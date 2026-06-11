/* ************************************************************************** */
/** Descriptive File Name

  @Company
    Company Name

  @File Name
    filename.h

  @Summary
    Brief description of the file.

  @Description
    Describe the purpose of this file.
 */
/* ************************************************************************** */

#ifndef _DIGITALIO_H    /* Guard against multiple inclusion */
#define _DIGITALIO_H


#include "../Drivers/PIC32MK_outputComp.h"
#include "../Drivers/PIC32MK_gpio.h"

/* ************************************************************************** */
/* ************************************************************************** */
/* Section: Included Files                                                    */
/* ************************************************************************** */
/* ************************************************************************** */

/* This section lists the other files that are included in this file.
 */

/* TODO:  Include other files here if needed. */


/* Provide C++ Compatibility */
#ifdef __cplusplus
extern "C" {
#endif


#define PWMPeriod               40000
#define PWMMFactor              (PWMPeriod/100)
#define PWMMONMargen            ((PWMPeriod*99)/100)    
#define	PWMPRESCALE                 TMR_B_C_1_1					
#define CurrentPWMConfig(x,z)		{OC2CONFIG(OC_PWM_WOFAULT);OC3CONFIG(OC_PWM_WOFAULT);OC4CONFIG(OC_PWM_WOFAULT);OC5CONFIG(OC_PWM_WOFAULT);OC6CONFIG(OC_PWM_WOFAULT);OC7CONFIG(OC_PWM_WOFAULT);OC10CONFIG(OC_PWM_WOFAULT);OC11CONFIG(OC_PWM_WOFAULT);OC14CONFIG(OC_PWM_WOFAULT);OCTIMERCONFIG(x,z);}
#define CurrentPWMTimerStart()		OCTIMERSTART()
  
#define HVPSLEDRedDuty(x)			{OC4OUTCOMPARE(x);OC4OUTCOMPARESECOND(x);}	
#define	HVPSLEDRedStart()           OC4START()
#define	HVPSLEDRedStop()            OC4STOP()  
    
#define HVPSLEDGreenDuty(x)			{OC3OUTCOMPARE(x);OC3OUTCOMPARESECOND(x);}	
#define	HVPSLEDGreenStart()         OC3START()
#define	HVPSLEDGreenStop()          OC3STOP()
    
#define HVPSLEDBlueDuty(x)			{OC5OUTCOMPARE(x);OC5OUTCOMPARESECOND(x);}	
#define	HVPSLEDBlueStart()          OC5START()
#define	HVPSLEDBlueStop()           OC5STOP()     
    
    
    
#define ChilLEDRedDuty(x)			{OC10OUTCOMPARE(x);OC10OUTCOMPARESECOND(x);}	
#define	ChilLEDRedStart()           OC10START()
#define	ChilLEDRedStop()            OC10STOP()  
    
#define ChilLEDGreenDuty(x)			{OC2OUTCOMPARE(x);OC2OUTCOMPARESECOND(x);}	
#define	ChilLEDGreenStart()         OC2START()
#define	ChilLEDGreenStop()          OC2STOP()
    
#define ChilLEDBlueDuty(x)			{OC6OUTCOMPARE(x);OC6OUTCOMPARESECOND(x);}	
#define	ChilLEDBlueStart()          OC6START()
#define	ChilLEDBlueStop()           OC6STOP()
    
    
#define HeadLEDRedDuty(x)			{OC7OUTCOMPARE(x);OC7OUTCOMPARESECOND(x);}	
#define	HeadLEDRedStart()           OC7START()
#define	HeadLEDRedStop()            OC7STOP()  
    
#define HeadLEDGreenDuty(x)			{OC11OUTCOMPARE(x);OC11OUTCOMPARESECOND(x);}	
#define	HeadLEDGreenStart()         OC11START()
#define	HeadLEDGreenStop()          OC11STOP()
    
#define HeadLEDBlueDuty(x)			{OC14OUTCOMPARE(x);OC14OUTCOMPARESECOND(x);}	
#define	HeadLEDBlueStart()          OC14START()
#define	HeadLEDBlueStop()           OC14STOP()


//#include "EEPROMInterface.h"
//#include "SMSERROR.h"

#define OUTPUT			1
#define INPUT			0
    
#define LEDON			100
#define LEDOFF			0  
    
#define COMMON_ANODE
//#define COMMON_CATHODE
// TRI Color LEDs Control signal
#ifdef COMMON_CATHODE
#ifdef COMMON_ANODE
error "Double define for LED common Type"
#else    
#define FRONTLED_EN()           {FRONTLED_COM=0;}  
    
#define HVPSREDLEDBRI(x)        {HVPSLEDRedDuty(x*400);}
#define HVPSBLUELEDBRI(x)       {HVPSLEDBlueDuty(x*400);}
#define HVPSGREENLEDBRI(x)      {HVPSLEDGreenDuty(x*400);}
#define HVPSLED_OFF()           {HVPSREDLEDBRI(LEDOFF);HVPSBLUELEDBRI(LEDOFF);HVPSGREENLEDBRI(LEDOFF);}  

#define CHILREDLEDBRI(x)        {ChilLEDRedDuty(x*400);}
#define CHILBLUELEDBRI(x)       {ChilLEDBlueDuty(x*400);}
#define CHILGREENLEDBRI(x)      {ChilLEDGreenDuty(x*400);}
#define CHILLED_OFF()           {CHILREDLEDBRI(LEDOFF);CHILBLUELEDBRI(LEDOFF);CHILGREENLEDBRI(LEDOFF);}
    
#define HEADREDLEDBRI(x)        {HeadLEDRedDuty(x*400);} 
#define HEADBLUELEDBRI(x)       {HeadLEDBlueDuty(x*400);}
#define HEADGREENLEDBRI(x)      {HeadLEDGreenDuty(x*400);}
#define HEADLED_OFF()           {HEADREDLEDBRI(LEDOFF);HEADBLUELEDBRI(LEDOFF);HEADGREENLEDBRI(LEDOFF);}   
#endif
#else

#ifdef COMMON_ANODE   
#define FRONTLED_EN()       {FRONTLED_COM=1;}
    
#define HVPSREDLEDBRI(x)        {HVPSLEDRedDuty(40000-(x*400));}
#define HVPSBLUELEDBRI(x)       {HVPSLEDBlueDuty(40000-(x*400));}
#define HVPSGREENLEDBRI(x)      {HVPSLEDGreenDuty(40000-(x*400));}
#define HVPSLED_OFF()           {HVPSREDLEDBRI(LEDOFF);HVPSBLUELEDBRI(LEDOFF);HVPSGREENLEDBRI(LEDOFF);}  

#define CHILREDLEDBRI(x)        {ChilLEDRedDuty(40000-(x*400));}
#define CHILBLUELEDBRI(x)       {ChilLEDBlueDuty(40000-(x*400));}
#define CHILGREENLEDBRI(x)      {ChilLEDGreenDuty(40000-(x*400));}
#define CHILLED_OFF()           {CHILREDLEDBRI(LEDOFF);CHILBLUELEDBRI(LEDOFF);CHILGREENLEDBRI(LEDOFF);}
    
#define HEADREDLEDBRI(x)        {HeadLEDRedDuty(40000-(x*400));} 
#define HEADBLUELEDBRI(x)       {HeadLEDBlueDuty(40000-(x*400));}
#define HEADGREENLEDBRI(x)      {HeadLEDGreenDuty(40000-(x*400));}
#define HEADLED_OFF()           {HEADREDLEDBRI(LEDOFF);HEADBLUELEDBRI(LEDOFF);HEADGREENLEDBRI(LEDOFF);}
    
#else
error "Define the LED common Type"
#endif
#endif

#define HVPS_LED                                1
#define CHIL_LED                                2
#define HEAD_LED                                3

#define REDLED                                  1
#define GREENLED                               	2
#define BLUELED                              	3

#define LEDNOChange                             0
#define LEDONConu                               1
#define LEDOFFConu                              2
#define LEDBlinkConu                            3
#define LEDONLimit                              4
#define LEDOFFLimit                             5
#define LEDBlinkLimit                           6
#define LEDMAXONOFFTime                         250

typedef struct LEDCtrl
{
    uint8_t   Type;													//Start charachter
    uint8_t  Ontime;
    uint8_t  Offtime;
	uint8_t  CtrlONTimeCnt;
	uint8_t  CtrlOFFTimeCnt;
	uint8_t  CtrlBlinkCnt;
}_LEDCtrlStru;


void TriLEDInit();
void TriLEDService();
//void REDLEDService();
//uint8_t SetUPTriLEDService(uint8_t LED, uint8_t LEDColor,uint8_t OperType,uint8_t LEDOnTime,uint8_t LEDOffTime,uint8_t LEDBlinkCnt);
void TRILEDServicePeriod();
uint8_t TRILEDServicePeriodStatus();
void TRILEDServicePeriodStart();
void HVPSWhiteLEDON();
void HVPSRedLEDON();
void HVPSRedLEDBlink();
void HVPSBlueLEDON();
void HVPSBlueLEDBlink();
void HVPSGreenLEDON();
void HVPSGreenLEDBlink();
void HVPSYellowLEDON();
void HVPSYellowLEDBlink();
void CHILWhiteLEDON();
void CHILRedLEDON();
void CHILRedLEDBlink();
void CHILBlueLEDON();
void CHILBlueLEDBlink();
void CHILGreenLEDON();
void CHILGreenLEDBlink();
void CHILYellowLEDON();
void CHILYellowLEDBlink();
void HEADWhiteLEDON();
void HEADRedLEDON();
void HEADRedLEDBlink();
void HEADBlueLEDON();
void HEADBlueLEDBlink();
void HEADGreenLEDON();
void HEADGreenLEDBlink();
void HEADYellowLEDON();
void HEADYellowLEDBlink();

uint8_t SetUPTriLEDService(uint8_t LED, uint8_t LEDColor,uint8_t OperType,uint8_t LEDOnTime,uint8_t LEDOffTime,uint8_t LEDBlinkCnt, uint8_t LEDBrightness);

#ifdef __cplusplus
}
#endif

#endif /* _EXAMPLE_FILE_NAME_H */

/* *****************************************************************************
 End of File
 */
