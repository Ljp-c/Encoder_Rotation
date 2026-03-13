
#ifndef __UART_H
#define __UART_H

#include "stm32f10x.h"
#include "../../common.h"

#define UART_INSTANCE          USART3
#define UART_CLK               RCC_APB1Periph_USART3
#define UART_GPIO_CLK          RCC_APB2Periph_GPIOB
#define UART_GPIO_PORT         GPIOB

#define UART_TX_PIN            GPIO_Pin_10
#define UART_RX_PIN            GPIO_Pin_11

#define UART_BAUDRATE          9600
#define UART_WORD_LENGTH       USART_WordLength_8b
#define UART_STOP_BITS         USART_StopBits_1
#define UART_PARITY            USART_Parity_No
#define UART_MODE              USART_Mode_Rx | USART_Mode_Tx
#define UART_HW_FLOW_CTRL      USART_HardwareFlowControl_None

#define UART_INT_BUFF_SIZE     16

err_code_t uart_init(void);
err_code_t uart_send_byte(uint8_t byte);
err_code_t uart_send_string(const char* str);
err_code_t uart_int_to_str(int32_t num, char* buffer, uint8_t buffer_size);
err_code_t uart_float_to_str(float num, char* buffer, uint8_t buffer_size, uint8_t decimal_places);
uint8_t uart_get_received_flag(void);
uint8_t uart_get_received_data(void);
void uart_clear_received_flag(void);

#endif

