#include "stm32f4xx.h"                  // Device header
#include "freertos.h"
#include "task.h"
#include "bsp_init.h"


int main(void)
{
	BSP_Init();
	Activate_FreeRTOS();
	while(1)
	{
		
	}
}
