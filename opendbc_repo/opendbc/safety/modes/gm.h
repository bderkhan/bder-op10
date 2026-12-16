#ifndef SAFETY_MODES_GM_H
#define SAFETY_MODES_GM_H

#include "opendbc/safety/declarations.h"

// TODO: do checksum and counter checks. Add correct timestep, 0.1s for now.
#define GM_COMMON_RX_CHECKS \
    {.msg = {{0x184, 0, 8, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}}, \
    {.msg = {{0x34A, 0, 5, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}}, \
    {.msg = {{0x1E1, 0, 7, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}}, \
    {.msg = {{0x1C4, 0, 8, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}}, \
    {.msg = {{0xC9, 0, 8, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}}, \

#define GM_ACC_RX_CHECKS \
    {.msg = {{0xBE, 0, 6, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true},    /* Volt, Silverado, Acadia Denali */ \
             {0xBE, 0, 7, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true},    /* Bolt EUV */ \
             {0xBE, 0, 8, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}}},  /* Escalade */ \

#define GM_BTN_UNPRESS 1U
#define GM_BTN_RESUME 2U
#define GM_BTN_SET 3U
#define GM_BTN_CANCEL 6U

static void gm_rx_hook(const CANPacket_t *msg) {
  const uint32_t GM_GAS_INTERCEPTOR_THRESHOLD = 550U;
  const uint32_t GM_STANDSTILL_THRSLD = 10U;  // 0.311kph

  if (msg_matches(msg, 0x184U, 0U)) {
    int torque_driver_new = to_signed(GET_BYTES_BE(msg, 6, 2) & 0x7FFU, 11);
    // update array of samples
    update_sample(&safety.torque_driver, torque_driver_new);
  }

  // sample rear wheel speeds
  if (msg_matches(msg, 0x34AU, 0U)) {
    uint32_t left_rear_speed = GET_BYTES_BE(msg, 0, 2);
    uint32_t right_rear_speed = GET_BYTES_BE(msg, 2, 2);
    safety.vehicle_moving = (left_rear_speed > GM_STANDSTILL_THRSLD) || (right_rear_speed > GM_STANDSTILL_THRSLD);
  }

  // ACC steering wheel buttons (GM_CAM is tied to the PCM)
  if (msg_matches(msg, 0x1E1U, 0U) && (!safety_setup.gm_pcm_cruise || safety_setup.gm_cc_long)) {
    uint8_t button = (msg->data[5] & 0x70U) >> 4;

    // enter controls on falling edge of set or rising edge of resume (avoids fault)
    bool set = (button != GM_BTN_SET) && (safety.cruise_button_prev == GM_BTN_SET);
    bool res = (button == GM_BTN_RESUME) && (safety.cruise_button_prev != GM_BTN_RESUME);
    if (set || res) {
      enter_controls();
    }

    // exit controls on cancel press
    if (button == GM_BTN_CANCEL) {
      exit_controls();
    }

    safety.cruise_button_prev = button;
  }

  // Reference for brake pressed signals:
  // https://github.com/commaai/openpilot/blob/master/selfdrive/car/gm/carstate.py
  if ((safety_setup.gm_hw == GM_ASCM) && !safety_setup.gm_alt_brake && msg_matches(msg, 0xBEU, 0U)) {
    safety.brake_pressed = msg->data[1] >= 8U;
  }

  if (safety_setup.gm_alt_brake && msg_matches(msg, 0xF1U, 0U)) {
    safety.brake_pressed = msg->data[1] >= 6U;
  }

  if (msg_matches(msg, 0xC9U, 0U) && (safety_setup.gm_hw == GM_CAM)) {
    safety.brake_pressed = GET_BIT(msg, 40U);
  }

  if (msg_matches(msg, 0x1C4U, 0U)) {
    if (!safety_setup.gm_gas_interceptor) {
      safety.gas_pressed = msg->data[5] != 0U;
    }

    // enter controls on rising edge of ACC, exit controls when ACC off
    if (safety_setup.gm_pcm_cruise && safety_setup.gm_has_acc) {
      bool cruise_engaged = (msg->data[1] >> 5) != 0U;
      pcm_cruise_check(cruise_engaged);
    }
  }

  // Conventional cruise has a separate status message.
  if (!safety_setup.gm_has_acc && msg_matches(msg, 0x3D1U, 0U)) {
    bool cruise_engaged = (msg->data[4] >> 7) != 0U;
    if (safety_setup.gm_cc_long) {
      pcm_cruise_check(cruise_engaged);
    } else {
      safety.cruise_engaged_prev = cruise_engaged;
    }
  }

  if (safety_setup.gm_gas_interceptor && msg_matches(msg, 0x201U, 0U)) {
    unsigned int track1 = GET_BYTES_BE(msg, 0, 2);
    unsigned int track2 = GET_BYTES_BE(msg, 2, 2);
    safety.gas_pressed = ((track1 + track2) / 2U) > GM_GAS_INTERCEPTOR_THRESHOLD;
  }

  if (msg_matches(msg, 0xBDU, 0U)) {
    safety.regen_braking = (msg->data[0] >> 4) != 0U;
  }
}

static bool gm_tx_hook(const CANPacket_t *msg) {
  const TorqueSteeringLimits GM_STEERING_LIMITS = {
    .max_torque = 300,
    .max_rate_up = 10,
    .max_rate_down = 15,
    .driver_torque_allowance = 65,
    .driver_torque_multiplier = 4,
    .max_rt_delta = 128,
    .type = TorqueDriverLimited,
  };

  bool tx = true;

  // BRAKE: safety check
  if (msg->addr == 0x315U) {
    uint32_t brake = GET_BYTES_BE(msg, 0, 2) & 0xFFFU;
    brake = (0x1000U - brake) & 0xFFFU;
    if (longitudinal_brake_checks((int)brake, *safety_setup.gm_long_limits)) {
      tx = false;
    }
  }

  // LKA STEER: safety check
  if (msg->addr == 0x180U) {
    int desired_torque = to_signed(GET_BYTES_BE(msg, 0, 2) & 0x7FFU, 11);

    bool steer_req = GET_BIT(msg, 3U);

    if (steer_torque_cmd_checks(desired_torque, steer_req, GM_STEERING_LIMITS)) {
      tx = false;
    }
  }

  if (msg->addr == 0x200U) {
    bool pedal_blocked = !get_longitudinal_allowed() || safety.brake_pressed_prev;
    bool pedal_command = (msg->data[0] != 0U) || (msg->data[1] != 0U);
    if (!safety_setup.gm_gas_interceptor || (pedal_blocked && pedal_command)) {
      tx = false;
    }
  }

  // GAS/REGEN: safety check
  if (msg->addr == 0x2CBU) {
    bool apply = GET_BIT(msg, 0U);
    // convert float CAN signal to an int for gas checks: 22534 / 0.125 = 180272
    int gas_regen = from_offset(GET_BYTES_BE(msg, 1, 3) & 0x7FFFFU, 180272);

    // Allow apply bit in pre-enabled and overriding states
    const bool apply_violation = !safety.controls_allowed && apply;
    const bool gas_violation = longitudinal_gas_checks(gas_regen, *safety_setup.gm_long_limits);
    bool violation = apply_violation || gas_violation;

    if (violation) {
      tx = false;
    }
  }

  // BUTTONS: used for resume spamming and cruise cancellation with stock longitudinal
  if (msg->addr == 0x1E1U) {
    uint8_t button = (msg->data[5] >> 4) & 0x7U;

    bool allowed = false;
    if (safety.cruise_engaged_prev) {
      if (safety_setup.gm_cc_long) {
        allowed = (button == GM_BTN_CANCEL) || (button == GM_BTN_SET) || (button == GM_BTN_RESUME) || (button == GM_BTN_UNPRESS);
      } else if (safety_setup.gm_pcm_cruise || safety_setup.gm_pedal_long) {
        allowed = (button == GM_BTN_CANCEL) && (!msg_matches(msg, 0x1E1U, 0U) || safety_setup.gm_pedal_long);
      } else {
        allowed = safety_setup.gm_gas_interceptor && (button == GM_BTN_CANCEL);
      }
    }
    if (!allowed) {
      tx = false;
    }
  }

  return tx;
}

static safety_config gm_init(uint16_t param) {
  const uint16_t GM_PARAM_HW_CAM = 1;
  const uint16_t GM_PARAM_EV = 4;

  // common safety checks assume unscaled integer values
  enum { GM_GAS_TO_CAN = 8 };  // 1 / 0.125

  static const LongitudinalLimits GM_ASCM_LONG_LIMITS = {
    .max_gas = 1018 * GM_GAS_TO_CAN,
    .min_gas = -650 * GM_GAS_TO_CAN,
    .inactive_gas = -650 * GM_GAS_TO_CAN,
    .max_brake = 400,
  };

  static const CanMsg GM_ASCM_TX_MSGS[] = {
    {0x200, 0, 6, .check_relay = false},
    {0x1E1, 0, 7, .check_relay = false},
    {0x180, 0, 4, .check_relay = true},
    {0x409, 0, 7, .check_relay = false},
    {0x40A, 0, 7, .check_relay = false},
    {0x2CB, 0, 8, .check_relay = true},
    {0x370, 0, 6, .check_relay = false},
    {0xA1, 1, 7, .check_relay = false},
    {0x306, 1, 8, .check_relay = false},
    {0x308, 1, 7, .check_relay = false},
    {0x310, 1, 2, .check_relay = false},
    {0x315, 0, 5, .check_relay = true},
  };

  static const LongitudinalLimits GM_CAM_LONG_LIMITS = {
    .max_gas = 1346 * GM_GAS_TO_CAN,
    .min_gas = -540 * GM_GAS_TO_CAN,
    .inactive_gas = -500 * GM_GAS_TO_CAN,
    .max_brake = 400,
  };

#ifdef ALLOW_DEBUG
  // block PSCMStatus (0x184); forwarded through openpilot to hide an alert from the camera
  static const CanMsg GM_CAM_LONG_TX_MSGS[] = {
    {0x200, 0, 6, .check_relay = false},
    {0x1E1, 0, 7, .check_relay = false},
    {0x180, 0, 4, .check_relay = true},
    {0x315, 0, 5, .check_relay = true},
    {0x2CB, 0, 8, .check_relay = true},
    {0x370, 0, 6, .check_relay = true},
    {0x184, 2, 8, .check_relay = true},
  };
#endif

  static const RxCheck gm_rx_checks[] = {
    GM_COMMON_RX_CHECKS
    GM_ACC_RX_CHECKS
  };

  static const RxCheck gm_ev_rx_checks[] = {
    GM_COMMON_RX_CHECKS
    GM_ACC_RX_CHECKS
    {.msg = {{0xBD, 0, 7, 40U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
  };

  static const RxCheck gm_no_acc_rx_checks[] = {
    GM_COMMON_RX_CHECKS
    {.msg = {{0x3D1, 0, 8, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
  };

  static const RxCheck gm_no_acc_ev_rx_checks[] = {
    GM_COMMON_RX_CHECKS
    {.msg = {{0x3D1, 0, 8, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{0xBD, 0, 7, 40U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
  };

  static const RxCheck gm_ev_alt_brake_rx_checks[] = {
    GM_COMMON_RX_CHECKS
    {.msg = {{0xF1, 0, 6, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{0xBD, 0, 7, 40U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
  };
  static const RxCheck gm_no_acc_ev_alt_brake_rx_checks[] = {
    GM_COMMON_RX_CHECKS
    {.msg = {{0xF1, 0, 6, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{0xBD, 0, 7, 40U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{0x3D1, 0, 8, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
  };

  static const RxCheck gm_pedal_rx_checks[] = {
    GM_COMMON_RX_CHECKS
    {.msg = {{0x3D1, 0, 8, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{0xBD, 0, 7, 40U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{0x201, 0, 6, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
  };

  static const CanMsg GM_CAM_TX_MSGS[] = {
    {0x200, 0, 6, .check_relay = false},
    {0x1E1, 0, 7, .check_relay = false},
    {0x180, 0, 4, .check_relay = true},
    {0x1E1, 2, 7, .check_relay = false},
    {0x184, 2, 8, .check_relay = true},
  };

  static const CanMsg GM_CC_LONG_TX_MSGS[] = {
    {0x180, 0, 4, .check_relay = true},
    {0x1E1, 0, 7, .check_relay = false},
    {0x1E1, 2, 7, .check_relay = false},
    {0x184, 2, 8, .check_relay = true},
  };

  if (GET_FLAG(param, GM_PARAM_HW_CAM)) {
    safety_setup.gm_hw = GM_CAM;
    safety_setup.gm_long_limits = &GM_CAM_LONG_LIMITS;
  } else {
    safety_setup.gm_hw = GM_ASCM;
    safety_setup.gm_long_limits = &GM_ASCM_LONG_LIMITS;
  }

  const uint16_t GM_PARAM_PEDAL_INTERCEPTOR = 16;
  const uint16_t GM_PARAM_PEDAL_LONG = 32;
  safety_setup.gm_gas_interceptor = GET_FLAG(param, GM_PARAM_PEDAL_INTERCEPTOR);
  safety_setup.gm_pedal_long = GET_FLAG(param, GM_PARAM_PEDAL_LONG);
  const uint16_t GM_PARAM_CC_LONG = 64;
  safety_setup.gm_cc_long = GET_FLAG(param, GM_PARAM_CC_LONG);
#ifdef ALLOW_DEBUG
  const uint16_t GM_PARAM_HW_CAM_LONG = 2;
  const bool gm_cam_long = GET_FLAG(param, GM_PARAM_HW_CAM_LONG);
#else
  const bool gm_cam_long = false;
#endif
  safety_setup.gm_pcm_cruise = (safety_setup.gm_hw == GM_CAM) && !gm_cam_long && !safety_setup.gm_pedal_long;

  const uint16_t GM_PARAM_NO_ACC = 8;
  safety_setup.gm_has_acc = !GET_FLAG(param, GM_PARAM_NO_ACC);

  safety_config ret = BUILD_SAFETY_CFG(gm_rx_checks, GM_ASCM_TX_MSGS);
  if (safety_setup.gm_hw == GM_CAM) {
    if (safety_setup.gm_cc_long) {
      SET_TX_MSGS(GM_CC_LONG_TX_MSGS, ret);
#ifdef ALLOW_DEBUG
    } else if (gm_cam_long) {
      SET_TX_MSGS(GM_CAM_LONG_TX_MSGS, ret);
#endif
    } else {
      SET_TX_MSGS(GM_CAM_TX_MSGS, ret);
    }
  }

  const bool gm_ev = GET_FLAG(param, GM_PARAM_EV);
  safety_setup.gm_alt_brake = gm_ev && (safety_setup.gm_hw == GM_ASCM) && !safety_setup.gm_gas_interceptor;
  if (safety_setup.gm_gas_interceptor) {
    SET_RX_CHECKS(gm_pedal_rx_checks, ret);
  } else if (safety_setup.gm_alt_brake) {
    if (safety_setup.gm_has_acc) {
      SET_RX_CHECKS(gm_ev_alt_brake_rx_checks, ret);
    } else {
      SET_RX_CHECKS(gm_no_acc_ev_alt_brake_rx_checks, ret);
    }
  } else if (!safety_setup.gm_has_acc) {
    if (gm_ev) {
      SET_RX_CHECKS(gm_no_acc_ev_rx_checks, ret);
    } else {
      SET_RX_CHECKS(gm_no_acc_rx_checks, ret);
    }
  } else if (gm_ev) {
    SET_RX_CHECKS(gm_ev_rx_checks, ret);
  } else {
    // Keep the default ACC receive checks for non-EVs.
  }

  // ASCM does not forward any messages
  if ((safety_setup.gm_hw == GM_ASCM) || safety_setup.gm_cc_long) {
    ret.disable_forwarding = true;
  }
  return ret;
}

static const safety_hooks gm_hooks = {
  .init = gm_init,
  .rx = gm_rx_hook,
  .tx = gm_tx_hook,
};

#endif  // SAFETY_MODES_GM_H
