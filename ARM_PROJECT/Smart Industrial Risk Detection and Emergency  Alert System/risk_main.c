#include <lpc21xx.h>
#include "header.h"
#define VIBRATION ((IOPIN0>>10)&1)
#define FLAME ((IOPIN0>>11)&1)
#define LED1 (1)
#define LED2 (1<<1)
#define LED3 (1<<2)
#define LED4 (1<<3)
int f1,f2,f3,f4,c=0;
void Timer1_isr(void)__irq
{
        c++;

        T1IR=1;
        VICVectAddr=0;
}
void init_timer1_intr(void)
{    
  T1PC=0;
        T1PR=14999;
        T1MR0=500;
        T1MCR=3;

        VICIntSelect=0;
        VICVectCntl5=5|(1<<5);
        VICVectAddr5=(unsigned int)Timer1_isr;
        VICIntEnable=(1<<5);
        T1TCR=1;
}
int main()
{
        unsigned int adc_val;
        float temp=0.0,sum=0.0,avg=0.0;
        int i;

        unsigned int mq2_val;

        uart0_init(9600);
        adc_init();
        init_timer1_intr();

        IODIR0 |= LED1 | LED2 | LED3 | LED4;
        IOSET0 = LED1 | LED2 | LED3 | LED4;

        uart0_tx_string("Smart Industrial Risk Detection System\r\n");

        while(1)
        {
                if(c==1)
                {
                if(f1==0)
                {
                f4=0;
                        f1=1;
                        // TEMPERATURE SENSOR >>>>>>>>>>>>>>>>>>>>

                        sum=0;
                        for(i=0; i<30; i++)
                        {
                                adc_val=adc_read(1);     // P0.27  (Channel 0)
                                sum=sum+adc_val;
                        }
                        avg = sum/30.0;
                        temp = (avg*3.3*100)/1023.0;

                        uart0_tx_string("Temp Value : ");
                        uart0_float(temp);
                        uart0_tx_string("\r\n");
                        if(temp>50)
                        {
                                uart0_tx_string("Temperature Exceeds\r\n");
                                IOCLR0=LED1;
                        }
                        else
                        {
                                uart0_tx_string("Temperature less\r\n");
                                IOSET0=LED1;
                        }
                        uart0_tx_string("\r\n");
                }
                }
                //MQ2 sensor>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
                if(c==2)
                {
                if(f2==0)
                {
                        f2=1;

                        mq2_val=adc_read(3);
                        uart0_tx_string("MQ2 Value : ");
                        uart0_integer(mq2_val);
                        uart0_tx_string("\r\n");
                        if(mq2_val>50)
                        {
                                uart0_tx_string("Smoke Detected\r\n");
                                IOCLR0=LED2;
                        }
                        else
                        {
                                uart0_tx_string("Smoke NOT Detected\r\n");
                                IOSET0=LED2;
                        }
                        uart0_tx_string("\r\n");
                }
                }
                //VIBRATION SENSOR >>>>>>>>>>>>>>>>>>>>>>>>
                if(c==3)
                {
                if(f3==0)
                {
                        f3=1;

                        if(VIBRATION!=1)
                        {
                                uart0_tx_string("Vibration Detected\r\n");
                                IOCLR0=LED3;
                        }
                        else
                        {
                                uart0_tx_string("Vibration Not Detected\r\n");
                                IOSET0=LED3;

                        }
                        uart0_tx_string("\r\n");

                }
                }
                //FLAME SENSOR>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
                if(c==4)
                {
                c=0;
                if(f4==0)
                {
                        f4=1;

                        if(FLAME==0)
                        {
                                uart0_tx_string("Flame Detected\r\n");
                                IOCLR0=LED4;
                        }
                        else
                        {
                                uart0_tx_string("Flame Not Detected\r\n");
                                IOSET0=LED4;
                        }


                        uart0_tx_string(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\r\n\n");

                }
                f1=0;
                f2=0;
                f3=0;

        }
        }
}