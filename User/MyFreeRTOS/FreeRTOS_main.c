#include "freertos_main.h"
//任务句柄区
TaskHandle_t AppTaskCreate_Handle = NULL;			//初始任务句柄
TaskHandle_t LCDInit_Handle=NULL;					//LCD初始化任务句柄
TaskHandle_t Key_TaskHandle=NULL;					//按键检测句柄
TimerHandle_t KeyScan_Timer = NULL;					//按键扫描定时器句柄
TimerHandle_t ESP8266_Timer = NULL;					//定时器句柄
TaskHandle_t MotorTask_Handle=NULL;					//电机控制任务句柄
TaskHandle_t DHT11Task_Handle=NULL;					//DHT11控制任务句柄
TaskHandle_t TimeSetTask_Handle=NULL;				//时间设置任务句柄
TaskHandle_t LXTask_Handle=NULL;					//调光任务句柄
TaskHandle_t ESP8266Task_Handle=NULL;				//ESP8266任务句柄
TaskHandle_t OLEDTask_Handle=NULL;					//OLED任务句柄
TaskHandle_t DMATask_Handle=NULL;					//调光任务句柄
//事件组
EventGroupHandle_t Page1_EventHandle = NULL;		//页面1事件组

//信号量
xSemaphoreHandle  ModelSwift_SemaphoreHandle=NULL;	//模式切换信号量B
xSemaphoreHandle  LXSwift_SemaphoreHandle=NULL;		//调光信号量B
xSemaphoreHandle  USARTSwift_SemaphoreHandle=NULL;	//usart信号量B
xSemaphoreHandle  LCD_Muxtex_SemaphoreHandle=NULL;	//刷屏互斥量M
xSemaphoreHandle  USART_Muxtex_SemaphoreHandle=NULL;//串口互斥量M
xSemaphoreHandle  CarCount_SemaphoreHandle=NULL;	//车位检测信号量C
xSemaphoreHandle  DMA_SemaphoreHandle=NULL;			//DMA信号量C
xSemaphoreHandle  OLED_SemaphoreHandle=NULL;		//OLED信号量C
//队列
QueueHandle_t KeyQueue;								//按键状态传递队列
QueueHandle_t TimeQueue;							//秒表数据传递队列
#define Mode 								1<<0
#define Setting 							1<<1
#define StopTimer 							1<<2
#define DHT11 								1<<3
#define Motor								1<<4
#define Beep								1<<5
#define ESP8266								1<<6

volatile u8 Page1_Flag=1;							//一级子菜单切换变量
volatile u8 In_WhichPage=0;							//指定位于1、2、3页面
volatile u8 Page_Temp=1;							//二级菜单子菜单切换变量
volatile u8 Page_Temp2=1;							//三级菜单子菜单切换变量
u8 LX_Change=1;										//调光信号量
u8 DHT11_Buffer[5];									//DHT11数据缓存
u8 Time_Change=0;									//时间设置标志位
u8 Stop_TimerChange=0;								//秒表设置标志位
u8 ESP8266_Change=0;								//秒表设置标志位
u8 Car_Count=0;
typedef struct{u8 sec;u8 min;u8 hou;}Time_Doc;		//结构体类型自定义
Time_Doc Stop_Time={0,0,0};							//定义结构体储存秒表时间
u8 i=0;
//刷屏函数
void Task_LCDInit(void *Parameters)
{	
	EventBits_t R_Event; 				//获取事件组标志位
	LCD_Init();							//LCD初始化
	Show_FirstPage();					//显示主菜单
	Time_Doc Stop_Rqueue={0,0,0};		//创建秒表记录函数
	while(1)
	{	
		//互斥锁保护，防止刷屏时被打断
		if(xSemaphoreTake(LCD_Muxtex_SemaphoreHandle,portMAX_DELAY)==pdTRUE)
		{
			R_Event = xEventGroupGetBits(Page1_EventHandle);
			//调试项目
			LCD_ShowIntNum(216,0,Page_Temp,2,BLACK,WHITE,24);
			LCD_ShowIntNum(192,0,Page1_Flag,2,BLACK,WHITE,24);
			LCD_ShowIntNum(168,0,In_WhichPage,2,BLACK,WHITE,24);
			LCD_ShowIntNum(144,0,LX_Change,2,BLACK,WHITE,24);
			LCD_ShowIntNum(216,24,Page_Temp2,2,BLACK,WHITE,24);
			LCD_ShowIntNum(192,24,Time_Change,2,BLACK,WHITE,24);
			LCD_ShowIntNum(168,24,Stop_TimerChange,2,BLACK,WHITE,24);	
			LCD_ShowIntNum(144,24,i,2,BLACK,WHITE,24);	
			LED1_OFF();
			LED2_OFF();
			
			//页面1显示逻辑
			if(In_WhichPage==0)
			{
				Show_Time();
				LCD_ShowIntNum(180,170,DHT11_Buffer[0],2,BLACK,WHITE,24);
				LCD_ShowIntNum(180,140,DHT11_Buffer[2],2,BLACK,WHITE,24);
				Show_Flag(Page1_Flag,12,(Page1_Flag*24)-12);
			}
			//页面2显示逻辑
			else if(In_WhichPage==1)//菜单2
			{
				if(R_Event & StopTimer)
				{
					//时间日期刷新
					LCD_ShowIntNum(0,120,Stop_Time.hou,2,BLACK,WHITE,32);
					LCD_ShowIntNum(48,120,Stop_Time.min,2,BLACK,WHITE,32);
					LCD_ShowIntNum(96,120,Stop_Time.sec,2,BLACK,WHITE,32);
					LCD_Fill(18,204,30,216,WHITE);
					LCD_Fill(114,204,126,216,WHITE);
					LCD_Fill(210,204,222,216,WHITE);
					//光标显示
					Show_Flag(Page_Temp,((2*Page_Temp-1)*48)-24,210);	
				}
				else if(R_Event & DHT11)
				{
					//温湿度显示
					Show_DHT11();									
				}
				else
				{
					//光标显示
					Show_Flag(Page_Temp,12,(Page_Temp*24)-12);
				}
			}
			//页面3显示逻辑
			else if(In_WhichPage==2)
			{
				//位于设置页的三级菜单
				if(R_Event & Setting)
				{
					switch(Page_Temp)
					{
						case 1:
								Show_Flag(Page_Temp2,12,(Page_Temp2*24)-12);
								break;
					}
				}
			}
			xSemaphoreGive(LCD_Muxtex_SemaphoreHandle);
		}
			vTaskDelay(100);
	}
	
}
volatile u8 KeyNumber=0;					//键值
typedef struct{u8 temp;
				u8 Lx_Level;}Queue_X;
Queue_X MyQueue={0,20};
Queue_X *pxOfMyQueue=&MyQueue;
typedef struct{	int year;
				int mou;
				int day;
				int hou;
				int min;
				int sec;}Time_X;
Time_X MyTime={0,0,0,0,0,0};
/**
 *
 * @brief       按键扫描函数
 * @details     
 *
 * @param  		无
 * @param  		无
 * @param  		无
 * @return 		无
 * @note        主要完成状态的转换和跳转下一页时的清屏功能
 * @warning     无
 *
 **/
void Key_Task(void *parameter)
{
	
	u8 Max_SonofPage=1;						//子页面最大值
	u8 Max_Son2ofPage=1;					//子页面最大值
	EventBits_t Scan_Event;					//获取事件组标志位
	xTimerStart(KeyScan_Timer,0);			//启动按键扫描所用定时器
	while(1)
	{
		KeyNumber=Key_GetNum();				//获取键值
		MyQueue.temp=KeyNumber;				//队列的变量为const void *，不能为volantile void*
		if(KeyNumber)
		{
			xQueueSend(KeyQueue, &MyQueue, 0);
		}	//把键值更新到队列以供其他任务获取
		//页面1按键逻辑
		if(In_WhichPage==0)
		{
			//完成页面1的光标切换
			//K1_PRESSED
			if(KeyNumber==1)
			{
				LED1_ON();
					Page1_Flag++;	
					if(Page1_Flag>7)
					{
						Page1_Flag=1;
					}
			}
			//K2_PRESSED
			if(KeyNumber==2)
			{
				LED2_ON();
				Page1_Flag--;
				if(Page1_Flag<1)
				{
					Page1_Flag=7;
				}
			}
			//K3_PRESSED
			if(KeyNumber==3)
			{
				//页面1对应事件组置位
				switch(Page1_Flag)
				{
					case 1:
						xEventGroupClearBits(Page1_EventHandle,Mode|Setting|StopTimer|DHT11|Motor|Beep|ESP8266);
						xEventGroupSetBits(Page1_EventHandle,Mode);
						break;
					case 2:
						xEventGroupClearBits(Page1_EventHandle,Mode|Setting|StopTimer|DHT11|Motor|Beep|ESP8266);
						xEventGroupSetBits(Page1_EventHandle,Setting);
						break;
					case 3:
						xEventGroupClearBits(Page1_EventHandle,Mode|Setting|StopTimer|DHT11|Motor|Beep|ESP8266);
						xEventGroupSetBits(Page1_EventHandle,StopTimer);
						break;
					case 4:
						xEventGroupClearBits(Page1_EventHandle,Mode|Setting|StopTimer|DHT11|Motor|Beep|ESP8266);
						xEventGroupSetBits(Page1_EventHandle,DHT11);
						break;
					case 5:
						xEventGroupClearBits(Page1_EventHandle,Mode|Setting|StopTimer|DHT11|Motor|Beep|ESP8266);
						xEventGroupSetBits(Page1_EventHandle,Motor);
						break;
					case 6:
						xEventGroupClearBits(Page1_EventHandle,Mode|Setting|StopTimer|DHT11|Motor|Beep|ESP8266);
						xEventGroupSetBits(Page1_EventHandle,Beep);
						break;
					case 7:
						xEventGroupClearBits(Page1_EventHandle,Mode|Setting|StopTimer|DHT11|Motor|Beep|ESP8266);
						xEventGroupSetBits(Page1_EventHandle,ESP8266);
						break;
				}
				//同步上述更改，防止事件组状态不匹配
				Scan_Event=xEventGroupGetBits(Page1_EventHandle);
				//使用互斥锁防止KEY_TASK抢占LCD_InitTask执行导致LCD黑屏
				if(xSemaphoreTake(LCD_Muxtex_SemaphoreHandle, portMAX_DELAY) == pdTRUE)
				{
					if(Scan_Event & Mode)
					{
						//模式选择
						LCD_Clear();
						Show_Mode();	
						Max_SonofPage=4;
					}
					
					else if(Scan_Event & Setting)
					{
						//时间日期，亮度调节
						LCD_Clear();
						Show_Setting();
						Max_SonofPage=2;
					}
					
					else if(Scan_Event & StopTimer)
					{
						//秒表页面
						LCD_Clear();
						Show_StopTimer();
						Max_SonofPage=3;
					}
					
					else if(Scan_Event & DHT11)
					{
						//DHT11页面展示
						LCD_Clear();
						Max_SonofPage=2;
					}
					else if(Scan_Event & Motor)
					{
						//电机调节，选择开启的电机
						LCD_Clear();
						Show_Motor();
						Max_SonofPage=2;
					}
					else if(Scan_Event & Beep)
					{
						//蜂鸣器，选择是否开启报警功能
						LCD_Clear();
						Show_Beep();
						Max_SonofPage=2;
					}
					else if(Scan_Event & ESP8266)
					{
						//联网页面，可选择手动更新还是自动更新时间等数据
						LCD_Clear();
						Show_Esp8266();
						Max_SonofPage=2;
					}
					//开锁
					xSemaphoreGive(LCD_Muxtex_SemaphoreHandle);
				}
				//在上述更改完成后再更改页面标志位跳转下一页面进行光标刷屏
					In_WhichPage=1;		//从0跳转1
				}
			}
		
		//页面2按键逻辑
		else if(In_WhichPage==1)
		{
			//完成页面2的光标切换
			//K1_PRESSED
			if(KeyNumber==1)
			{
				LED1_ON();
				Page_Temp++;
				if(Page_Temp>Max_SonofPage)
				{
					Page_Temp=1;
				}
			}
			//K2_PRESSED
			else if(KeyNumber==2)
			{
				LED2_ON();
				Page_Temp--;
				if(Page_Temp<1)
				{
					Page_Temp=Max_SonofPage;
				}
			}
			//确认按键，主要功能包括跳转下一页，状态置位等
			//K3_PRESSED
			else if(KeyNumber==3)
			{
				//释放系统控制信号量
				if(Scan_Event & Mode)
				{
					xSemaphoreGive(ModelSwift_SemaphoreHandle);	//设置控制系统模式
					In_WhichPage=1;
				}
				//选择设置页想要设置的项目
				else if(Scan_Event & Setting)
				{
				//互斥锁(有多任务访问LCD资源时都需要上锁开锁步骤)
					if(xSemaphoreTake(LCD_Muxtex_SemaphoreHandle, portMAX_DELAY) == pdTRUE)
					{
						xQueueReceive(KeyQueue,&MyQueue,0);
						if(Scan_Event & Setting)
						{
							LCD_Clear();
							switch(Page_Temp)
							{
								//时间设置
								case 1:
									Show_TimeSet();
									Max_Son2ofPage=6;								//下一级菜单有六个子项
									break;
								//亮度调节
								case 2:
									Show_SwiftLumiance(MyQueue.Lx_Level);					
									break;
							}
						}
						xSemaphoreGive(LCD_Muxtex_SemaphoreHandle);	//开锁
						In_WhichPage=2;								//修改页面标志位为2，以便后续跳转
					}
				}
				//秒表页项目跳转逻辑
				else if(Scan_Event & StopTimer)
				{
					//计时标志位
					if(Page_Temp==1)
					{
						Stop_TimerChange=1;
					}
					//暂停标志位
					else if(Page_Temp==2)
					{
						Stop_TimerChange=2;
					}
					//结束标志位
					else if(Page_Temp==3)
					{
						Stop_TimerChange=3;
					}
				}
				else if(Scan_Event & Motor)
				{
					switch(Page_Temp)
					{
						case 1:
							break;
						case 2:
							break;
					}
				}
				else if(Scan_Event & ESP8266)
				{
					switch(Page_Temp)
					{
						case 1:
							break;
						case 2:
							
							break;
					}
				}
			}
			//返回键
			else if(KeyNumber==4)
			{
				Page_Temp=1;									//退出后重新进入子页时光标复位到第一个子项
				Stop_TimerChange=0;								//复位时间设置标志位
				//互斥锁保护刷屏函数
				if(xSemaphoreTake(LCD_Muxtex_SemaphoreHandle, portMAX_DELAY) == pdTRUE)
				{
					LCD_Clear();
					Show_FirstPage();
					xSemaphoreGive(LCD_Muxtex_SemaphoreHandle);	//开锁
					In_WhichPage=0;//回到主页
				}
			}
		}
		//页面3操作逻辑
		else if(In_WhichPage==2)
		{
			//同步事件组状态
			Scan_Event=xEventGroupGetBits(Page1_EventHandle);
			//K1 PRESSED
			if(KeyNumber==1)
			{
				LED1_ON();
				if(Time_Change==0){Page_Temp2++;}
				if(Page_Temp2>Max_Son2ofPage)
				{
					Page_Temp2=1;
				}
			}
			//K2 PRESSED
			else if(KeyNumber==2)
			{
				LED2_ON();
				if(Time_Change==0){Page_Temp2--;}
				if(Page_Temp2<1)
				{
					Page_Temp2=Max_Son2ofPage;
				}
			}
			//K3 PRESSED
			else if(KeyNumber==3)
			{
				//位于调光页面
				if(Scan_Event & Setting)
				{
					switch(Page_Temp)
					{
						//位于时间设置页，在哪个光标按下确认键就是调节哪个数字
						case 1:
							Time_Change=Page_Temp2;
							break;
						//位于调光页，通过按下KEY3可切换标志位，标志位为2时可满足调光条件之一
						case 2:
							LX_Change++;//释放调光任务信号量
							if(LX_Change>2)LX_Change=1;
							break;
					}	
				}
			}
			else if(KeyNumber==4)
			{
				//返回上一级菜单时复位所有标志位
				LX_Change=1;
				Page_Temp2=1;
				In_WhichPage=1;
				Time_Change=0;
				//上锁保护
				if(xSemaphoreTake(LCD_Muxtex_SemaphoreHandle, portMAX_DELAY) == pdTRUE)
				{
					LCD_Clear();
					if(Scan_Event&Setting)
					{
						Show_Setting();
					}
					/////////3级菜单返回逻辑
					xSemaphoreGive(LCD_Muxtex_SemaphoreHandle);
				}
			}
		}
		vTaskDelay(20);
	}
}

/**
 *
* @brief       电机调速任务函数
 * @details     
 *
 * @param  		无
 * @param  		无
 * @param  		无
 * @return 		无
 * @note        等待二级菜单暂态变量参数、页面标志位、事件组状态才能执行一次任务，主要实现方式是使用PWM调节
 * @warning     无
 *
 **/
void Motor_Task(void *parameters)
{
	EventBits_t Scan_Event;
	while(1)
	{
		xSemaphoreTake(ModelSwift_SemaphoreHandle,portMAX_DELAY);
		Scan_Event=xEventGroupGetBits(Page1_EventHandle);
		if((In_WhichPage==1)&&((Scan_Event&Mode)==Mode))
		{
			switch(Page_Temp)
			{
				case 1:
					Set_Hot();
					break;
				case 2:
					Set_Cold();
					break;
				case 3:
					Set_DEH();
					break;
				case 4:
					Set_Auto();
					break;
			}
		}
		else
		vTaskDelay(10);
	}
}
/**
 *
 * @brief       调光任务函数
 * @details     
 *
 * @param  		无
 * @param  		无
 * @param  		无
 * @return 		无
 * @note        等待调光参数、键值改变、事件组状态才能执行一次任务，调光参数为2才可调，调光完成可通过KEY4退出
 * @warning     无
 *
 **/
void LX_Task(void *parameter)
{
	u8 PWM_Level=20;
	EventBits_t LX_Event;
	while(1)
	{
		LX_Event=xEventGroupGetBits(Page1_EventHandle);
		//调完光记得退出，让LX_Change=1，否则该任务和LCD一起刷屏
		if((xQueueReceive(KeyQueue, &MyQueue, portMAX_DELAY) == pdTRUE)&&(LX_Event&Setting)&&(LX_Change==2))
		{
			if(MyQueue.temp==1)
			{
				PWM_Level++;
					if(PWM_Level>20)
					{
						PWM_Level=1;
					}
					TIM_SetCompare1(TIM3,PWM_Level*42);//亮度增加
			}
			else if(MyQueue.temp==2)
			{
				PWM_Level--;
				if(PWM_Level<1)
				{
					PWM_Level=20;
				}
					TIM_SetCompare1(TIM3,PWM_Level*42);//亮度减少
			}
			MyQueue.Lx_Level=PWM_Level;
			xQueueSend(KeyQueue,&MyQueue,0);
			if(xSemaphoreTake(LCD_Muxtex_SemaphoreHandle, portMAX_DELAY) == pdTRUE)
			{
				Show_SwiftLumiance(PWM_Level);
				xSemaphoreGive(LCD_Muxtex_SemaphoreHandle);
			}
		}
		vTaskDelay(10);
	}
}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    OLED_ShowString(4,1,"Stack Over!");
    taskDISABLE_INTERRUPTS();
    for(;;);
}

/**
 *
 * @brief       定时器回调函数
 * @details     
 *
 * @param  		无
 * @param  		无
 * @param  		无
 * @return 		无
 * @note        进行按键检测，秒表时间记录等操作，秒表计时只有获取到标志位才会进入，按键检测则是10Tick检测一次
 * @warning     无
 *
 **/
static u8 Timer_Tick=0;
static u8 Systemp=0;
static u32 SysTime=0;
//u8 BEEP_Tick=0;
void KeyScan_Task(void *parameter)
{
//	BEEP_Tick++;
//	if(BEEP_Tick>100)
//	{
//		BEEP_Tick=0;
//		BEEP_TURN();
//	}
//	userHandle();
	Systemp++;
	if(Systemp>100)
	{
		Systemp=0;
		SysTime++;
	}
	if(Stop_TimerChange==1)
	{
		Timer_Tick++;
		if(Timer_Tick>100)
		{
			
			Timer_Tick=0;
			Stop_Time.sec++;
			if(Stop_Time.sec>59)
			{
				Stop_Time.sec=0;
				Stop_Time.min++;
				if(Stop_Time.min>59)
				{
					Stop_Time.hou=0;
					Stop_Time.hou++;
				}
			}
		}
	}
	else if(Stop_TimerChange==2)
	{
		
	}
	else if(Stop_TimerChange==3)
	{
		Stop_Time.sec=Stop_Time.min=Stop_Time.hou=0;
	}
	Key_Tick();
	
}

/**
 *
 * @brief       时间设置任务函数
 * @details     
 *
 * @param  		无
 * @param  		无
 * @param  		无
 * @return 		无
 * @note        等待时间设置参数、键值改变、事件组状态才能执行一次任务
 * @warning     无
 *
 **/
void TimeSet_Task(void *parameter)
{
	EventBits_t TimeSet_Event;
	while(1)
	{
		TimeSet_Event=xEventGroupGetBits(Page1_EventHandle);
		if((xQueueReceive(KeyQueue, &MyQueue, portMAX_DELAY) == pdTRUE)&&(TimeSet_Event&Setting)&&(Time_Change!=0))
		{
			if(MyQueue.temp==1)
			{
				switch(Time_Change)
				{
					case 1:
						MyRTC_Time[0]++;
						if(MyRTC_Time[0]>2300)
						MyRTC_Time[0]=1970;
						break;
					case 2:
						MyRTC_Time[1]++;
						if(MyRTC_Time[1]>12)
						MyRTC_Time[1]=1;
						break;
					case 3:
						MyRTC_Time[2]++;
						if(MyRTC_Time[2]>31)
						MyRTC_Time[2]=1;
						break;
					case 4:
						MyRTC_Time[3]++;
						if(MyRTC_Time[3]>23)
						MyRTC_Time[3]=0;
						break;
					case 5:
						MyRTC_Time[4]++;
						if(MyRTC_Time[4]>59)
						MyRTC_Time[4]=0;
						break;
					case 6:
						MyRTC_Time[4]++;
						if(MyRTC_Time[4]>59)
						MyRTC_Time[4]=0;
						break;
				}
			}
			if(MyQueue.temp==2)
			{
				switch(Time_Change)
				{
					case 1:
						MyRTC_Time[0]--;
						if(MyRTC_Time[0]<1970)
						MyRTC_Time[0]=2025;
						break;
					case 2:
						MyRTC_Time[1]--;
						if(MyRTC_Time[1]<0)
						MyRTC_Time[1]=59;
						break;
					case 3:
						MyRTC_Time[2]--;
						if(MyRTC_Time[2]<0)
						MyRTC_Time[2]=31;
						break;
					case 4:
						MyRTC_Time[3]--;
						if(MyRTC_Time[3]<0)
						MyRTC_Time[3]=23;
						break;
					case 5:
						MyRTC_Time[4]--;
						if(MyRTC_Time[4]<0)
						MyRTC_Time[4]=59;
						break;
					case 6:
						MyRTC_Time[5]--;
						if(MyRTC_Time[5]<0)
						MyRTC_Time[5]=59;
						break;
				}
			}
			MyRTC_SetTime();
			if(xSemaphoreTake(LCD_Muxtex_SemaphoreHandle, portMAX_DELAY) == pdTRUE)
			{
				Show_TimeSet();
				xSemaphoreGive(LCD_Muxtex_SemaphoreHandle);
			}
		}
		else
			vTaskDelay(10);
	}
}

void DHT11Task(void *parameters)
{
	while(1)
	{
			if(DHT_Get_Temp_Humi_Data(DHT11_Buffer))
			{
//				LED3_TURN();
					if((DHT11_Buffer[0]>60)&&(DHT11_Buffer[2]>20))
					{
						BEEP_ON();
					}
					else
					{
						BEEP_OFF();
					}
			}
			vTaskDelay(1000); 
	}
}

//void ESP8266_Send(void *parameter)
//{
//	while(1)
//	{
//		if(xSemaphoreTake(USART_Muxtex_SemaphoreHandle,portMAX_DELAY)==pdTRUE)
//		{
//			gizwitsHandle((dataPoint_t *)&currentDataPoint);
//			xSemaphoreGive(USART_Muxtex_SemaphoreHandle);
//		}
//		else
//			vTaskDelay(1000);
//	}
//}


//void DMA_Send(void *parameter)
//{
//	while(1)
//	{
//		if(xSemaphoreTake(DMA_SemaphoreHandle,portMAX_DELAY)==pdTRUE)
//		{
//			
//			MyDMA1_Transfer();
//			while(!dma_tx_done);  // 或直接在任务中判断
//			dma_tx_done = 0;
//			xSemaphoreGive(DMA_SemaphoreHandle);
//			vTaskDelay(1500);
//		}
//	}
//}

void OLED_Task(void	*parameter)
{
	OLED_ShowString(1,1,"SysTime:");
	OLED_ShowString(2,1,"LCD:");
	OLED_ShowString(2,8,"KEY:");
	OLED_ShowString(3,1,"LXS:");
	OLED_ShowString(3,8,"TIM:");
	OLED_ShowString(4,1,"DHT:");
	OLED_ShowString(4,8,"OLE:");
	while(1)
	{
		if(xSemaphoreTake(OLED_SemaphoreHandle,portMAX_DELAY)==pdTRUE)
		{
			//记录系统
			OLED_ShowNum(1,9,SysTime,5);
			//
			OLED_ShowNum(2,5,uxTaskGetStackHighWaterMark(LCDInit_Handle),3);
			OLED_ShowNum(2,12,uxTaskGetStackHighWaterMark(Key_TaskHandle),3);
			OLED_ShowNum(3,5,uxTaskGetStackHighWaterMark(LXTask_Handle),3);
			OLED_ShowNum(3,12,uxTaskGetStackHighWaterMark(TimeSetTask_Handle),3);
			OLED_ShowNum(4,5,uxTaskGetStackHighWaterMark(DHT11Task_Handle),3);
			OLED_ShowNum(4,12,uxTaskGetStackHighWaterMark(OLEDTask_Handle),3);
			xSemaphoreGive(OLED_SemaphoreHandle);
		}
		else
			vTaskDelay(100);
	}
}

//初始化任务
void AppTaskCreate(void)
{
	
	BaseType_t xReturn=pdPASS;
	taskENTER_CRITICAL(); 									//进入临界区
	ModelSwift_SemaphoreHandle=xSemaphoreCreateBinary();	//创建模式改变信号量
	USARTSwift_SemaphoreHandle=xSemaphoreCreateBinary();
	LCD_Muxtex_SemaphoreHandle=xSemaphoreCreateMutex();		//创建互斥量保护刷屏函数
	USART_Muxtex_SemaphoreHandle=xSemaphoreCreateMutex();	//创建互斥量保护串口
	OLED_SemaphoreHandle=xSemaphoreCreateMutex();			//创建互斥量保护OLED
	LXSwift_SemaphoreHandle=xSemaphoreCreateBinary();		//创建调光信号量
	DMA_SemaphoreHandle=xSemaphoreCreateMutex();
	Page1_EventHandle = xEventGroupCreate();				//创建翻页事件组
	KeyQueue=xQueueCreate(2,2);								//调光值的传输队列
	TimeQueue=xQueueCreate(3,4);							//秒表值的传输队列
	
	KeyScan_Timer = xTimerCreate("KeyScan_Timer",10,pdTRUE,(void*)1,(void *)KeyScan_Task);		//创键软件定时器检测按键
	//创建主程序任务
	xTaskCreate((TaskFunction_t )Task_LCDInit,"Task_LCDInit",512,NULL,2,&LCDInit_Handle );		//刷屏任务
	xTaskCreate((TaskFunction_t )Key_Task,"Key_Task",512,NULL,4,&Key_TaskHandle );				//按键扫描任务
	xTaskCreate((TaskFunction_t )Motor_Task,"Motor_Task",512,NULL,3,&MotorTask_Handle );		//电机任务
	xTaskCreate((TaskFunction_t )LX_Task,"LX_Task",128,NULL,3,&LXTask_Handle );					//调光任务
	xTaskCreate((TaskFunction_t )TimeSet_Task,"TimeSet_Task",256,NULL,3,&TimeSetTask_Handle );	//时间设置任务
	xTaskCreate((TaskFunction_t )DHT11Task,"DHT11Task",256,NULL,4,&DHT11Task_Handle );			//温湿度获取任务
//	xTaskCreate((TaskFunction_t )ESP8266_Send,"ESP8266_Send",256,NULL,4,&ESP8266Task_Handle );	//温湿度获取任务
//	xTaskCreate((TaskFunction_t )DMA_Send,"DMA_Send",256,NULL,2,&DMATask_Handle );				//DMA发送任务
	xTaskCreate((TaskFunction_t )OLED_Task,"OLED_Task",256,NULL,2,&OLEDTask_Handle );			//OLED任务
	//删除AppTaskCreate任务
	vTaskDelete(AppTaskCreate_Handle); 
	
	//退出临界区
	taskEXIT_CRITICAL();            	
}

//启动FreeRTOS
void Activate_FreeRTOS(void)
{
	BaseType_t xReturn = pdPASS;//定义默认返回
	xReturn = xTaskCreate((TaskFunction_t )AppTaskCreate,"AppTaskCreate",512,NULL,1,&AppTaskCreate_Handle );			
	if(pdPASS==xReturn)
	{
		LED1_ON();
		vTaskStartScheduler();   /* 启动任务，开启调度 */
	}
}
