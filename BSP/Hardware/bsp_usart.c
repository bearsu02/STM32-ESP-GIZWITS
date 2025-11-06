#include "bsp_usart.h"
#include "led.h"
#include "gizwits_product.h"
#include "gizwits_protocol.h"
#include "freertos.h"
#include "semphr.h"
//USART1用来接收数据，USART2用来打印 
void NVIC_Config(u8 pre,u8 sub)
{
	//中端配置
	NVIC_InitTypeDef NVIC_InitStructure;
  
	/* 嵌套向量中断控制器组选择 */
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	NVIC_InitStructure.NVIC_IRQChannel = DEBUG_USART_IRQ;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = pre;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =sub;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	
	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
}
void USART_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;

	
	DEBUG_USART_GPIO_AHBxClkCmd(DEBUG_USART_GPIO_CLK, ENABLE);
	
	
	DEBUG_USART_APBxClkCmd(DEBUG_USART_CLK, ENABLE);

	
	GPIO_InitStructure.GPIO_Pin = DEBUG_USART_TX_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(DEBUG_USART_TX_GPIO_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource9, GPIO_AF_USART1); // TX
	
  
	GPIO_InitStructure.GPIO_Pin = DEBUG_USART_RX_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(DEBUG_USART_RX_GPIO_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource10, GPIO_AF_USART1); // RX
	
	USART_InitStructure.USART_BaudRate = DEBUG_USART_BAUDRATE;
	
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	
	USART_InitStructure.USART_Parity = USART_Parity_No ;
	
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	
	USART_Init(DEBUG_USARTx, &USART_InitStructure);	
	
	NVIC_Config(0,1);				//开启中断

	USART_Cmd(DEBUG_USARTx, ENABLE);	    
}


void Usart_SendByte( USART_TypeDef * pUSARTx, uint8_t ch)
{
	
	USART_SendData(pUSARTx,ch);
		
	
	while (USART_GetFlagStatus(pUSARTx, USART_FLAG_TXE) == RESET);	
}


void Usart_SendArray( USART_TypeDef * pUSARTx, uint8_t *array, uint16_t num)
{
  uint8_t i;
	
	for(i=0; i<num; i++)
  {
	    
	    Usart_SendByte(pUSARTx,array[i]);	
  
  }
	
	while(USART_GetFlagStatus(pUSARTx,USART_FLAG_TC)==RESET);
}


void Usart_SendString( USART_TypeDef * pUSARTx, char *str)
{
	unsigned int k=0;
  do 
  {
      Usart_SendByte( pUSARTx, *(str + k) );
      k++;
  } while(*(str + k)!='\0');
  
  while(USART_GetFlagStatus(pUSARTx,USART_FLAG_TC)==RESET)
  {}
}


void Usart_SendHalfWord( USART_TypeDef * pUSARTx, uint16_t ch)
{
	uint8_t temp_h, temp_l;
	
	temp_h = (ch&0XFF00)>>8;

	temp_l = ch&0XFF;
	
	USART_SendData(pUSARTx,temp_h);	
	while (USART_GetFlagStatus(pUSARTx, USART_FLAG_TXE) == RESET);
	
	USART_SendData(pUSARTx,temp_l);	
	while (USART_GetFlagStatus(pUSARTx, USART_FLAG_TXE) == RESET);	
}


extern SemaphoreHandle_t USART_Muxtex_SemaphoreHandle;
//int fputc(int ch, FILE *f)
//{
//		
////		if(xSemaphoreTake(USART_Muxtex_SemaphoreHandle,portMAX_DELAY)==pdTRUE)
////		{
//			USART_SendData(Send_USARTx, (uint8_t) ch);
//		
////			while (USART_GetFlagStatus(Send_USARTx, USART_FLAG_TXE) == RESET);		
////			xSemaphoreGive(USART_Muxtex_SemaphoreHandle);
////		}
//	
//		return (ch);
//}


void DEBUG_USART_IRQHandler(void)
{
	u8 data=0;
	while(USART_GetFlagStatus(DEBUG_USARTx,USART_FLAG_RXNE)==SET)
	{
			USART_ClearITPendingBit(DEBUG_USARTx,USART_FLAG_RXNE);
			data = USART_ReceiveData(DEBUG_USARTx);
			gizPutData(&data, 1);
	}
}



/*USART2*/
void USART2_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;

	
	Send_USART_GPIO_AHBxClkCmd(Send_USART_GPIO_CLK, ENABLE);
	
	
	Send_USART_APBxClkCmd(Send_USART_CLK, ENABLE);

	
	GPIO_InitStructure.GPIO_Pin = Send_USART_TX_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(Send_USART_TX_GPIO_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(GPIOD, GPIO_PinSource5, GPIO_AF_USART2); // TX
	
  
	GPIO_InitStructure.GPIO_Pin = Send_USART_RX_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(Send_USART_RX_GPIO_PORT, &GPIO_InitStructure);
	GPIO_PinAFConfig(GPIOD, GPIO_PinSource6, GPIO_AF_USART2); // RX
	
	USART_InitStructure.USART_BaudRate = Send_USART_BAUDRATE;
	
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	
	USART_InitStructure.USART_Parity = USART_Parity_No ;
	
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	
	USART_Init(Send_USARTx, &USART_InitStructure);	
	
//	NVIC_Config(0,1);				//开启中断

//	NVIC_InitTypeDef NVIC_InitStructure;
//  
//	/* 嵌套向量中断控制器组选择 */
//	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
//	NVIC_InitStructure.NVIC_IRQChannel = Send_USART_IRQ;
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 4;
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority =1;
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
//	NVIC_Init(&NVIC_InitStructure);
//	
//	USART_ITConfig(USART1, USART_IT_TXE, ENABLE);
//	
	USART_Cmd(Send_USARTx, ENABLE);	    
}

//void Send_USART_IRQHandler(void)
//{
//	
//	while(USART_GetFlagStatus(Send_USARTx,USART_IT_TXE)==SET)
//	{
//		USART_ClearITPendingBit(Send_USARTx,USART_IT_TXE);
//	}
//}
