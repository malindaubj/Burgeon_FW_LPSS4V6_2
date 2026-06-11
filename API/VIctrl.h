#ifndef __CAVITYENVMON_H
#define __CAVITYENVMON_H

#include    "../Drivers/PIC32MK_CDAC.h"
#include    "Utility.h"
#include    "../LPSS4Config/LPSS4Config.h"
#include    "../Core/Device/MICROCHIP/PIC32MK/Include/toolchain_specifics.h"
#include    "../Drivers/PIC32MK_adc.h"
#include    "../Drivers/PIC32MK_timer_B_C.h"
#include    "../Drivers/PIC32MK_OutputComp.h"
#include    "../Drivers/plib_evic.h"
#include    "../Drivers/PIC32MK_GPIO.h"
#include    "LPSS4ERROR.h"

#define ADCVDDVoltage       3.3
#define VIDACMAXVoltage     2.5             //opamp used 4x to get 10V max
#define DACMaxValue         4095
#define VIDACFactorMin      3000            //for 2.5V DAC count minimum for 12bit
#define MaximumDACCNTVAlue  4095            //for 12bit dac

#define	DefaultMaxVoltage   150
#define	DefaultMaxCurrent   250
#define	AdjMaxVoltage       198
#define	AdjMaxCurrent       330
#define	MaxFirePulseRate    1000
#define	MinFirePulseRate    10
#define	MaxFirePulseWidth   500
#define	MinFirePulseWidth   100
#define MaxQDelay           500
#define MinQDelay           50
#define MaxQPulseWidth      500
#define MinQPulseWidth      10
#define MaxQDivision        1000
#define MinQDivision        1
#define MinQDelayStep       10
#define MaxQDelaySetp       500
#define VIPulseSampDlyCnt   3000

//set the reference voltage as AVDD,the DAC as 0V,Enable the output and module
#define VoltageCTRLInit()       {CDAC1REFSEL(REFHAVDD);CDAC1DATA(0);CDAC1OUTEN();CDAC1EN();}
#define VoltageData(x)          CDAC1DATA(x)

//set the reference voltage as AVDD,the DAC as 0V,Enable the output and module
#define CurrentCTRLInit()       {CDAC3REFSEL(REFHAVDD);CDAC3DATA(0);CDAC3OUTEN();CDAC3EN();}
#define CurrentData(x)          CDAC3DATA(x)

#define LDDActualVOut           ADCFilter1
#define LDDActualIOut           ADCFilter2

#define LDDTempFaultMask        IOBIT5      //pin 5 assign to temp fault
#define LDDLoadFaultMask        IOBIT2      //pin 2 assign to load fault

//#define LDDFaultDetectInit()    {IOPORTDCNCONFIG(CNLEVLDETECT|CN_IDEL_STOP);IOPORTDCNLEVLPEDGEEN(0x00000024);IOPORTDCNNEDGEEN(0x00000024);IOPORTDCNINTPRIORITY(6);IOPORTDCNINTSUBPRIORITY(3);IOPORTDCNCLRINTFLAG();IOPORTDCNEN();IOPORTDCNINTEN();}
//#define LDDFaultFlagCLR()       {IOPORTDCNCLRINTFLAG();}
//#define LDDFaultINTDis()        {IOPORTDCNINTDIS();IOPORTDCNCLRINTFLAG();}
//#define LDDFaultStat()          IOPORTDINPSTATREAD();

//pin 5 assign to LDD over temperature fault
#define LDDOverTempIntlk()          LDDTEMPFAULT
//pin 2 assign to LDD Load fault
#define LDDLoadFaultIntlk()         LDDLOADFAULT 

#define LDDOverTempClose              0
#define LDDOverTempCloseWait          1
#define LDDOverTempCloseOpenTran      2
#define LDDOverTempOpen               3
#define LDDOverTempOpenWait           4
#define LDDOverTempOpenCloseTran      5

#define LDDLoadFaultClose              0
#define LDDLoadFaultCloseWait          1
#define LDDLoadFaultCloseOpenTran      2
#define LDDLoadFaultOpen               3
#define LDDLoadFaultOpenWait           4
#define LDDLoadFaultOpenCloseTran      5

//timer9 assign to that with generate 50us delay
#define VICtrlVIReadTmrInit()   {TMR9CONFIG(TMR_B_C_1_1|TMR_B_C_IDEL_STOP);TMR9PERIOD(VIPulseSampDlyCnt);TMR9INTPRIORITY(4);TMR9INTSUBPRIORITY(1);TMR9INTERRUPTEN();}
#define VICtrlVIReadTmrStart()  {TMR9RESET();TMR9START();}
#define VICtrlVIReadTmrStop()   {TMR9STOP();TMR9CLRINTFLAG();}

//Fire pulse generation configuration
#define FirePulseFormerInit()   {TMR6CONFIG(TMR_B_C_1_1|TMR_B_C_IDEL_STOP|TMR_B_C_32_BIT);TMR6MODE32INTERRUPTDIS();OC8CONFIG(OC_CNT_PULSE|OC_IDEL_STOP|OC_32_BIT|OC_Y_TIMER_BIT);OC8INTERRUPTDIS();}
#define FireDutyStartCnt(x)     OC8OUTCOMPARE(x)
#define FireDutyEndCnt(x)       OC8OUTCOMPARESECOND(x)
#define	FirePulsePeriod(x)	TMR6PERIOD(x)
#define FirePulseStart()        {TMR6RESET();TMR6START();OC8START();}
#define FirePulseStop()         {OC8STOP();TMR6STOP();}
#define FireTimerRead()         TMR6READ()
#define FireCaptureINTEnable()  {EXTINT3EDGE(EXTINTRISINGEDGE);EXTINT3PRIORITY(7);EXTINT3SUBPRIORITY(3);EXTINT3CLRINTFLAG();EXTINT3EN();}
#define FireCaptureINTDisable() {EXTINT3DIS();EXTINT3CLRINTFLAG();}
#define FireCaptureINTCLRFLAG() {EXTINT3CLRINTFLAG();}
#define	FirePulseDelayStart     3000

//Q pulse generation configuration
#define QPulseFormerInit()   	{TMR4CONFIG(TMR_B_C_1_1|TMR_B_C_IDEL_STOP|TMR_B_C_32_BIT);TMR4MODE32INTERRUPTDIS();OC1CONFIG(OC_SINGLE_PULSE|OC_IDEL_STOP|OC_32_BIT|OC_Y_TIMER_BIT);OC1INTERRUPTDIS();}
#define QDutyStartCnt(x)     	OC1OUTCOMPARE(x)
#define QDutyEndCnt(x)       	{OC1OUTCOMPARESECOND(x);TMR4PERIOD(x)}
#define QPulseStart()        	{TMR4RESET();TMR4START();OC1START();}
#define QPulseStop()        	{OC1STOP();TMR4STOP();}

//Close the LDD interlock with the GND
#define LDDINTLClose()          {LDD_INTL_CTRL=1;}
//Open the LDD interlock with the GND
#define LDDINTLOpen()           {LDD_INTL_CTRL=0;}

//Laser Diode driver enable
#define LDDENABLE()             {LDDENABLECTRL=1;}  
//Laser Diode driver Disable
#define LDDDISABLE()            {LDDENABLECTRL=0;}

//Internal fire source
#define INTERFIRESOURCESEL()       {FIRE_SOURCE_SEL=1;}  
//External fire source
#define EXTFIRESOURCESEL()         {FIRE_SOURCE_SEL=0;}
//fire source status
#define FIRESOURCESEL             FIRE_SOURCE_SEL           


//Fire source Enable
#define FIRESOURCEENABLE()          {FIRE_SOURCE_EN=0;}  
//Fire source Disable
#define FIRESOURCEDISABLE()         {FIRE_SOURCE_EN=1;}

//Internal QSW source
#define INTERQSWSOURCESEL()         {QSW_SOURCE_SEL=1;}  
//External QSW source
#define EXTQSWSOURCESEL()           {QSW_SOURCE_SEL=0;}
//QSW source status
#define QSWSOURCESEL                QSW_SOURCE_SEL 

//QSW source Enable
#define QSWSOURCEENABLE()          {QSW_SOURCE_EN=0;}  
//QSW source Disable
#define QSWSOURCEDISABLE()         {QSW_SOURCE_EN=1;}

//Internal QSW Gate source
#define INTERQSWGATESEL()         {QSW_GATE_SEL=1;}  
//External QSW Gate source
#define EXTQSWGATESEL()           {QSW_GATE_SEL=0;}
//QSW source status
#define QSWGATESEL                QSW_GATE_SEL 


void VIctrlInit();
uint16_t ReadMaxCtrlVoltage();
uint8_t SetMaxCtrlVoltage(uint16_t TempMaxVoltage);
uint16_t ReadMaxCtrlCurrent();
uint8_t SetMaxCtrlCurrent(uint16_t TempMaxCurrent);
uint16_t ReadCtrlSetOutCurrent();
uint8_t SetCtrlOutCurrent(uint16_t TempCurrent);
uint16_t ReadCtrlSetOutVoltage();
uint8_t SetCtrlOutVoltage(uint16_t TempVoltage);
uint16_t ReadVIDACFactor();
uint8_t SetVIDACFactor(uint16_t TempFactor);
void StartVIOut();
void StopVIOut();
void StartPulsing();
void StopPulsing();
void LDDOutEnable();
void LDDOutDisable();
void QTRIOutEnable();
void QTRIOutDisable();
uint16_t ReadLDDActualVOut();
uint16_t ReadLDDActualIOut();
uint16_t ReadLDDLastVPulseOut();
uint16_t ReadLDDLastIPulseOut();
uint16_t ReadInternalFirePulseRate();
uint8_t SetInternalFirePulseRate(uint16_t TempRate);
uint32_t ReadInternalFirePulseWidth();
uint8_t SetInternalFirePulseWidth(uint32_t TempWidth);
uint32_t ReadInternalQTriDelay();
uint8_t SetInternalQTriDelay(uint32_t TempQDelay);
uint32_t ReadInternalQPulseWidth();
uint8_t SetInternalQPulseWidth(uint32_t TempWidth);
uint16_t ReadInternalQDivision();
uint8_t SetInternalQDivision(uint16_t TempDivision);
uint32_t ReadInternalQTriDelayStep();
uint8_t SetInternalQTriDelayStep(uint32_t TempQDelaystep);
uint8_t ReadInternalQRampMode();
uint8_t SetInternalQRampMode(uint8_t Temp);
uint8_t ReadFireSource();
uint8_t SetFireSource(uint8_t Temp);
uint8_t ReadQSWSource();
uint8_t SetQSWSource(uint8_t Temp);
uint8_t SetLDDOverTempEn(uint8_t Stat);
uint8_t ReadLDDOverTempEnState();
void LDDOverTempSampleThresholdChange(uint8_t Thresholdcnt);
uint8_t LDDOverTempSampleThresholdRead();
void LDDOverTempIntlkService();
uint8_t LDDLoadFaultMonStatRead();
uint8_t SetLDDLoadFaultEn(uint8_t Stat);
uint8_t ReadLDDLoadFaultEnState();
void LDDLoadFaultSampleThresholdChange(uint8_t Thresholdcnt);
uint8_t LDDLoadFaultSampleThresholdRead();
void LDDLoadFaultIntlkService();

#endif /* __CAVITYENVMON_H */