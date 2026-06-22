#include "isr.h"

void UART1_I() interrupt 4	//´®¿Ú1ÖÐ¶Ï
{
  if(TI==1)  
  {
    TI=0; 
  }
  if(RI==1)  
  {
    UART1_isr();
    RI=0; 
  }
}