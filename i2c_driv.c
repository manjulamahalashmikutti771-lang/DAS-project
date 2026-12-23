#include <LPC21xx.H>
#include "header.h"
void i2c_init(void){
    PINSEL0|=0x50;//select i2c functionality
                               //on P0.2 & P0.3 pins
    I2CONSET=(1<<6);//I2EN=1, AA=0 Master Mode
    I2SCLH=I2SCLL=75;//Std speed mode
}


#define SI ((I2CONSET>>3)&1)
void i2c_send(unsigned char sa,unsigned char
mr,unsigned char data){
    /*step1: generate start condi*/
    I2CONSET=(1<<5);
    I2CONCLR=(1<<3);
    while(SI==0);
    I2CONCLR=(1<<5);
    /*step2: send SA+W & check ack*/
    I2DAT=sa;//SA+W
    I2CONCLR=(1<<3);//clear SI

while(SI==0);
if(I2STAT==0x20){
    uart0_tx_string("Err: SA+W\r\n");
    goto exit;
}
/*step3: send mr_addr & check ack*/
I2DAT=mr;//mr addr
I2CONCLR=(1<<3);//clear
while(SI==0);
if(I2STAT==0x30){
    uart0_tx_string("Err: Mr Addr\r\n");
    goto exit;
}
/*step4: send data & check ack*/
I2DAT=data;//data
I2CONCLR=(1<<3);//clear
while(SI==0);
if(I2STAT==0x30){
    uart0_tx_string("Err: Data\r\n");
    //goto exit;
}

    /*step5: generate stop condi*/
    exit:
    I2CONSET=(1<<4);//STO=1
    I2CONCLR=(1<<3);//Clear SI flag
}


unsigned char i2c_receiev(unsigned char sa, unsigned
char mr){
    unsigned char temp=0;
    /*step1: generate start condi*/
    I2CONSET=(1<<5);
    I2CONCLR=(1<<3);
    while(SI==0);
    I2CONCLR=(1<<5);
    /*step2: send SA+W & check ack*/
    I2DAT=sa&0xFE;//SA+W
    I2CONCLR=(1<<3);//clear SI
    while(SI==0);
        if(I2STAT==0x20){
        uart0_tx_string("Err: SA+W\r\n");
        goto exit;

   }
   /*step3: send mr_addr & check ack*/
   I2DAT = mr;//mr addr
   I2CONCLR=(1<<3);//clear
   while(SI==0);
if(I2STAT==0x30){
uart0_tx_string("Err: Mr Addr\r\n");
       goto exit;
   }
   /*step4: start condi again*/
   I2CONSET=(1<<5);
   I2CONCLR=(1<<3);
   while(SI==0);
   I2CONCLR=(1<<5);
   /*step5: send SA+R & check ack*/
   I2DAT=sa;//SA+R
I2CONCLR=(1<<3);//clear SI
while(SI==0);
if(I2STAT==0x48){
 uart0_tx_string("Err: SA+R\r\n");
 goto exit;

    }
         /*step6: read data & send noack*/
         I2CONCLR=(1<<3);//clear SI
         while(SI==0);//waiting for data receive
         temp=I2DAT;
         /*step7: generate stop condi*/
         exit:
         I2CONSET=(1<<4);//STO=1
         I2CONCLR=(1<<3);//Clear SI flag
         /*step8: return data*/
         return temp;
}
