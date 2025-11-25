#include "stm32f10x.h"                  // Device header

uint8_t Serial_RxData;
uint8_t Serial_RxFlag;

void Serial_Init(void)
{
RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);	

GPIO_InitTypeDef USARTGPIO1;
USARTGPIO1.GPIO_Mode=GPIO_Mode_AF_PP;
USARTGPIO1.GPIO_Pin=GPIO_Pin_10;
USARTGPIO1.GPIO_Speed=GPIO_Speed_50MHz;

GPIO_Init(GPIOB,&USARTGPIO1);

GPIO_InitTypeDef USARTGPIO2;
USARTGPIO2.GPIO_Mode=GPIO_Mode_IPU;
USARTGPIO2.GPIO_Pin=GPIO_Pin_11;
USARTGPIO2.GPIO_Speed=GPIO_Speed_50MHz;

GPIO_Init(GPIOB,&USARTGPIO2);	
	
USART_InitTypeDef usartype;
	usartype.USART_BaudRate=9600;
	usartype.USART_HardwareFlowControl=USART_HardwareFlowControl_None;
	usartype.USART_Mode=USART_Mode_Rx|USART_Mode_Tx;
	usartype.USART_Parity=USART_Parity_No;
	usartype.USART_StopBits=USART_StopBits_1;
	usartype.USART_WordLength=USART_WordLength_8b;
	USART_Init(USART3,&usartype);
	
USART_ITConfig(USART3,USART_IT_RXNE,ENABLE);

NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

NVIC_InitTypeDef NVICYTPE;
NVICYTPE.NVIC_IRQChannel=USART3_IRQn;
NVICYTPE.NVIC_IRQChannelCmd=ENABLE;
NVICYTPE.NVIC_IRQChannelPreemptionPriority=2;
NVICYTPE.NVIC_IRQChannelSubPriority=1;
NVIC_Init(&NVICYTPE);

USART_Cmd(USART3,ENABLE);

}

void serial_sendByte(uint8_t Byte)
{

USART_SendData(USART3,Byte);
	while(USART_GetFlagStatus(USART3,USART_FLAG_TXE)==RESET);


}

void serial_senstring(char* String)
{
uint8_t i;
	for(i=0;String[i];i++)
	{
	serial_sendByte(String[i]);
	}

}

// 手动实现整数转字符数组
void int_to_char_array(int num, char* buffer) {
    char temp[12];  // 临时数组，int最大11位+符号
    int i = 0, j = 0;
    int is_negative = 0;
    
    // 处理负数
    if (num < 0) {
        is_negative = 1;
        num = -num;
    }
    
    // 处理0的特殊情况
    if (num == 0) {
        temp[i++] = '0';
    } else {
        // 从低位到高位提取数字
        while (num > 0) {
            temp[i++] = '0' + (num % 10);  // 获取最后一位数字
            num = num / 10;                // 去掉最后一位
        }
    }
    
    // 添加负号
    if (is_negative) {
        temp[i++] = '-';
    }
    
    // 反转字符串（因为提取的数字是反的）
    for (j = 0; j < i; j++) {
        buffer[j] = temp[i - j - 1];
    }
    buffer[j] = '\0';  // 字符串结束符
}

void USART3_IRQHandler(void)
{
	if (USART_GetITStatus(USART3, USART_IT_RXNE) == SET)
	{
		Serial_RxData = USART_ReceiveData(USART3);
		Serial_RxFlag = 1;
		USART_ClearITPendingBit(USART3, USART_IT_RXNE);
	}
}

