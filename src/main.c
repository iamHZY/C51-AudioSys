#include <c8051f360.h>
#include <stdio.h>
#include <absacc.h>
#include "Initialzer.h"
#include "lcd.h"
#include "audio.h"

#define KEYCS 	 XBYTE[0XC00C]				//键盘片选地址

unsigned char code CHINESE1[]={"语音存储示范程序"};
//unsigned char code CHINESE2[]={"设计：傅越千"};
unsigned char code CHINESE3[]={"正在录音"};
unsigned char code CHINESE4[]={"录音完成"};
unsigned char code CHINESE5[]={"正在放音"};
unsigned char code CHINESE6[]={"放音完成"};

unsigned char code CHINESE7[] = {"倒放中"};


unsigned int page; 							//下一可存储RAM的页号
unsigned char xdata *addr;			 		//下一可存储RAM地址
unsigned char flag,record;

unsigned int START_PAGE;    // 录音开始的页号
unsigned char xdata *START_ADDR;  // 录音开始的地址

void KEY_INIT0(void) ;
unsigned char key_num=0xff;					//存键号



void main()
{
   	int i,ii=0,jj;
	page=0;
	addr=0x4000;
	flag=0;
	record=0;

	Init_device();
	LCD_REST();
	LCD_INIT();

	LCD_HZ(0x80,CHINESE1);
	//LCD_HZ(0x90,CHINESE2);
//	LCD_HZ(0x88,CHINESE3);
//	LCD_HZ(0x98,CHINESE4);
	
	ET1=0;


while(1)
{	
	if((key_num&0xf0)==0) 
	{
		switch(key_num&0x0f)
		{
			case 0 :page=0;addr=0x4000;
					flag=1;ET1=1;
					
					START_PAGE = page;
    				START_ADDR = addr;

					LCD_HZ(0x88,CHINESE3);
			
			break;



			case 1 :page=0;addr=0x4000;
					flag=2;ET1=1;
					
					
					LCD_HZ(0x88,CHINESE5);
			
			break;



			case 2 :flag = 3; ET1 = 1;


					LCD_HZ(0x88,CHINESE7); 
			
			break;


		}

	}
	key_num=0xff;
}


}

void KEY_INIT0(void) interrupt 0
{
	key_num=KEYCS&0x0f;
} 