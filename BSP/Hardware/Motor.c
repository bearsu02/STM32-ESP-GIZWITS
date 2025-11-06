#include "stm32f4xx.h"                  // Device header
#include "timer.h"

//电机输入初始化
void Motor_Init(void)
{
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOG,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8|GPIO_Pin_9; //依次接IN1,IN2,IN3,IN4 
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOG, &GPIO_InitStructure);
}
/*
电机制动：通过某种方式使电机转子快速减速，通常是利用电机自身的反电动势产生制动力，或者通过外部电路对电机绕组短接或施加反向电压。
电机停止：停止对电机供电，使电机自由转动直到停下来
ENA   	IN1  IN2  点击状态
PWM信号   1 	  0		正转
PWM信号   0 	  1		反转
PWM信号   1 	  1		制动
PWM信号   0 	  0		制动
0		 X	  X     停止
PWM信号占空比越大，输出电压就越大；VOUT=VIN*占空比
PWM信号占空比越大，直流电机平均电压越大，转动速度越快
*/
void Set_MotorSpeed(int MotorSpeed)
{
	
	if(MotorSpeed>0)				//正转，IN3:1,IN4:0
	{
		TIM_SetCompare2(TIM3,MotorSpeed);
		GPIO_SetBits(GPIOG,GPIO_Pin_8);
		GPIO_ResetBits(GPIOG,GPIO_Pin_9);
	}
	else if(MotorSpeed<0)			//反转，IN3:0,IN4:1
	{
		TIM_SetCompare2(TIM3,-MotorSpeed);
		GPIO_ResetBits(GPIOG,GPIO_Pin_8);
		GPIO_SetBits(GPIOG,GPIO_Pin_9);
	}
	else							//停止，PWM给0
	{
		TIM_SetCompare2(TIM3,0);
		GPIO_SetBits(GPIOG,GPIO_Pin_8);
		GPIO_SetBits(GPIOG,GPIO_Pin_9);
	}
}

void Set_Hot(void)
{
	Set_MotorSpeed(400);
}

void Set_Cold(void)
{
	Set_MotorSpeed(0);
}

void Set_DEH(void)
{
	Set_MotorSpeed(0);
}

void Set_Auto(void)
{
	Set_MotorSpeed(400);
}

