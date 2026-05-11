#ifndef __BSP_PWM_H__
#define __BSP_PWM_H__

#include <stdint.h>

#define PWM_ANGLE_MIN      0.0f
#define PWM_ANGLE_MAX      180.0f
#define PWM_COMPARE_MIN    50
#define PWM_COMPARE_MAX    250

#define GRIPPER_OPEN       12.5f
#define GRIPPER_CLOSE      8.0f

void PWM_SetAngle1(float Angle);
void PWM_SetAngle2(float Angle);
void PWM_SetAngle3(float Angle);
void PWM_SetGripper(float ratio);

#endif