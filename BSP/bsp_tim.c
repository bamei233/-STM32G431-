#include "bsp_tim.h"
#include "tim.h"

static volatile uint8_t uart_flage = 0;
static volatile uint8_t servo_flage = 0;
static uint16_t uart_count = 0;
static uint16_t servo_count = 0;

#define UART_PERIOD   50    // 50ms
#define SERVO_PERIOD  20    // 20ms

void TIM_Init(void)
{
    HAL_TIM_Base_Start_IT(&htim6);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM6)
    {
        uart_count++;
        servo_count++;
        if (uart_count >= UART_PERIOD)
        {
            uart_count = 0;
            uart_flage = 1;
        }
        if (servo_count >= SERVO_PERIOD)
        {
            servo_count = 0;
            servo_flage = 1;
        }
    }
}

uint8_t getuart_flage(void)
{
    if (uart_flage)
    {
        uart_flage = 0;
        return 1;
    }
    return 0;
}

uint8_t getservo_flage(void)
{
    if (servo_flage)
    {
        servo_flage = 0;
        return 1;
    }
    return 0;
}