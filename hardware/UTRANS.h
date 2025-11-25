#ifndef __UTRANS_H
#define __UTRANS_H

void Serial_Init(void);
void serial_sendByte(uint8_t Byte);
void serial_senstring(char* String);
void int_to_char_array(int num, char* buffer);

#endif

