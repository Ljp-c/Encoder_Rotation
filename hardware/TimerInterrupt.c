#include "stm32f10x.h"                  // Device header

void Timer_Init(void)
{

RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	TIM_InternalClockConfig(TIM2);

	TIM_TimeBaseInitTypeDef TIMBaseInitStruct;
	TIMBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;
	TIMBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;
	TIMBaseInitStruct.TIM_Period=10000-1;
	TIMBaseInitStruct.TIM_Prescaler=7200-1;
	TIMBaseInitStruct.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM2,&TIMBaseInitStruct);
	
	TIM_ClearFlag(TIM2,TIM_FLAG_Update);
	TIM_ITConfig(TIM2,TIM_FLAG_Update,ENABLE);

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef NVICtypedefStructure;
	NVICtypedefStructure.NVIC_IRQChannel=TIM2_IRQn;
	NVICtypedefStructure.NVIC_IRQChannelCmd=ENABLE;
	NVICtypedefStructure.NVIC_IRQChannelPreemptionPriority=1;
	NVICtypedefStructure.NVIC_IRQChannelSubPriority=1;
	NVIC_Init(&NVICtypedefStructure);
	
	TIM_Cmd(TIM2,ENABLE);
}

//void TIM2_IRQHander(void)
//{
//if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET)
//{
//Num++;
//TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
//}


//}
