#ifndef __BSP_UART_H__
#define __BSP_UART_H__

#include "main.h"
#include <stdint.h>

#define RX_BUFFER_SIZE 100

extern uint8_t RXbuffer[RX_BUFFER_SIZE];

void UART_Init(void);
void UART_SendData(uint8_t *data, uint16_t len);

#endif