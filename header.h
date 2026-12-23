#include <lpc21xx.h>


extern void adc_init(void);
extern unsigned int adc_read(int );


extern void delay_ms(unsigned int );

extern void delay_sec(unsigned int);


extern void uart0_init(unsigned int);
extern void uart0_tx(unsigned char );
extern unsigned char uart0_rx(void);
extern void uart0_tx_string(const char *);
extern void uart0_tx_integer(int );
extern void uart0_tx_float(float );


extern void init_timer1_intr(void);
extern void timer1_handler(void) __irq;
extern void config_vic(void);


void i2c_init(void);
void i2c_send(unsigned char sa,
        unsigned char mr,
                                             unsigned
char data);
unsigned int i2c_receive(unsigned char sa, unsigned char
mr);
void spi0_init(void);

unsigned int spi0 (unsigned int data);
unsigned short int mcp3204_adc_read(unsigned int
ch_num);
void config_vic(void);
extern void   rtc_init(void);
    extern void rtc_set(void);
    extern void rtc_read(void);
    extern void rtc_display(void);
