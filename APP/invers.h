#ifndef __INVERS_H__
#define __INVERS_H__

#include "main.h"
#include <math.h>

#define FOREARM_LENGTH    8.3f
#define REARARM_LENGTH    8.0f
#define GRIPPER_LENGTH    7.0f
#define PI_VALUE          3.14159265f
#define SHOULDER_OFFSET   40.0f
#define ELBOW_OFFSET      70.0f

void INVERS_Calculate(float x, float y);

extern float Angle0;
extern float Angle1;
extern float Angle2;

#endif