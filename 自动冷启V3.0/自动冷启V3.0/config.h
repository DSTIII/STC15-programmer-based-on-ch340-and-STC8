#ifndef		__CONFIG_H
#define		__CONFIG_H

#include "STC8G.h"       
#include "intrins.h"   //汇编头文件，因为使用了_nop_ ();

typedef unsigned int u16;	//数据类型定义
typedef unsigned char u8;

sbit VCC = P5^4;	//控制电源正
sbit GND = P3^2;	//控制电源负
sbit txd = P3^0;	//TXD_LED控制端
sbit K1  = P5^5;	//手动冷启按键
sbit RTS = P3^3;	//判断是否下载完成
sbit p31 = P3^1;	//空脚

//#define XTAL		 5529600L	//5.5296MHZ
//#define XTAL		11059200L	//11.0592MHZ
//#define XTAL		12000000L	//12MHZ
//#define XTAL		22118400L	//22.1184MHZ
#define XTAL		24000000L	  //24MHZ

#define BTL         2400         //STC-ISP软件默认最低波特率
//#define BTL		4800       //接收波特率4800
//#define BTL		9600      
//#define BTL		115200

#endif

