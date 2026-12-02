#ifndef CORE_INC_APP_MAIN_H_
#define CORE_INC_APP_MAIN_H_

#include "main.h"
#include "usart.h"
#include "gpio.h"
#include "my_usb.h"
#include <string.h>

void app_main(void);

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);

void receive_uart_it(UART_HandleTypeDef *huart, char terminator);

void wait_usb_rx_valid();

void restart_usb();


#endif /* CORE_INC_APP_MAIN_H_ */
