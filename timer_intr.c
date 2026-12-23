#include"header.h"
volatile unsigned int temp_flag = 0;
volatile unsigned int c = 0;

void init_timer1_intr(void)
{
        T1TCR=0x02;//reset timer1
        T1PC=T1TC=0;
        T1PR=14999;//pclk 15mhz
        T1MR0=1000;//1sec//1000
        T1MCR=3;         //intr and reset on mr0
        T1IR=1; //clear pending interrupt
        T1TCR=0x01; //enable timer1
}


void timer1_handler(void) __irq
{
    c++;


    if(c >= 5)
    {
        temp_flag = 1;
        c = 0;
    }

    T1IR = 1;
    VICVectAddr = 0;
}
void config_vic(void)
{
    VICIntSelect=0;
       VICVectCntl5=5|(1<<5);
       VICVectAddr5=(unsigned int)timer1_handler;
       VICIntEnable=1<<5;
}
