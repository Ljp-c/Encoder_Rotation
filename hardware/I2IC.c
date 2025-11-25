#include "stm32f10x.h"                  // Device header
#include "Delay.h"
void IIc_w_scl(uint8_t BitValue)
{

	GPIO_WriteBit(GPIOB,GPIO_Pin_10,(BitAction)BitValue);
	Delay_us(10);
}


void IIc_w_sda(uint8_t BitValue)
{
 GPIO_WriteBit(GPIOB,GPIO_Pin_11,(BitAction)BitValue);
	Delay_us(10);

}



uint8_t IIc_r_sda(void)
{

uint8_t BitValue;
	BitValue=GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11);
	Delay_us(10);
	
	return BitValue;

}

void IIc_init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_INITstructure;
GPIO_INITstructure.GPIO_Mode=GPIO_Mode_Out_OD;
GPIO_INITstructure.GPIO_Pin=GPIO_Pin_10|GPIO_Pin_11;
GPIO_INITstructure.GPIO_Speed=GPIO_Speed_50MHz;
GPIO_Init(GPIOB,&GPIO_INITstructure);

GPIO_SetBits(GPIOB,GPIO_Pin_10|GPIO_Pin_11);
}

void IIc_Start(void)
{
	IIc_w_sda(1);
	IIc_w_scl(1);
	IIc_w_sda(0);
	IIc_w_scl(0);
}
void IIc_stop(void)
{
IIc_w_sda(0);
IIc_w_scl(1);
IIc_w_sda(1);
}


void IIc_sendByte(uint8_t Byte)
{
uint8_t i;
	for(i=0;i<8;i++)
{
	IIc_w_sda(!!(Byte&(0x80>>i)));
	IIc_w_scl(1);
	IIc_w_scl(0);

}
}

uint8_t IIc_receivebyte(void)
{
uint8_t i,Byte=0x00;
	
	IIc_w_sda(1);
	
	for (i=0;i<8;i++)	
	{
		IIc_w_scl(1);
		
	if(IIc_r_sda()){Byte|=(0x80>>i);}
	
	IIc_w_scl(0);
	
	}
return Byte;

}

void IIc_sendack(uint8_t Ackbit)
{
IIc_w_sda(Ackbit);
	IIc_w_scl(1);
	IIc_w_scl(0);
}

uint8_t IIc_receiceAck(void)
{
uint8_t Ackbit;

	IIc_w_sda(1);
	IIc_w_scl(1);
	Ackbit=IIc_r_sda();
	IIc_w_scl(0);
	return Ackbit;

}






