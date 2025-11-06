#include "delay.h"
#include "lcd.h"
#include "lcd_init.h"
#include "myrtc.h"
#include "dht11.h"
#include "menu.h"
#include "bsp_key.h"
void Show_FirstPage(void)
{
	LCD_Fill(0,0,240,240,WHITE);
	LCD_ShowChinese(24,0,"模式切换",BLACK,WHITE,24,1);
	LCD_ShowChinese(24,24,"设置",BLACK,WHITE,24,1);
	LCD_ShowChinese(24,48,"秒表",BLACK,WHITE,24,1);
	LCD_ShowChinese(24,72,"温湿度传感器",BLACK,WHITE,24,1);
	LCD_ShowChinese(24,96,"电动机",BLACK,WHITE,24,1);
	LCD_ShowChinese(24,120,"蜂鸣器",BLACK,WHITE,24,1);
	LCD_ShowChinese(24,144,"联网设置",BLACK,WHITE,24,1);
}
static u8 last_pos = 0;  // 记录上一次光标位置 
extern 
void Show_Flag(u8 temp,u8 x,u8 y)
{
	// 先清除旧光标
    if(last_pos != 0) 
    {
        LCD_Fill(0, (last_pos-1)*24, 20, last_pos*24, WHITE);  
    }
    // 绘制新光标 (一个圆圈即可，不要循环画多个)
    Draw_Circle(x, y, 6, RED);  

    last_pos = temp;  // 更新记录
}
u8 Key_Number=0;
void Show_Mode(void)
{
	LCD_ShowChinese(24,0,"制热模式",BLACK,WHITE,24,1);//制热
	LCD_ShowChinese(24,24,"制冷模式",BLACK,WHITE,24,1);//制冷
	LCD_ShowChinese(24,48,"抽湿模式",BLACK,WHITE,24,1);//抽湿
	LCD_ShowChinese(24,72,"自动模式",BLACK,WHITE,24,1);//自动
}

void Show_Setting(void)
{
	LCD_ShowChinese(24,0,"时间设置",BLACK,WHITE,24,1);//时钟设置
	LCD_ShowChinese(24,24,"亮度调节",BLACK,WHITE,24,1);//亮度调节
}
void Show_SwiftLumiance(u8 LXtemp)
{
	LCD_ShowString(24,0,"LX:",BLACK,WHITE,24,0);
	LCD_ShowIntNum(96,0,LXtemp,2,BLACK,WHITE,24);
}
void Show_StopTimer(void)
{
	LCD_ShowChinese(0,216,"开始",BLACK,WHITE,24,1);//秒表
	LCD_ShowChinese(96,216,"暂停",BLACK,WHITE,24,1);//秒表
	LCD_ShowChinese(192,216,"结束",BLACK,WHITE,24,1);//秒表
}
void Show_Motor(void)
{
	LCD_ShowChinese(24,0,"启动",BLACK,WHITE,24,1);//电动机控制
	LCD_ShowChinese(24,24,"停止",BLACK,WHITE,24,1);//电动机控制
}
void Show_Beep()
{
	LCD_ShowChinese(24,0,"开启",BLACK,WHITE,24,1);//蜂鸣器控制
	LCD_ShowChinese(24,24,"关闭",BLACK,WHITE,24,1);//蜂鸣器控制
}
void Show_Esp8266()
{
	LCD_ShowChinese(24,0,"联网",BLACK,WHITE,24,1);//ESP8266控制
	LCD_ShowChinese(24,24,"同步",BLACK,WHITE,24,1);//ESP8266控制
}
void Show_Time(void)
{
		MyRTC_ReadTime();
		LCD_ShowIntNum(0,190,MyRTC_Time[0],4,BLUE,WHITE,24);
		LCD_ShowIntNum(100,190,MyRTC_Time[1],2,BLUE,WHITE,24);
		LCD_ShowIntNum(196,190,MyRTC_Time[2],2,BLUE,WHITE,24);
		LCD_ShowIntNum(0,215,MyRTC_Time[3],2,BLUE,WHITE,24);
		LCD_ShowIntNum(100,215,MyRTC_Time[4],2,BLUE,WHITE,24);
		LCD_ShowIntNum(196,215,MyRTC_Time[5],2,BLUE,WHITE,24);
		
}
extern u8 DHT11_Buffer[5];
void Show_TimeSet(void)
{
		LCD_ShowIntNum(24,0,MyRTC_Time[0],4,BLUE,WHITE,24);
		LCD_ShowIntNum(24,24,MyRTC_Time[1],2,BLUE,WHITE,24);
		LCD_ShowIntNum(24,48,MyRTC_Time[2],2,BLUE,WHITE,24);
		LCD_ShowIntNum(24,72,MyRTC_Time[3],2,BLUE,WHITE,24);
		LCD_ShowIntNum(24,96,MyRTC_Time[4],2,BLUE,WHITE,24);
		LCD_ShowIntNum(24,120,MyRTC_Time[5],2,BLUE,WHITE,24);
}
void Show_DHT11(void)
{
		LCD_ShowChinese(24,0,"温度",BLACK,GREEN,24,0);
		LCD_ShowIntNum(74,0,DHT11_Buffer[2],2,BLACK,WHITE,24);
		LCD_ShowChinese(24,26,"湿度",BLACK,GREEN,24,0);
		LCD_ShowIntNum(74,26,DHT11_Buffer[0],2,BLACK,WHITE,24);
}
