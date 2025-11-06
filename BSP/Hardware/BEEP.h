#ifndef __BEEP_H
#define __BEEP_H

#define BEEP_PeriphClk		RCC_AHB1Periph_GPIOA

#define BEEP_PORT			GPIOA
#define BEEP_PIN			GPIO_Pin_4

void BEEP_Init(void);
void BEEP_ON(void);
void BEEP_OFF(void);
void BEEP_TURN(void);

#endif
