#!/usr/bin/env python3
# simple pandad wrapper that updates the panda first
import os
import signal
import struct
import subprocess
import time
from pathlib import Path

from opendbc import INCLUDE_PATH
from panda import Panda, PandaDFU
from panda.python.constants import compute_version_hash
from openpilot.common.basedir import BASEDIR
from openpilot.common.params import Params
from openpilot.common.hardware import HARDWARE
from openpilot.common.swaglog import cloudlog


def panda_ready() -> bool:
  """Is the panda up and running the firmware we ship?"""
  try:
    # a healthy panda answers on SPI within ~200ms of reset
    if not Panda.wait_for_panda(None, timeout=1):
      cloudlog.warning("no panda found")
      return False
    with Panda(cli=False) as p:
      if p.bootstub:
        cloudlog.warning(f"panda stuck in bootstub, version {p.get_version()}")
        return False
      if not p.up_to_date():
        cloudlog.warning(f"panda firmware out of date, version {p.get_version()}")
        return False
      return True
  except Exception:
    # e.g. SPI protocol mismatch with old firmware
    cloudlog.exception("pandad.panda_check_failed")
    return False


def flash_panda() -> None:
  """Reflash bootstub + app from the ST bootloader. Works from any state the panda can be in."""
  cloudlog.warning("flashing panda")
  HARDWARE.recover_internal_panda()
  assert Panda.wait_for_dfu(None, timeout=5), "panda didn't enter DFU"
  with PandaDFU(None) as dfu:
    dfu.recover()

  assert Panda.wait_for_panda(None, timeout=5), "panda didn't boot into bootstub"
  with Panda(cli=False) as p:
    p.flash()
  cloudlog.warning("done flashing panda")


tici_flash_last_attempt = -30.0


def _wait_internal_tici_panda(timeout: float = 10.0) -> str | None:
  """Wait for the internal panda on its fixed USB port; return its serial."""
  usb = Path("/sys/bus/usb/devices/1-1.2")
  deadline = time.monotonic() + timeout
  while time.monotonic() < deadline:
    try:
      serial = (usb / "serial").read_text().strip()
    except OSError:
      serial = ""
    if serial:
      return serial
    time.sleep(0.1)
  return None


def flash_tici_panda(firmware: Path) -> bool:
  """Flash the internal tici F4 panda from any state. Returns True on success."""
  bootstub = firmware.parent / "bootstub.panda.bin"

  # App-mode flash first: reset with BOOT0 low so the chip re-enumerates
  # running whatever it already has, then flash through it. ROM-DFU
  # enumeration can fail (EPROTO) on some units and wedge the panda
  # off-bus, so DFU is only the fallback.
  try:
    cloudlog.warning("tici panda: app-mode flash")
    HARDWARE.reset_internal_panda()
    serial = _wait_internal_tici_panda()
    if serial is not None and Panda.wait_for_panda(serial, timeout=10):
      with Panda(serial, cli=False) as p:
        p.flash(fn=firmware)
      HARDWARE.reset_internal_panda()
      cloudlog.warning("done flashing tici panda (app-mode)")
      return True
    cloudlog.warning("tici panda didn't enumerate after reset; trying DFU")
  except Exception:
    cloudlog.exception("tici panda app-mode flash failed; trying DFU")
    HARDWARE.reset_internal_panda()

  # Fallback: reflash bootstub + app from the ST ROM bootloader. Works from
  # any state the panda can be in.
  try:
    cloudlog.warning("tici panda: recovering into DFU")
    HARDWARE.recover_internal_panda()
    if not Panda.wait_for_dfu(None, timeout=10):
      cloudlog.warning("tici panda didn't enter DFU")
      return False

    with PandaDFU(None) as dfu:
      if bootstub.is_file():
        dfu.recover(fn=bootstub)
      else:
        cloudlog.warning("tici panda bootstub image missing, using default")
        dfu.recover()

    if not Panda.wait_for_panda(None, timeout=10):
      cloudlog.warning("tici panda didn't come back as bootstub")
      return False

    with Panda(cli=False) as p:
      p.flash(fn=firmware)

    HARDWARE.reset_internal_panda()
    cloudlog.warning("done flashing tici panda (DFU)")
    return True
  except Exception:
    cloudlog.exception("tici panda flash failed")
    HARDWARE.reset_internal_panda()
    return False


def tici_panda_serial(firmware: Path) -> str | None:
  # USB may take several seconds to enumerate. Pin the internal device rather
  # than claiming an arbitrary Panda that happens to be attached.
  usb = Path("/sys/bus/usb/devices/1-1.2")
  try:
    serial = (usb / "serial").read_text().strip()
  except OSError:
    return None
  context, handle, _, bootstub = Panda.usb_connect(serial, claim=False, no_error=True)
  if handle is None:
    return None

  try:
    # Panda() configures the bus and heartbeat on connect. Check compatibility
    # with read-only requests before letting the native daemon take ownership.
    versions = handle.controlRead(Panda.REQUEST_IN, 0xdd, 0, 0, 8)
    source = firmware.parents[2]
    expected = struct.pack("<II", compute_version_hash(source / "board/health.h"),
                           compute_version_hash(Path(INCLUDE_PATH) / "opendbc/safety/can.h"))
    if bootstub or versions != expected:
      # old or bootstub tici firmware: flash what this build ships instead of
      # failing forever. Rate-limit so a failing flash doesn't hammer DFU.
      global tici_flash_last_attempt
      cloudlog.warning(f"Tici Panda firmware mismatch (bootstub={bootstub}), flashing expected firmware")
      now = time.monotonic()
      if now - tici_flash_last_attempt > 30.0:
        tici_flash_last_attempt = now
        flash_tici_panda(firmware)
      return None
    signature = handle.controlRead(Panda.REQUEST_IN, 0xd3, 0, 0, 64) + handle.controlRead(Panda.REQUEST_IN, 0xd4, 0, 0, 64)
    if signature != Panda.get_signature_from_firmware(firmware):
      # wire protocol is fine but the firmware is from a different build of this
      # tree: reflash it too, instead of failing forever
      cloudlog.warning("Tici Panda firmware does not match this build, flashing expected firmware")
      now = time.monotonic()
      if now - tici_flash_last_attempt > 30.0:
        tici_flash_last_attempt = now
        flash_tici_panda(firmware)
      return None
  finally:
    handle.close()
    context.close()
  return serial


def main() -> None:
  # signal pandad to close the relay and exit
  def signal_handler(signum, frame):
    cloudlog.info(f"Caught signal {signum}, exiting")
    nonlocal do_exit
    do_exit = True
    if process is not None:
      process.send_signal(signal.SIGINT)

  process = None
  do_exit = False
  signal.signal(signal.SIGINT, signal_handler)

  tici = HARDWARE.get_device_type() == "tici"
  tici_firmware = Path(BASEDIR) / "panda_tici/board/obj/panda.bin.signed"
  if tici:
    if not tici_firmware.is_file():
      cloudlog.error("Tici needs a matching STM32F4 Panda firmware build")
      return
  else:
    # check health for lost heartbeat
    try:
      for s in Panda.list():
        with Panda(s) as p:
          health = p.health()
          if p.is_internal() and health["heartbeat_lost"]:
            Params().put_bool("PandaHeartbeatLost", True, block=True)
            cloudlog.event("heartbeat lost", deviceState=health)
    except Exception:
      cloudlog.exception("pandad.uncaught_exception")

  count = 0
  while not do_exit:
    try:
      cloudlog.event("pandad.flash_and_connect", count=count)
      count += 1

      args = ["./pandad"]
      if tici:
        serial = tici_panda_serial(tici_firmware)
        if serial is None:
          # panda absent, wedged, or parked in DFU: periodically run the
          # recovery (GPIO reset / DFU flash) instead of retrying silently
          global tici_flash_last_attempt
          now = time.monotonic()
          if now - tici_flash_last_attempt > 30.0:
            tici_flash_last_attempt = now
            cloudlog.warning("tici panda not connecting, running recovery")
            flash_tici_panda(tici_firmware)
          time.sleep(1)
          continue
        args.append(serial)
      else:
        # a missing Panda is not fatal: like a normal install, the device
        # stays usable (offroad UI up) and we retry until one appears
        if not Panda.wait_for_panda(None, timeout=5):
          time.sleep(5)
          continue

        HARDWARE.reset_internal_panda()
        if not panda_ready():
          flash_panda()
          assert panda_ready(), "panda not ready after flashing"

      # run real pandad
      os.environ['MANAGER_DAEMON'] = 'pandad'
      process = subprocess.Popen(args, cwd=os.path.join(BASEDIR, "openpilot/selfdrive/pandad"))
      process.wait()
    except Exception:
      cloudlog.exception("pandad.uncaught_exception")
      time.sleep(1 if tici else 5)


if __name__ == "__main__":
  main()
