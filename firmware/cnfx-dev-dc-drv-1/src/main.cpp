#include <Arduino.h>

#include <cnfx_can/cnfx_can.h>
#include <cnfx_dc_drv/dc_drv_node.h>

#include "pins.h"

using cnfx::can::CanController;
using cnfx::can::read_node_id;
using cnfx::dcdrv::DcDrvNode;
using cnfx::dcdrv::DcDrvNodeConfig;
using cnfx::dcdrv::MotorPins;

CanController can;
DcDrvNode driver(can);

void setup() {
  can.begin();

  DcDrvNodeConfig config;
  config.node = read_node_id(SEL_0_PIN, SEL_1_PIN, SEL_2_PIN);
  config.motors[0] = MotorPins{DC_1_SLEEP, DC_1_IN1, DC_1_IN2, false};
  config.motors[1] = MotorPins{DC_2_SLEEP, DC_2_IN1, DC_2_IN2, false};

  driver.begin(config);
}

void loop() {
  can.poll();
}
