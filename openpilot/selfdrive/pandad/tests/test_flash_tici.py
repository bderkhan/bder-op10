#!/usr/bin/env python3
"""flash_tici_panda must try the app-mode flash before ROM-DFU."""

import unittest
from unittest import mock

import openpilot.selfdrive.pandad.pandad as pandad


FW = "/nonexistent/panda.bin.signed"


def _patches(panda_cls):
  hardware = mock.MagicMock()
  dfu_cls = mock.MagicMock()
  params_cls = mock.MagicMock()
  choice = pandad.FirmwareChoice()
  startup_choice_mock = mock.MagicMock(return_value=choice)
  firmware_path_mock = mock.MagicMock(return_value=FW)
  wait_mock = mock.MagicMock(return_value="fake-serial")
  return mock.patch.multiple(
    pandad,
    HARDWARE=hardware,
    Panda=panda_cls,
    PandaDFU=dfu_cls,
    Params=params_cls,
    startup_choice=startup_choice_mock,
    firmware_path=firmware_path_mock,
    _wait_internal_tici_panda=wait_mock,
  ), hardware, dfu_cls, firmware_path_mock, choice


def _entered(cls_mock):
  return cls_mock.return_value.__enter__.return_value


class TestFlashTiciPanda(unittest.TestCase):

  def test_app_mode_flash_first(self):
    panda_cls = mock.MagicMock()
    panda_cls.wait_for_panda = mock.MagicMock(return_value=True)
    patches, hardware, dfu_cls, fw_mock, choice = _patches(panda_cls)
    with patches:
      ok = pandad.flash_tici_panda()
    self.assertTrue(ok)
    fw_mock.assert_called_once_with(pandad.FW_PATH, pandad.McuType.F4.config.app_fn, choice)
    # reset (BOOT0 low) drives the flow, ROM-DFU is never touched
    self.assertGreaterEqual(hardware.reset_internal_panda.call_count, 2)
    hardware.recover_internal_panda.assert_not_called()
    dfu_cls.assert_not_called()
    panda_cls.wait_for_panda.assert_called_once_with("fake-serial", timeout=10)
    panda_cls.assert_called_once_with("fake-serial", cli=False)
    _entered(panda_cls).flash.assert_called_once_with(fn=FW)

  def test_dfu_fallback_when_enumeration_fails(self):
    panda_cls = mock.MagicMock()
    # first wait (app-mode) fails, second wait (DFU bootstub) succeeds
    panda_cls.wait_for_panda = mock.MagicMock(side_effect=[False, True])
    patches, hardware, dfu_cls, fw_mock, choice = _patches(panda_cls)
    with patches:
      ok = pandad.flash_tici_panda()
    self.assertTrue(ok)
    fw_mock.assert_called_once_with(pandad.FW_PATH, pandad.McuType.F4.config.app_fn, choice)
    hardware.reset_internal_panda.assert_called()
    hardware.recover_internal_panda.assert_called_once()
    dfu_cls.assert_called_once_with(None)
    _entered(dfu_cls).recover.assert_called_once_with()
    _entered(panda_cls).flash.assert_called_once_with(fn=FW)

  def test_dfu_fallback_when_app_flash_raises(self):
    panda_cls = mock.MagicMock()
    panda_cls.wait_for_panda = mock.MagicMock(return_value=True)
    dfu_panda = mock.MagicMock()
    # first construction raises (app-mode flash), second succeeds (DFU path)
    panda_cls.return_value.__enter__ = mock.MagicMock(
      side_effect=[RuntimeError("EPROTO"), dfu_panda])
    panda_cls.return_value.__exit__ = mock.MagicMock(return_value=False)
    patches, hardware, dfu_cls, fw_mock, choice = _patches(panda_cls)
    with patches:
      ok = pandad.flash_tici_panda()
    self.assertTrue(ok)
    fw_mock.assert_called_once_with(pandad.FW_PATH, pandad.McuType.F4.config.app_fn, choice)
    hardware.recover_internal_panda.assert_called_once()
    dfu_cls.assert_called_once_with(None)
    _entered(dfu_cls).recover.assert_called_once_with()
    dfu_panda.flash.assert_called_once_with(fn=FW)


if __name__ == "__main__":
  unittest.main()
