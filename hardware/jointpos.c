#include "stm32f10x.h"                  // Device header

int16_t datlaAction0;
int16_t datlaAction1;
int16_t datlaAction2;
int16_t datlaAction3;
int16_t datlaAction4;
int16_t datlaAction5;

void jOINT_INIT(void)
{
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);

GPIO_InitTypeDef JOINt_init;
JOINt_init.GPIO_Mode=GPIO_Mode_IPU;
JOINt_init.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7|GPIO_Pin_10|GPIO_Pin_11|GPIO_Pin_12|GPIO_Pin_13;
JOINt_init.GPIO_Speed=GPIO_Speed_50MHz;

GPIO_Init(GPIOA,&JOINt_init);


	
GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource0 );
GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource1 );
GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource2 );
GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource3 );
GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource4 );
GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource5 );
GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource6 );
GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource7 );
GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource10 );
GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource11 );
GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource12 );
GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource13 );

EXTI_InitTypeDef JOintP;
JOintP.EXTI_Line=EXTI_Line0|EXTI_Line1|EXTI_Line2|EXTI_Line3|EXTI_Line4|EXTI_Line5|EXTI_Line6|EXTI_Line7|EXTI_Line10|EXTI_Line11|EXTI_Line12|EXTI_Line13;
JOintP.EXTI_LineCmd=ENABLE;
JOintP.EXTI_Mode=EXTI_Mode_Interrupt;
JOintP.EXTI_Trigger=EXTI_Trigger_Falling;
EXTI_Init(&JOintP);
NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

NVIC_InitTypeDef JOintPro0;
JOintPro0.NVIC_IRQChannel=EXTI0_IRQn;
JOintPro0.NVIC_IRQChannelCmd=ENABLE;
JOintPro0.NVIC_IRQChannelPreemptionPriority=1;
JOintPro0.NVIC_IRQChannelSubPriority=1;
NVIC_Init(&JOintPro0);

NVIC_InitTypeDef JOintPro1;
JOintPro1.NVIC_IRQChannel=EXTI1_IRQn;
JOintPro1.NVIC_IRQChannelCmd=ENABLE;
JOintPro1.NVIC_IRQChannelPreemptionPriority=1;
JOintPro1.NVIC_IRQChannelSubPriority=2;
NVIC_Init(&JOintPro1);

NVIC_InitTypeDef JOintPro2;
JOintPro2.NVIC_IRQChannel=EXTI2_IRQn;
JOintPro2.NVIC_IRQChannelCmd=ENABLE;
JOintPro2.NVIC_IRQChannelPreemptionPriority=1;
JOintPro2.NVIC_IRQChannelSubPriority=1;
NVIC_Init(&JOintPro2);

NVIC_InitTypeDef JOintPro3;
JOintPro3.NVIC_IRQChannel=EXTI3_IRQn;
JOintPro3.NVIC_IRQChannelCmd=ENABLE;
JOintPro3.NVIC_IRQChannelPreemptionPriority=1;
JOintPro3.NVIC_IRQChannelSubPriority=2;
NVIC_Init(&JOintPro3);

NVIC_InitTypeDef JOintPro4;
JOintPro4.NVIC_IRQChannel=EXTI4_IRQn;
JOintPro4.NVIC_IRQChannelCmd=ENABLE;
JOintPro4.NVIC_IRQChannelPreemptionPriority=1;
JOintPro4.NVIC_IRQChannelSubPriority=1;
NVIC_Init(&JOintPro4);

NVIC_InitTypeDef JOintPro5;
JOintPro5.NVIC_IRQChannel=EXTI9_5_IRQn;
JOintPro5.NVIC_IRQChannelCmd=ENABLE;
JOintPro5.NVIC_IRQChannelPreemptionPriority=1;
JOintPro5.NVIC_IRQChannelSubPriority=2;
NVIC_Init(&JOintPro5);

NVIC_InitTypeDef JOintPro6;
JOintPro6.NVIC_IRQChannel=EXTI15_10_IRQn;
JOintPro6.NVIC_IRQChannelCmd=ENABLE;
JOintPro6.NVIC_IRQChannelPreemptionPriority=1;
JOintPro6.NVIC_IRQChannelSubPriority=2;
NVIC_Init(&JOintPro6);

}

int16_t Joint_delta0(void)
{

int16_t temp0;
temp0=datlaAction0;
datlaAction0=0;

return temp0;

}

int16_t Joint_delta1(void)
{

int16_t temp1;
temp1=datlaAction1;
datlaAction1=0;

return temp1;

}

int16_t Joint_delta2(void)
{

int16_t temp2;
temp2=datlaAction2;
datlaAction2=0;

return temp2;

}

int16_t Joint_delta3(void)
{

int16_t temp3;
temp3=datlaAction3;
datlaAction3=0;

return temp3;

}

int16_t Joint_delta4(void)
{

int16_t temp4;
temp4=datlaAction4;
datlaAction4=0;

return temp4;

}

int16_t Joint_delta5(void)
{

int16_t temp5;
temp5=datlaAction5;
datlaAction5=0;

return temp5;

}



void EXTI0_IRQHandler(void)
{
if(EXTI_GetITStatus(EXTI_Line0)==SET)
{
if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0) == 0)
{if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1) == 0){datlaAction0--;}}



EXTI_ClearITPendingBit(EXTI_Line0);
}

}


void EXTI1_IRQHandler(void)
{

if(EXTI_GetITStatus(EXTI_Line1)==SET)
{
if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1) == 0)
{if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0) == 0){datlaAction0++;}}


EXTI_ClearITPendingBit(EXTI_Line1);
}


}

void EXTI2_IRQHandler(void)
{
if(EXTI_GetITStatus(EXTI_Line2)==SET)
{
if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_2) == 0)
{if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_3) == 0){datlaAction1--;}}



EXTI_ClearITPendingBit(EXTI_Line2);
}

}

	
void EXTI3_IRQHandler(void)
{

if(EXTI_GetITStatus(EXTI_Line3)==SET)
{
if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_3) == 0)
{if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_2) == 0){datlaAction1++;}}

EXTI_ClearITPendingBit(EXTI_Line3);
}

}

void EXTI4_IRQHandler(void)
{

if(EXTI_GetITStatus(EXTI_Line4)==SET)
{
if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_4) == 0)
{if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5) == 0){datlaAction2--;}}


EXTI_ClearITPendingBit(EXTI_Line4);
}


}


void EXTI9_5_IRQHandler(void)
{

if(EXTI_GetITStatus(EXTI_Line5)==SET)
{
if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5) == 0)
{if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_4) == 0){datlaAction2++;}}

EXTI_ClearITPendingBit(EXTI_Line5);
}

if(EXTI_GetITStatus(EXTI_Line6)==SET)
{
if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6) == 0)
{if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_7) == 0){datlaAction3--;}}
EXTI_ClearITPendingBit(EXTI_Line6);
}

if(EXTI_GetITStatus(EXTI_Line7)==SET)
{


if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_7) == 0)
{if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6) == 0){datlaAction3++;}}

EXTI_ClearITPendingBit(EXTI_Line7);
}

}

void EXTI15_10_IRQHandler(void)
{



if(EXTI_GetITStatus(EXTI_Line10)==SET)
{
if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_10) == 0)
{if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_11) == 0){datlaAction4--;}}
EXTI_ClearITPendingBit(EXTI_Line10);
}

if(EXTI_GetITStatus(EXTI_Line11)==SET)
{
if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_11) == 0)
{if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_10) == 0){datlaAction4++;}}
EXTI_ClearITPendingBit(EXTI_Line11);
}


if(EXTI_GetITStatus(EXTI_Line12)==SET)
{
if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_12) == 0)
{if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_13) == 0){datlaAction5--;}}
EXTI_ClearITPendingBit(EXTI_Line12);
}

if(EXTI_GetITStatus(EXTI_Line13)==SET)
{
if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_13) == 0)
{if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_12) == 0){datlaAction5++;}}
EXTI_ClearITPendingBit(EXTI_Line13);
}


}
