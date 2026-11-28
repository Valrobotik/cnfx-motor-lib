#include "cnfx_motor/motor.h"

namespace cnfx {
namespace motor {

Motor::Motor(can::CanController& can, uint8_t node, uint8_t channel)
    : can_(&can), node_(node), channel_(channel) {}

bool Motor::set(Mode mode, float value) {
  t_command command = {};
  command.node = node_;
  command.channel = channel_;
  command.mode = mode;
  command.value = value;
  return can_->send(command);
}

}  // namespace motor
}  // namespace cnfx
