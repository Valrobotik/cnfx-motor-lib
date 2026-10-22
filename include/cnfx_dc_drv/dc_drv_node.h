#pragma once

#include <cstdint>

#include <cnfx_can/can_controller.h>

#include "messages.h"

namespace cnfx {
namespace dcdrv {

struct MotorPins {
  uint32_t sleep_pin;
  uint32_t in1_pin;
  uint32_t in2_pin;
  bool invert;
};

struct DcDrvNodeConfig {
  uint8_t node;
  MotorPins motors[2];
};

class DcDrvNode {
 public:
  explicit DcDrvNode(can::CanController& can);

  bool begin(const DcDrvNodeConfig& config);

 private:
  static void on_command(const t_command& command);
  void handle(const t_command& command);
  void apply(uint8_t channel, int percent);

  static DcDrvNode* instance_;
  can::CanController* can_;
  DcDrvNodeConfig config_;
  bool started_;
};

}  // namespace dcdrv
}  // namespace cnfx
