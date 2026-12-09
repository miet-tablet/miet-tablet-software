#include "my_usb.h"

// USB signals
volatile uint8_t rx_usb_valid = 0;
uint32_t size_usb = 0;
uint8_t usb_rx_buffer[CHAR_BUF_SIZE];
extern USBD_HandleTypeDef hUsbDeviceFS;
extern uint8_t UserRxBufferFS[];

void usb_receive_blocking(uint8_t *dest, uint16_t *size)
{
	wait_usb_rx_valid();
	memcpy(dest, usb_rx_buffer, size_usb);
	*size = size_usb;
}

void wait_usb_rx_valid()
{
	while (!rx_usb_valid);
	rx_usb_valid = 0;
}

void restart_usb()
{
	size_usb = 0;
	rx_usb_valid = 0;
	memset(usb_rx_buffer, '\0', CHAR_BUF_SIZE);
	USBD_CDC_SetRxBuffer(&hUsbDeviceFS, &UserRxBufferFS[0]);
	USBD_CDC_ReceivePacket(&hUsbDeviceFS);
}

void usb_transmit(uint8_t* Buf, uint16_t Len)
{
	CDC_Transmit_FS(Buf, Len);
}
