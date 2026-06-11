#ifndef __PIC32MK_OUTPUTCOMP_H_
#define __PIC32MK_OUTPUTCOMP_H_

/* Includes ------------------------------------------------------------------- */
#include "../LPSS4Config/LPSS4HardwareProfile.h"
#include "PIC32MK_timer_B_C.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* Public Macros -------------------------------------------------------------- */

#define OC_PWM_WFAULT           0x7
#define OC_PWM_WOFAULT          0x6
#define OC_CNT_PULSE            0x5
#define OC_SINGLE_PULSE         0x4
#define OC_TOGGLE               0x3
#define OC_COMP_LOW             0x2
#define OC_COMP_HIGH            0x1
#define OC_NO_OPERATION         0x0
  
#define OC_IDEL_STOP     		0x2000
#define OC_IDEL_RUN      		0x0000
  
#define OC_32_BIT      		  	0x20
#define OC_16_BIT        		0x00
  
#define OC_Y_TIMER_BIT	        0x8
#define OC_X_TIMER_BIT        	0x0
  
/************************************************************/
/*Basic configuration output comparator timer               */
/*input x=Timer pre-scaler                                  */
/*      z=period counter                                    */
/************************************************************/
#define OCTIMERCONFIG(x,z)      {TMR2CONFIG(x|TMR_B_C_16_BIT|TMR_B_C_IDEL_STOP);TMR2PERIOD(z);} 
#define OCTIMERRESET()			TMR2RESET()
#define OCTIMERSTART()			{TMR2START();} 
  
#define OC1CONFIG(x)        	{OC1CON=(0x0|x);}  
#define OC1OUTCOMPARE(x)        {OC1R=x;}
#define OC1OUTCOMPARESECOND(x)  {OC1RS=x;}  
#define OC1START()              {OC1CONbits.ON=1;}
#define OC1STOP()               {OC1CONbits.ON=0;}
#define	OC1INTPRIORITY(x)       {IPC1bits.OC1IP=x;}
#define	OC1INTSUBPRIORITY(x)    {IPC1bits.OC1IS=x;}  
#define	OC1INTERRUPTEN()        {IEC0bits.OC1IE=1;}
#define	OC1INTERRUPTDIS()       {IEC0bits.OC1IE=0;}
#define OC1CLRINTFLAG()         {IFS0bits.OC1IF=0;}
    
#define OC2CONFIG(x)        	{OC2CON=(0x0|x);}  
#define OC2OUTCOMPARE(x)        {OC2R=x;}
#define OC2OUTCOMPARESECOND(x)  {OC2RS=x;}  
#define OC2START()              {OC2CONbits.ON=1;}
#define OC2STOP()               {OC2CONbits.ON=0;}
#define	OC2INTPRIORITY(x)       {IPC3bits.OC2IP=x;}
#define	OC2INTSUBPRIORITY(x)    {IPC3bits.OC2IS=x;}  
#define	OC2INTERRUPTEN()        {IEC0bits.OC2IE=1;}
#define	OC2INTERRUPTDIS()       {IEC0bits.OC2IE=0;}
#define OC2CLRINTFLAG()         {IFS0bits.OC2IF=0;}
  
#define OC3CONFIG(x)        	{OC3CON=(0x0|x);}  
#define OC3OUTCOMPARE(x)        {OC3R=x;}
#define OC3OUTCOMPARESECOND(x)  {OC3RS=x;}  
#define OC3START()              {OC3CONbits.ON=1;}
#define OC3STOP()               {OC3CONbits.ON=0;}
#define	OC3INTPRIORITY(x)       {IPC4bits.OC3IP=x;}
#define	OC3INTSUBPRIORITY(x)    {IPC4bits.OC3IS=x;}  
#define	OC3INTERRUPTEN()        {IEC0bits.OC3IE=1;}
#define	OC3INTERRUPTDIS()       {IEC0bits.OC3IE=0;}
#define OC3CLRINTFLAG()         {IFS0bits.OC3IF=0;}
  
#define OC4CONFIG(x)        	{OC4CON=(0x0|x);}  
#define OC4OUTCOMPARE(x)        {OC4R=x;}
#define OC4OUTCOMPARESECOND(x)  {OC4RS=x;}  
#define OC4START()              {OC4CONbits.ON=1;}
#define OC4STOP()               {OC4CONbits.ON=0;}
#define	OC4INTPRIORITY(x)       {IPC5bits.OC4IP=x;}
#define	OC4INTSUBPRIORITY(x)    {IPC5bits.OC4IS=x;}  
#define	OC4INTERRUPTEN()        {IEC0bits.OC4IE=1;}
#define	OC4INTERRUPTDIS()       {IEC0bits.OC4IE=0;}
#define OC4CLRINTFLAG()         {IFS0bits.OC4IF=0;}
  
#define OC5CONFIG(x)        	{OC5CON=(0x0|x);}  
#define OC5OUTCOMPARE(x)        {OC5R=x;}
#define OC5OUTCOMPARESECOND(x)  {OC5RS=x;}  
#define OC5START()              {OC5CONbits.ON=1;}
#define OC5STOP()               {OC5CONbits.ON=0;}
#define	OC5INTPRIORITY(x)       {IPC6bits.OC5IP=x;}
#define	OC5INTSUBPRIORITY(x)    {IPC6bits.OC5IS=x;}  
#define	OC5INTERRUPTEN()        {IEC0bits.OC5IE=1;}
#define	OC5INTERRUPTDIS()       {IEC0bits.OC5IE=0;}
#define OC5CLRINTFLAG()         {IFS0bits.OC5IF=0;}
  
#define OC6CONFIG(x)        	{OC6CON=(0x0|x);}  
#define OC6OUTCOMPARE(x)        {OC6R=x;}
#define OC6OUTCOMPARESECOND(x)  {OC6RS=x;}  
#define OC6START()              {OC6CONbits.ON=1;}
#define OC6STOP()               {OC6CONbits.ON=0;}
#define	OC6INTPRIORITY(x)       {IPC19bits.IC6IP=x;}
#define	OC6INTSUBPRIORITY(x)    {IPC19bits.IC6IS=x;}  
#define	OC6INTERRUPTEN()        {IEC2bits.OC6IE=1;}
#define	OC6INTERRUPTDIS()       {IEC2bits.OC6IE=0;}
#define OC6CLRINTFLAG()         {IFS2bits.OC6IF=0;}
  
#define OC7CONFIG(x)        	{OC7CON=(0x0|x);}  
#define OC7OUTCOMPARE(x)        {OC7R=x;}
#define OC7OUTCOMPARESECOND(x)  {OC7RS=x;}  
#define OC7START()              {OC7CONbits.ON=1;}
#define OC7STOP()               {OC7CONbits.ON=0;}
#define	OC7INTPRIORITY(x)       {IPC20bits.OC7IP=x;}
#define	OC7INTSUBPRIORITY(x)    {IPC20bits.OC7IS=x;}  
#define	OC7INTERRUPTEN()        {IEC2bits.OC7IE=1;}
#define	OC7INTERRUPTDIS()       {IEC2bits.OC7IE=0;}
#define OC7CLRINTFLAG()         {IFS2bits.OC7IF=0;}
  
#define OC8CONFIG(x)        	{OC8CON=(0x0|x);}  
#define OC8OUTCOMPARE(x)        {OC8R=x;}
#define OC8OUTCOMPARESECOND(x)  {OC8RS=x;}  
#define OC8START()              {OC8CONbits.ON=1;}
#define OC8STOP()               {OC8CONbits.ON=0;}
#define	OC8INTPRIORITY(x)       {IPC21bits.IC8IP=x;}
#define	OC8INTSUBPRIORITY(x)    {IPC21bits.IC8IS=x;}  
#define	OC8INTERRUPTEN()        {IEC2bits.OC8IE=1;}
#define	OC8INTERRUPTDIS()       {IEC2bits.OC8IE=0;}
#define OC8CLRINTFLAG()         {IFS2bits.OC8IF=0;}

#define OC9CONFIG(x)        	{OC9CON=(0x0|x);}  
#define OC9OUTCOMPARE(x)        {OC9R=x;}
#define OC9OUTCOMPARESECOND(x)  {OC9RS=x;}  
#define OC9START()              {OC9CONbits.ON=1;}
#define OC9STOP()               {OC9CONbits.ON=0;}
#define	OC9INTPRIORITY(x)       {IPC22bits.OC9IP=x;}
#define	OC9INTSUBPRIORITY(x)    {IPC22bits.OC9IS=x;}  
#define	OC9INTERRUPTEN()        {IEC2bits.OC9IE=1;}
#define	OC9INTERRUPTDIS()       {IEC2bits.OC9IE=0;}
#define OC9CLRINTFLAG()         {IFS2bits.OC9IF=0;}
  
#define OC10CONFIG(x)        	{OC10CON=(0x0|x);}  
#define OC10OUTCOMPARE(x)        {OC10R=x;}
#define OC10OUTCOMPARESECOND(x)  {OC10RS=x;}  
#define OC10START()              {OC10CONbits.ON=1;}
#define OC10STOP()               {OC10CONbits.ON=0;}
#define	OC10INTPRIORITY(x)       {IPC49bits.OC10IP=x;}
#define	OC10INTSUBPRIORITY(x)    {IPC49bits.OC10IS=x;}  
#define	OC10INTERRUPTEN()        {IEC6bits.OC10IE=1;}
#define	OC10INTERRUPTDIS()       {IEC6bits.OC10IE=0;}
#define OC10CLRINTFLAG()         {IFS6bits.OC10IF=0;}
  
#define OC11CONFIG(x)        	{OC11CON=(0x0|x);}  
#define OC11OUTCOMPARE(x)        {OC11R=x;}
#define OC11OUTCOMPARESECOND(x)  {OC11RS=x;}  
#define OC11START()              {OC11CONbits.ON=1;}
#define OC11STOP()               {OC11CONbits.ON=0;}
#define	OC11INTPRIORITY(x)       {IPC50bits.OC11IP=x;}
#define	OC11INTSUBPRIORITY(x)    {IPC50bits.OC11IS=x;}  
#define	OC11INTERRUPTEN()        {IEC6bits.OC11IE=1;}
#define	OC11INTERRUPTDIS()       {IEC6bits.OC11IE=0;}
#define OC11CLRINTFLAG()         {IFS6bits.OC11IF=0;}
  
#define OC12CONFIG(x)        	{OC12CON=(0x0|x);}  
#define OC12OUTCOMPARE(x)        {OC12R=x;}
#define OC12OUTCOMPARESECOND(x)  {OC12RS=x;}  
#define OC12START()              {OC12CONbits.ON=1;}
#define OC12STOP()               {OC12CONbits.ON=0;}
#define	OC12INTPRIORITY(x)       {IPC51bits.OC12IP=x;}
#define	OC12INTSUBPRIORITY(x)    {IPC51bits.OC12IS=x;}  
#define	OC12INTERRUPTEN()        {IEC6bits.OC12IE=1;}
#define	OC12INTERRUPTDIS()       {IEC6bits.OC12IE=0;}
#define OC12CLRINTFLAG()         {IFS6bits.OC12IF=0;}
  
#define OC13CONFIG(x)        	{OC13CON=(0x0|x);}  
#define OC13OUTCOMPARE(x)        {OC13R=x;}
#define OC13OUTCOMPARESECOND(x)  {OC13RS=x;}  
#define OC13START()              {OC13CONbits.ON=1;}
#define OC13STOP()               {OC13CONbits.ON=0;}
#define	OC13INTPRIORITY(x)       {IPC52bits.OC13IP=x;}
#define	OC13INTSUBPRIORITY(x)    {IPC52bits.OC13IS=x;}  
#define	OC13INTERRUPTEN()        {IEC6bits.OC13IE=1;}
#define	OC13INTERRUPTDIS()       {IEC6bits.OC13IE=0;}
#define OC13CLRINTFLAG()         {IFS6bits.OC13IF=0;}
  
#define OC14CONFIG(x)        	{OC14CON=(0x0|x);}  
#define OC14OUTCOMPARE(x)        {OC14R=x;}
#define OC14OUTCOMPARESECOND(x)  {OC14RS=x;}  
#define OC14START()              {OC14CONbits.ON=1;}
#define OC14STOP()               {OC14CONbits.ON=0;}
#define	OC14INTPRIORITY(x)       {IPC52bits.OC14IP=x;}
#define	OC14INTSUBPRIORITY(x)    {IPC52bits.OC14IS=x;}  
#define	OC14INTERRUPTEN()        {IEC6bits.OC14IE=1;}
#define	OC14INTERRUPTDIS()       {IEC6bits.OC14IE=0;}
#define OC14CLRINTFLAG()         {IFS6bits.OC14IF=0;}
  
#define OC15CONFIG(x)        	{OC15CON=(0x0|x);}  
#define OC15OUTCOMPARE(x)        {OC15R=x;}
#define OC15OUTCOMPARESECOND(x)  {OC15RS=x;}  
#define OC15START()              {OC15CONbits.ON=1;}
#define OC15STOP()               {OC15CONbits.ON=0;}
#define	OC15INTPRIORITY(x)       {IPC53bits.OC15IP=x;}
#define	OC15INTSUBPRIORITY(x)    {IPC53bits.OC15IS=x;}  
#define	OC15INTERRUPTEN()        {IEC6bits.OC15IE=1;}
#define	OC15INTERRUPTDIS()       {IEC6bits.OC15IE=0;}
#define OC15CLRINTFLAG()         {IFS6bits.OC15IF=0;}
  
#define OC16CONFIG(x)        	{OC16CON=(0x0|x);}  
#define OC16OUTCOMPARE(x)        {OC16R=x;}
#define OC16OUTCOMPARESECOND(x)  {OC16RS=x;}  
#define OC16START()              {OC16CONbits.ON=1;}
#define OC16STOP()               {OC16CONbits.ON=0;}
#define	OC16INTPRIORITY(x)       {IPC54bits.OC16IP=x;}
#define	OC16INTSUBPRIORITY(x)    {IPC54bits.OC16IS=x;}  
#define	OC16INTERRUPTEN()        {IEC6bits.OC16IE=1;}
#define	OC16INTERRUPTDIS()       {IEC6bits.OC16IE=0;}
#define OC16CLRINTFLAG()         {IFS6bits.OC16IF=0;}
  
#ifdef __cplusplus
}
#endif


#endif /* __LPC_UART_H_ */

/**
 * @}
 */

/* --------------------------------- End Of File ------------------------------ */
