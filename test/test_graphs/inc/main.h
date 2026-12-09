
#pragma once

#include <stdint.h>
#include "stm32h7xx_hal.h"

#include "clock_config.h"
#include "mpu_config.h"
#include "ra8875.h"

#define LED_PORT          GPIOE
#define LED_PIN           GPIO_PIN_3
#define LED_CLK_ENABLE()  __HAL_RCC_GPIOE_CLK_ENABLE()

int main(void);
