#include <lpc21xx.h>
extern void delay_ms(int ms);


void lcd_data(unsigned char data)
{
    IOCLR1 = 0xFE << 16;
    IOSET1 = (data & 0xF0) << 16;
    IOSET1 = 1 << 17;
    IOCLR1 = 1 << 18;
    IOSET1 = 1 << 19;

    delay_ms(2);
    IOCLR1 = 1 << 19;


    IOCLR1 = 0xFE << 16;
    IOSET1 = (data & 0x0F) << 20;
    IOSET1 = 1 << 17;
    IOCLR1 = 1 << 18;
    IOSET1 = 1 << 19;
    delay_ms(2);
    IOCLR1 = 1 << 19;
}


void lcd_cmd(unsigned int cmd)
{
    IOCLR1 = 0xFE << 16;
    IOSET1 = (cmd & 0xF0) << 16;
    IOCLR1 = 1 << 17;
    IOCLR1 = 1 << 18;
    IOSET1 = 1 << 19;
    delay_ms(2);
    IOCLR1 = 1 << 19;

    IOCLR1 = 0xFE << 16;
    IOSET1 = (cmd & 0x0F) << 20;
    IOCLR1 = 1 << 17;
    IOCLR1 = 1 << 18;
    IOSET1 = 1 << 19;
    delay_ms(2);
    IOCLR1 = 1 << 19;
}


void lcd_init()
{
    IODIR1 = 0xFE << 16;
    IOCLR1 = 1 << 19;
    delay_ms(20);
    lcd_cmd(0x02);
    lcd_cmd(0x28);
    lcd_cmd(0x0E);
    lcd_cmd(0x01);
    delay_ms(2);
}

void lcd_string(char *ptr)
{
    while(*ptr != 0)
    {
        lcd_data(*ptr);
        ptr++;
    }
}
void lcd_integer(int num)
{
int a[10], i = 0;
if(num == 0) // If number is zero, print '0'
{
lcd_data('0');
}
if(num < 0) // If negative, print minus sign
{
num = -num;
lcd_data('-');
}

while(num > 0) // Extract individual digits
{
a[i] = num % 10 + 48; // Convert numeric to ASCII
num = num / 10; // Reduce number
i++;
}
for(i = i-1; i >= 0; i--) // Print digits in correct order
{
lcd_data(a[i]);
}


}
void lcd_cgram(void)
{
    unsigned char i;
    unsigned char warning[8] =
    {
        0x04,
        0x0E,
        0x0E,
        0x0E,

         0x1F,
         0x04,
         0x00,
         0x04
    };


    lcd_cmd(0x40); // CGRAM starting address


    for(i = 0; i < 8; i++)
    {
         lcd_data(warning[i]);
    }


    lcd_cmd(0x80); // Return to DDRAM
}
void lcd_flame_symbol(void)
{
    unsigned char i;


    unsigned char flame[8] =
    {

         0x04,
         0x0E,
         0x0E,
         0x1F,
         0x1B,
         0x1F,
         0x0E,
         0x04
    };


    lcd_cmd(0x48); // CGRAM location 1


    for(i = 0; i < 8; i++)
    {
         lcd_data(flame[i]);
    }


    lcd_cmd(0x80);
}
