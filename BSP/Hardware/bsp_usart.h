#ifndef __USART_H
#define	__USART_H


#include <stm32f4xx.h>
#include <stdio.h>

	

#define  DEBUG_USARTx                   USART1
#define  DEBUG_USART_CLK                RCC_APB2Periph_USART1
#define  DEBUG_USART_APBxClkCmd         RCC_APB2PeriphClockCmd
#define  DEBUG_USART_BAUDRATE           9600

#define  DEBUG_USART_GPIO_CLK           RCC_AHB1Periph_GPIOA
#define  DEBUG_USART_GPIO_AHBxClkCmd    RCC_AHB1PeriphClockCmd
    
#define  DEBUG_USART_TX_GPIO_PORT       GPIOA   
#define  DEBUG_USART_TX_GPIO_PIN        GPIO_Pin_9
#define  DEBUG_USART_RX_GPIO_PORT       GPIOA
#define  DEBUG_USART_RX_GPIO_PIN        GPIO_Pin_10

#define  DEBUG_USART_IRQ                USART1_IRQn
#define  DEBUG_USART_IRQHandler         USART1_IRQHandler


#define  Send_USARTx                   USART2
#define  Send_USART_CLK                RCC_APB1Periph_USART2
#define  Send_USART_APBxClkCmd         RCC_APB1PeriphClockCmd
#define  Send_USART_BAUDRATE           115200

#define  Send_USART_GPIO_CLK           RCC_AHB1Periph_GPIOD
#define  Send_USART_GPIO_AHBxClkCmd    RCC_AHB1PeriphClockCmd
    
#define  Send_USART_TX_GPIO_PORT       GPIOD   
#define  Send_USART_TX_GPIO_PIN        GPIO_Pin_5
#define  Send_USART_RX_GPIO_PORT       GPIOD
#define  Send_USART_RX_GPIO_PIN        GPIO_Pin_6

#define  Send_USART_IRQ                USART2_IRQn
#define  Send_USART_IRQHandler         USART2_IRQHandler


void USART_Config(void);
void Usart_SendByte( USART_TypeDef * pUSARTx, uint8_t ch);
void Usart_SendString( USART_TypeDef * pUSARTx, char *str);
void Usart_SendHalfWord( USART_TypeDef * pUSARTx, uint16_t ch);
void USART2_Config(void);
#endif /* __USART_H */
