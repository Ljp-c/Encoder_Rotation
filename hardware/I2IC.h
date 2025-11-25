#ifndef __IIC_H
#define __IIC_H

uint8_t IIc_receiceAck(void);
void IIc_sendack(uint8_t Ackbit);
uint8_t IIc_receivebyte(void);
void IIc_sendByte(uint8_t Byte);
void IIc_Start(void);
void IIc_init(void);
uint8_t IIc_r_sda(void);
void IIc_w_sda(uint8_t BitValue);
void IIc_w_scl(uint8_t BitValue);
void IIc_stop(void);

#endif
