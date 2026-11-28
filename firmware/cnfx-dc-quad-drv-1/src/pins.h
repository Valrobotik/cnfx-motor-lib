#pragma once

// cnfx-can defaults to PA11/PA12 on STM32. If a board revision moves CAN,
// override CNFX_CAN_STM32_RX_PIN / CNFX_CAN_STM32_TX_PIN in platformio.ini.
#define CAN_TX_PIN PA12
#define CAN_RX_PIN PA11

#define SEL_0_PIN PB5
#define SEL_1_PIN PB6
#define SEL_2_PIN PB7

#define DC_1_SLEEP PA4
#define DC_1_IN1 PA1
#define DC_1_IN2 PA6

#define DC_2_SLEEP PA5
#define DC_2_IN1 PA7
#define DC_2_IN2 PB1

#define DC_3_SLEEP PB13
#define DC_3_IN1 PA9
#define DC_3_IN2 PA10

#define DC_4_SLEEP PB12
#define DC_4_IN1 PB8
#define DC_4_IN2 PA8

// Revision 01 routes /IN1_3 through both PB8 and PB15. PB15 is only a PCB
// routing bridge; PB8 (TIM4_CH3) is the timer pin that drives the DRV8837.
// The firmware leaves PB15 as an input and must never configure it as output.
#define DC_4_IN1_UNUSED PB15

// Serial uses UART2 (PA2/PA3) by default and is routed to J5.
// Do not enable Serial1: PA9/PA10 drive M3 IN1/IN2.
