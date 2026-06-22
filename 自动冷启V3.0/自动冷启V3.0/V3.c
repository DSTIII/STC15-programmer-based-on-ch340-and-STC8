/****************************************************************** 
          适用于STC8G1K08A，晶振频率24MHz，接收波特率2400
          引脚定义见config.h      
          HU-2023/06/10                       
*******************************************************************/

#include "config.h" 

u16 Rx_flag  , dat;//Rx_flag(Rx_flag)接收完成标志,dat数据变量
u16 d;          //for循环延时变量

void Delay(u16 t)		//@24MHz 1ms
{
  unsigned char i,j;
  while(t--)
  {      
    _nop_();
    i = 32;
    j = 40;
    do
    {
      while (--j);
    } while (--i);
  }
}

void key() //手动冷启
{ 
 if(K1==0)                  
  {
    Delay(10);
    if(K1==0)          
    {
      P3M0=0x00;P3M1=0x00; //关闭p32强上拉，确保稳定关断电源
      VCC=1;GND=0;	//断开
      Delay(800);
      P3M0=0x04;P3M1=0x00; //开启p32强上拉，确保mos稳定导通
      VCC=0;GND=1;	//接通
      Delay(200);
    }
  }
}

void blink()  //电源和TXD交替闪烁
{
  int i; 
  for(i=0;i<5;i++)    //闪烁次数
  {
    P3M0=0x00;P3M1=0x00; //关闭p32强上拉，确保稳定关断电源
    VCC=1;GND=0;txd=0;	//断开
    Delay(80); 
    P3M0=0x04;P3M1=0x00; //开启p32强上拉，确保mos稳定导通
    VCC=0;GND=1;txd=1;	//接通
    Delay(80);
  }
}

void ineffective()  //失能自动冷启  
{  //ineffective; adj. 无效的;不起作用的
 
   blink();  //闪烁提示失能
   while(1)
   {
        ES=0;  //关串口中断
        EA=0;  //关总中断
        VCC=0;GND=1;  //失能后正负极常通
        P3M0=0x04;P3M1=0x01;  //P30设置高阻，避免影响串口通讯      
        if(K1==0)  //失能后依然可以手动冷启
        {
           Delay(10);
           if(K1==0)          
           {
                 P3M0=0x00;P3M1=0x01; //关闭p32强上拉，确保稳定关断电源
                 VCC=1;GND=0;	//断开
                 Delay(800);
                 P3M0=0x04;P3M1=0x01; //开启p32强上拉，确保mos稳定导通
                 VCC=0;GND=1;	//接通
                 Delay(200);                 
                 if(K1==0)    //长按识别
                 { 
                   for(d=0;d<1800;d++) //for延时2秒  
                   {
                     Delay(1);  
                     if(K1==1) //延时中一但松开按键，便在50毫秒后跳出for循环         
                     {  
                       d=1800; 
                       Delay(50);
                     }
                   }
                   if(K1==0)       //按键按下
                   {  
                     goto loop1;   //跳出死循环-Rx_flag 
                   }
                 }
           } 
         }  
    } 
    loop1:   //跳到这里-Rx_flag
    ES=1;    //开串口中断
    EA=1;    //开总中断
    P3M0=0x04;P3M1=0x00;  //关闭P30高阻，设置为准双向口
    blink(); //闪烁提示使能  
}

void Uart_init()  //串口初始化
{
  P_SW1|=0x00;  //串口1引脚切换，0x00为默认p30,p31
  SCON=0x50;    //8位数据模式       
  AUXR&=0xFE;   //串口1选择定时器1作为波特率发生器
  TMOD|=0x00;   //串口1工作模式为0 ,（16位自动重载）
  TL1=(65536-XTAL/BTL/4);  //定时器1赋值
  TH1=(65536-XTAL/BTL/4)>>8; 
  TR1=1;        //启动定时器1
  AUXR|=0x40;   //定时器1，1T模式
  ES=1;         //开串口中断
  EA=1;         //开总中断
}
void main()
{ 
    u8 Rx_cnt;Rx_cnt=0;Rx_flag=0; //Rx_cnt,0x7f计数变量、Rx_flag,接收完成标志位
    P3M0=0x04; //除P32(0000 0100)全部为准双向口模式，P32须强上拉驱动N-MOS
    P3M1=0x00; //解释在explain.c里
    P5M0=0x00; //设置 P5.0~P5.7 为双向口模式
    P5M1=0x00; 
    VCC=0;GND=1;//电源初始化 
    
    Uart_init(); //串口初始化
    while(1)
    {
       if(K1==0)
       {
         Delay(10);
         if(K1==0)
         {
               P3M0=0x00;P3M1=0x00; //关闭p32强上拉，确保稳定关断电源
               VCC=1;GND=0;	//断开
               Delay(800);
               P3M0=0x04;P3M1=0x00; //开启p32强上拉，确保mos稳定导通
               VCC=0;GND=1;//接通
               Delay(200);
               if(K1==0)    //长按识别
               { 
                     for(d=0;d<1800;d++) //for延时2秒  
                     {
                       Delay(1);  
                       if(K1==1) //延时中一但松开按键，便在50毫秒后跳出for循环         
                       {  
                         d=1800; 
                         Delay(50);
                       }
                     }
                     if(K1==0)  //按键按下
                     {
                       ineffective(); //失能自动冷启
                     }
               }
         }
       }
       if(RTS==0)
       {
            while(Rx_cnt<16)
            {
                 if(Rx_flag==1)  //Rx_flag=接收完成标志位
                 {
                      if(dat==0x7f) //必须是连续16个0x7f
                      {
                        Rx_cnt++; 
                      }
                      if(dat!=0x7f) //一旦有一个不是0x7f的任意值
                      {
                        Rx_cnt=0;        //清零0x7f计数
                      }
                      Rx_flag=0;  //清零接收完成标志位
                 }
                 key(); //当Rx_cnt<16，RTS==0时，程序会卡在这里，但是也可以手动冷启
            }
            if(Rx_cnt>=16) //计够16个0x7f
            {
                 P3M0=0x00;P3M1=0x00; //关闭p32强上拉，确保稳定关断电源
                 VCC=1;GND=0; //冷启动
                 Delay(800);
                 P3M0=0x04;P3M1=0x00; //开启p32强上拉，确保mos稳定导通
                 VCC=0;GND=1;
                 Delay(200); 
                 Rx_flag = Rx_cnt = 0;     //清零计数和接收完成标志位
                 for(d=0;d<2000;d++) //for延时两秒  
                 {
                      Delay(1);  
                      key();  //延时内依然可以手动冷启
                      if(RTS==1) //检测到下载完成，跳出循环         
                      {
                       d=2000;
                       Rx_flag = Rx_cnt = 0;
                      }
                 } 
            }
       }else          //以上所有条件都不满足时
       { 
         P3M0=0x04;P3M1=0x00; //开启p32强上拉，确保mos稳定导通
         VCC=0;GND=1;         //接通电源
       }  
    }
}

void UART1_isr()
{
    dat = SBUF;  //数据赋给dat变量
    Rx_flag = 1;       //接收完成标志置1
}