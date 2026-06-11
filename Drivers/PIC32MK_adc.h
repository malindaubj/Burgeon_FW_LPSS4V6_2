/* 
 * File:   PIC32MK_adc.h
 * Author: Thanushka
 *
 * Created on August 27, 2021, 11:33 AM
 */

#ifndef PIC32MK_ADC_H
#define	PIC32MK_ADC_H

/* Includes ------------------------------------------------------------------- */
#include <xc.h>
#include <sys/attribs.h>
#include "../LPSS4Config/LPSS4HardwareProfile.h"

#ifdef	__cplusplus
extern "C" {
#endif

/* initialize ADC calibration setting */
  
#define ADCRESOULATION_12   3
#define ADCRESOULATION_10   2
#define ADCRESOULATION_8    1
#define ADCRESOULATION_0    0
  
#define ADC0INPUT_AN0       0x00000000
#define ADC0INPUT_AN3       0x00010000 
#define ADC0INPUT_AN5       0x00020000
#define ADC0INPUT_AN24      0x00030000
  
#define ADC1INPUT_AN1       0x00000000
#define ADC1INPUT_AN4       0x00040000 
#define ADC1INPUT_AN7       0x00080000
#define ADC1INPUT_AN0       0x000C0000
  
#define ADC2INPUT_AN2       0x00000000
#define ADC2INPUT_AN5       0x00100000 
#define ADC2INPUT_AN6       0x00200000
#define ADC2INPUT_AN25      0x00300000
  
#define ADC3INPUT_AN3       0x00000000
#define ADC3INPUT_AN0       0x00400000 
#define ADC3INPUT_AN8       0x00800000
#define ADC3INPUT_AN26      0x00C00000
  
#define ADC4INPUT_AN4       0x00000000
#define ADC4INPUT_AN1       0x01000000 
#define ADC4INPUT_AN9       0x02000000
#define ADC4INPUT_AN0       0x03000000
  
#define ADC5INPUT_AN5       0x00000000
#define ADC5INPUT_AN2       0x04000000 
#define ADC5INPUT_AN6       0x08000000
#define ADC5INPUT_AN25      0x0C000000
  
#define DMAGLOBALENABLE     0x80000000
#define DMAGLOBALDISABLE    0x00000000 
  
#define ADCFilter1          1
#define ADCFilter2          2
#define ADCFilter3          3
#define ADCFilter4          4
  

 
//use only the ADC0,1 
#define ADCCALIDATALOAD()   {ADC0CFG = DEVADC0; ADC1CFG = DEVADC1;} 
#define ADCINIT()           {ADCCON1=0X00603004;ADCCON2=0X00200078;ADCCON3=0XC0031000;ADCTRGMODE=0X00000000;}
#define ADCSINGLENDUNSIGN() {ADCIMCON1 = 0x0;ADCIMCON2 = 0x0;ADCIMCON3 = 0x0;ADCIMCON4 = 0x0;}
#define ADCSINGLENDSIGN()   {ADCIMCON1 = 0x55555555;ADCIMCON2 = 0x55555555;ADCIMCON3 = 0x55555555;ADCIMCON4 = 0x55555555;}  
#define ADCDIFFUNSIGN()     {ADCIMCON1 = 0xAAAAAAAA;ADCIMCON2 = 0xAAAAAAAA;ADCIMCON3 = 0xAAAAAAAA;ADCIMCON4 = 0xAAAAAAAA;}
#define ADCDIFFSIGN()       {ADCIMCON1 = 0xFFFFFFFF;ADCIMCON2 = 0xFFFFFFFF;ADCIMCON3 = 0xFFFFFFFF;ADCIMCON4 = 0xFFFFFFFF;}
#define ADCSCANCHANEN()     {ADCCSS1 = 0x0;ADCCSS2 = 0x0;}
#define ADCCMPCHNDISABLE()  {ADCCMPEN1 =0;ADCCMPEN2 =0;ADCCMPEN3 =0;ADCCMPEN4 =0;}
#define ADCCMPCONDISABLE()  {ADCCMPCON1=0;ADCCMPCON2 =0;ADCCMPCON3 =0;ADCCMPCON4 =0;} 
#define ADCDIGITALCMPDIS()  {ADCCMPCHNDISABLE();ADCCMPCONDISABLE();}
#define ADCFILTERDIS()          {ADCFLTR1 =0;ADCFLTR2 =0;ADCFLTR3 =0;ADCFLTR4 =0;}
#define ADCCHANNOTRIG()         {ADCTRG1=0;ADCTRG2=0;ADCTRG3=0;ADCTRG4=0;ADCTRG5=0;ADCTRG6=0;ADCTRG7=0;}
#define ADCALLEARLYINTDISABLE() {ADCEIEN1=0;ADCEIEN2=0;}
#define ADCALLEARLYINTENABLE()  {ADCEIEN1=0xFFFFFFFF;ADCEIEN2=0xFFFFFFFF;}
#define ADCEARLYIRQSTAT0_31(x)     (ADCEISTAT1&(1<<x))	  
#define ADCEARLYIRQSTAT32_63(x)    (ADCEISTAT2&(1<<(x-32))
#define ADCALLGLOBALINTDISABLE() {ADCGIRQEN1=0;ADCGIRQEN2=0;}
#define ADCALLGLOBALINTENABLE()  {ADCGIRQEN1=0xFFFFFFFF;ADCGIRQEN2=0xFFFFFFFF;}
#define ADCGLOBALINT0_31(x)     {ADCGIRQEN1|=(1<<x);}	  
#define ADCGLOBALINT32_63(x)    {ADCGIRQEN2|=(1<<(x-32));}
#define ADCDATAREADYSTAT0_31(x)     (ADCDSTAT1&(1<<x))	  
#define ADCDATAREADYSTAT32_63(x)    (ADCDSTAT2&(1<<(x-32))
#define ADCINTBASEADDRLOAD(x)       {ADCBASE=x;}
  
  
#define ADC0TIMECONFIG(x,y,z)   {ADC0TIMEbits.ADCEIS=0;ADC0TIMEbits.SELRES=x;ADC0TIMEbits.ADCDIV=(y/2);ADC0TIMEbits.SAMC=(z-2);}
#define ADC1TIMECONFIG(x,y,z)   {ADC1TIMEbits.ADCEIS=0;ADC1TIMEbits.SELRES=x;ADC1TIMEbits.ADCDIV=(y/2);ADC1TIMEbits.SAMC=(z-2);} 
#define ADC2TIMECONFIG(x,y,z)   {ADC2TIMEbits.ADCEIS=0;ADC2TIMEbits.SELRES=x;ADC2TIMEbits.ADCDIV=(y/2);ADC2TIMEbits.SAMC=(z-2);}
#define ADC3TIMECONFIG(x,y,z)   {ADC3TIMEbits.ADCEIS=0;ADC3TIMEbits.SELRES=x;ADC3TIMEbits.ADCDIV=(y/2);ADC3TIMEbits.SAMC=(z-2);}
#define ADC4TIMECONFIG(x,y,z)   {ADC4TIMEbits.ADCEIS=0;ADC4TIMEbits.SELRES=x;ADC4TIMEbits.ADCDIV=(y/2);ADC4TIMEbits.SAMC=(z-2);} 
#define ADC5TIMECONFIG(x,y,z)   {ADC5TIMEbits.ADCEIS=0;ADC5TIMEbits.SELRES=x;ADC5TIMEbits.ADCDIV=(y/2);ADC5TIMEbits.SAMC=(z-2);}
#define ADCALLTIMECONFIG(x,y,z) {ADC0TIMECONFIG(x,y,z);ADC1TIMECONFIG(x,y,z);ADC2TIMECONFIG(x,y,z);ADC3TIMECONFIG(x,y,z);ADC4TIMECONFIG(x,y,z);ADC5TIMECONFIG(x,y,z);}
#define ADCALLTRIGEDGE()        {ADCTRGSNS=0xFFFFFFFF;}
#define ADCDMACTRLDISABLE(x)    {ADCDSTAT=0;}
#define ADCDMACNTBASEADDR(x)    {ADCCNTB=x;}
#define ADCDMADATABASEADDR(x)   {ADCDMAB=x;}
#define ADCWARMUPCTRL()         {ADCANCON=0;} 
#define ADCALLTRIGLEVEL()       {ADCTRGSNS=0x0;}
#define ADCPORTAVALIABLE0_31(x) (ADCSYSCFG0&(1<<x))	  
#define ADCPORTAVALIABLE32_63(x) (ADCSYSCFG1&(1<<(x-32))  
#define ADCINPUTANDTRIMODE(x)   {ADCTRGMODE=x;)  
#define ADCCTRL1(x,y,z)         {ADCCON1=0|(x<<21)|(y<<4)|z;}
#define ADCCTRL2(x,y,z)         {ADCCON2=0|((x-2)<<16)|(y/2);} 
#define ADCCTRL3()              {ADCCON3=0xC0000100;}  

#define ADCCON1Config()     {ADCCON1 = 0x600000;}
#define ADCCON2Config()     {ADCCON1 = 0x0;}
#define ADCCON3Config()     {ADCCON1 = 0x1000000;}
         
#define ADCCON1Enable()     {ADCCON1bits.ON = 1;}
#define ADCCON1Disable()    {ADCCON1bits.ON = 0;}
#define ADCTRGMODEConfig()  {ADCTRGMODE = 0x2000000;}
  
#define ADCTRG1Config()     {ADCTRG1 = 0x0;}
#define ADCTRG2Config()     {ADCTRG2 = 0x0;}
#define ADCTRG3Config()     {ADCTRG3 = 0x0;}
#define ADCTRG4Config()     {ADCTRG4 = 0x0;}
#define ADCTRG5Config()     {ADCTRG5 = 0x0;}       

#define ADCTRGSNSConfig()   {ADCTRGSNS = 0x0;}

#define ADCGIRQ1Enable()    {ADCGIRQEN1 = 0x20f;}       //ADC Global Interrupt Enable
#define ADCGIRQ2Enable()    {ADCGIRQEN2 = 0x0;}
         
#define ADC0TIMEConfig()    {ADC0TIME = 0x3000001;}
#define ADC1TIMEConfig()    {ADC1TIME = 0x3000001;}  
#define ADC2TIMEConfig()    {ADC2TIME = 0x3000001;}
#define ADC3TIMEConfig()    {ADC3TIME = 0x3000001;}
#define ADC4TIMEConfig()    {ADC4TIME = 0x3000001;}
         
#define ADCVREFREADY()      ADCCON2bits.BGVRRDY
#define ADCVREFFAULTSTAT()  ADCCON2bits.REFFLT

#define ADCANEN0Enable()    {ADCANCONbits.ANEN0 = 1;}
#define ADCANEN1Enable()    {ADCANCONbits.ANEN1 = 1;}
#define ADCANEN2Enable()    {ADCANCONbits.ANEN2 = 1;}    
#define ADCANEN3Enable()    {ADCANCONbits.ANEN3 = 1;}  
#define ADCANEN4Enable()    {ADCANCONbits.ANEN4 = 1;}  

#define ADCWKRDY0           ADCANCONbits.WKRDY0
#define ADCWKRDY1           ADCANCONbits.WKRDY1
#define ADCWKRDY2           ADCANCONbits.WKRDY2
#define ADCWKRDY3           ADCANCONbits.WKRDY3
#define ADCWKRDY4           ADCANCONbits.WKRDY4       

#define ADC0Enable()        {ADCCON3bits.DIGEN0;}
#define ADC1Enable()        {ADCCON3bits.DIGEN1;}
#define ADC2Enable()        {ADCCON3bits.DIGEN2;}  
#define ADC3Enable()        {ADCCON3bits.DIGEN3;}
#define ADC4Enable()        {ADCCON3bits.DIGEN4;}

#define ADCHSGlobalEdgeConversionStart()    {ADCCON3bits.GSWTRG = 1;}
#define ADCHSGlobalEdgeConversionStop()     {ADCCON3bits.GSWTRG = 0;}    
#define ADCHSGlobalLevelConversionStart()   {ADCCON3bits.GLSWTRG = 1;}     
#define ADCHSGlobalLevelConversionStop()    {ADCCON3bits.GLSWTRG = 0;}    

void ADC_Init();
uint8_t ReadFilterADC(uint8_t FilterAdd,uint16_t *Data);
         
#ifdef	__cplusplus
}
#endif

#endif	/* PIC32MK_ADC_H */

