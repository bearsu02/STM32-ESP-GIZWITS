#include <stm32f4xx.h>
#include "beep.h"

void BEEP_Init(void)
{
	RCC_AHB1PeriphClockCmd(BEEP_PeriphClk,ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode=GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType=GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Pin=BEEP_PIN;
    GPIO_InitStructure.GPIO_Speed=GPIO_High_Speed;
    GPIO_Init(BEEP_PORT,&GPIO_InitStructure);
}
void BEEP_ON(void)
{
	GPIO_SetBits(BEEP_PORT,BEEP_PIN);
}
void BEEP_OFF(void)
{
	GPIO_ResetBits(BEEP_PORT,BEEP_PIN);
}
void BEEP_TURN(void)
{
	GPIO_ToggleBits(BEEP_PORT, BEEP_PIN);
}