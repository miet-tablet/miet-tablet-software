#include "app_main.h"
#define CHAR_BUF_SIZE  128

// USB signals
volatile uint8_t rx_usb_valid = 0;
uint32_t size_usb = 0;
uint8_t usb_rx_buffer[CHAR_BUF_SIZE];
extern USBD_HandleTypeDef hUsbDeviceFS;
extern uint8_t UserRxBufferFS[];

// UART signals
volatile uint8_t hc05_rx_valid_byte = 0;
volatile uint8_t hc05_rx_end = 0;
char hc05_resp[CHAR_BUF_SIZE] = {0};
uint16_t rx_hc05_length = 0;

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance == USART1)
	{
		// rx_hc05_length++;
		// hc05_rx_valid_byte = 1;

	}
}

void receive_uart_it(UART_HandleTypeDef *huart, char terminator)
{
	memset(hc05_resp, '\0', CHAR_BUF_SIZE);
	hc05_rx_valid_byte = 0;
	rx_hc05_length = 0;
	HAL_UART_Receive_IT(huart, (uint8_t *)hc05_resp, 1);
	while (1)
	{
		while (!hc05_rx_valid_byte);
		if (hc05_resp[rx_hc05_length - 1] == terminator) break;
		hc05_rx_valid_byte = 0;
		HAL_UART_Receive_IT(huart, (uint8_t *)&hc05_resp[rx_hc05_length], 1);
	}
}

void wait_usb_valid()
{
	while (!rx_usb_valid);
}

void restart_usb()
{
	size_usb = 0;
	rx_usb_valid = 0;
	USBD_CDC_SetRxBuffer(&hUsbDeviceFS, &UserRxBufferFS[0]);
	USBD_CDC_ReceivePacket(&hUsbDeviceFS);
}

void app_main(void)
{
	HAL_Delay(500);
	HAL_GPIO_WritePin(BT_ENABLE_GPIO_Port, BT_ENABLE_Pin, GPIO_PIN_SET);
	while (1)
	{
		wait_usb_valid();
		HAL_UART_Transmit(&huart1, (uint8_t *)usb_rx_buffer, size_usb, 500);
		HAL_UARTEx_ReceiveToIdle(&huart1, (uint8_t *)hc05_resp, CHAR_BUF_SIZE, &rx_hc05_length, 50);
		CDC_Transmit_FS((uint8_t *)hc05_resp, rx_hc05_length);
		restart_usb();
	}
}
