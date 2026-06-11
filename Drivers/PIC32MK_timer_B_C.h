#ifndef __PIC32MK_TIMER_B_C_H_
#define __PIC32MK_TIMER_B_C_H_

/* Includes ------------------------------------------------------------------- */
#include "../LPSS4Config/LPSS4HardwareProfile.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* Public Macros -------------------------------------------------------------- */
 
#define TMR_B_C_1_256         0x70
#define TMR_B_C_1_64          0x60
#define TMR_B_C_1_32          0x50
#define TMR_B_C_1_16          0x40
#define TMR_B_C_1_8           0x30
#define TMR_B_C_1_4           0x20
#define TMR_B_C_1_2           0x10
#define TMR_B_C_1_1           0x00
  
#define TMR_B_C_IDEL_STOP     0x2000
#define TMR_B_C_IDEL_RUN      0x0000
  
#define TMR_B_C_32_BIT        0x8
#define TMR_B_C_16_BIT        0x0
  
#define TMR2CONFIG(x)                   {T2CON=0|x;}
#define TMR2START()                     {T2CONbits.ON=1;}
#define TMR2STOP()                      {T2CONbits.ON=0;}  
#define TMR2RESET()                     {TMR2=0;}
//#define TMR2MODE32RESET()     {TMR2=0;TMR3=0;}
#define TMR2PERIOD(x)                   {PR2=x;}
//#define TMR2MODE32PERIOD(x)   {PR2=x & 0xFFFF;PR3=(x>>16);} 
#define	TMR2MODE16INTPRIORITY(x)        {IPC2bits.IC2IP=x;}
#define	TMR2MODE16INTSUBPRIORITY(x)     {IPC2bits.IC2IS=x;}  
#define	TMR2MODE16INTERRUPTEN()         {IEC0bits.T2IE=1;}
#define	TMR2MODE16INTERRUPTDIS()        {IEC0bits.T2IE=0;}
#define TMR2MODE16CLRINTFLAG()          {IFS0bits.T2IF=0;}
#define	TMR2MODE32INTPRIORITY(x)        {IPC3bits.T3IP=x;}
#define	TMR2MODE32INTSUBPRIORITY(x)     {IPC3bits.T3IS=x;}  
#define	TMR2MODE32INTERRUPTEN()         {IEC0bits.T3IE=1;}
#define	TMR2MODE32INTERRUPTDIS()        {IEC0bits.T3IE=0;}
#define TMR2MODE32CLRINTFLAG()          {IFS0bits.T3IF=0;}
  
#define TMR3CONFIG(x)                   {T3CON=0|x;}
#define TMR3START()                     {T3CONbits.ON=1;}
#define TMR3STOP()                      {T3CONbits.ON=0;}  
#define TMR3RESET()                     {TMR3=0;} 
#define TMR3PERIOD(x)                   {PR3=x;}
#define	TMR3INTPRIORITY(x)              {IPC3bits.T3IP=x;}
#define	TMR3INTSUBPRIORITY(x)           {IPC3bits.T3IS=x;}  
#define	TMR3INTERRUPTEN()               {IEC0bits.T3IE=1;}
#define	TMR3INTERRUPTDIS()              {IEC0bits.T3IE=0;}
#define TMR3CLRINTFLAG()                {IFS0bits.T3IF=0;}
  
#define TMR4CONFIG(x)                   {T4CON=0|x;}
#define TMR4START()                     {T4CONbits.ON=1;}
#define TMR4STOP()                      {T4CONbits.ON=0;}  
#define TMR4RESET()                     {TMR4=0;}
//#define TMR4MODE32RESET()             {TMR4=0;TMR5=0;}
#define TMR4PERIOD(x)                   {PR4=x;}
//#define TMR4MODE32PERIOD(x)           {PR4=x & 0xFFFF;PR5=(x>>16);}   
#define	TMR4MODE16INTPRIORITY(x)        {IPC5bits.IC4IP=x;}
#define	TMR4MODE16INTSUBPRIORITY(x)     {IPC5bits.IC4IS=x;}  
#define	TMR4MODE16INTERRUPTEN()         {IEC0bits.T4IE=1;}
#define	TMR4MODE16INTERRUPTDIS()        {IEC0bits.T4IE=0;}
#define TMR4MODE16CLRINTFLAG()          {IFS0bits.T4IF=0;}
#define	TMR4MODE32INTPRIORITY(x)        {IPC6bits.T5IP=x;}
#define	TMR4MODE32INTSUBPRIORITY(x)     {IPC6bits.T5IS=x;}  
#define	TMR4MODE32INTERRUPTEN()         {IEC0bits.T5IE=1;}
#define	TMR4MODE32INTERRUPTDIS()        {IEC0bits.T5IE=0;}
#define TMR4MODE32CLRINTFLAG()          {IFS0bits.T5IF=0;}
  
#define TMR5CONFIG(x)                   {T5CON=0|x;}
#define TMR5START()                     {T5CONbits.ON=1;}
#define TMR5STOP()                      {T5CONbits.ON=0;} 
#define TMR5RESET()                     {TMR5=0;}  
#define TMR5PERIOD(x)                   {PR5=x;}
#define	TMR5INTPRIORITY(x)              {IPC6bits.T5IP=x;}
#define	TMR5INTSUBPRIORITY(x)           {IPC6bits.T5IS=x;}  
#define	TMR5INTERRUPTEN()               {IEC0bits.T5IE=1;}
#define	TMR5INTERRUPTDIS()              {IEC0bits.T5IE=0;}
#define TMR5CLRINTFLAG()                {IFS0bits.T5IF=0;}
  
#define TMR6CONFIG(x)                   {T6CON=0|x;}
#define TMR6START()                     {T6CONbits.ON=1;}
#define TMR6STOP()                      {T6CONbits.ON=0;}  
#define TMR6READ()                      TMR6
#define TMR6RESET()                     {TMR6=0;}
//#define TMR6MODE32RESET()             {TMR6=0;TMR7=0;}
#define TMR6PERIOD(x)                   {PR6=x;}
//#define TMR6MODE32PERIOD(x)           {PR6=x & 0xFFFF;PR7=(x>>16);} 
#define	TMR6MODE16INTPRIORITY(x)        {IPC19bits.IC6IP=x;}
#define	TMR6MODE16INTSUBPRIORITY(x)     {IPC19bits.IC6IS=x;}  
#define	TMR6MODE16INTERRUPTEN()         {IEC2bits.T6IE=1;}
#define	TMR6MODE16INTERRUPTDIS()        {IEC2bits.T6IE=0;}
#define TMR6MODE16CLRINTFLAG()          {IFS2bits.T6IF=0;}
#define	TMR6MODE32INTPRIORITY(x)        {IPC20bits.T7IP=x;}
#define	TMR6MODE32INTSUBPRIORITY(x)     {IPC20bits.T7IS=x;}  
#define	TMR6MODE32INTERRUPTEN()         {IEC2bits.T7IE=1;}
#define	TMR6MODE32INTERRUPTDIS()        {IEC2bits.T7IE=0;}
#define TMR6MODE32CLRINTFLAG()          {IFS2bits.T7IF=0;}
  
#define TMR7CONFIG(x)                   {T7CON=0|x;}
#define TMR7START()                     {T7CONbits.ON=1;}
#define TMR7STOP()                      {T7CONbits.ON=0;} 
#define TMR7RESET()                     {TMR7=0;} 
#define TMR7PERIOD(x)                   {PR7=x;}
#define	TMR7INTPRIORITY(x)              {IPC20bits.T7IP=x;}
#define	TMR7INTSUBPRIORITY(x)           {IPC20bits.T7IS=x;}  
#define	TMR7INTERRUPTEN()               {IEC2bits.T7IE=1;}
#define	TMR7INTERRUPTDIS()              {IEC2bits.T7IE=0;}
#define TMR7CLRINTFLAG()                {IFS2bits.T7IF=0;}
  
#define TMR8CONFIG(x)                   {T8CON=0|x;}
#define TMR8START()                   	{T8CONbits.ON=1;}
#define TMR8STOP()                    	{T8CONbits.ON=0;}
#define TMR8RESET()                   	{TMR8=0;}
//#define TMR8MODE32RESET()     		{TMR8=0;TMR9=0;}  
#define TMR8PERIOD(x)                 	{PR8=x;}
//#define TMRR8MODE32PERIOD(x)   		{PR8=x & 0xFFFF;PR9=(x>>16);} 
#define	TMR8MODE16INTPRIORITY(x)        {IPC21bits.IC8IP=x;}
#define	TMR8MODE16INTSUBPRIORITY(x)     {IPC21bits.IC8IS=x;}  
#define	TMR8MODE16INTERRUPTEN()         {IEC2bits.T8IE=1;}
#define	TMR8MODE16INTERRUPTDIS()        {IEC2bits.T8IE=0;}
#define TMR8MODE16CLRINTFLAG()          {IFS2bits.T8IF=0;}
#define	TMR8MODE32INTPRIORITY(x)        {IPC22bits.T9IP=x;}
#define	TMR8MODE32INTSUBPRIORITY(x)     {IPC22bits.T9IS=x;}  
#define	TMR8MODE32INTERRUPTEN()         {IEC2bits.T9IE=1;}
#define	TMR8MODE32INTERRUPTDIS()        {IEC2bits.T9IE=0;}
#define TMR8MODE32CLRINTFLAG()          {IFS2bits.T9IF=0;}
  
#define TMR9CONFIG(x)                   {T9CON=0|x;}
#define TMR9START()                     {T9CONbits.ON=1;}
#define TMR9STOP()                      {T9CONbits.ON=0;}  
#define TMR9RESET()                     {TMR9=0;}
#define TMR9PERIOD(x)                   {PR9=x;}
#define	TMR9INTPRIORITY(x)              {IPC22bits.T9IP=x;}
#define	TMR9INTSUBPRIORITY(x)           {IPC22bits.T9IS=x;}  
#define	TMR9INTERRUPTEN()               {IEC2bits.T9IE=1;}
#define	TMR9INTERRUPTDIS()              {IEC2bits.T9IE=0;}
#define TMR9CLRINTFLAG()                {IFS2bits.T9IF=0;}

  
#ifdef __cplusplus
}
#endif


#endif /* __LPC_UART_H_ */

/**
 * @}
 */

/* --------------------------------- End Of File ------------------------------ */
