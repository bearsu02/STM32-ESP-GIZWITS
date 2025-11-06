#include <stm32f4xx.h>
#include "led.h"
#include "gizwits_product.h"
void Timer2_Init(u32 ARR,u32 PSC)
{
	
	/*开启定时器时钟*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE); // 启用TIM3时钟
	
	TIM_InternalClockConfig(TIM2);//开启内部时钟
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
	TIM_TimeBaseStructure.TIM_Period = ARR-1; // 自动重装载值
	TIM_TimeBaseStructure.TIM_Prescaler = PSC-1; // 预分频系数
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseStructure);
	
	
	
	TIM_ClearFlag(TIM2,TIM_IT_Update); 
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);
	
	
	/*NVIC_Config*/
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_PriorityGroupConfig( NVIC_PriorityGroup_4 );
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	
	TIM_Cmd(TIM2,ENABLE);
	
}

void TIM2_IRQHandler(void)
{
	if(TIM_GetFlagStatus(TIM2,TIM_IT_Update)==SET)
	{
		TIM_ClearFlag(TIM2,TIM_FLAG_Update); 
	}
}

void TIM2_TickCount(u32 xus)
{
    uint32_t start = TIM_GetCounter(TIM2);
    while ((TIM_GetCounter(TIM2) - start) < xus);
}

void ESP8266_TickCount(u32 xus)
{
	uint32_t start = TIM_GetCounter(TIM2);
    while ((TIM_GetCounter(TIM2) - start) < xus);
}
void Timer4_Init(u32 ARR,u32 PSC)
{
	
	/*开启定时器时钟*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE); // 启用TIM3时钟
	
	TIM_InternalClockConfig(TIM4);//开启内部时钟
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
	TIM_TimeBaseStructure.TIM_Period = ARR-1; // 自动重装载值
	TIM_TimeBaseStructure.TIM_Prescaler = PSC-1; // 预分频系数
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM4,&TIM_TimeBaseStructure);
	
	
	
	TIM_ClearFlag(TIM4,TIM_IT_Update); 
	TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE);
	
	
	/*NVIC_Config*/
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_PriorityGroupConfig( NVIC_PriorityGroup_4 );
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	
	TIM_Cmd(TIM4,ENABLE);
	
}

void TIM4_IRQHandler(void)
{
	if(TIM_GetFlagStatus(TIM4,TIM_IT_Update)==SET)
	{
		gizTimerMs();
		TIM_ClearFlag(TIM4,TIM_FLAG_Update); 
	}
}
