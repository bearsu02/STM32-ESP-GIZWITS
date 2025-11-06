#ifndef __DHT11_H
#define __DHT11_H

#define DHT_GPIO_PORT		GPIOD
#define DHT_GPIO_PIN		GPIO_Pin_10
#define DHT_RCC_PORT		RCC_AHB1Periph_GPIOD

void DHT_OUT_Init(void);
void DHT_IN_Init(void);
uint8_t DHT_Start(void);
uint8_t DHT_Get_Byte_Data(void);
uint8_t DHT_Get_Temp_Humi_Data(uint8_t buffer[]);

#endif
