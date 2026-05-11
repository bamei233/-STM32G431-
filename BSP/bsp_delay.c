#include "bsp_delay.h"
#include "main.h"

void DELAY_Us(uint16_t nus)
{
    uint32_t tick = 150 * nus;
    uint32_t reload = SysTick->LOAD;
    uint32_t told = SysTick->VAL;
    uint32_t tent = 0;

    while (1)
    {
        uint32_t tnow = SysTick->VAL;
        if (tnow != told)
        {
            if (tnow < told)
                tent += told - tnow;
            else
                tent += reload - tnow + 1 + told;
            told = tnow;
            if (tent >= tick)
                break;
        }
    }
}

void DELAY_Ms(uint16_t nms)
{
    DELAY_Us((uint32_t)nms * 1000);
}