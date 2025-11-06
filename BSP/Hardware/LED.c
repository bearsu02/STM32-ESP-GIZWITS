#include <stm32f4xx.h>
#include "led.h"
void LED_Init(void)
{
	RCC_AHB1PeriphClockCmd(LED_PeriphClk,ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode=GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType=GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Pin=LED1_PIN;
    GPIO_InitStructure.GPIO_Speed=GPIO_High_Speed;
    GPIO_Init(LED1_PORT,&GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType=GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Pin=LED2_PIN;
    GPIO_InitStructure.GPIO_Speed=GPIO_High_Speed;
    GPIO_Init(LED2_PORT,&GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType=GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Pin=LED3_PIN;
    GPIO_InitStructure.GPIO_Speed=GPIO_High_Speed;
    GPIO_Init(LED3_PORT,&GPIO_InitStructure);
}


void LED1_ON(void)
{
	GPIO_SetBits(LED1_PORT,LED1_PIN);
}


void LED1_OFF(void)
{
	GPIO_ResetBits(LED1_PORT,LED1_PIN);
}


void LED1_TURN(void)
{
	GPIO_ToggleBits(LED1_PORT, LED1_PIN);
}

void LED2_ON(void)
{
	GPIO_SetBits(LED2_PORT,LED2_PIN);
}


void LED2_OFF(void)
{
	GPIO_ResetBits(LED2_PORT,LED2_PIN);
}


void LED2_TURN(void)
{
	GPIO_ToggleBits(LED2_PORT, LED2_PIN);
}

void LED3_ON(void)
{
	GPIO_SetBits(LED3_PORT,LED3_PIN);
}


void LED3_OFF(void)
{
	GPIO_ResetBits(LED3_PORT,LED3_PIN);
}


void LED3_TURN(void)
{
	GPIO_ToggleBits(LED3_PORT, LED3_PIN);
}

