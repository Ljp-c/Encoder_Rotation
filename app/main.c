
#include "stm32f10x.h"
#include "../common.h"
#include "../src/peripherals/oled.h"
#include "../src/peripherals/delay.h"
#include "../src/drivers/encoder.h"
#include "../src/drivers/uart.h"

#define JOINT_COUNT          6
#define FLOAT_STR_BUFFER_SIZE  16
#define TX_BUFFER_SIZE       128

static int16_t _joint_pos[JOINT_COUNT] = {0};
static char _float_str[FLOAT_STR_BUFFER_SIZE];
static char _tx_buffer[TX_BUFFER_SIZE];

int main(void)
{
    uint8_t i;
    uint8_t buf_idx;
    
    encoder_init();
    oled_init();
    uart_init();
    
    while (1)
    {
        for (i = 0; i < JOINT_COUNT; i++)
        {
            _joint_pos[i] += encoder_get_delta((encoder_idx_t)i);
        }
        
        oled_show_signed_num(1, 1, _joint_pos[0], 4);
        oled_show_signed_num(2, 1, _joint_pos[1], 4);
        oled_show_signed_num(3, 1, _joint_pos[2], 4);
        oled_show_signed_num(1, 8, _joint_pos[3], 4);
        oled_show_signed_num(2, 8, _joint_pos[4], 4);
        oled_show_signed_num(3, 8, _joint_pos[5], 4);
        
        buf_idx = 0;
        
        for (i = 0; i < JOINT_COUNT; i++)
        {
            if (i > 0)
            {
                _tx_buffer[buf_idx++] = ',';
            }
            
            _tx_buffer[buf_idx++] = 'J';
            _tx_buffer[buf_idx++] = '1' + i;
            _tx_buffer[buf_idx++] = ':';
            
            uart_float_to_str((float)_joint_pos[i], _float_str, FLOAT_STR_BUFFER_SIZE, 2);
            
            {
                uint8_t k = 0;
                while (_float_str[k] != '\0' && buf_idx < TX_BUFFER_SIZE - 2)
                {
                    _tx_buffer[buf_idx++] = _float_str[k++];
                }
            }
        }
        
        _tx_buffer[buf_idx++] = '\r';
        _tx_buffer[buf_idx++] = '\n';
        _tx_buffer[buf_idx] = '\0';
        
        uart_send_string(_tx_buffer);
        
        delay_ms(100);
    }
}

