#ifndef INITIALZER_H
#define INITIALZER_H

#include <c8051f360.h>

// 函数声明
void IO_INIT(void);							//端口初始化
void XRAM_INIT(void);						//总线初始化
void OSC_INIT(void);						//振荡器初始化
void SMB_INIT(void);						//SMBus初始化
void UART_INIT(void);						//UART初始化
void INT0_INIT(void);						//外部中断0初始化
void TIMER_INIT(void);						//定时器初始化
void PCA_INIT(void);						//PCA初始化
void INT_INIT(void);						//中断初始化
void Init_device(void);						//设备初始化（总初始化函数）

#endif // INITIALZER_H
