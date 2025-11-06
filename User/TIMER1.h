#ifndef __TIMER1_H
#define __TIMER1_H

void Timer2_Init(u32 ARR,u32 PSC);
void TIM2_IRQHandler(void);
void TIM2_TickCount(u32 xus);
void ESP8266_TickCount(u32 xus);
void Timer4_Init(u32 ARR,u32 PSC);
void TIM4_IRQHandler(void);
#endif
