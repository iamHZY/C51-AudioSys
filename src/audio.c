#include <c8051f360.h>
#include <stdio.h>
#include <absacc.h>
#include "audio.h"

#define RAM_PAGE XBYTE[0XC000]				//RAM分页控制端口
#define RAM_AD	 XBYTE[0X4000]				//每页RAM的首地址，每页2KB

extern START_PAGE;
extern START_ADDR;

void DAC_INIT(void)//D/A转换器初始化
{
	IDA0CN=0XF2;
}
//********************************************
void ADC_INIT(void)//A/D转换器初始化
{
	REF0CN=0x08;			//VDD为基准
	AMX0P=0X08;				//正端接P20
	AMX0N=0X1F;				//负端接GND
	ADC0CF=0X5C;			//左对齐，转换时钟2MHZ
	ADC0CN=0X80;			//写ADOBUSY启动AD
}


void ADC0INT(void) interrupt 10	//adc转换完成，每次10位数据，存放在连续两个ram中	  
{
	AD0INT=0;

	RAM_PAGE=(unsigned char)page;	//切换到页
	*addr=ADC0H;					//保存高8位
	next_addr();					//计算下一个可用RAM的地址
	*addr=ADC0L;					//保存低2位
	next_addr();
	if(page==0 && addr==0x4000){
	ET1=0;					    	//关闭定时器1中断（停止录音触发）
	record=1;						//录音结束
	LCD_HZ(0x88,CHINESE4);	
	} 
//	IDA0H=ADC0H;					

}

void  TT1_INT0(void) interrupt 3//录/放flag ad or da
{
	TL1=0X06;
	TH1=0XFF;					//8kHz频率
 	switch(flag)
	{
	case 1:AD0BUSY=1;break;		//启动AD
	case 2:play();
	case 3:play_reverse();
	}	
}

void next_addr(void)//计算下一个可用RAM的地址
{
	addr++;
	if(addr==0x4000+2048) {
		addr=0x4000;
		page++;
		if(page==256) 
			page=0;
		}
}

void prev_addr(void)  // 计算上一个RAM地址
{
    addr--;
    if(addr < 0x4000) {
        addr = 0x4000 + 2048 - 1;  // 0x4000 + 2047 = 0x47FF
        page--;
        if(page < 0) {
            page = 255;  // 回到最大页
        }
    }
}

void play(void)//放音，将16位数据（10为有效数据）从RAM读出，送入DAC，指向下一个地址
{
	RAM_PAGE=(unsigned char)page;
	IDA0H=*addr;
	next_addr();
	IDA0L=*addr;
	next_addr();				
	if(page==0 && addr==0x4000) {//放音结束
	ET1=0;
	flag=1;
	LCD_HZ(0x88,CHINESE6);	
	}
}

void play_reverse(void) {
    // 读取数据（注意顺序：先低字节后高字节）
    RAM_PAGE = (unsigned char)page;
    IDA0L = *addr;      // 先读低字节
    prev_addr();
    IDA0H = *addr;      // 再读高字节
    prev_addr();
    
    // 结束检测：是否回到录音起点
    if(page == START_PAGE && addr == START_ADDR) {
        ET1 = 0;        // 关闭定时器中断
        flag = 1;       // 恢复标志位
        LCD_HZ(0x88, CHINESE6);  // 显示"放音完成"
    }
}