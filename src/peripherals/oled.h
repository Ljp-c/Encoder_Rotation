
#ifndef __OLED_H
#define __OLED_H

#include "stm32f10x.h"
#include "../../common.h"
#include "oled_font.h"

#define OLED_GPIO_CLK         RCC_APB2Periph_GPIOB
#define OLED_GPIO_PORT        GPIOB
#define OLED_SCL_PIN          GPIO_Pin_8
#define OLED_SDA_PIN          GPIO_Pin_9

#define OLED_I2C_ADDR         0x78
#define OLED_CMD              0x00
#define OLED_DATA             0x40

#define OLED_WIDTH            128
#define OLED_HEIGHT           64
#define OLED_PAGE_COUNT       8
#define OLED_COLUMN_COUNT     128

#define OLED_LINE_MIN         1
#define OLED_LINE_MAX         4
#define OLED_COLUMN_MIN       1
#define OLED_COLUMN_MAX       16

err_code_t oled_init(void);
void oled_clear(void);
void oled_set_cursor(uint8_t page, uint8_t column);
err_code_t oled_show_char(uint8_t line, uint8_t column, char ch);
err_code_t oled_show_string(uint8_t line, uint8_t column, const char* str);
err_code_t oled_show_num(uint8_t line, uint8_t column, uint32_t num, uint8_t len);
err_code_t oled_show_signed_num(uint8_t line, uint8_t column, int32_t num, uint8_t len);
err_code_t oled_show_hex_num(uint8_t line, uint8_t column, uint32_t num, uint8_t len);
err_code_t oled_show_bin_num(uint8_t line, uint8_t column, uint32_t num, uint8_t len);

#endif

