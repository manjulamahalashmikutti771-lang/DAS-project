#include <lpc21xx.h>
#include "header.h"
void spi0_init(void)
{
    PINSEL0 |= 0x1500;
    IO0DIR |= (1<<7);
    IO0SET |= (1<<7);
    S0SPCR = 0x20;
    S0SPCCR = 15;
}


unsigned int spi0(unsigned int data)
{
    S0SPDR = data;
    while(((S0SPSR >> 7) & 1) == 0);

    return S0SPDR;
}
