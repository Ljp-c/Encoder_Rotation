
#include "delay.h"

void delay_us(uint32_t us)
{
    SysTick-&gt;LOAD = 72 * us;
    SysTick-&gt;VAL = 0x00;
    SysTick-&gt;CTRL = 0x00000005;
    while (!(SysTick-&gt;CTRL &amp; 0x00010000));
    SysTick-&gt;CTRL = 0x00000004;
}

void delay_ms(uint32_t ms)
{
    while (ms--)
    {
        delay_us(1000);
    }
}

void delay_s(uint32_t s)
{
    while (s--)
    {
        delay_ms(1000);
    }
}

