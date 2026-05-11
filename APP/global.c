#include "global.h"
#include "bsp_uart.h"
#include "bsp_pwm.h"
#include "bsp_tim.h"
#include "command.h"
#include "servo.h"
#include "invers.h"
#include "usart.h"

static uint8_t user_command[32];
static uint8_t command_length = 0;

static uint8_t ack_frame[5];

static void command_task(void)
{
    command_length = Command_GetCommand(user_command);
    if (command_length != 0)
    {
        float targetX, targetY;
        memcpy(&targetX, &user_command[2], 4);
        memcpy(&targetY, &user_command[6], 4);
        sort_flage = user_command[10];

        INVERS_Calculate(targetX, targetY);

        SERVO_Home1();
        SERVO_Process(Angle0, Angle1 + SHOULDER_OFFSET, Angle2 + ELBOW_OFFSET);

        if (sort_flage == 0)
            SERVO_Home1();
        else
            SERVO_Home2();

        ack_frame[0] = COMMAND_HEADER;
        ack_frame[1] = 5;
        ack_frame[2] = sort_flage;
        ack_frame[3] = 0;
        ack_frame[4] = ack_frame[0] + ack_frame[1] + ack_frame[2] + ack_frame[3];
        UART_SendData(ack_frame, 5);
    }
}

static void servo_task(void)
{
}

void GLOBAL_Init(void)
{
    UART_Init();
    TIM_Init();
}

void GLOBAL_Task(void)
{
    while (1)
    {
        if (getuart_flage())
        {
            command_task();
        }
        if (getservo_flage())
        {
            servo_task();
        }
    }
}