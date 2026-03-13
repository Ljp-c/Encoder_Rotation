
#ifndef __ENCODER_H
#define __ENCODER_H

#include "stm32f10x.h"
#include "../../common.h"

#define ENCODER_COUNT          6

#define ENCODER_GPIO_CLK       RCC_APB2Periph_GPIOA
#define ENCODER_AFIO_CLK       RCC_APB2Periph_AFIO

#define ENCODER_0_PIN_A        GPIO_Pin_0
#define ENCODER_0_PIN_B        GPIO_Pin_1
#define ENCODER_1_PIN_A        GPIO_Pin_2
#define ENCODER_1_PIN_B        GPIO_Pin_3
#define ENCODER_2_PIN_A        GPIO_Pin_4
#define ENCODER_2_PIN_B        GPIO_Pin_5
#define ENCODER_3_PIN_A        GPIO_Pin_6
#define ENCODER_3_PIN_B        GPIO_Pin_7
#define ENCODER_4_PIN_A        GPIO_Pin_10
#define ENCODER_4_PIN_B        GPIO_Pin_11
#define ENCODER_5_PIN_A        GPIO_Pin_12
#define ENCODER_5_PIN_B        GPIO_Pin_13

#define ENCODER_GPIO_PORT      GPIOA

typedef enum {
    ENCODER_0 = 0,
    ENCODER_1 = 1,
    ENCODER_2 = 2,
    ENCODER_3 = 3,
    ENCODER_4 = 4,
    ENCODER_5 = 5
} encoder_idx_t;

err_code_t encoder_init(void);
int16_t encoder_get_delta(encoder_idx_t idx);
void encoder_clear_delta(encoder_idx_t idx);

#endif

