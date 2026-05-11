#include "invers.h"

static const float Length1 = FOREARM_LENGTH;
static const float Length2 = REARARM_LENGTH;
static const float Length3 = GRIPPER_LENGTH;
static const float val = 180.0f / PI_VALUE;

float Angle0 = 0;
float Angle1 = 0;
float Angle2 = 0;

static float defference = 3.3f;

void INVERS_Calculate(float x, float y)
{
    float Projection = sqrtf(x * x + y * y);
    Angle0 = atan2f(y, x) * val;

    float Aux = sqrtf(Projection * Projection + defference * defference);

    float cos_angle1 = (Length1 * Length1 + Aux * Aux - (Length2 + Length3) * (Length2 + Length3))
                     / (2.0f * Length1 * Aux);
    float angle1_part = acosf(cos_angle1);
    float base_angle = atan2f(defference, Projection);
    Angle1 = (base_angle + angle1_part) * val;

    float cos_angle2 = (Length1 * Length1 + (Length2 + Length3) * (Length2 + Length3) - Aux * Aux)
                     / (2.0f * Length1 * (Length2 + Length3));
    Angle2 = acosf(cos_angle2) * val;
}