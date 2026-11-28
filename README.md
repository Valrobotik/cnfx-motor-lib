# cnfx-motor-lib

Motor control library and firmware for the CNFX dev-dc-drv and quad-dc-drv
boards. The library and the PCB firmware live in the same repository; the
library is still importable from any other PlatformIO project.

The CAN core is [cnfx-can](https://github.com/Valrobotik/cnfx-can). The library
owns the motor command message and the client-side `Motor` API. The
board-specific pin map and DRV8837 output code live in the firmware folder.

## User API

```cpp
#include <cnfx_can/cnfx_can.h>
#include <cnfx_dc_drv/dc_drv.h>

using cnfx::can::CanController;
using cnfx::dcdrv::Motor;

CanController can;
Motor motor(can, 1, 0);   // board node 1, channel 0

void setup() {
  can.begin(GPIO_NUM_11, GPIO_NUM_12);  // ESP32 example: RX, TX
  motor.set_speed(50);                  // 50 % PWM
}

void loop() {
  can.poll();
}
```

- `Motor(can, node, channel)`: `channel` 0 is DC_1, channel 1 is DC_2.
- `set_speed(percent)` / `set_pwm(percent)`: PWM duty in percent. The firmware
  uses Arduino `constrain` and `map` to clamp `-100..+100` into `0..255`.
- `stop()`: `set_speed(0)`. The firmware drives both IN pins low (coast).

The dc-drv has no encoder, so `set_speed` is PWM percent and the wire message
carries `mode = PWM`. Closed-loop cards will expose their own `set_speed` in
rad/s and a `set_position` in rad, using the same message envelope.

## Wire message

Defined in `include/cnfx_dc_drv/messages.h`:

```cpp
CAN_STRUCT(t_command, cnfx::can::make_id(1, 0),
  uint8_t node;
  uint8_t channel;
  Mode mode;
  float value;
);
```

`Mode` values: `PWM = 0` (percent), `SPEED = 1` (rad/s), `POSITION = 2` (rad).

The dc-drv firmware accepts `PWM` only; `SPEED`/`POSITION` are ignored until a
closed-loop card implements them. No static asserts are repeated here; the
`CAN_STRUCT` macro in `cnfx-can` checks size, trivial copyability and 11-bit ID
range.

## Import in another project

```ini
lib_deps =
	https://github.com/Valrobotik/cnfx-can.git
	https://github.com/Valrobotik/cnfx-motor-lib.git
```

