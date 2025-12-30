#ifndef LCD_H
#define LCD_H

#include <c8051f360.h>

// 引脚定义
sbit LCD_RST=P3^0;

// 宏定义
#define WDATADDR XBYTE[0XC009]				//LCD写数据地址
#define RDATADDR XBYTE[0XC00B]				//LCD读数据地址
#define WCOMADDR XBYTE[0XC008]				//LCD写命令地址
#define RCOMADDR XBYTE[0XC00A]				//LCD读命令地址

// 函数声明
void LCD_REST(void);						//LCD复位
void LCD_WC(unsigned char command);			//LCD写命令
void LCD_INIT(void);						//LCD初始化
void LCD_WD(unsigned char d);				//LCD写数据
void LCD_HZ(unsigned char x, unsigned char temp[]);	//显示一行字符
void LCD_BYTE(unsigned char x, unsigned char temp);	//显示一个字节
void LCD_CLR(void);							//LCD清屏

#endif // LCD_H
