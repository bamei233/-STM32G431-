#ifndef __SERVO_H__
#define __SERVO_H__

#include <stdint.h>

void SERVO_Home1(void);
void SERVO_Home2(void);
void SERVO_Process(float angle1, float angle2, float angle3);

extern uint8_t sort_flage;
extern uint8_t side_flage;

#endif