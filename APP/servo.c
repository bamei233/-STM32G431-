#include "servo.h"
#include "bsp_pwm.h"
#include "bsp_delay.h"

uint8_t sort_flage = 0;
uint8_t side_flage = 0;

void SERVO_Home1(void)
{
    PWM_SetAngle1(0);
    DELAY_Ms(500);
    PWM_SetAngle3(115);
    DELAY_Ms(500);
    PWM_SetAngle2(160);
    DELAY_Ms(500);
    PWM_SetGripper(GRIPPER_OPEN);
    DELAY_Ms(500);
}

void SERVO_Home2(void)
{
    PWM_SetAngle1(180);
    DELAY_Ms(500);
    PWM_SetAngle3(115);
    DELAY_Ms(500);
    PWM_SetAngle2(160);
    DELAY_Ms(500);
    PWM_SetGripper(GRIPPER_OPEN);
    DELAY_Ms(500);
}

void SERVO_Process(float servo_Angle1, float servo_Angle2, float servo_Angle3)
{
    PWM_SetGripper(GRIPPER_OPEN);
    DELAY_Ms(100);

    PWM_SetAngle1(servo_Angle1);
    DELAY_Ms(500);

    PWM_SetAngle3(servo_Angle3);
    DELAY_Ms(1000);

    PWM_SetAngle2(servo_Angle2);
    DELAY_Ms(200);

    PWM_SetGripper(GRIPPER_CLOSE);
    DELAY_Ms(500);

    side_flage = !side_flage;
}