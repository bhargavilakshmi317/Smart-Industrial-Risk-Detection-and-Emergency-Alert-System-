#include<lpc21xx.h> 
#include "header.h" 
extern volatile int f1,f2,f3,f4; 
extern unsigned int c=0; 
void Timer1_isr(void)__irq 
{ 
c++; 
if(c%30==0) 
f4=1;               
// flame sensor 
else if(c%20==0) 
f3=1;              
// vibration sensor 
else if(c%10==0) 
f2=1;               
//gas sensor 
else if(c%5==0) 
f1=1;               
T1IR=1; 
//temp sensor 
VICVectAddr=0; 
} 
void init_timer1_intr(void) 
{ 
T1PC=0; 
T1PR=14999; 
T1MR0=100; 
T1TC=0; 
T1MCR=3; 
VICIntSelect=0; 
VICVectCntl5=5|(1<<5); 
VICVectAddr5=(unsigned int)Timer1_isr; 
VICIntEnable=1<<5; 
T1TCR=1; 
} 
