#ifndef __MPU6050_H
#define __MPU6050_H

void MPU6050_INIT(void);
uint8_t MPU6050_readrag(uint8_t Regaddress);
void MPU6050_writeReg(uint8_t Regaddress,uint8_t Data);
void MPU6050_BASe(uint8_t Regaddress);
void MPU6050_getdata(int16_t *Accx,int16_t *Accy,int16_t *Accz
	,int16_t *gyrox,int16_t *gyroy,int16_t *gyroz);
#endif
