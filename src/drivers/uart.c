
#include "uart.h"

static volatile uint8_t _rx_data = 0;
static volatile uint8_t _rx_flag = 0;

static void _uart_gpio_init(void);
static void _uart_periph_init(void);
static void _uart_nvic_init(void);

err_code_t uart_init(void)
{
    _uart_gpio_init();
    _uart_periph_init();
    _uart_nvic_init();
    
    USART_Cmd(UART_INSTANCE, ENABLE);
    
    return ERR_OK;
}

static void _uart_gpio_init(void)
{
    GPIO_InitTypeDef gpio_init_struct;
    
    RCC_APB2PeriphClockCmd(UART_GPIO_CLK, ENABLE);
    
    gpio_init_struct.GPIO_Mode = GPIO_Mode_AF_PP;
    gpio_init_struct.GPIO_Speed = GPIO_Speed_50MHz;
    gpio_init_struct.GPIO_Pin = UART_TX_PIN;
    GPIO_Init(UART_GPIO_PORT, &amp;gpio_init_struct);
    
    gpio_init_struct.GPIO_Mode = GPIO_Mode_IPU;
    gpio_init_struct.GPIO_Pin = UART_RX_PIN;
    GPIO_Init(UART_GPIO_PORT, &amp;gpio_init_struct);
}

static void _uart_periph_init(void)
{
    USART_InitTypeDef usart_init_struct;
    
    RCC_APB1PeriphClockCmd(UART_CLK, ENABLE);
    
    usart_init_struct.USART_BaudRate = UART_BAUDRATE;
    usart_init_struct.USART_WordLength = UART_WORD_LENGTH;
    usart_init_struct.USART_StopBits = UART_STOP_BITS;
    usart_init_struct.USART_Parity = UART_PARITY;
    usart_init_struct.USART_Mode = UART_MODE;
    usart_init_struct.USART_HardwareFlowControl = UART_HW_FLOW_CTRL;
    
    USART_Init(UART_INSTANCE, &amp;usart_init_struct);
    
    USART_ITConfig(UART_INSTANCE, USART_IT_RXNE, ENABLE);
}

static void _uart_nvic_init(void)
{
    NVIC_InitTypeDef nvic_init_struct;
    
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    
    nvic_init_struct.NVIC_IRQChannel = USART3_IRQn;
    nvic_init_struct.NVIC_IRQChannelCmd = ENABLE;
    nvic_init_struct.NVIC_IRQChannelPreemptionPriority = 2;
    nvic_init_struct.NVIC_IRQChannelSubPriority = 1;
    NVIC_Init(&amp;nvic_init_struct);
}

err_code_t uart_send_byte(uint8_t byte)
{
    USART_SendData(UART_INSTANCE, byte);
    while (USART_GetFlagStatus(UART_INSTANCE, USART_FLAG_TXE) == RESET);
    
    return ERR_OK;
}

err_code_t uart_send_string(const char* str)
{
    uint8_t i;
    
    if (str == NULL)
    {
        return ERR_NULL_PTR;
    }
    
    for (i = 0; str[i] != '\0'; i++)
    {
        uart_send_byte((uint8_t)str[i]);
    }
    
    return ERR_OK;
}

err_code_t uart_int_to_str(int32_t num, char* buffer, uint8_t buffer_size)
{
    char temp[12];
    uint8_t i = 0, j = 0;
    uint8_t is_negative = 0;
    
    if (buffer == NULL)
    {
        return ERR_NULL_PTR;
    }
    
    if (buffer_size < 2)
    {
        return ERR_PARAM_INVALID;
    }
    
    if (num < 0)
    {
        is_negative = 1;
        num = -num;
    }
    
    if (num == 0)
    {
        temp[i++] = '0';
    }
    else
    {
        while (num > 0 && i < 11)
        {
            temp[i++] = '0' + (num % 10);
            num = num / 10;
        }
    }
    
    if (is_negative && i < 11)
    {
        temp[i++] = '-';
    }
    
    if (i >= buffer_size)
    {
        i = buffer_size - 1;
    }
    
    for (j = 0; j < i; j++)
    {
        buffer[j] = temp[i - j - 1];
    }
    buffer[j] = '\0';
    
    return ERR_OK;
}

err_code_t uart_float_to_str(float num, char* buffer, uint8_t buffer_size, uint8_t decimal_places)
{
    char temp[30];
    int32_t int_part;
    int32_t dec_part;
    uint8_t i = 0, j = 0;
    uint8_t is_negative = 0;
    int32_t multiplier = 1;
    uint8_t k;
    int32_t temp_int;
    
    if (buffer == NULL)
    {
        return ERR_NULL_PTR;
    }
    
    if (buffer_size < 8)
    {
        return ERR_PARAM_INVALID;
    }
    
    if (decimal_places > 6)
    {
        decimal_places = 6;
    }
    
    for (k = 0; k < decimal_places; k++)
    {
        multiplier *= 10;
    }
    
    if (num < -180.0f)
    {
        num = -180.0f;
    }
    if (num > 180.0f)
    {
        num = 180.0f;
    }
    
    if (num < 0.0f)
    {
        is_negative = 1;
        num = -num;
    }
    
    int_part = (int32_t)num;
    dec_part = (int32_t)((num - int_part) * multiplier + 0.5f);
    
    if (dec_part >= multiplier)
    {
        dec_part -= multiplier;
        int_part++;
    }
    
    temp_int = dec_part;
    for (k = 0; k < decimal_places; k++)
    {
        temp[i++] = '0' + (temp_int % 10);
        temp_int = temp_int / 10;
    }
    
    temp[i++] = '.';
    
    temp_int = int_part;
    if (temp_int == 0)
    {
        temp[i++] = '0';
    }
    else
    {
        while (temp_int > 0)
        {
            temp[i++] = '0' + (temp_int % 10);
            temp_int = temp_int / 10;
        }
    }
    
    if (is_negative)
    {
        temp[i++] = '-';
    }
    
    if (i >= buffer_size)
    {
        i = buffer_size - 1;
    }
    
    for (j = 0; j < i; j++)
    {
        buffer[j] = temp[i - j - 1];
    }
    buffer[j] = '\0';
    
    return ERR_OK;
}

uint8_t uart_get_received_flag(void)
{
    return _rx_flag;
}

uint8_t uart_get_received_data(void)
{
    return _rx_data;
}

void uart_clear_received_flag(void)
{
    _rx_flag = 0;
}

void USART3_IRQHandler(void)
{
    if (USART_GetITStatus(UART_INSTANCE, USART_IT_RXNE) == SET)
    {
        _rx_data = USART_ReceiveData(UART_INSTANCE);
        _rx_flag = 1;
        USART_ClearITPendingBit(UART_INSTANCE, USART_IT_RXNE);
    }
}

