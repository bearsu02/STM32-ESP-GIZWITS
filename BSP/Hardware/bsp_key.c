#include "bsp_key.h"  

/**
  * @brief  配置按键用到的I/O口
  * @param  无
  * @retval 无
  */
void Key_GPIO_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	/*开启按键端口的时钟*/
	RCC_AHB1PeriphClockCmd(KEY1_GPIO_CLK|KEY2_GPIO_CLK|KEY3_GPIO_CLK|KEY4_GPIO_CLK,ENABLE);
	
	//选择按键的引脚
	//K1
	GPIO_InitStructure.GPIO_Pin = KEY1_GPIO_PIN; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;          // 上拉输入; 
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	//使用结构体初始化按键
	GPIO_Init(KEY1_GPIO_PORT, &GPIO_InitStructure);
	//K2
	GPIO_InitStructure.GPIO_Pin = KEY2_GPIO_PIN; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;          // 上拉输入; 
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	//使用结构体初始化按键
	GPIO_Init(KEY2_GPIO_PORT, &GPIO_InitStructure);
	//K3
	GPIO_InitStructure.GPIO_Pin = KEY3_GPIO_PIN; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;          // 上拉输入; 
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	//使用结构体初始化按键
	GPIO_Init(KEY3_GPIO_PORT, &GPIO_InitStructure);
	//K4
	GPIO_InitStructure.GPIO_Pin = KEY4_GPIO_PIN; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;          // 上拉输入; 
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	//使用结构体初始化按键
	GPIO_Init(KEY4_GPIO_PORT, &GPIO_InitStructure);
	
}

 /*
 * 函数名：Key_GetNum
 * 描述  ：检测是否有按键按下
 * 输入  ：无 
 * 输出  ：键值
 */

u8 KeyNum=0;
u8 Key_GetNum(void)
{
	u8 temp=0;
	if(KeyNum)
	{
		temp=KeyNum;
		KeyNum=0;
		return temp;
	}
	else 
		return 0;
	
}
u8 Key_GetState(void)
{
	
	if(GPIO_ReadInputDataBit(KEY1_GPIO_PORT,KEY1_GPIO_PIN)==0)
	{
		return 1;
	}
	if(GPIO_ReadInputDataBit(KEY2_GPIO_PORT,KEY2_GPIO_PIN)==0)
	{
		return 2;
	}
	if(GPIO_ReadInputDataBit(KEY3_GPIO_PORT,KEY3_GPIO_PIN)==0)
	{
		return 3;
	}
	if(GPIO_ReadInputDataBit(KEY4_GPIO_PORT,KEY4_GPIO_PIN)==0)
	{
		return 4;
	}
	else
	return 0;
}

void Key_Tick(void)
{
	static u8 Current_State=0;
	static u8 Last_State=0;
	Last_State=Current_State;
	Current_State=Key_GetState();
	if((Current_State!=Last_State)&&(Last_State!=0)&&(Current_State==0))
	{
		KeyNum=Last_State;
	}
}

/*********************************************END OF FILE**********************/
