
#include "encoder.h"

static volatile int16_t _encoder_delta[ENCODER_COUNT] = {0};

static void _encoder_gpio_init(void);
static void _encoder_exti_init(void);
static void _encoder_nvic_init(void);
static void _encoder_handle_isr(uint8_t idx, uint16_t pin_a, uint16_t pin_b);

err_code_t encoder_init(void)
{
    _encoder_gpio_init();
    _encoder_exti_init();
    _encoder_nvic_init();
    
    return ERR_OK;
}

static void _encoder_gpio_init(void)
{
    GPIO_InitTypeDef gpio_init_struct;
    
    RCC_APB2PeriphClockCmd(ENCODER_GPIO_CLK, ENABLE);
    RCC_APB2PeriphClockCmd(ENCODER_AFIO_CLK, ENABLE);
    
    gpio_init_struct.GPIO_Mode = GPIO_Mode_IPU;
    gpio_init_struct.GPIO_Speed = GPIO_Speed_50MHz;
    gpio_init_struct.GPIO_Pin = ENCODER_0_PIN_A | ENCODER_0_PIN_B |
                                    ENCODER_1_PIN_A | ENCODER_1_PIN_B |
                                    ENCODER_2_PIN_A | ENCODER_2_PIN_B |
                                    ENCODER_3_PIN_A | ENCODER_3_PIN_B |
                                    ENCODER_4_PIN_A | ENCODER_4_PIN_B |
                                    ENCODER_5_PIN_A | ENCODER_5_PIN_B;
    
    GPIO_Init(ENCODER_GPIO_PORT, &amp;gpio_init_struct);
}

static void _encoder_exti_init(void)
{
    EXTI_InitTypeDef exti_init_struct;
    
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource0);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource1);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource2);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource3);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource4);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource5);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource6);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource7);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource10);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource11);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource12);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource13);
    
    exti_init_struct.EXTI_Line = EXTI_Line0 | EXTI_Line1 | EXTI_Line2 |
                                   EXTI_Line3 | EXTI_Line4 | EXTI_Line5 |
                                   EXTI_Line6 | EXTI_Line7 | EXTI_Line10 |
                                   EXTI_Line11 | EXTI_Line12 | EXTI_Line13;
    exti_init_struct.EXTI_LineCmd = ENABLE;
    exti_init_struct.EXTI_Mode = EXTI_Mode_Interrupt;
    exti_init_struct.EXTI_Trigger = EXTI_Trigger_Falling;
    
    EXTI_Init(&amp;exti_init_struct);
}

static void _encoder_nvic_init(void)
{
    NVIC_InitTypeDef nvic_init_struct;
    
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    
    nvic_init_struct.NVIC_IRQChannel = EXTI0_IRQn;
    nvic_init_struct.NVIC_IRQChannelCmd = ENABLE;
    nvic_init_struct.NVIC_IRQChannelPreemptionPriority = 1;
    nvic_init_struct.NVIC_IRQChannelSubPriority = 1;
    NVIC_Init(&amp;nvic_init_struct);
    
    nvic_init_struct.NVIC_IRQChannel = EXTI1_IRQn;
    nvic_init_struct.NVIC_IRQChannelSubPriority = 2;
    NVIC_Init(&amp;nvic_init_struct);
    
    nvic_init_struct.NVIC_IRQChannel = EXTI2_IRQn;
    nvic_init_struct.NVIC_IRQChannelSubPriority = 1;
    NVIC_Init(&amp;nvic_init_struct);
    
    nvic_init_struct.NVIC_IRQChannel = EXTI3_IRQn;
    nvic_init_struct.NVIC_IRQChannelSubPriority = 2;
    NVIC_Init(&amp;nvic_init_struct);
    
    nvic_init_struct.NVIC_IRQChannel = EXTI4_IRQn;
    nvic_init_struct.NVIC_IRQChannelSubPriority = 1;
    NVIC_Init(&amp;nvic_init_struct);
    
    nvic_init_struct.NVIC_IRQChannel = EXTI9_5_IRQn;
    nvic_init_struct.NVIC_IRQChannelSubPriority = 2;
    NVIC_Init(&amp;nvic_init_struct);
    
    nvic_init_struct.NVIC_IRQChannel = EXTI15_10_IRQn;
    nvic_init_struct.NVIC_IRQChannelSubPriority = 2;
    NVIC_Init(&amp;nvic_init_struct);
}

int16_t encoder_get_delta(encoder_idx_t idx)
{
    int16_t temp;
    
    if (idx &gt;= ENCODER_COUNT)
    {
        return 0;
    }
    
    temp = _encoder_delta[idx];
    _encoder_delta[idx] = 0;
    
    return temp;
}

void encoder_clear_delta(encoder_idx_t idx)
{
    if (idx &lt; ENCODER_COUNT)
    {
        _encoder_delta[idx] = 0;
    }
}

static void _encoder_handle_isr(uint8_t idx, uint16_t pin_a, uint16_t pin_b)
{
    if (GPIO_ReadInputDataBit(ENCODER_GPIO_PORT, pin_a) == RESET)
    {
        if (GPIO_ReadInputDataBit(ENCODER_GPIO_PORT, pin_b) == RESET)
        {
            _encoder_delta[idx]--;
        }
    }
}

void EXTI0_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line0) == SET)
    {
        _encoder_handle_isr(0, ENCODER_0_PIN_A, ENCODER_0_PIN_B);
        EXTI_ClearITPendingBit(EXTI_Line0);
    }
}

void EXTI1_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line1) == SET)
    {
        if (GPIO_ReadInputDataBit(ENCODER_GPIO_PORT, ENCODER_0_PIN_B) == RESET)
        {
            if (GPIO_ReadInputDataBit(ENCODER_GPIO_PORT, ENCODER_0_PIN_A) == RESET)
            {
                _encoder_delta[0]++;
            }
        }
        EXTI_ClearITPendingBit(EXTI_Line1);
    }
}

void EXTI2_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line2) == SET)
    {
        _encoder_handle_isr(1, ENCODER_1_PIN_A, ENCODER_1_PIN_B);
        EXTI_ClearITPendingBit(EXTI_Line2);
    }
}

void EXTI3_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line3) == SET)
    {
        if (GPIO_ReadInputDataBit(ENCODER_GPIO_PORT, ENCODER_1_PIN_B) == RESET)
        {
            if (GPIO_ReadInputDataBit(ENCODER_GPIO_PORT, ENCODER_1_PIN_A) == RESET)
            {
                _encoder_delta[1]++;
            }
        }
        EXTI_ClearITPendingBit(EXTI_Line3);
    }
}

void EXTI4_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line4) == SET)
    {
        _encoder_handle_isr(2, ENCODER_2_PIN_A, ENCODER_2_PIN_B);
        EXTI_ClearITPendingBit(EXTI_Line4);
    }
}

void EXTI9_5_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line5) == SET)
    {
        if (GPIO_ReadInputDataBit(ENCODER_GPIO_PORT, ENCODER_2_PIN_B) == RESET)
        {
            if (GPIO_ReadInputDataBit(ENCODER_GPIO_PORT, ENCODER_2_PIN_A) == RESET)
            {
                _encoder_delta[2]++;
            }
        }
        EXTI_ClearITPendingBit(EXTI_Line5);
    }
    
    if (EXTI_GetITStatus(EXTI_Line6) == SET)
    {
        _encoder_handle_isr(3, ENCODER_3_PIN_A, ENCODER_3_PIN_B);
        EXTI_ClearITPendingBit(EXTI_Line6);
    }
    
    if (EXTI_GetITStatus(EXTI_Line7) == SET)
    {
        if (GPIO_ReadInputDataBit(ENCODER_GPIO_PORT, ENCODER_3_PIN_B) == RESET)
        {
            if (GPIO_ReadInputDataBit(ENCODER_GPIO_PORT, ENCODER_3_PIN_A) == RESET)
            {
                _encoder_delta[3]++;
            }
        }
        EXTI_ClearITPendingBit(EXTI_Line7);
    }
}

void EXTI15_10_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line10) == SET)
    {
        _encoder_handle_isr(4, ENCODER_4_PIN_A, ENCODER_4_PIN_B);
        EXTI_ClearITPendingBit(EXTI_Line10);
    }
    
    if (EXTI_GetITStatus(EXTI_Line11) == SET)
    {
        if (GPIO_ReadInputDataBit(ENCODER_GPIO_PORT, ENCODER_4_PIN_B) == RESET)
        {
            if (GPIO_ReadInputDataBit(ENCODER_GPIO_PORT, ENCODER_4_PIN_A) == RESET)
            {
                _encoder_delta[4]++;
            }
        }
        EXTI_ClearITPendingBit(EXTI_Line11);
    }
    
    if (EXTI_GetITStatus(EXTI_Line12) == SET)
    {
        _encoder_handle_isr(5, ENCODER_5_PIN_A, ENCODER_5_PIN_B);
        EXTI_ClearITPendingBit(EXTI_Line12);
    }
    
    if (EXTI_GetITStatus(EXTI_Line13) == SET)
    {
        if (GPIO_ReadInputDataBit(ENCODER_GPIO_PORT, ENCODER_5_PIN_B) == RESET)
        {
            if (GPIO_ReadInputDataBit(ENCODER_GPIO_PORT, ENCODER_5_PIN_A) == RESET)
            {
                _encoder_delta[5]++;
            }
        }
        EXTI_ClearITPendingBit(EXTI_Line13);
    }
}

