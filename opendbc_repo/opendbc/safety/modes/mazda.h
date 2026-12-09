#ifndef SAFETY_MODES_MAZDA_H
#define SAFETY_MODES_MAZDA_H

#include "opendbc/safety/declarations.h"
#include "opendbc/safety/modes/mazda_stock_aol.h"

// CAN msgs we care about
/********** GEN1 msgs **********/
#define MAZDA_LKAS          0x243U
#define MAZDA_LKAS_HUD      0x440U
#define MAZDA_CRZ_CTRL      0x21cU
#define MAZDA_CRZ_BTNS      0x09dU
#define MAZDA_STEER_TORQUE  0x240U
#define MAZDA_ENGINE_DATA   0x202U
#define MAZDA_PEDALS        0x165U
#define MAZDA_TI_FEEDBACK   0x24AU  // GEN1 Torque Interceptor driver torque (aux bus)
// GEN1 Radar Interceptor
#define MAZDA_CRZ_INFO      0x21BU
#define MAZDA_RADAR_361     0x361U
#define MAZDA_RADAR_362     0x362U
#define MAZDA_RADAR_363     0x363U
#define MAZDA_RADAR_364     0x364U
#define MAZDA_RADAR_365     0x365U
#define MAZDA_RADAR_366     0x366U
#define MAZDA_RADAR_499     0x499U
/************* GEN2 msgs *************/
#define MAZDA_2019_BRAKE          0x43FU  // main bus
#define MAZDA_2019_GAS            0x202U  // camera bus. DBC: ENGINE_DATA
#define MAZDA_2019_CRUISE         0x44AU  // main bus (GEN2), aux bus (GEN3). DBC: CRUZE_STATE
#define MAZDA_2019_SPEED          0x217U  // camera bus. DBC: SPEED
#define MAZDA_2019_STEER_TORQUE   0x24BU  // aux bus. DBC: TI_FEEDBACK
#define MAZDA_2019_ACC            0x220U  // camera bus. DBC: ACC
#define MAZDA_TI_LKAS             0x249U  // aux bus. Torque Interceptor steering command
/************* GEN3 msgs *************/
#define MAZDA_2023_SPEED          0x215U  // camera bus. DBC: WHEEL_SPEEDS
#define MAZDA_2023_BRAKE          0x9FU   // main bus. DBC: BRAKE_PEDAL

// CAN bus numbers
#define MAZDA_MAIN 0
#define MAZDA_AUX  1
#define MAZDA_CAM  2

// safety param flags (opendbc.car.mazda.values.MazdaFlags). GEN1 is implied when neither GEN2
// nor GEN3 is set, so an unmodified GEN1 car keeps param 0 for the stock AOL path.
#define MAZDA_FLAG_GEN2               2U
#define MAZDA_FLAG_GEN3               4U
#define MAZDA_FLAG_TORQUE_INTERCEPTOR 8U
#define MAZDA_FLAG_RADAR_INTERCEPTOR  16U
#define MAZDA_FLAG_NO_FSC             32U
#define MAZDA_FLAG_NO_MRCC            64U

#define MAZDA_TI_MAX_TORQUE 600

static bool mazda_gen2 = false;
static bool mazda_gen3 = false;
static bool mazda_torque_interceptor = false;
static bool mazda_radar_interceptor = false;
static bool mazda_no_mrcc = false;

static int mazda_get_int16(const CANPacket_t *msg) {
  int value = (msg->data[0] << 8) | msg->data[1];
  if (value >= 32768) {
    value -= 65536;
  }
  return value;
}

static void mazda_gen1_rx_hook(const CANPacket_t *msg) {
  if (msg_matches(msg, MAZDA_ENGINE_DATA, MAZDA_MAIN)) {
    // sample speed: scale by 0.01 to get kph
    int speed = (msg->data[2] << 8) | msg->data[3];
    vehicle_moving = speed > 10;  // moving when speed > 0.1 kph
  }

  if (!mazda_torque_interceptor && msg_matches(msg, MAZDA_STEER_TORQUE, MAZDA_MAIN)) {
    int torque_driver_new = msg->data[0] - 127U;
    // update array of samples
    update_sample(&torque_driver, torque_driver_new);
  }

  if (mazda_torque_interceptor && msg_matches(msg, MAZDA_TI_FEEDBACK, MAZDA_AUX)) {
    int torque_driver_new = msg->data[0] - 127U;
    update_sample(&torque_driver, torque_driver_new);
  }

  // enter controls on rising edge of ACC, exit controls on ACC off
  if (!mazda_no_mrcc && !mazda_radar_interceptor && msg_matches(msg, MAZDA_CRZ_CTRL, MAZDA_MAIN)) {
    bool cruise_engaged = msg->data[0] & 0x8U;
    const bool was_allowed = controls_allowed;
    pcm_cruise_check(cruise_engaged);
    mazda_aol_engagement(msg, cruise_engaged, !was_allowed && controls_allowed);
  }

  if (msg_matches(msg, MAZDA_ENGINE_DATA, MAZDA_MAIN)) {
    gas_pressed = (msg->data[4] | (msg->data[5] & 0xF0U)) != 0U;
  }

  if (msg_matches(msg, MAZDA_PEDALS, MAZDA_MAIN)) {
    brake_pressed = (msg->data[0] & 0x10U);
    if (mazda_radar_interceptor || mazda_no_mrcc) {
      // without stock CRZ_CTRL, cruise state comes from PEDALS
      bool cruise_engaged = msg->data[0] & 0x8U;
      pcm_cruise_check(cruise_engaged);
    }
  }
}

static void mazda_gen2_gen3_rx_hook(const CANPacket_t *msg) {
  if (mazda_gen2 && msg_matches(msg, MAZDA_2019_BRAKE, MAZDA_MAIN)) {
    brake_pressed = (msg->data[5] & 0x4U);
  }

  if (mazda_gen3 && msg_matches(msg, MAZDA_2023_BRAKE, MAZDA_MAIN)) {
    brake_pressed = (msg->data[7] & 0x8U);
  }

  if (mazda_gen2 && msg_matches(msg, MAZDA_2019_CRUISE, MAZDA_MAIN)) {
    acc_main_on = true;
    bool cruise_engaged = msg->data[0] & 0x20U;
    bool pre_enable = msg->data[0] & 0x40U;
    pcm_cruise_check(cruise_engaged || pre_enable);
  }

  if (mazda_gen3 && msg_matches(msg, MAZDA_2019_CRUISE, MAZDA_AUX)) {
    uint8_t state = msg->data[0] & 0x70U;
    bool cruise_engaged = (state == 0x30U);
    bool cruise_override = (state == 0x40U);
    acc_main_on = true;
    pcm_cruise_check(cruise_engaged || cruise_override);
  }

  // driver torque comes from the Torque Interceptor
  if (msg_matches(msg, MAZDA_2019_STEER_TORQUE, MAZDA_AUX)) {
    update_sample(&torque_driver, mazda_get_int16(msg));
  }

  if (msg_matches(msg, MAZDA_2019_GAS, MAZDA_CAM)) {
    gas_pressed = (msg->data[4] | (msg->data[5] & 0xC0U)) != 0U;
  }

  if (mazda_gen2 && msg_matches(msg, MAZDA_2019_SPEED, MAZDA_CAM)) {
    // sample speed: scale by 0.01 to get kph
    int speed = (msg->data[4] << 8) | msg->data[5];
    vehicle_moving = speed > 10;  // moving when speed > 0.1 kph
  }

  if (mazda_gen3 && msg_matches(msg, MAZDA_2023_SPEED, MAZDA_CAM)) {
    int speed_raw = (msg->data[0] << 8) | msg->data[1];  // front left wheel speed, offset by 10000
    vehicle_moving = speed_raw != 10000;
  }
}

// track msgs coming from OP so that we know what CAM msgs to drop and what to forward
static void mazda_rx_hook(const CANPacket_t *msg) {
  mazda_aol_rx(msg);
  if (mazda_gen2 || mazda_gen3) {
    mazda_gen2_gen3_rx_hook(msg);
  } else {
    mazda_gen1_rx_hook(msg);
  }
}

static bool mazda_tx_hook(const CANPacket_t *msg) {
  const TorqueSteeringLimits MAZDA_STEERING_LIMITS = {
    .max_torque = 800,
    .max_rate_up = 10,
    .max_rate_down = 25,
    .max_rt_delta = 300,
    .driver_torque_multiplier = 1,
    .driver_torque_allowance = 15,
    .type = TorqueDriverLimited,
  };

  const TorqueSteeringLimits MAZDA_2019_STEERING_LIMITS = {
    .max_torque = 8000,
    .max_rate_up = 45,
    .max_rate_down = 80,
    .max_rt_delta = 1688,  // (45*100hz*250000/1000000)*1.5
    .driver_torque_multiplier = 1,
    .driver_torque_allowance = 1400,
    .type = TorqueDriverLimited,
  };

  bool tx = true;
  if (mazda_gen2 || mazda_gen3) {
    if (msg_matches(msg, MAZDA_TI_LKAS, MAZDA_AUX)) {
      int desired_torque = mazda_get_int16(msg);  // signal is signed
      if (steer_torque_cmd_checks(desired_torque, -1, MAZDA_2019_STEERING_LIMITS)) {
        tx = false;
      }
    }
    // MAZDA_2019_ACC is the stock ACC message re-sent with openpilot's accel; it is only relay-checked,
    // as it must keep flowing while openpilot is disengaged.
    return tx;
  }

  // steer cmd checks
  if (msg_matches(msg, MAZDA_LKAS, MAZDA_MAIN)) {
    int desired_torque = (((msg->data[0] & 0x0FU) << 8) | msg->data[1]) - 2048U;

    if (steer_torque_cmd_checks(desired_torque, -1, MAZDA_STEERING_LIMITS)) {
      tx = false;
    }
  }

  // GEN1 Torque Interceptor command (CAM_LKAS2, same encoding as CAM_LKAS). The stock LKAS command
  // already owns the rate-limited torque history, so the TI command gets stateless checks:
  // no torque unless controls are allowed, and never more than the TI torque limit.
  if (mazda_torque_interceptor && msg_matches(msg, MAZDA_TI_LKAS, MAZDA_AUX)) {
    int desired_torque = (((msg->data[0] & 0x0FU) << 8) | msg->data[1]) - 2048U;
    bool violation = !controls_allowed && (desired_torque != 0);
    violation |= safety_max_limit_check(desired_torque, MAZDA_TI_MAX_TORQUE, -MAZDA_TI_MAX_TORQUE);
    if (violation) {
      tx = false;
    }
  }

  // cruise buttons check
  if (msg_matches(msg, MAZDA_CRZ_BTNS, MAZDA_MAIN)) {
    // allow resume spamming while controls allowed, but
    // only allow cancel while controls not allowed
    bool cancel_cmd = (msg->data[0] == 0x1U);
    if (!controls_allowed && !cancel_cmd) {
      tx = false;
    }
  }

  mazda_aol_tx_commit(msg, tx && !relay_malfunction);
  return tx;
}

static safety_config mazda_init(uint16_t param) {
  static CanMsg MAZDA_TX_MSGS[] = {
    {MAZDA_LKAS, 0, 8, .check_relay = true},
    {MAZDA_CRZ_BTNS, 0, 8, .check_relay = false},
    {MAZDA_LKAS_HUD, 0, 8, .check_relay = true},
  };

  static const CanMsg MAZDA_TI_TX_MSGS[] = {
    {MAZDA_LKAS, 0, 8, .check_relay = true},
    {MAZDA_TI_LKAS, 1, 8, .check_relay = false},
    {MAZDA_CRZ_BTNS, 0, 8, .check_relay = false},
    {MAZDA_LKAS_HUD, 0, 8, .check_relay = true},
  };

#define MAZDA_RI_TX_COMMON \
    {MAZDA_LKAS, 0, 8, .check_relay = true}, {MAZDA_CRZ_BTNS, 0, 8, .check_relay = false}, \
    {MAZDA_LKAS_HUD, 0, 8, .check_relay = true}, {MAZDA_CRZ_CTRL, 0, 8, .check_relay = true}, \
    {MAZDA_CRZ_INFO, 0, 8, .check_relay = true}, {MAZDA_RADAR_361, 0, 8, .check_relay = true}, \
    {MAZDA_RADAR_362, 0, 8, .check_relay = true}, {MAZDA_RADAR_363, 0, 8, .check_relay = true}, \
    {MAZDA_RADAR_364, 0, 8, .check_relay = true}, {MAZDA_RADAR_365, 0, 8, .check_relay = true}, \
    {MAZDA_RADAR_366, 0, 8, .check_relay = true}, {MAZDA_RADAR_499, 0, 8, .check_relay = true}

  static const CanMsg MAZDA_RI_TX_MSGS[] = {MAZDA_RI_TX_COMMON};
  static const CanMsg MAZDA_TI_RI_TX_MSGS[] = {MAZDA_RI_TX_COMMON, {MAZDA_TI_LKAS, 1, 8, .check_relay = false}};
#undef MAZDA_RI_TX_COMMON

  static const CanMsg MAZDA_2019_TX_MSGS[] = {
    {MAZDA_TI_LKAS, 1, 8, .check_relay = false},
    {MAZDA_2019_ACC, 2, 8, .check_relay = true},
  };

  static const CanMsg MAZDA_2023_TX_MSGS[] = {
    {MAZDA_TI_LKAS, 1, 8, .check_relay = false},
  };

  static const RxCheck mazda_rx_checks[] = {
    {.msg = {{MAZDA_CRZ_CTRL,     0, 8, 50U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_CRZ_BTNS,     0, 8, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_STEER_TORQUE, 0, 8, 83U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_ENGINE_DATA,  0, 8, 100U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_PEDALS,       0, 8, 50U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
  };

  static const RxCheck mazda_ti_rx_checks[] = {
    {.msg = {{MAZDA_CRZ_CTRL,     0, 8, 50U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_CRZ_BTNS,     0, 8, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_STEER_TORQUE, 0, 8, 83U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_ENGINE_DATA,  0, 8, 100U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_PEDALS,       0, 8, 50U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_TI_FEEDBACK,  1, 8, 50U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
  };

  static const RxCheck mazda_2019_rx_checks[] = {
    {.msg = {{MAZDA_2019_BRAKE,         0, 8, 20U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_2019_GAS,           2, 8, 100U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_2019_CRUISE,        0, 8, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_2019_SPEED,         2, 8, 30U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_2019_STEER_TORQUE,  1, 8, 50U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
  };

  static const RxCheck mazda_2023_rx_checks[] = {
    // Sent at 5 Hz, but 7.1's core rejects RX checks declared below 10 Hz. Declaring 10 Hz keeps the
    // lag window at its 1 s floor, which still covers the 200 ms period.
    {.msg = {{MAZDA_2023_BRAKE,         0, 8, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_2019_GAS,           2, 8, 100U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_2019_CRUISE,        1, 8, 10U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_2023_SPEED,         2, 8, 30U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
    {.msg = {{MAZDA_2019_STEER_TORQUE,  1, 8, 50U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},
  };

  mazda_gen2 = GET_FLAG(param, MAZDA_FLAG_GEN2);
  mazda_gen3 = GET_FLAG(param, MAZDA_FLAG_GEN3) && !mazda_gen2;
  const bool gen1 = !mazda_gen2 && !mazda_gen3;
  mazda_torque_interceptor = gen1 && GET_FLAG(param, MAZDA_FLAG_TORQUE_INTERCEPTOR);
  mazda_radar_interceptor = gen1 && GET_FLAG(param, MAZDA_FLAG_RADAR_INTERCEPTOR);
  mazda_no_mrcc = gen1 && GET_FLAG(param, MAZDA_FLAG_NO_MRCC);

  mazda_aol_reset();
  mazda_aol_enabled = (param == 0U) && ((unsigned int)alternative_experience == 32U);
  MAZDA_TX_MSGS[0].check_relay = !mazda_aol_enabled;
  MAZDA_TX_MSGS[2].check_relay = !mazda_aol_enabled;
  if (mazda_aol_enabled) {
    static const AolSafetyPolicy policy = {
      .reset = mazda_aol_reset,
      .host_request = mazda_aol_request,
      .request_mask = mazda_aol_request_mask,
      .permission_mask = mazda_aol_permission,
      .rx_invalid = mazda_aol_clear,
    };
    aol_policy = &policy;
  }

  safety_config ret = BUILD_SAFETY_CFG(mazda_rx_checks, MAZDA_TX_MSGS);
  if (mazda_gen2) {
    ret = BUILD_SAFETY_CFG(mazda_2019_rx_checks, MAZDA_2019_TX_MSGS);
  } else if (mazda_gen3) {
    ret = BUILD_SAFETY_CFG(mazda_2023_rx_checks, MAZDA_2023_TX_MSGS);
  } else if (mazda_torque_interceptor && mazda_radar_interceptor) {
    ret = BUILD_SAFETY_CFG(mazda_ti_rx_checks, MAZDA_TI_RI_TX_MSGS);
  } else if (mazda_torque_interceptor) {
    ret = BUILD_SAFETY_CFG(mazda_ti_rx_checks, MAZDA_TI_TX_MSGS);
  } else if (mazda_radar_interceptor) {
    ret = BUILD_SAFETY_CFG(mazda_rx_checks, MAZDA_RI_TX_MSGS);
  } else {
    // unmodified GEN1: keep the stock configuration
  }

  // Stock AOL only supports the unmodified GEN1 configuration
  if (((unsigned int)alternative_experience == 32U) && (param != 0U)) {
    ret.tx_msgs = NULL;
    ret.tx_msgs_len = 0;
  }
  return ret;
}

const safety_hooks mazda_hooks = {
  .init = mazda_init,
  .rx = mazda_rx_hook,
  .tx = mazda_tx_hook,
  .optional_rx = mazda_aol_optional_rx,
  .fwd = mazda_aol_fwd,
};

#endif  // SAFETY_MODES_MAZDA_H
