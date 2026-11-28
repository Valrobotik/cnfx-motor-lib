#pragma once

#include <cnfx_can/can_struct.h>

namespace cnfx {
namespace motor {

constexpr uint8_t MOTION_LIBRARY_ID = 1;
constexpr uint8_t MOTOR_COMMAND_MESSAGE_ID = 0;

enum class Mode : uint8_t {
  PWM = 0,       // value in percent
  SPEED = 1,     // value in rad/s
  POSITION = 2,  // value in rad
  TORQUE = 3,    // value in N*m
};

CAN_STRUCT(t_command, cnfx::can::make_id(MOTION_LIBRARY_ID, MOTOR_COMMAND_MESSAGE_ID),
  uint8_t node;
  uint8_t channel;
  Mode mode;
  float value;
);

}  // namespace motor
}  // namespace cnfx
