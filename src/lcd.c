#include <c8051f360.h>
#include <stdio.h>
#include <absacc.h>
#include "lcd.h"

#define WDATADDR XBYTE[0XC009]				//LCD写数据地址
#define RDATADDR XBYTE[0XC00B]				//LCD读数据地址
#define WCOMADDR XBYTE[0XC008]				//LCD写命令地址
#define RCOMADDR XBYTE[0XC00A]				//LCD读命令地址


void LCD_REST(void)
{
	int i;
	LCD_RST=0;
	for(i=0;i<255;i++);
	LCD_RST=1;
}
//********************************************************
void LCD_WC(unsigned char command)				//LCD写命令
{
	while(RCOMADDR&0X80);
	WCOMADDR=command;
}
//********************************************************
void LCD_INIT(void)							   //LCD初始化
{
	LCD_WC(0X30);								//设为基本命令集
	LCD_WC(0X01); 	
	LCD_WC(0X02);								//将DDRAM填满20H，并设定DDRAM地址计数器为0
	LCD_WC(0X0C);								//开整体显示
}
//***********************************************************

void LCD_WD(unsigned char d)					//LCD写数据
{
	while(RCOMADDR&0X80);
	WDATADDR=d;
}
//**********************************************************
void LCD_HZ(unsigned char x,unsigned char temp[])				//显示一行字符
{
   int i=0;
   LCD_WC(x);												   //x代表位置，=0x80对应左上角
   while(temp[i]!=0)
	 {
		LCD_WD(temp[i]);
		i++;
	}
}
//********************************************************
void LCD_BYTE(unsigned char x,unsigned char temp)				//显示一行字符
{
   LCD_WC(x);												   //x代表位置，=0x80对应左上角
   LCD_WD(temp);
}


//*********************************************************
void LCD_CLR(void) 								//LCD清屏
{
 	  LCD_WC(0X01);
}
