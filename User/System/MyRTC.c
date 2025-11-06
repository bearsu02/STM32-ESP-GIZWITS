#include "stm32f4xx.h"
#include "myrtc.h"
/* 全局时间数组: 年、月、日、时、分、秒 */
int MyRTC_Time[6] = {2025, 9, 23, 10, 0, 0};

/* 每个月的天数（平年 / 闰年） */
const int month_day[2][12] = {
    {31,28,31,30,31,30,31,31,30,31,30,31},
    {31,29,31,30,31,30,31,31,30,31,30,31}
};

/* 判断闰年 */
int is_leap_year(int year)
{
    return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
}

/* 将年月日时分秒转换为秒数（从 1970-01-01 00:00:00 开始计） */
uint32_t DateToEpoch(int year, int mon, int day, int hour, int min, int sec)
{
    uint32_t days = 0;

    /* 计算从1970到去年底的总天数 */
    for (int y = 1970; y < year; y++)
    {
        days += is_leap_year(y) ? 366 : 365;
    }

    /* 计算本年已过去的月份天数 */
    for (int m = 1; m < mon; m++)
    {
        days += month_day[is_leap_year(year)][m-1];
    }

    /* 加上本月已过去的天数 */
    days += (day - 1);

    /* 转换成秒 */
    uint32_t seconds = days * 86400 + hour * 3600 + min * 60 + sec;

    return seconds;
}

/* 将秒数转换为年月日时分秒 */
void EpochToDate(uint32_t seconds, int *year, int *mon, int *day, int *hour, int *min, int *sec)
{
    uint32_t days = seconds / 86400;
    uint32_t rem  = seconds % 86400;

    *hour = rem / 3600;
    rem   = rem % 3600;
    *min  = rem / 60;
    *sec  = rem % 60;

    /* 计算年份 */
    int y = 1970;
    while (1)
    {
        int yd = is_leap_year(y) ? 366 : 365;
        if (days >= yd)
        {
            days -= yd;
            y++;
        }
        else break;
    }
    *year = y;

    /* 计算月份 */
    int m = 1;
    while (1)
    {
        int md = month_day[is_leap_year(y)][m-1];
        if (days >= md)
        {
            days -= md;
            m++;
        }
        else break;
    }
    *mon = m;

    /* 剩余天数就是日期 */
    *day = days + 1;
}

void MyRTC_Init(void)
{
    RTC_InitTypeDef RTC_InitStruct;

    /* 开启PWR时钟 */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);

    /* 允许访问后备寄存器 */
    PWR_BackupAccessCmd(ENABLE);

    /* 检查备份寄存器，判断是否是第一次配置RTC */
    if (RTC_ReadBackupRegister(RTC_BKP_DR1) != 0xA5A5)
    {
        /* 1. 开启LSE */
        RCC_LSEConfig(RCC_LSE_ON);
        while (RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET);

        /* 2. 选择LSE作为RTC时钟 */
        RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);

        /* 3. 使能RTC时钟 */
        RCC_RTCCLKCmd(ENABLE);

        /* 4. 等待RTC同步 */
        RTC_WaitForSynchro();

        /* 5. 配置RTC */
        RTC_InitStruct.RTC_HourFormat = RTC_HourFormat_24;
        RTC_InitStruct.RTC_AsynchPrediv = 0x7F;   // 127
        RTC_InitStruct.RTC_SynchPrediv  = 0xFF;   // 255  --> 32768Hz / (127+1) / (255+1) = 1Hz
        RTC_Init(&RTC_InitStruct);

        /* 6. 设置时间 */
        MyRTC_SetTime();

        /* 7. 写入标志，避免重复初始化 */
        RTC_WriteBackupRegister(RTC_BKP_DR1, 0xA5A5);
    }
    else
    {
        /* 已经初始化过，只需要同步即可 */
        RCC_RTCCLKCmd(ENABLE);
        RTC_WaitForSynchro();
    }
}

void MyRTC_SetTime(void)
{
    RTC_TimeTypeDef RTC_TimeStruct;
    RTC_DateTypeDef RTC_DateStruct;

    /* 转换为秒计数 */
    uint32_t epoch = DateToEpoch(MyRTC_Time[0], MyRTC_Time[1], MyRTC_Time[2],
                                 MyRTC_Time[3], MyRTC_Time[4], MyRTC_Time[5]);

    /* 东八区修正 */
    epoch -= 8 * 3600;

    /* 再转回年月日，写入 RTC */
    int y, m, d, hh, mm, ss;
    EpochToDate(epoch, &y, &m, &d, &hh, &mm, &ss);

    RTC_TimeStruct.RTC_Hours   = hh;
    RTC_TimeStruct.RTC_Minutes = mm;
    RTC_TimeStruct.RTC_Seconds = ss;
    RTC_SetTime(RTC_Format_BIN, &RTC_TimeStruct);

    RTC_DateStruct.RTC_Year    = y - 2000;  // RTC只能存 2000-2099
    RTC_DateStruct.RTC_Month   = m;
    RTC_DateStruct.RTC_Date    = d;
    RTC_DateStruct.RTC_WeekDay = 1;         // 可以写个函数计算星期
    RTC_SetDate(RTC_Format_BIN, &RTC_DateStruct);
}

void MyRTC_ReadTime(void)
{
    RTC_TimeTypeDef RTC_TimeStruct;
    RTC_DateTypeDef RTC_DateStruct;

    RTC_GetTime(RTC_Format_BIN, &RTC_TimeStruct);
    RTC_GetDate(RTC_Format_BIN, &RTC_DateStruct);

    /* 转换为秒计数 */
    uint32_t epoch = DateToEpoch(RTC_DateStruct.RTC_Year + 2000,
                                 RTC_DateStruct.RTC_Month,
                                 RTC_DateStruct.RTC_Date,
                                 RTC_TimeStruct.RTC_Hours,
                                 RTC_TimeStruct.RTC_Minutes,
                                 RTC_TimeStruct.RTC_Seconds);

    /* 东八区修正 */
    epoch += 8 * 3600;

    /* 再转回数组 */
    EpochToDate(epoch, &MyRTC_Time[0], &MyRTC_Time[1], &MyRTC_Time[2],
                           &MyRTC_Time[3], &MyRTC_Time[4], &MyRTC_Time[5]);
}
