
#ifndef __DELAY_H
#define __DELAY_H

#include "stm32f10x.h"
#include "../../common.h"

#define DELAY_SYSCLK_FREQ       72000000

void delay_us(uint32_t us);
void delay_ms(uint32_t ms);
void delay_s(uint32_t s);

#endif

