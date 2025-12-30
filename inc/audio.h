#ifndef AUDIO_H
#define AUDIO_H

#include <c8051f360.h>
#include "lcd.h"

// 宏定义
#define RAM_PAGE XBYTE[0XC000]				//RAM分页控制端口
#define RAM_AD	 XBYTE[0X4000]				//每页RAM的首地址，每页2KB

// 函数声明
void DAC_INIT(void);						//D/A转换器初始化
void ADC_INIT(void);						//A/D转换器初始化
void ADC0INT(void);							//ADC中断服务函数
void TT1_INT0(void);						//定时器1中断服务函数
void next_addr(void);						//计算下一个可用RAM的地址
void prev_addr(void);						//计算上一个RAM地址
void play(void);							//放音函数
void play_reverse(void);                    //反向放音函数
// 外部变量声明（在main.c中定义）
extern unsigned int page;					//下一可存储RAM的页号
extern unsigned char xdata *addr;			//下一可存储RAM地址
extern unsigned char flag;					//标志位
extern unsigned char record;				//录音标志

// 外部常量数组声明（在main.c中定义）
extern unsigned char code CHINESE1[];
extern unsigned char code CHINESE2[];
extern unsigned char code CHINESE3[];
extern unsigned char code CHINESE4[];
extern unsigned char code CHINESE5[];
extern unsigned char code CHINESE6[];

#endif // AUDIO_H
