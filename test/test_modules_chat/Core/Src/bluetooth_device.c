#include "main.h"
#include "usart.h"
#include "gpio.h"
#include <stdint.h>
#include <string.h>

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;

typedef enum {AT, COMM, IDLE} BT_MODES;

typedef struct
{
	UART_HandleTypeDef *huart;
	uint32_t tx_timeout;
	uint32_t rx_timeout;
	BT_MODES mode;
	uint8_t *send_data;
	uint16_t send_data_size;
	uint8_t *receive_data;
	uint16_t receive_data_size;
	uint16_t en_pin;
	GPIO_TypeDef *en_port;
	const char MACADDR[18];
} bluetooth_device_t;

void enter_at_mode(bluetooth_device_t *dev)
{
	HAL_GPIO_WritePin(dev->en_port, dev->en_pin, GPIO_PIN_SET);
	HAL_Delay(1000);
	// while (strncmp(dev->receive_data, "AT+RESET\r\n") != 0);
}

HAL_StatusTypeDef bt_send(bluetooth_device_t *from, bluetooth_device_t *to)
{
	if (0 == strncmp((const char *)from->receive_data, "AT\r\n", 4))
	{
		from->mode = AT;
		to->mode = IDLE;
		enter_at_mode(from);
	}
	HAL_StatusTypeDef tx_status;
	if (from->mode == AT)
	{
		tx_status = HAL_UART_Transmit(from->huart, from->receive_data, from->receive_data_size, from->tx_timeout);
		HAL_UARTEx_ReceiveToIdle(from->huart, from->send_data, 128, &from->receive_data_size, 50);
		from->receive_data = '\0';
	}
	else
	{
		tx_status = HAL_UART_Transmit(from->huart, from->send_data, from->send_data_size, from->tx_timeout);
		HAL_UART_Receive_IT(to->huart, to->receive_data, to->receive_data_size);
	}
	return tx_status;
}
