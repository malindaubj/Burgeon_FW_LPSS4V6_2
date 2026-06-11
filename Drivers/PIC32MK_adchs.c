#include "PIC32MK_adc.h"

void ADC_Init()
{
    //ADC output is integer|12 bit for ADC7|ADC OFF|Disable in Idel mode|No Charge Pump|No DMA SYNC|
    //NO Peripheral SYNC|No IRQ address shift|DMA deapth 2    //
    ADCCON1     =   0x00602600;
    //Load the calibration data to the 
    ADC0CFG     =   DEVADC0; 
    ADC1CFG     =   DEVADC1;
    //CVD 0 capacitor|Sample time 7TADfor ADC7|No Band gap ready & error interrupt|No end of scan interrupt|
    //No early interrupt request for ADC7|Early period 1ADC clock|6 clock division from the source
    ADCCON2     =   0x00050003;
    //system clock|Clock divider 0|Disable the All ADC|VFERH=AVDD,VREFL=AVSS|
    //Trigger is not block|SFR update ready interrupt is disable|ADC7 Sampling disable|
    //individual ADC Trigger off|Global level software trigger on|Global software trigger off.
    ADCCON3     =   0x00000080;
    //ADC5=AN5|ADC4=AN4|ADC3=AN3|ADC2=AN2|ADC1=AN1|ADC0=AN0|Pre-Synchronized to trigger all ADC disable|
    //Synchronized to sample all ADC disable
    ADCTRGMODE  =   0x00000000;
    //Single Ended unsigned ADC mode for all channel
    ADCIMCON1   =   0x00000000;
    ADCIMCON2   =   0x00000000; 
    ADCIMCON3   =   0x00000000;
    ADCIMCON4   =   0x00000000;
    //Disable all global interrupt for all channel
    ADCGIRQEN1  =   0x00000000;
    ADCGIRQEN2  =   0x00000000;
    //Disable the ADC common scan for all chanel
    ADCCSS1     =   0x00000000;
    ADCCSS2     =   0x00000000;
    //clear all ADC data ready for each channel 
    ADCDSTAT1   =   0x00000000;  
    ADCDSTAT2   =   0x00000000;
    //disable the comparator ADC channel conversion process
    ADCCMPEN1   =   0x00000000;
    ADCCMPEN2   =   0x00000000;
    ADCCMPEN3   =   0x00000000;
    ADCCMPEN4   =   0x00000000;
    //set the comparator limit as 0
    ADCCMP1     =   0x00000000;
    ADCCMP2     =   0x00000000;
    ADCCMP3     =   0x00000000;
    ADCCMP4     =   0x00000000;
    //Disable the Digital comparator|Disable the comparator event generation and mode|disable the comparator interrupt
    ADCCMPCON1  =   0x00000000;
    ADCCMPCON2  =   0x00000000;
    ADCCMPCON3  =   0x00000000;
    ADCCMPCON4  =   0x00000000;
    //Set the trigger source as Software level trigger for ADC0,ADC1 other 
    ADCTRG1     =   0x00000202; 
    ADCTRG2     =   0x00000000;
    ADCTRG3     =   0x00000000;
    ADCTRG4     =   0x00000000;
    ADCTRG5     =   0x00000000;
    ADCTRG6     =   0x00000000;
    ADCTRG7     =   0x00000000;
    //Set the AN0, AN1 as a level trigger
    ADCTRGSNS   =   0x00000003;
    //DMA is disabled|DMA interrupt disable
    ADCDSTAT    =   0x00000000;
    //No need the DMA base address
    ADCCNTB     =   0x00000000;
    ADCDMAB     =   0x00000000;    
    //No need the ISR base address
    ADCBASE     =   0x00000000;
    //Early period 1ADC clock|12bit resolution|Data save in DMA disable|
    //4 clock division from the source for ADC0|Sample time 7TADfor ADC0
    ADC0TIME    =   0x03020005;
    //Early period 1ADC clock|12bit resolution|Data save in DMA disable|
    //4 clock division from the source for ADC1|Sample time 7TADfor ADC1
    ADC1TIME    =   0x03020005;
    //Early period 1ADC clock|12bit resolution|Data save in DMA disable|
    //6 clock division from the source for ADC2|Sample time 7TADfor ADC2
    ADC2TIME    =   0x03000005;
    //Early period 1ADC clock|12bit resolution|Data save in DMA disable|
    //6 clock division from the source for ADC3|Sample time 7TADfor ADC3
    ADC3TIME    =   0x03000005;
    //Early period 1ADC clock|12bit resolution|Data save in DMA disable|
    //6 clock division from the source for ADC4|Sample time 7TADfor ADC4
    ADC4TIME    =   0x03000005;
    //Early period 1ADC clock|12bit resolution|Data save in DMA disable|
    //6 clock division from the source for ADC5|Sample time 7TADfor ADC5
    ADC5TIME    =   0x03000005;
    //disable all early interrupt
    ADCEIEN1    =   0x00000000;
    ADCEIEN2    =   0x00000000;
    ADCEISTAT1  =   0x00000000;
    ADCEISTAT2  =   0x00000000;  
    //Enable the digital filter|16 bit data type|8 sample Average|Disable the filter ready interrupt
    //Assign ADC0
    ADCFLTR1    =   0xE8000000;
    //Enable the digital filter|16 bit data type|8 sample Average|Disable the filter ready interrupt
    //Assign ADC1
    ADCFLTR2    =   0xE8010000;      
    //Disable the digital filter|16 bit data type|8 sample Average|Disable the filter ready interrupt
    //Assign ADC0
    ADCFLTR3    =   0x68000000;    
    //Disable the digital filter|16 bit data type|8 sample Average|Disable the filter ready interrupt
    //Assign ADC0
    ADCFLTR4    =   0x68000000;
    /* Turn ON ADC */
    ADCCON1Enable();
    // Wait until the reference voltage is ready
    while(!ADCVREFREADY());
    // Wait if there is a fault with the reference voltage
    while(ADCVREFFAULTSTAT());
    
    //Set the wake up clock as 16|disable the wake up interrupt|Enable the ADC0,ADC1 for bias
    ADCANCON    =   0x00000003;
    // Wait until ADC is ready    
    while((ADCANCON&0x00000300)!=0x00000300); 
    // Enable ADC0,ADC1
    ADCCON3     |=  0x00030000;   
}

uint8_t ReadFilterADC(uint8_t FilterAdd,uint16_t *Data)
{
    uint32_t    TempData;
    uint16_t    TempData2;
    
    //clear the buffer
    *Data   =   0;
    //get the data from the filter out
    switch(FilterAdd)
    {
        case ADCFilter1:
            TempData=ADCFLTR1;
            break;
            
        case ADCFilter2:
            TempData=ADCFLTR2;
            break;
            
        case ADCFilter3:
            TempData=ADCFLTR3;
            break;            
            
        case ADCFilter4:
            TempData=ADCFLTR4;
            break;
            
        default:
            //indicate there is no new data
            return 0;
    }
    
    //check that data ready in the filter output buffer
    if(TempData&0x01000000)
    {
        //load the data to the buffer
        TempData2   =   (uint16_t)TempData;
        *Data       =   TempData2;
        //indicate the there is a new data 
        return 1;
    }
    
    //indicate there is no new data
    return 0;
    
}