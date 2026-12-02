#include "app_main.h"

#define CHAR_BUF_SIZE  32

void app_main(void)
{

	char message[CHAR_BUF_SIZE] = {0};
	char hc05_resp[CHAR_BUF_SIZE] = {0};
	uint16_t size;
	uint16_t rx_hc05_length;
	while (1)
	{
		usb_receive_blocking((uint8_t *)message, &size);
		HAL_UART_Transmit(&huart1, (uint8_t *)message, size, 50);
		HAL_UARTEx_ReceiveToIdle(&huart1, (uint8_t *)hc05_resp, CHAR_BUF_SIZE, &rx_hc05_length, 50);
		usb_transmit((uint8_t *)hc05_resp, rx_hc05_length);
		memset(message, '\0', CHAR_BUF_SIZE);
		memset(hc05_resp, '\0', CHAR_BUF_SIZE);
		restart_usb();
	}
}
