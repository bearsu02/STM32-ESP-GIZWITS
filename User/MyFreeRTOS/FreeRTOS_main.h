#ifndef __FREERTOS_MAIN_H
#define __FREERTOS_MAIN_H

//STM32标准库
#include <stm32f4xx.h>


//FreeRTOS头文件
#include "freertos.h"
#include "task.h"
#include "event_groups.h"
#include "queue.h"
#include "semphr.h"
//BSP头文件
#include "bsp_init.h"


//函数声明
void Activate_FreeRTOS(void);

#endif
