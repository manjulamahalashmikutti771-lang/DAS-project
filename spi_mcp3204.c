#include<lpc21xx.h>
#include"header.h"


unsigned short int mcp3204_adc_read(unsigned int
ch_num)
{
     unsigned int b=0,c=0;
     unsigned short int result=0;
     ch_num<<=6;
     IOCLR0=(1<<7);
     spi0(0x06);//start bit
     b=spi0(ch_num);//m->s:d1 &d0
     c=spi0(0x00);//invalid/dummy data
     IOSET0=(1<<7);//slave deselect
     b &= (0x0f);//masking higher nibble
     result=(b<<8)|c;//merging result
     return result;
}
