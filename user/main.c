	#include "stm32f10x.h"                  // Device header
	#include "OLED.h"
	#include "Delay.h"
	#include "jointpos.h"
	#include "UTRANS.h"
						 
	int16_t dataActions[6];
	char action1[7];
	char action2[7];
	char action3[7];
	char action4[7];
	char action5[7];
	char action6[7];
	char finish[4]="OK!";
	int16_t A,B,C,D,E,F;
	
	int main(void)
	{
		jOINT_INIT();

		OLED_Init();
		
Serial_Init();
	while(1)
	{
	A+=Joint_delta0();
	B+=Joint_delta1();
	C+=Joint_delta2();
	E+=Joint_delta3();
	D+=Joint_delta4();
	F+=Joint_delta5();
		
	OLED_ShowSignedNum(1,1,A,4);
	OLED_ShowSignedNum(2,1,B,4);
	OLED_ShowSignedNum(3,1,C,4);
	OLED_ShowSignedNum(1,8,D,4);
	OLED_ShowSignedNum(2,8,E,4);
	OLED_ShowSignedNum(3,8,F,4);

	int_to_char_array(A, action1);
	int_to_char_array(B, action2);
	int_to_char_array(C, action3);
	int_to_char_array(D, action4);
	int_to_char_array(E, action5);
	int_to_char_array(F, action6);
		
		serial_senstring(action1);
		serial_senstring(finish);
		Delay_ms(1);
		serial_senstring(action2);
		serial_senstring(finish);
		Delay_ms(1);
		serial_senstring(action3);
		serial_senstring(finish);		
		Delay_ms(1);
		serial_senstring(action4);
		serial_senstring(finish);		
		Delay_ms(1);
		serial_senstring(action5);
		serial_senstring(finish);		
		Delay_ms(1);
		serial_senstring(action6);
		serial_senstring(finish);		
		

	}	
	}




