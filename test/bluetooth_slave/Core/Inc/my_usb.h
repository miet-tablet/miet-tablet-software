#ifndef CORE_INC_MY_USB_H_
#define CORE_INC_MY_USB_H_
// usbd_cdc_if.c -> CDC_Receive_FS defines receive until newline character

#define CHAR_BUF_SIZE  128
#include "main.h"
#include "usb_device.h"
#include "usbd_cdc_if.h"
#include <string.h>

void usb_receive_blocking(uint8_t *dest, uint16_t *size);

void usb_transmit(uint8_t* Buf, uint16_t Len);

void wait_usb_rx_valid();

void restart_usb();

#endif /* CORE_INC_MY_USB_H_ */
