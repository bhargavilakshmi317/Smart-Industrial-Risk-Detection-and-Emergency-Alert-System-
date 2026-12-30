  #include<lpc21xx.h> 
   #include"header.h" 
   #define VIBRATION ((IOPIN0>>10)&1) 
  #define FLAME ((IOPIN0>>11)&1) 
         #define LED1 (1) 
         #define LED2 (1<<1) 
         #define LED3 (1<<2) 
         #define LED4 (1<<3) 
         extern volatile int f1=0,f2=0,f3=0,f4=0; 
         int main() 
         { 
unsigned int adc_val; 
         float temp=0.0,sum=0.0,avg=0.0; 
         int i; 
  unsigned int mq2_val; 
         uart0_init(9600); 
         adc_init(); 
         init_timer1_intr(); 
  IODIR0|=LED1|LED2|LED3|LED4; 
         IOSET0=LED1|LED2|LED3|LED4; 
 uart0_tx_string("Smart Industrial Risk Detection System\n"); 
         while(1) 
         { 
         if(f1==1) 
         { 
         sum=0; 
         for(i=0;i<30;i++) 
         { 
         adc_val=adc_read(1); 
         sum=sum+adc_val; 
         } 
         avg=sum/30.0; 
         temp=(avg*3.3)/1023.0; 
         temp=temp*100; 
         uart0_tx_string("Temp value:"); 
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
         f1=0; 
         uart0_tx_string("\r\n"); 
  // gas sensor // 
 if(f2==1) 
         { 
 mq2_val=adc_read(3); 
         uart0_tx_string("MQ2  value:"); 
         uart0_integer(mq2_val); 
         uart0_tx_string("\r\n"); 
         if(mq2_val>150) 
         { 
         uart0_tx_string("smoke detected\r\n"); 
         IOCLR0=LED2; 
         } 
         else 
         { 
         uart0_tx_string("smoke not detected\r\n"); 
         IOSET0=LED2; 
} 
         f2=0; 
         uart0_tx_string("\r\n"); 
         } 
         // vibration sensor // 
         if(f3==1) 
         { 
         if(VIBRATION==1) 
         { 
         uart0_tx_string("Vibration detected\r\n"); 
         IOCLR0=LED3; 
         } 
         else 
         { 
         uart0_tx_string("vibration not detected\r\n"); 
         IOSET0=LED3; 
         } 
         f3=0; 
         uart0_tx_string("\r\n"); 
         } 
         // flame  sensor // 
         if(f4==1) 
         { 
         if(FLAME==1) 
         { 
         uart0_tx_string("flame detected\r\n"); 
IOCLR0=LED4; 
         } 
         else 
         { 
         uart0_tx_string("flame not detected\r\n"); 
         IOSET0=LED4; 
         } 
         f4=0; 
         uart0_tx_string("\r\n"); 
         } 
         } 
         } 
         } 
 
