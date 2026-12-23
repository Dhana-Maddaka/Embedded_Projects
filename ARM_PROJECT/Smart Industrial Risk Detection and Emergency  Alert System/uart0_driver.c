
#include<lpc21xx.h>
#include"header.h"
void adc_init(void)
{
      PINSEL1 |= 0x15400000;
          ADCR=0x00200400;
}
#define DONE ((ADDR>>31)&1)
unsigned int adc_read(unsigned int ch_num)
{
      unsigned int result=0;
          ADCR |= (1<<ch_num);
          ADCR |= (1<<24);
          while(DONE==0);
          ADCR ^= (1<<24);
          ADCR ^= (1<<ch_num);
          result=(ADDR>>6)&0x3FF;
          return result;
}

v25be11m8@system7:~/arm_project$ cat uart0_driver.c
#include<lpc21xx.h>
void uart0_init(unsigned int baud)
{
        int result=0,pclk;
        if(VPBDIV==0x00)
                pclk=15000000;

        else if(VPBDIV==0x01)
                pclk=60000000;

        else if(VPBDIV==0x02)
                pclk=30000000;

        result=pclk/(16*baud);
        PINSEL0|=0x5;

        U0LCR=0x83;
        U0DLL=result&0xff;
        U0DLM=result&0xff0;
        U0LCR=0x03;
}
//printing data
#define THRE ((U0LSR>>5)&1)
void uart0_tx(unsigned char data)
{
        while(THRE==0)
                U0THR=data;
}

//scanning
#define RDR (U0LSR&1)
unsigned char uart0_rx()
{
        while(RDR==0)
                return U0RBR;
}
//