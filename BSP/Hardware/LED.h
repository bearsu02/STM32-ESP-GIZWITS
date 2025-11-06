#ifndef	__LED_H
#define	__LED_H

#define LED_PeriphClk		RCC_AHB1Periph_GPIOA|RCC_AHB1Periph_GPIOF

#define LED1_PORT			GPIOA
#define LED1_PIN			GPIO_Pin_2

#define LED2_PORT			GPIOA
#define LED2_PIN			GPIO_Pin_3

#define LED3_PORT			GPIOF
#define LED3_PIN			GPIO_Pin_7

void LED_Init(void);

void LED1_ON(void);
void LED1_OFF(void);
void LED1_TURN(void);

void LED2_ON(void);
void LED2_OFF(void);
void LED2_TURN(void);

void LED3_ON(void);
void LED3_OFF(void);
void LED3_TURN(void);

#endif
