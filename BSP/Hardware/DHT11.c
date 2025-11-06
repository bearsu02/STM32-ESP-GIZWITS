#include <stm32f4xx.h>
#include "dht11.h"
#include "timer1.h"
#include "led.h"
//*****DHT11的引脚模式配置*****//
void DHT_OUT_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_AHB1PeriphClockCmd(DHT_RCC_PORT,ENABLE);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Pin = DHT_GPIO_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(DHT_GPIO_PORT,&GPIO_InitStructure);
	GPIO_SetBits(DHT_GPIO_PORT,DHT_GPIO_PIN);
}

void DHT_IN_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitStructure.GPIO_Pin = DHT_GPIO_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(DHT_GPIO_PORT,&GPIO_InitStructure);
}

//*****起始条件*****//
uint8_t DHT_Start(void)
{
	DHT_OUT_Init();							//输出模式为推挽输出				
	GPIO_ResetBits(DHT_GPIO_PORT,DHT_GPIO_PIN);					//输出20ms的低电平
	TIM2_TickCount(20000);			
	GPIO_SetBits(DHT_GPIO_PORT,DHT_GPIO_PIN);					//立刻输出10-35us的高电平
	TIM2_TickCount(30);			
	DHT_IN_Init();												//把引脚模式切换为输入模式，用来接收传感器的数据
/*DHT11 的 DATA 引脚检测到外部信号有低电平时，等待外部信号低电平结束，延迟后DHT11的DATA
引脚处于输出状态，输出83微秒的低电平作为应答信号，紧接着输出87微秒的高电平通知外设准备接收数据，
微处理器的 I/O 此时处于输入状态，检测到 I/O 有低电平（ DHT11 回应信号）后，等待87微秒
的高电平后的数据接收	
*/
	if(!GPIO_ReadInputDataBit(DHT_GPIO_PORT,DHT_GPIO_PIN))		 	//引脚检测到外部有低电平（接收一下从机的应答信号）
	{
		while(!GPIO_ReadInputDataBit(DHT_GPIO_PORT,DHT_GPIO_PIN));	//等待外部低电平结束（接收从机的83us低电平）
		while(GPIO_ReadInputDataBit(DHT_GPIO_PORT,DHT_GPIO_PIN));	//等待外部高电平结束（接收从机的87us高电平）
		return 1;													//响应信号接收完毕后，置标志位1表示DHT11开始发送数据
	}
	return 0;
}

//*****获取数据*****//
uint8_t DHT_Get_Byte_Data(void)
{
	uint8_t temp = 0;			//定义一个暂态变量存放数据
	for(int i = 0; i < 8; i++)	//循环一共走8次
	{
		temp <<=  1;//先接受的数据在高位，每次进入循环都要把数据向高位移动一次，从i=1开始一共会移动7次，刚好把i=0接到的高位数据移到最高位
		//while（0）跳出循环
		while(!GPIO_ReadInputDataBit(DHT_GPIO_PORT,DHT_GPIO_PIN));//等待低电平结束判断高电平时间即可，while（0）跳出循环
		TIM2_TickCount(28);											  //官方文档中逻辑0高电平时间可取范围有23-27us
		if(GPIO_ReadInputDataBit(DHT_GPIO_PORT,DHT_GPIO_PIN)==1)
		{
			//若经过28us后还是高电平，那此时即可将数据判为1再赋值给数据掩码
			temp |=0x01; 
			while(GPIO_ReadInputDataBit(DHT_GPIO_PORT,DHT_GPIO_PIN));//如果还是高电平要等待高电平结束再接收下一位
		}
		else
			temp &=~0x01; 
	}
	return temp;
}

//判断接收到的数据是否正确，正确返回1，错误返回0
uint8_t DHT_Get_Temp_Humi_Data(uint8_t buffer[])
{
	if(DHT_Start())//只要满足起始条件就会收到40位数据，在主程序中不断调用此函数即可接受数据
	{
		buffer[0] = DHT_Get_Byte_Data();
		buffer[1] = DHT_Get_Byte_Data();
		buffer[2] = DHT_Get_Byte_Data();
		buffer[3] = DHT_Get_Byte_Data();
		buffer[4] = DHT_Get_Byte_Data();
		TIM2_TickCount(54);//数据接收完毕后等待传感器输出个54us的低电平
	}
	return (buffer[0]+buffer[1]+buffer[2]+buffer[3] == buffer[4]) ? 1 : 0;//通过三目运算符判断接受数据是否正确
}
