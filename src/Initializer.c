#include <c8051f360.h>
#include <stdio.h>
#include <absacc.h>
#include "Initialzer.h"
#include "audio.h"

void IO_INIT(void)//端口初始化
{
	SFRPAGE=0X0F;
	P0MDIN=0Xe7;
	P0MDOUT=0X83;
	P0SKIP=0XF9;

	P1MDIN=0XFF;
	P1MDOUT=0XFF;
	P1SKIP=0XFF;

	P2MDIN=0XFE;			 			//P2.0为AD模拟输入
	P2MDOUT=0XFE;
	P2SKIP=0XFF;

	P3MDIN=0XFF;
	P3MDOUT=0XFF;
	P3SKIP=0XFD;   

	P4MDOUT=0XFF;
	
	XBR0=0X09;
	XBR1=0XC0;
	SFRPAGE=0X0;
}

void XRAM_INIT(void)//总线初始化
{
	SFRPAGE=0X0F;
	EMI0CF=0X07;
	EMI0TC=0X51;   				//扩展RAM时序相关
	SFRPAGE=0;
}

void OSC_INIT (void)
{
	SFRPAGE=0X0F;
	OSCICL=OSCICL+4;
	OSCICN=0XC3;							//最快速度
	CLKSEL=0X30;
	SFRPAGE=0;

}

//********************************************
void SMB_INIT(void)
{
	SMB0CF=0XC1;

}
//********************************************
void UART_INIT(void)
{
	  	SCON0=0X0;
}

//********************************************
void INT0_INIT(void)
{
	IT01CF=0X05;				//P0.5为INT0
	IT0=1;						//下降沿触发
}
//********************************************
void TIMER_INIT(void)
{
	TMOD=0x11;					//T0、T1方式1
	CKCON=0; 					//系统时钟12分频

	TL0=0X78;
	TH0=0XEC;					//10MS

	TL1=0X06;
	TH1=0XFF;					//8kHz频率

	TMR2CN=0X04;				//16位自动重装
	TMR2RLL=0XF0;				//10MS
	TMR2RLH=0XD8;

	TMR3CN=0X0C;				//双8位自动重装入，系统时钟1/12
	TMR3RLL=0XE0;				//定时100us
	TMR3RLH=0XFF;

	TR0=1;
	TR1=1;
}
//***********************************************
void PCA_INIT(void)
{
	PCA0CN=0X40;				//允许PCA计数器、定时器
	PCA0MD=0;					//禁止看门狗定时器
}
//***********************************************
void INT_INIT(void)
{
	EX0=1;						//INIT0，键盘
	PX0=0;						//INT0为低优先级
	ET0=0;						//T0
	ET1=0;						//T1	DA转换
	ET2=0;						//T2
	EIE1=0X8;					//0X08,允许ADC中断
	ES0=0;						//uart
	EA=1;

}
//**************************************************

void Init_device(void) 
{
	OSC_INIT();
	IO_INIT();
	XRAM_INIT();
	SMB_INIT();
	UART_INIT();
	DAC_INIT();
	ADC_INIT();
	INT0_INIT();
	TIMER_INIT();
	PCA_INIT();
	INT_INIT();
}
