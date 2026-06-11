#ifndef   __LPSS4ERROR_H__
#define   __LPSS4ERROR_H__

#include	"DigitalIO.h"
#include	"Utility.h"
#include	"SystemHandling.h"
#include    "../LPSS4Config/LPSS4HardwareProfile.h"

typedef enum
{
    //OK  
    ER_ok,
    //DELIVERY INTERLOCK  
    ER_Delivery,
    //OPTICS COVER INTERLOCK  
    ER_OPTICS_COVER,
    //HEAD 1 OVER TEMPERATURE  
    ER_HD1Overtemp,
    //HEAD 2 OVER TEMPERATURE  
    ER_HD2Overtemp,
    //HEAD 3 OVER TEMPERATURE 
    ER_HD3Overtemp,
    //HEAD 4 OVER TEMPERATURE  
    ER_HD4Overtemp,
    //SHG 1 OVER TEMPERATURE  
    ER_SHG1Overtemp,
    //THG 1 OVER TEMPERATURE  
    ER_THG1Overtemp,
    //SHG 2 OVER TEMPERATURE  
    ER_SHG2Overtemp,
    //THG 2 OVER TEMPERATURE  
    ER_THG2Overtemp,
    //HEAD 1 THERMISTOR OPEN  
    ER_HD1Open,
    //HEAD 2 THERMISTOR OPEN  
    ER_HD2Open,
    //HEAD 3 THERMISTOR OPEN  
    ER_HD3Open,
    //HEAD 4 THERMISTOR OPEN  
    ER_HD4Open,
    //SHG1 THERMISTOR OPEN  
    ER_SHG1Open,
    //THG1 THERMISTOR OPEN  
    ER_THG1Open,
    //SHG2 THERMISTOR OPEN  
    ER_SHG2Open,
    //THG2 THERMISTOR OPEN  
    ER_THG2Open,
    //EEPROM READ ERROR  
    ER_E2READ,
    //EEPROM WRITE ERROR  
    ER_E2WRITE,
    //HIGH CURRENT CABLE NOT CONNECTED  
    ER_HC_CABLE,
    //HEAD 1 RATE OF CHANGE OF TEMPERATURE EXCEED UPPER LIMIT 
    ER_HD1TempOverRate,
    //HEAD 2 RATE OF CHANGE OF TEMPERATURE EXCEED UPPER LIMIT  
    ER_HD2TempOverRate,
    //HEAD 3 RATE OF CHANGE OF TEMPERATURE EXCEED UPPER LIMIT  
    ER_HD3TempOverRate,
    //HEAD 4 RATE OF CHANGE OF TEMPERATURE EXCEED UPPER LIMIT  
    ER_HD4TempOverRate,
    //HEAD 1 THERMISTOR SHORT CIRCUIT  
    ER_HD1Short,
    //HEAD 2 THERMISTOR SHORT CIRCUIT  
    ER_HD2Short,
    //HEAD 3 THERMISTOR SHORT CIRCUIT  
    ER_HD3Short,
    //HEAD 4 THERMISTOR SHORT CIRCUIT  
    ER_HD4Short,
    //SHG1 THERMISTOR SHORT CIRCUIT  
    ER_SHG1Short,
    //THG1 THERMISTOR SHORT CIRCUIT  
    ER_THG1Short,
    //SHG2 THERMISTOR SHORT CIRCUIT  
    ER_SHG2Short,
    //THG2 THERMISTOR SHORT CIRCUIT  
    ER_THG2Short,
    //CAVITY OVER TEMPERATURE  
    ER_CavityOverTemp,
    //CAVITY OVER HUMIDITY  
    ER_CavityOverHumi,
    //CAVITY SENSOR COMMUNICATION LOST.  
    ER_CavitySenCommFault,
    //SHUTTER STATUS ERROR  
    ER_ShutterStat,
    //USER INTERFACE WATCH DOG TIME OUT  
    ER_UserIntfWDTOut,
    //HEAD 1 UNDER TEMPERATURE  
    ER_HD1Undertemp,
    //HEAD 2 UNDER TEMPERATURE  
    ER_HD2Undertemp,
    //HEAD 3 UNDER TEMPERATURE  
    ER_HD3Undertemp,
    //HEAD 4 UNDER TEMPERATURE  
    ER_HD4Undertemp,
    //SHG 1 UNDER TEMPERATURE  
    ER_SHG1Undertemp,
    //THG 1 UNDER TEMPERATURE  
    ER_THG1Undertemp,
    //SHG 2 UNDER TEMPERATURE  
    ER_SHG2Undertemp,
    //THG 2 UNDER TEMPERATURE  
    ER_THG2Undertemp,
    //CAVITY UNDER TEMPERATURE  
    ER_CavityMinTemp,
    //CAVITY UNDER HUMIDITY     
    ER_CavityUnderHumi,
    //SHUTTER STATUS ERROR  
    ER_EXTShutterStat,
    //INTERNAL COOLING GROUP OVER TEMPERATURE  
    ER_INTCGOverTemp,
    //INTERNAL COOLING GROUP SENSOR FAULT  
    ER_INTCGSenFault,
    //INTERNAL COOLING GROUP POWER FAULT  
    ER_INTCGOutPowerFault,
    //INTERNAL COOLING GROUP FLOW INTERRUPT  
    ER_INTCGFlowInterrupt,
    //INTERNAL COOLING GROUP WATER LEVEL WRONG  
    ER_INTCGLevInterlock,
    //INTERNLA COOLING GROUP COMMUNICATION FAULT  
    ER_INTCGCOMFault,
    //INTERNAL COOLING GROUP UNDER TEMPERATURE  
    ER_INTCGUnderTemp,
    //LASER DIODE DRIVER OVER TEMPERATURE  
    ER_LDDOverTemp,
    //LASER DIODE DRIVER LOAD FAULT
    ER_LDDLoadFault,
    //EXTERNAL COOLING GROUP FLOW INTERRUPT  
    ER_EXTCGFlowInterrupt,
    //EXTERNAL COOLING GROUP WATER LEVEL WRONG  
    ER_EXTCGLevInterlock,
    //end of the error
	ER_END           
}Errorindex;

typedef struct ERRORDesStruct
{
	const uint8_t ErrorNumber;
	/*---------------------------------------------------------------------------*/
	/*|Bit Position	|     7     |     6    |   5  |   4   |    3     |     2     |     1       |   0    |*/
	/*---------------------------------------------------------------------------*/
	/*|Description	| SHUTCLOSE | QDISABLE | Type | ReSet | ErrorImp | ENINTLOCK | Mask status | Active |*/
	/*---------------------------------------------------------------------------*/
	const uint8_t ErrorDefine;
	/*---------------------------------------------------------------*/
	/*|Bit Position	| 7  | 6  | 5  | 4  | 3  |    2    |   1    |   0    |*/
	/*---------------------------------------------------------------*/
	/*|Description	| NA | NA | NA | NA | NA | Service | Enable | Detect |*/
	/*---------------------------------------------------------------*/
	uint8_t	ErrorCtrlFlag;
	//uint8_t	enabled;
	const uint8_t *msg;
}_ERRORDesStruct;

#define	EActive		1
#define EUnMask		2
#define	EIntL		4
#define	EImp		8
#define	EReSet		16
#define	EType		32
#define	QDISABLE	64
#define	SHUTCLOSE	128


#define	EDetect		1
#define	EEnable		2
#define	EService	4

#define	ESTATREGSize 4
#if		ESTATREGSize<((ER_END/32)+1)
#error	"ESTATREGSize not enough"
#endif

#define	ErrorStart ER_ok+1	

#define EXTINTLOCKOPEN				{EXT_INTL_CTRL=0;}//EXT_INTL_CTRL = 0							//External interlock open
#define EXTINTLOCKCLOSE				{EXT_INTL_CTRL=1;}//EXT_INTL_CTRL = 1							//External interlock close

uint8_t ErrorValidCheck(uint8_t ErrorNo);
uint8_t ErrorSwitch(uint8_t ErrorNo, uint8_t ErrorStat);
uint8_t ErrorSwitchState(uint8_t ErrorNo, uint8_t *ErrorStat);
uint8_t ErrorDetectState();
uint8_t ErrorDetectSetup(uint8_t ErrorNo);
void ClearShutterCloseState();
void ClearQDisableState();
uint8_t ErrorDetectClear(uint8_t ErrorNo);
uint8_t SystemErrorState();
uint8_t ErrQTigerCanEnable();
uint8_t ErrShutterCanopen();
uint8_t ErrorReset();
uint8_t ErrorDisplay(uint8_t *DataBuffer,uint8_t Errorno,uint16_t Maxlength);
uint8_t ErrorStateRegDisplay(uint8_t *DataBuffer,uint16_t Maxlength);
uint8_t ErrorServiceRegDisplay(uint8_t *DataBuffer,uint16_t Maxlength);



#endif    // __SMSERROR_H__
