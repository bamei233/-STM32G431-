#include "bsp_uart.h"
#include "command.h"
#include "usart.h"

uint8_t RXbuffer[RX_BUFFER_SIZE];
static uint16_t actualsize = 0;

static void RXbuffer_proce(void)
{
    Command_Write(RXbuffer, actualsize);
}

void UART_Init(void)
{
    HAL_UARTEx_ReceiveToIdle_IT(&huart3, RXbuffer, RX_BUFFER_SIZE);
}

void UART_SendData(uint8_t *data, uint16_t len)
{
    HAL_UART_Transmit(&huart1, data, len, 100);
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart->Instance == USART3)
    {
        actualsize = Size;
        HAL_UARTEx_ReceiveToIdle_IT(&huart3, RXbuffer, RX_BUFFER_SIZE);
        RXbuffer_proce();
    }
}