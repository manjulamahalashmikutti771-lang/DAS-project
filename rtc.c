#include <LPC21xx.h>
#include "header.h"
typedef struct
{
        unsigned char sec;
        unsigned char min;
        unsigned char hour;
        unsigned char day;

    unsigned char date;
    unsigned char month;
    unsigned char year;
    unsigned char am_pm;
} RTC;


RTC time;
void rtc_init(void)
{
    i2c_init();
}
void rtc_set(void)
{
    i2c_send(0xD0,0x00,0x55);//seconds
    i2c_send(0xD0,0x01,0x59);//minutes
    i2c_send(0xD0,0x02,0x71);//12 hour mode
    i2c_send(0xD0,0x03,0x01);//day
    i2c_send(0xD0,0x04,0x15);//date
    i2c_send(0xD0,0x05,0x12);//month
    i2c_send(0xD0,0x06,0x26);//year
}

void rtc_read(void)
{
    time.sec = i2c_receiev(0xD1,0x00);
    time.min = i2c_receiev(0xD1,0x01);
    time.hour = i2c_receiev(0xD1,0x02);
    time.day = i2c_receiev(0xD1,0x03);
    time.date = i2c_receiev(0xD1,0x04);
    time.month = i2c_receiev(0xD1,0x05);
    time.year = i2c_receiev(0xD1,0x06);
    time.am_pm = (time.hour & 0x20) ? 1 : 0;
    time.hour &= 0x1F;
}
void rtc_display(void)
{
    uart0_tx_string("\r\nTIME:");
    uart0_tx(((time.hour/16)+48));
    uart0_tx(((time.hour%16)+48));
    uart0_tx(':');
    uart0_tx((time.min/16)+48);
    uart0_tx((time.min%16)+48);
    uart0_tx(':');

    uart0_tx((time.sec/16)+48);
    uart0_tx((time.sec%16)+48);
    if(time.am_pm)
      uart0_tx_string(" PM");
    else
      uart0_tx_string(" AM");
    uart0_tx_string("\r\nDATE:");
    uart0_tx((time.date/16)+48);
    uart0_tx((time.date%16)+48);
    uart0_tx('/');
    uart0_tx((time.month/16)+48);
    uart0_tx((time.month%16)+48);
    uart0_tx('/');
    uart0_tx((time.year/16)+48);
    uart0_tx((time.year%16)+48);
}
