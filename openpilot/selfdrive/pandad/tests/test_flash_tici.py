#!/usr/bin/env python3
"""flash_tici_panda must try the app-mode flash before ROM-DFU."""

import unittest
from pathlib import Path
from unittest import mock

import openpilot.selfdrive.pandad.pandad as pandad


FW = Path("/nonexistent/panda.bin.signed")


def _patches(panda_cls):
  hardware = mock.MagicMock()
  dfu_cls = mock.MagicMock()
  return mock.patch.multiple(
    pandad, HARDWARE=hardware, Panda=panda_cls, PandaDFU=dfu_cls,
    _wait_internal_tici_panda=mock.MagicMock(return_value="fake-serial"),
  ), hardware, dfu_cls


def _entered(panda_cls):
  return panda_cls.return_value.__enter__.return_value


class TestFlashTiciPanda(unittest.TestCase):

  def test_app_mode_flash_first(self):
    panda_cls = mock.MagicMock()
    panda_cls.wait_for_panda = mock.MagicMock(return_value=True)
    patches, hardware, dfu_cls = _patches(panda_cls)
    with patches:
      ok = pandad.flash_tici_panda(FW)
    self.assertTrue(ok)
    # reset (BOOT0 low) drives the flow, ROM-DFU is never touched
    self.assertGreaterEqual(hardware.reset_internal_panda.call_count, 1)
    hardware.recover_internal_panda.assert_not_called()
    dfu_cls.assert_not_called()
    panda_cls.wait_for_panda.assert_called_once()
    _entered(panda_cls).flash.assert_called_once_with(fn=FW)

  def test_dfu_fallback_when_enumeration_fails(self):
    panda_cls = mock.MagicMock()
    # first wait (app-mode) fails, second wait (DFU bootstub) succeeds
    panda_cls.wait_for_panda = mock.MagicMock(side_effect=[False, True])
    patches, hardware, dfu_cls = _patches(panda_cls)
    with patches:
      ok = pandad.flash_tici_panda(FW)
    self.assertTrue(ok)
    hardware.reset_internal_panda.assert_called()
    hardware.recover_internal_panda.assert_called_once()
    dfu_cls.assert_called_once()
    _entered(panda_cls).flash.assert_called_once_with(fn=FW)

  def test_dfu_fallback_when_app_flash_raises(self):
    panda_cls = mock.MagicMock()
    panda_cls.wait_for_panda = mock.MagicMock(return_value=True)
    # first construction raises (app-mode flash), second succeeds (DFU path)
    panda_cls.return_value.__enter__ = mock.MagicMock(
      side_effect=[RuntimeError("EPROTO"), mock.MagicMock()])
    panda_cls.return_value.__exit__ = mock.MagicMock(return_value=False)
    patches, hardware, dfu_cls = _patches(panda_cls)
    with patches:
      ok = pandad.flash_tici_panda(FW)
    self.assertTrue(ok)
    hardware.recover_internal_panda.assert_called_once()
    dfu_cls.assert_called_once()


if __name__ == "__main__":
  unittest.main()
