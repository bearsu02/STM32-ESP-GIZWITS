#ifndef __KEY_H
#define	__KEY_H


#include <stm32f4xx.h>

//  引脚定义
#define    KEY1_GPIO_CLK     RCC_AHB1Periph_GPIOB
#define    KEY1_GPIO_PORT    GPIOB			   
#define    KEY1_GPIO_PIN		 GPIO_Pin_12

#define    KEY2_GPIO_CLK     RCC_AHB1Periph_GPIOB
#define    KEY2_GPIO_PORT    GPIOB			   
#define    KEY2_GPIO_PIN		 GPIO_Pin_13

#define    KEY3_GPIO_CLK     RCC_AHB1Periph_GPIOB
#define    KEY3_GPIO_PORT    GPIOB			   
#define    KEY3_GPIO_PIN		 GPIO_Pin_14

#define    KEY4_GPIO_CLK     RCC_AHB1Periph_GPIOD
#define    KEY4_GPIO_PORT    GPIOD			   
#define    KEY4_GPIO_PIN		 GPIO_Pin_9

void Key_GPIO_Config(void);
u8 Key_GetNum(void);
u8 Key_GetState(void);
void Key_Tick(void);

#endif /* __KEY_H */

