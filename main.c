#include <lpc21xx.h>

#include "header.h"




extern volatile unsigned int temp_flag;
unsigned int flag=0;
int main()
{
    unsigned int adc_val, i;
    unsigned int flame, vibration;
    unsigned int h, m, s, DD, MM, YY;
    unsigned int adcount, ldr_val;
    float vout, Temp, sum = 0;
    float light;
    uart0_init(9600);
    adc_init();
    init_timer1_intr();
       config_vic();
    spi0_init();
    i2c_init();
    lcd_init();
    lcd_cgram();

            rtc_init();
        rtc_set();
    // Buzzer P0.9
    IODIR0 |= (1 << 9);
    IOCLR0 = (1 << 9);
    // Flame and vibration inputs
    IODIR0 &= ~(1 << 10);
    IODIR0 &= ~(1<< 11);


    // Vibration LED P0.8 (active LOW)
    IODIR0 |= (1 << 8);
    IOSET0 = (1 << 8);
    while(1)
    {
rtc_read();
rtc_display();
//// ///// // ////////////// TEMPERATURE ///////////
if(     temp_flag==1)
{
        temp_flag=0;
                sum=0;

for(i = 0; i < 20; i++)
{
    adc_val = adc_read(1);


    vout = (adc_val * 3.3) / 1023.0;


    Temp = vout * 100.0;
    sum = sum + Temp;
}
          }
Temp = sum / 20.0;


uart0_tx_string("\r\nTEMPERATURE:");
uart0_tx_float(Temp);


// Buzzer and temperature status
if(Temp > 40)
{
    uart0_tx_string("\r\nStatus: Danger\r\n");
    IOSET0 = (1<< 9);
}

else if(Temp <= 30)
{
    uart0_tx_string("\r\nStatus: Safe\r\n");
    IOCLR0 = (1 << 9);
}
else
{
    uart0_tx_string("\r\nStatus: Warning\r\n");
    IOCLR0 = (1<< 9);
}




////////////// POTENTIOMETER //////////////


adcount = mcp3204_adc_read(1);
vout = (adcount * 5.0) / 4095.0;
uart0_tx_string("\r\nPOTENTIOMETER:");
uart0_tx_integer(adcount);
uart0_tx_string("\r\nVOLTAGE:");
uart0_tx_float(vout);
uart0_tx_string("\r\n");

////////////// LDR //////////////


ldr_val = mcp3204_adc_read(2);
light = (ldr_val * 100.0) / 4095.0;
uart0_tx_string("\r\nLDR ADC VALUE:");
uart0_tx_integer(ldr_val);
uart0_tx_string("\r\nLIGHT INTENSITY:");
uart0_tx_float(light);
uart0_tx_string(" %\r\n");
////////////// FLAME SENSOR //////////////
flame = (IOPIN0 >> 10) & 1;
if(flame == 0)
    uart0_tx_string("\r\nFLAME DETECTED\r\n");
else
    uart0_tx_string("\r\nNO FLAME\r\n");
////////////// VIBRATION SENSOR //////////////
vibration = (IOPIN0 >> 11) & 1;
if(vibration == 0)
{
    uart0_tx_string("\r\nVIBRATION DETECTED\r\n");
    IOCLR0 = (1U << 8);

}
else
{
    uart0_tx_string("\r\nNO VIBRATION\r\n");
    IOSET0 = (1<< 8);
}
////////////// LCD DISPLAY //////////////
lcd_cmd(0x80);
lcd_string("            ");
// Temperature and potentiometer
lcd_cmd(0x80);
lcd_string("T:");
lcd_integer((int)Temp);
lcd_string(" P:");
lcd_integer(adcount);
// Clear second row
lcd_cmd(0xC0);
lcd_string("            ");
// LDR and sensor symbols
lcd_cmd(0xC0);
lcd_string("L:");

        lcd_integer((int)light);
        lcd_data('%');
        lcd_data(' ');
        if(flame == 0)
          lcd_data(1);
        else
          lcd_data(' ');
        if(vibration == 0)
          lcd_data(0);
        else
          lcd_data(' ');
    delay_ms(50);
    }
}
