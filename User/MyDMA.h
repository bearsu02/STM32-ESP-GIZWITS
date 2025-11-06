#ifndef __MYDMA_H
#define __MYDMA_H
#define SEND_BUF_SIZE 32
extern uint16_t MyDMA_Size;
extern char send_buf[SEND_BUF_SIZE];
extern volatile uint8_t dma_tx_done;
void MyDMA1_Init(uint32_t AddrA, uint32_t AddrB, uint16_t Size);
void MyDMA1_Transfer(void);
void DMA1_Stream6_IRQHandler(void);

void MyDMA2_Init(uint32_t AddrA, uint32_t AddrB, uint16_t Size);
void MyDMA2_Transfer(void);
void DMA2_Stream7_IRQHandler(void);
#endif
