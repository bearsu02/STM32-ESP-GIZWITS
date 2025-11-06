#ifndef __MYRTC_H
#define __MYRTC_H

extern int MyRTC_Time[6];

/* 函数声明 */
void MyRTC_Init(void);
void MyRTC_SetTime(void);
void MyRTC_ReadTime(void);

#endif
