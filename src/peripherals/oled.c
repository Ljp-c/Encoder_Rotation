
#include "oled.h"
#include "delay.h"

static void _oled_i2c_init(void);
static void _oled_i2c_start(void);
static void _oled_i2c_stop(void);
static void _oled_i2c_send_byte(uint8_t byte);
static void _oled_write_cmd(uint8_t cmd);
static void _oled_write_data(uint8_t data);
static uint32_t _oled_pow(uint32_t x, uint32_t y);

err_code_t oled_init(void)
{
    uint32_t i, j;
    
    for (i = 0; i &lt; 1000; i++)
    {
        for (j = 0; j &lt; 1000; j++);
    }
    
    _oled_i2c_init();
    
    _oled_write_cmd(0xAE);
    _oled_write_cmd(0xD5);
    _oled_write_cmd(0x80);
    _oled_write_cmd(0xA8);
    _oled_write_cmd(0x3F);
    _oled_write_cmd(0xD3);
    _oled_write_cmd(0x00);
    _oled_write_cmd(0x40);
    _oled_write_cmd(0xA1);
    _oled_write_cmd(0xC8);
    _oled_write_cmd(0xDA);
    _oled_write_cmd(0x12);
    _oled_write_cmd(0x81);
    _oled_write_cmd(0xCF);
    _oled_write_cmd(0xD9);
    _oled_write_cmd(0xF1);
    _oled_write_cmd(0xDB);
    _oled_write_cmd(0x30);
    _oled_write_cmd(0xA4);
    _oled_write_cmd(0xA6);
    _oled_write_cmd(0x8D);
    _oled_write_cmd(0x14);
    _oled_write_cmd(0xAF);
    
    oled_clear();
    
    return ERR_OK;
}

static void _oled_i2c_init(void)
{
    GPIO_InitTypeDef gpio_init_struct;
    
    RCC_APB2PeriphClockCmd(OLED_GPIO_CLK, ENABLE);
    
    gpio_init_struct.GPIO_Mode = GPIO_Mode_Out_OD;
    gpio_init_struct.GPIO_Speed = GPIO_Speed_50MHz;
    gpio_init_struct.GPIO_Pin = OLED_SCL_PIN;
    GPIO_Init(OLED_GPIO_PORT, &amp;gpio_init_struct);
    
    gpio_init_struct.GPIO_Pin = OLED_SDA_PIN;
    GPIO_Init(OLED_GPIO_PORT, &amp;gpio_init_struct);
    
    GPIO_WriteBit(OLED_GPIO_PORT, OLED_SCL_PIN, SET);
    GPIO_WriteBit(OLED_GPIO_PORT, OLED_SDA_PIN, SET);
}

static void _oled_i2c_start(void)
{
    GPIO_WriteBit(OLED_GPIO_PORT, OLED_SDA_PIN, SET);
    GPIO_WriteBit(OLED_GPIO_PORT, OLED_SCL_PIN, SET);
    GPIO_WriteBit(OLED_GPIO_PORT, OLED_SDA_PIN, RESET);
    GPIO_WriteBit(OLED_GPIO_PORT, OLED_SCL_PIN, RESET);
}

static void _oled_i2c_stop(void)
{
    GPIO_WriteBit(OLED_GPIO_PORT, OLED_SDA_PIN, RESET);
    GPIO_WriteBit(OLED_GPIO_PORT, OLED_SCL_PIN, SET);
    GPIO_WriteBit(OLED_GPIO_PORT, OLED_SDA_PIN, SET);
}

static void _oled_i2c_send_byte(uint8_t byte)
{
    uint8_t i;
    
    for (i = 0; i &lt; 8; i++)
    {
        GPIO_WriteBit(OLED_GPIO_PORT, OLED_SDA_PIN, (BitAction)!!(byte &amp; (0x80 &gt;&gt; i)));
        GPIO_WriteBit(OLED_GPIO_PORT, OLED_SCL_PIN, SET);
        GPIO_WriteBit(OLED_GPIO_PORT, OLED_SCL_PIN, RESET);
    }
    
    GPIO_WriteBit(OLED_GPIO_PORT, OLED_SCL_PIN, SET);
    GPIO_WriteBit(OLED_GPIO_PORT, OLED_SCL_PIN, RESET);
}

static void _oled_write_cmd(uint8_t cmd)
{
    _oled_i2c_start();
    _oled_i2c_send_byte(OLED_I2C_ADDR);
    _oled_i2c_send_byte(OLED_CMD);
    _oled_i2c_send_byte(cmd);
    _oled_i2c_stop();
}

static void _oled_write_data(uint8_t data)
{
    _oled_i2c_start();
    _oled_i2c_send_byte(OLED_I2C_ADDR);
    _oled_i2c_send_byte(OLED_DATA);
    _oled_i2c_send_byte(data);
    _oled_i2c_stop();
}

void oled_set_cursor(uint8_t page, uint8_t column)
{
    _oled_write_cmd(0xB0 | page);
    _oled_write_cmd(0x10 | ((column &amp; 0xF0) &gt;&gt; 4));
    _oled_write_cmd(0x00 | (column &amp; 0x0F));
}

void oled_clear(void)
{
    uint8_t i, j;
    
    for (j = 0; j &lt; OLED_PAGE_COUNT; j++)
    {
        oled_set_cursor(j, 0);
        for (i = 0; i &lt; OLED_COLUMN_COUNT; i++)
        {
            _oled_write_data(0x00);
        }
    }
}

err_code_t oled_show_char(uint8_t line, uint8_t column, char ch)
{
    uint8_t i;
    
    if (line &lt; OLED_LINE_MIN || line &gt; OLED_LINE_MAX ||
        column &lt; OLED_COLUMN_MIN || column &gt; OLED_COLUMN_MAX)
    {
        return ERR_PARAM_INVALID;
    }
    
    if (ch &lt; ' ' || ch &gt; 0x7E)
    {
        return ERR_PARAM_INVALID;
    }
    
    oled_set_cursor((line - 1) * 2, (column - 1) * 8);
    for (i = 0; i &lt; 8; i++)
    {
        _oled_write_data(OLED_F8x16[ch - ' '][i]);
    }
    
    oled_set_cursor((line - 1) * 2 + 1, (column - 1) * 8);
    for (i = 0; i &lt; 8; i++)
    {
        _oled_write_data(OLED_F8x16[ch - ' '][i + 8]);
    }
    
    return ERR_OK;
}

err_code_t oled_show_string(uint8_t line, uint8_t column, const char* str)
{
    uint8_t i;
    err_code_t err;
    
    if (str == NULL)
    {
        return ERR_NULL_PTR;
    }
    
    for (i = 0; str[i] != '\0'; i++)
    {
        err = oled_show_char(line, column + i, str[i]);
        if (err != ERR_OK)
        {
            return err;
        }
    }
    
    return ERR_OK;
}

static uint32_t _oled_pow(uint32_t x, uint32_t y)
{
    uint32_t result = 1;
    
    while (y--)
    {
        result *= x;
    }
    
    return result;
}

err_code_t oled_show_num(uint8_t line, uint8_t column, uint32_t num, uint8_t len)
{
    uint8_t i;
    
    if (len == 0 || len &gt; 10)
    {
        return ERR_PARAM_INVALID;
    }
    
    for (i = 0; i &lt; len; i++)
    {
        oled_show_char(line, column + i, num / _oled_pow(10, len - i - 1) % 10 + '0');
    }
    
    return ERR_OK;
}

err_code_t oled_show_signed_num(uint8_t line, uint8_t column, int32_t num, uint8_t len)
{
    uint8_t i;
    uint32_t num1;
    
    if (len == 0 || len &gt; 10)
    {
        return ERR_PARAM_INVALID;
    }
    
    if (num &gt;= 0)
    {
        oled_show_char(line, column, '+');
        num1 = num;
    }
    else
    {
        oled_show_char(line, column, '-');
        num1 = -num;
    }
    
    for (i = 0; i &lt; len; i++)
    {
        oled_show_char(line, column + i + 1, num1 / _oled_pow(10, len - i - 1) % 10 + '0');
    }
    
    return ERR_OK;
}

err_code_t oled_show_hex_num(uint8_t line, uint8_t column, uint32_t num, uint8_t len)
{
    uint8_t i, single_num;
    
    if (len == 0 || len &gt; 8)
    {
        return ERR_PARAM_INVALID;
    }
    
    for (i = 0; i &lt; len; i++)
    {
        single_num = num / _oled_pow(16, len - i - 1) % 16;
        if (single_num &lt; 10)
        {
            oled_show_char(line, column + i, single_num + '0');
        }
        else
        {
            oled_show_char(line, column + i, single_num - 10 + 'A');
        }
    }
    
    return ERR_OK;
}

err_code_t oled_show_bin_num(uint8_t line, uint8_t column, uint32_t num, uint8_t len)
{
    uint8_t i;
    
    if (len == 0 || len &gt; 16)
    {
        return ERR_PARAM_INVALID;
    }
    
    for (i = 0; i &lt; len; i++)
    {
        oled_show_char(line, column + i, num / _oled_pow(2, len - i - 1) % 2 + '0');
    }
    
    return ERR_OK;
}

