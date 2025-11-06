#include <stm32f4xx.h>
#include "led.h"
#include "bsp_key.h"
void Timer3_Init(u32 ARR,u32 PSC)
{
	
	/*开启定时器时钟*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE); // 启用TIM3时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
	
	//  初始化 GPIOA6 和 GPIOA7 为复用推挽输出
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;// 复用推挽
	
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF; 
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource6, GPIO_AF_TIM3);
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource7, GPIO_AF_TIM3);
	
	TIM_InternalClockConfig(TIM3);//开启内部时钟
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
	TIM_TimeBaseStructure.TIM_Period = ARR-1; // 自动重装载值
	TIM_TimeBaseStructure.TIM_Prescaler = PSC-1; // 预分频系数
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseStructure);
	
	
	
	TIM_ClearFlag(TIM3,TIM_FLAG_Update); 
//	TIM_ITConfig(TIM3,TIM_FLAG_Update,ENABLE);
	
	
	/*NVIC_Config*/
//	NVIC_InitTypeDef NVIC_InitStructure;
//	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
//	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
//	NVIC_Init(&NVIC_InitStructure);
	
	//初始化PWM模式
	TIM_OCInitTypeDef TIM_OCInitStructure;							//输出比较模式结构体
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;    			// PWM 模式 1
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;	//输出比较模式
	/*配置初始占空比*/
    TIM_OCInitStructure.TIM_Pulse = 0;                   			// 初始占空比 0%
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;		//输出引脚电平为高电平
	//使能通道1，启用ccr预装载功能，防止输出的PWM波产生毛刺
	TIM_OC1Init(TIM3, &TIM_OCInitStructure);//CH1
    TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);
	//使能通道2，启用ccr预装载功能，防止输出的PWM波产生毛刺
	TIM_OC2Init(TIM3, &TIM_OCInitStructure);//CH2
    TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);
	//使能arr自动重装，当修改arr时等待下一次更新事件才改变计数值
	TIM_ARRPreloadConfig(TIM3, ENABLE);
	TIM_SetCompare1(TIM3,840);
	TIM_Cmd(TIM3,ENABLE);
	
}


//u16 Count=0;
//void TIM3_IRQHandler(void)
//{
//	//1ms产生一个更新中断
//	if(TIM_GetFlagStatus(TIM3,TIM_IT_Update)==SET)
//	{
//		Key_Tick();
//		TIM_ClearFlag(TIM3,TIM_FLAG_Update); 
//	}
//}
