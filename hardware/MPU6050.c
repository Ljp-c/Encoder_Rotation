#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "I2IC.h"
#include "MPU6050_reg.h"
#define MPU6050_ADDRESS 0xD0

void MPU6050_BASe(uint8_t Regaddress)
{
	IIc_Start();
	IIc_sendByte(MPU6050_ADDRESS);
	IIc_receiceAck();
	IIc_sendByte(Regaddress);
	IIc_receiceAck();

}

void MPU6050_writeReg(uint8_t Regaddress,uint8_t Data)
{
	MPU6050_BASe( Regaddress);
	IIc_sendByte(Data);
	IIc_receiceAck();
	IIc_stop();
}
uint8_t MPU6050_readrag(uint8_t Regaddress)
{
	uint8_t Data;
	MPU6050_BASe( Regaddress);
	IIc_Start();
	IIc_sendByte(MPU6050_ADDRESS|0x01);//最后的一位是读写位 现在写1 表示即将读取(默认是0)
	IIc_receiceAck();
	Data=IIc_receivebyte();//接受数据
	IIc_sendack(1);//写1表示非应答 表示停止进程 0是继续
	IIc_stop();
	
	return Data;
}

void MPU6050_INIT(void)
{
	IIc_init();
	MPU6050_writeReg(MPU6050_PWR_MGMT_1 ,0x01);
	MPU6050_writeReg(MPU6050_PWR_MGMT_2 ,0x00);
	MPU6050_writeReg(MPU6050_SMPLRT_DIV ,0x09);
	MPU6050_writeReg(MPU6050_CONFIG , 0x06);
	MPU6050_writeReg(MPU6050_GYRO_CONFIG,0x18 );
	MPU6050_writeReg(MPU6050_ACCEL_CONFIG ,0x18);
}




uint8_t MPU6050_Getid(void)
{

return MPU6050_readrag(MPU6050_WHO_AM_I);


}




void MPU6050_getdata(int16_t *Accx,int16_t *Accy,int16_t *Accz
	,int16_t *gyrox,int16_t *gyroy,int16_t *gyroz)
{
uint8_t  DAtaH,DataL;
	
DAtaH=MPU6050_readrag(MPU6050_ACCEL_XOUT_H);
DataL=MPU6050_readrag(MPU6050_ACCEL_XOUT_L);
*Accx=(DAtaH<<8)|DataL;

DAtaH=MPU6050_readrag(MPU6050_ACCEL_YOUT_H);
DataL=MPU6050_readrag(MPU6050_ACCEL_YOUT_L);
*Accy=(DAtaH<<8)|DataL;

DAtaH=MPU6050_readrag(MPU6050_ACCEL_ZOUT_H);
DataL=MPU6050_readrag(MPU6050_ACCEL_ZOUT_L);
*Accz=(DAtaH<<8)|DataL;

DAtaH=MPU6050_readrag(MPU6050_GYRO_XOUT_H);
DataL=MPU6050_readrag(MPU6050_GYRO_XOUT_L);
*gyrox=(DAtaH<<8)|DataL;

DAtaH=MPU6050_readrag(MPU6050_GYRO_YOUT_H);
DataL=MPU6050_readrag(MPU6050_GYRO_YOUT_L);
*gyroy=(DAtaH<<8)|DataL;

DAtaH=MPU6050_readrag(MPU6050_GYRO_ZOUT_H);
DataL=MPU6050_readrag(MPU6050_GYRO_ZOUT_L);
*gyroz=(DAtaH<<8)|DataL;

}















