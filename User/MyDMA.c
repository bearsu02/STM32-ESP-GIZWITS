#include <stm32f4xx.h>
#include <string.h>
#include "mydma.h"
uint16_t MyDMA_Size;					//定义全局变量，用于记住Init函数的Size，供Transfer函数使用
char send_buf[SEND_BUF_SIZE] = "abcdefghijklmn\r\n";

/**
  * 函    数：DMA初始化
  * 参    数：AddrA 原数组的首地址
  * 参    数：AddrB 目的数组的首地址
  * 参    数：Size 转运的数据大小（转运次数）
  * 返 回 值：无
  */
void MyDMA1_Init(uint32_t AddrA, uint32_t AddrB, uint16_t Size)
{
	MyDMA_Size = Size;					//将Size写入到全局变量，记住参数Size
	
	/*开启时钟*/
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA1, ENABLE);						//开启DMA的时钟
	
	/*DMA初始化*/
	DMA_InitTypeDef DMA_InitStructure;										//定义结构体变量
	DMA_DeInit(DMA1_Stream6);
	DMA_InitStructure.DMA_BufferSize=strlen(send_buf);						//要传输的数据数量
	DMA_InitStructure.DMA_Channel=DMA_Channel_4;							//传输通道
	DMA_InitStructure.DMA_DIR=DMA_DIR_MemoryToPeripheral;												//传输方向
	DMA_InitStructure.DMA_FIFOMode=DMA_FIFOMode_Disable;    				//FIFO模式开关
																			//FIFO阈值
	DMA_InitStructure.DMA_Memory0BaseAddr=(uint32_t)send_buf;         		//存储器基地址
																			//存储器端突发传输数量
	DMA_InitStructure.DMA_MemoryDataSize=DMA_MemoryDataSize_Byte;           //存储器端单数据大小
	DMA_InitStructure.DMA_MemoryInc=DMA_MemoryInc_Enable;                   //存储器地址是否自增
	DMA_InitStructure.DMA_Mode=DMA_Mode_Normal;                             //传输模式
	DMA_InitStructure.DMA_PeripheralBaseAddr=(uint32_t)&USART2->DR;         //外设地址
																			//外设端突发传输数量
	DMA_InitStructure.DMA_PeripheralDataSize=DMA_PeripheralDataSize_Byte;   //外设端单数据大小
	DMA_InitStructure.DMA_PeripheralInc=DMA_PeripheralInc_Disable;          //外设地址是否自增
	DMA_InitStructure.DMA_Priority=DMA_Priority_High;                       //DMA straem优先级
	DMA_Init(DMA1_Stream6, &DMA_InitStructure);								//将结构体变量交给DMA_Init，配置DMA1的通道1
	
	// 1. 启用 TC 中断
	DMA_ITConfig(DMA1_Stream6, DMA_IT_TC, ENABLE);
	
	// 2. NVIC 配置
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = DMA1_Stream6_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	
	/*DMA使能*/
	USART_DMACmd(USART2, USART_DMAReq_Tx, ENABLE);	
}  
  
void MyDMA1_Transfer(void)
{
	DMA_ClearFlag(DMA1_Stream6, DMA_FLAG_TCIF6
								| DMA_FLAG_HTIF6
								| DMA_FLAG_TEIF6
								| DMA_FLAG_DMEIF6
								| DMA_FLAG_FEIF6);
	// 禁能 DMA，重新加载计数器
    DMA_Cmd(DMA1_Stream6, DISABLE);
//	memset(send_buf, 0, sizeof(send_buf));
//	strcpy(send_buf, "Hello,DMA World!\r\n");
    DMA_SetCurrDataCounter(DMA1_Stream6, strlen(send_buf));
    DMA_Cmd(DMA1_Stream6, ENABLE);

    // 等待传输完成（可改用中断，避免阻塞）
    
}
volatile uint8_t dma_tx_done = 0;
void DMA1_Stream6_IRQHandler(void)
{
    if (DMA_GetITStatus(DMA1_Stream6, DMA_IT_TCIF6))
    {
        DMA_ClearITPendingBit(DMA1_Stream6, DMA_IT_TCIF6);
        dma_tx_done=1;// TODO: 这里写发送完成后的处理逻辑
    }
}

void MyDMA2_Init(uint32_t AddrA, uint32_t AddrB, uint16_t Size)
{
	MyDMA_Size = Size;					//将Size写入到全局变量，记住参数Size
	
	/*开启时钟*/
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE);						//开启DMA的时钟
	
	/*DMA初始化*/
	DMA_InitTypeDef DMA_InitStructure;										//定义结构体变量
	DMA_DeInit(DMA2_Stream7);
	DMA_InitStructure.DMA_BufferSize=strlen(send_buf);						//要传输的数据数量
	DMA_InitStructure.DMA_Channel=DMA_Channel_4;							//传输通道
	DMA_InitStructure.DMA_DIR=DMA_DIR_MemoryToPeripheral;												//传输方向
	DMA_InitStructure.DMA_FIFOMode=DMA_FIFOMode_Disable;    				//FIFO模式开关
																			//FIFO阈值
	DMA_InitStructure.DMA_Memory0BaseAddr=(uint32_t)send_buf;         		//存储器基地址
																			//存储器端突发传输数量
	DMA_InitStructure.DMA_MemoryDataSize=DMA_MemoryDataSize_Byte;           //存储器端单数据大小
	DMA_InitStructure.DMA_MemoryInc=DMA_MemoryInc_Enable;                   //存储器地址是否自增
	DMA_InitStructure.DMA_Mode=DMA_Mode_Normal;                             //传输模式
	DMA_InitStructure.DMA_PeripheralBaseAddr=(uint32_t)&USART1->DR;         //外设地址
																			//外设端突发传输数量
	DMA_InitStructure.DMA_PeripheralDataSize=DMA_PeripheralDataSize_Byte;   //外设端单数据大小
	DMA_InitStructure.DMA_PeripheralInc=DMA_PeripheralInc_Disable;          //外设地址是否自增
	DMA_InitStructure.DMA_Priority=DMA_Priority_High;                       //DMA straem优先级
	DMA_Init(DMA2_Stream7, &DMA_InitStructure);								//将结构体变量交给DMA_Init，配置DMA1的通道1
	
	// 1. 启用 TC 中断
	DMA_ITConfig(DMA2_Stream7, DMA_IT_TC, ENABLE);
	
	// 2. NVIC 配置
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = DMA2_Stream7_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	
	/*DMA使能*/
	USART_DMACmd(USART1, USART_DMAReq_Tx, ENABLE);	
}

/**
  * 函    数：启动DMA数据转运
  * 参    数：无
  * 返 回 值：无
  */
void MyDMA2_Transfer(void)
{
	// 禁能 DMA，重新加载计数器
    DMA_Cmd(DMA2_Stream7, DISABLE);
	memset(send_buf, 0, sizeof(send_buf));
	strcpy(send_buf, "Hello,DMA World!");
    DMA_SetCurrDataCounter(DMA2_Stream7, strlen(send_buf));
    DMA_Cmd(DMA2_Stream7, ENABLE);

    // 等待传输完成（可改用中断，避免阻塞）
    while(DMA_GetFlagStatus(DMA2_Stream7, DMA_FLAG_TCIF7) == RESET);
    DMA_ClearFlag(DMA2_Stream7, DMA_FLAG_TCIF7);
}

void DMA2_Stream7_IRQHandler(void)
{
    if(DMA_GetITStatus(DMA2_Stream7, DMA_IT_TCIF7))
    {
        DMA_ClearITPendingBit(DMA2_Stream7, DMA_IT_TCIF7);
       // 这里可以设置标志，通知任务发送完成
    }
}
