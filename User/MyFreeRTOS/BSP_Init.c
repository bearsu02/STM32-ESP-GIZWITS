#include <stm32f4xx.h>
#include "bsp_init.h"

void My_NVICInit(void)
{
	NVIC_PriorityGroupConfig( NVIC_PriorityGroup_4 );
}
void BSP_Init(void)
{
	//NVIC
	My_NVICInit();
	
	//LED
	LED_Init();
	LED1_OFF();
	LED2_OFF();
	
	//KEY
	Key_GPIO_Config();
	
	//MyRTC
	MyRTC_Init();
	
	//MOTOR
	Timer3_Init(840,20);
	Motor_Init();
	
	//Timer
	Timer2_Init(0xffff,84);
	Timer4_Init(1000,84);
	
	
	//USART
//	USART_Config();
//	USART2_Config();

	//DMA
//	MyDMA1_Init(0,0,0);

	//ESP8266
//	userInit();
//	gizwitsInit();

	//BEEP
	BEEP_Init();
	
	//OLED
	OLED_Init();
}
