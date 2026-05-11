#include "bsp_pwm.h"
#include "tim.h"

void PWM_SetAngle1(float Angle)
{
    __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2,
        (uint16_t)(Angle / 180.0f * 200 + 50));
}

void PWM_SetAngle2(float Angle)
{
    __HAL_TIM_SetCompare(&htim2, TIM_CHANNEL_4,
        (uint16_t)(Angle / 180.0f * 200 + 50));
}

void PWM_SetAngle3(float Angle)
{
    __HAL_TIM_SetCompare(&htim2, TIM_CHANNEL_1,
        (uint16_t)(Angle / 180.0f * 200 + 50));
}

void PWM_SetGripper(float ratio)
{
    TIM15->CCR2 = (uint16_t)(20 * ratio);
}