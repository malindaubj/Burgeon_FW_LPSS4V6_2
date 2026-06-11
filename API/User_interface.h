#ifndef	__USER_INTERFACE_H_
#define	__USER_INTERFACE_H_

#include    "../Drivers/PIC32MK_uart.h"
#include    "Utility.h"
#include    "../LPSS4Config/LPSS4Config.h"
#include    "CG_control.h"
#include    "VIctrl.h"
#include    "LPSS4ERROR.h"
#include    "SMS_interface.h"
#include    "../Core/Device/MICROCHIP/PIC32MK/Include/toolchain_specifics.h"

/************************** PRIVATE DEFINTIONS *************************/
#define	_User_UART		UART_4
#define	_User_UART_BaudRate	115200
#define	_User_UART_CharWidth    UART_DATABIT_8
#define	_User_UART_Parity       UART_PARITY_NONE
#define	_User_UART_Stopbit	UART_STOPBIT_1
#define _User_Int_IPL           3

#if (_User_Int_IPL == 1)
#define UserRX_InterruptHandler __ISR(_UART4_RX_VECTOR,IPL1SOFT) UART4RX_InterruptHandler  
#define UserTX_InterruptHandler __ISR(_UART4_TX_VECTOR,IPL1SOFT) UART4TX_InterruptHandler
#define UserFAULT_InterruptHandler __ISR(_UART4_FAULT_VECTOR,IPL1SOFT) UART4FAULT_InterruptHandler
#elif (_User_Int_IPL == 2)
#define UserRX_InterruptHandler __ISR(_UART4_RX_VECTOR,IPL2SOFT) UART4RX_InterruptHandler  
#define UserTX_InterruptHandler __ISR(_UART4_TX_VECTOR,IPL2SOFT) UART4TX_InterruptHandler
#define UserFAULT_InterruptHandler __ISR(_UART4_FAULT_VECTOR,IPL2SOFT) UART4FAULT_InterruptHandler
#elif (_User_Int_IPL == 3)
//#define UserRX_InterruptHandler __ISR(_UART4_RX_VECTOR,IPL3AUTO) UART4RX_InterruptHandler  
//#define UserTX_InterruptHandler __ISR(_UART4_TX_VECTOR,IPL3AUTO) UART4TX_InterruptHandler
//#define UserFAULT_InterruptHandler __ISR(_UART4_FAULT_VECTOR,IPL3AUTO) UART4FAULT_InterruptHandler
#elif (_User_Int_IPL == 4)
#define UserRX_InterruptHandler __ISR(_UART4_RX_VECTOR,IPL4SOFT) UART4RX_InterruptHandler  
#define UserTX_InterruptHandler __ISR(_UART4_TX_VECTOR,IPL4SOFT) UART4TX_InterruptHandler
#define UserFAULT_InterruptHandler __ISR(_UART4_FAULT_VECTOR,IPL4SOFT) UART4FAULT_InterruptHandler
#elif (_User_Int_IPL == 5)
#define UserRX_InterruptHandler __ISR(_UART4_RX_VECTOR,IPL5SOFT) UART4RX_InterruptHandler  
#define UserTX_InterruptHandler __ISR(_UART4_TX_VECTOR,IPL5SOFT) UART4TX_InterruptHandler
#define UserFAULT_InterruptHandler __ISR(_UART4_FAULT_VECTOR,IPL5SOFT) UART4FAULT_InterruptHandler
#elif (_User_Int_IPL == 6)
#define UserRX_InterruptHandler __ISR(_UART4_RX_VECTOR,IPL6SOFT) UART4RX_InterruptHandler  
#define UserTX_InterruptHandler __ISR(_UART4_TX_VECTOR,IPL6SOFT) UART4TX_InterruptHandler
#define UserFAULT_InterruptHandler __ISR(_UART4_FAULT_VECTOR,IPL6SOFT) UART4FAULT_InterruptHandler
#elif (_User_Int_IPL == 7)
#define UserRX_InterruptHandler __ISR(_UART4_RX_VECTOR,IPL7SOFT) UART4RX_InterruptHandler  
#define UserTX_InterruptHandler __ISR(_UART4_TX_VECTOR,IPL7SOFT) UART4TX_InterruptHandler
#define UserFAULT_InterruptHandler __ISR(_UART4_FAULT_VECTOR,IPL7SOFT) UART4FAULT_InterruptHandler
#else
#error "Invalid User Interrupt priority Level"
#endif

#define UserRXIntEnable()       UART4RXINTENABLE()
#define UserRXIntDisable()      UART4RXINTDISABLE()
#define UserRXIntFlagClr()      UART4RXINTFLAGCLR()
#define UserINTIPL(x)           UART4INTIPL(x)
#define UserTXIntEnable()       UART4TXINTENABLE()
#define UserTXIntDisable()      UART4TXINTDISABLE()
#define UserTXIntFlagClr()      UART4TXINTFLAGCLR()
#define UserFaultIntEnable()    UART4FAULTINTENABLE()
#define UserFaultIntDisable()   UART4FAULTINTDISABLE()
#define UserFaultIntFlagClr()   UART4FAULTINTFLAGCLR()

//#define	_User_IRQ			UART3_IRQn
//#define	_User_IRQHander		UART3_IRQHandler
#define	UserDataFIFODep			UART_FIFO_DEP

#define UserRXDataFIFOLvl       UART_RX_FIFO_1_TRG          //UART_RX_FIFO_1_2_TRG
#define UserTXDataFIFOLvl       UART_TX_FIFO_BUF_EMPTY

#define UserBaudRate(x)         UART4BAUDRATE(x) 
#define UserConfig(x)           UART4CONFIG(x)
#define UserTRIGGERSET(x)       UART4TRIGGERSET(x)

#define	UserRXLineStatus()      UART4RXLINESTATUS()
#define UserTXLineStatus()      UART4TXLINESTATUS()
#define	UserRXByte()            UART4RXBYTE()
#define	UserTXByte(x)           UART4TXBYTE(x)
#define	UserErrorREset()        UART4ERRORRESET()
#define	UserInterfaceEnable()   UART4ENABLE()
#define	UserInterfaceDisable()  UART4DISABLE()
#define UserRXIntEnable()       UART4RXINTENABLE() 
#define UserRXIntDisable()      UART4RXINTDISABLE()
#define UserTXIntEnable()       UART4TXINTENABLE() 
#define UserTXIntDisable()      UART4TXINTDISABLE()
#define UserFAULTIntEnable()    UART4FAULTINTENABLE() 
#define UserFAULTIntDisable()   UART4FAULTINTDISABLE()
#define UserTXOperStat()        UART4TXOPERSTAT()

#define	UserBufSize			256
//#define UserTXBufSize   UserRXBufSize
#define	UserCmdCount		2
#define	UserStartCharCount	1
#define	UserMinPacketSize	5
#define	UserParameterSize	(UserBufSize - UserCmdCount-UserStartCharCount)

#define	UserRXStartChar		':'
#define	UserRXEndChar		'\n'
#define	UserRXPreEndChar	'\r'
#define	USERSEPARATORCHAR	','

#define	UserTXStartChar		'>'
#define	UserTXEndChar		'\n'
#define	UserTXPreEndChar	'\r'
#define	UserWrongCMDChar	'!'

#define	UserHexStartChar	':'
#define	UserHexPreEndChar	'\r'
#define	UserHexEndChar		'\n'

#define	ResponseMask		0x80
#define	StateMask           0x3F

#define	DecimalPoint		'.'

#define	SMSAddress          0
#define	PYRO3Address		3
#define	PYRO4Address		4


#define	ComInitstate		0
#define	ComExeStat          1
#define	WaitReBoot          2
#define SMSComWait          (5|ResponseMask)
#define CGComWait           (6|ResponseMask)
//#define	FlashReadTX		(3|ResponseMask)
//#define	MonDataTX		(4|ResponseMask)
//#define	PYRO3ComWait		(5|ResponseMask)
//#define	PYRO4ComWait		(6|ResponseMask)

//command char concatenate
#define	CMDCONCATENATE(CMD1,CMD2)	(CMD1<<8)|CMD2							

//shutter control  
#define SH (('S')<<8)|('H')
//External shutter control  
#define S1 (('S')<<8)|('1')
//version command  
#define VE (('V')<<8)|('E')
//reboot the system  
#define RB (('R')<<8)|('B')
//Read the head1 temperature  
#define H1 (('H')<<8)|('1')
//Read the head2 temperature  
#define H2 (('H')<<8)|('2')
//Read the head3 temperature  
#define H3 (('H')<<8)|('3')
//Read the head4 temperature  
#define H4 (('H')<<8)|('4')
//Read the Rate head1 temperature  
#define R1 (('R')<<8)|('1')
//Read the Rate head2 temperature  
#define R2 (('R')<<8)|('2')
//Read the Rate head3 temperature  
#define R3 (('R')<<8)|('3')
//Read the Rate head4 temperature  
#define R4 (('R')<<8)|('4')
//Read the SHG1 temperature  
#define X1 (('X')<<8)|('1')
//Read the THG1 temperature  
#define X2 (('X')<<8)|('2')
//Read the SHG2 temperature  
#define X3 (('X')<<8)|('3')
//Read the THG2 temperature  
#define X4 (('X')<<8)|('4')
//List Max temperature for thermistor  
#define ZT (('Z')<<8)|('T')
//List Min temperature for thermistor  
#define ZL (('Z')<<8)|('L')
//Load the Max rate of change of temperature  
#define ZR (('Z')<<8)|('R')
//Read the cavity temperature  
#define CT (('C')<<8)|('T')
//Read the cavity humidity  
#define CH (('C')<<8)|('H')
//EEPROM Save command  
#define SA (('S')<<8)|('A')
//Read the Energy sensor 3 energy reading  
#define P3 (('P')<<8)|('3')
//Read the Energy sensor 4 energy reading  
#define P4 (('P')<<8)|('4')
//Read error description / read the error  
#define ER (('E')<<8)|('R')
//Error reset  
#define EB (('E')<<8)|('B')
//Enable the Q trig signal  
#define QE (('Q')<<8)|('E')
//load the set SHG1 Temperature  
#define C1 (('C')<<8)|('1')
//load the set THG1 Temperature  
#define C2 (('C')<<8)|('2')
//load the set SHG2 Temperature  
#define C3 (('C')<<8)|('3')
//load the set THG2 Temperature  
#define C4 (('C')<<8)|('4')
//Load the cavity max temperature  
#define TM (('T')<<8)|('M')
//Load the cavity min temperature  
#define TL (('T')<<8)|('L')
//Load the cavity Maximum Humidity  
#define HM (('H')<<8)|('M')
//Load the cavity Minimum Humidity  
#define HL (('H')<<8)|('L')
//Watch dog timer  
#define WD (('W')<<8)|('D')
//Error status bit  
#define ES (('E')<<8)|('S')
//Error warning status bit  
#define EW (('E')<<8)|('W')
//programming mode  
#define PR (('P')<<8)|('R')
//Boot location read  
#define BR (('B')<<8)|('R')
//user location read  
#define FR (('F')<<8)|('R')
//programming Write  
#define BW (('B')<<8)|('W')
//Boot location erase  
#define BE (('B')<<8)|('E')
//Boot location Blank check  
#define BB (('B')<<8)|('B')
//Boot firmware Version  
#define BV (('B')<<8)|('V')
//User firmware Version  
#define FV (('F')<<8)|('V')
//Read Head1 & Head2 temperature,Rate of change Temp,SHG1 Temp,Cavity Temp,Cavity Humidity,Shutter Status,Q trig status,system clock  
#define LB (('L')<<8)|('B')
//Set the system mode  
#define MD (('M')<<8)|('D')
//Set the system mode to ready  
#define M0 (('M')<<8)|('0')
//Set the system mode to Stand By mode  
#define M1 (('M')<<8)|('1')
//Set the system mode to flashing mode  
#define M2 (('M')<<8)|('2')
//Set the system mode to Emission  
#define M3 (('M')<<8)|('3')
//write the data to the EEPROM  
#define WE (('W')<<8)|('E')
//Reading EEPROM  
#define RE (('R')<<8)|('E')
//Read Q switch count  
#define QC (('Q')<<8)|('C')
//Reset the Q count  
#define QR (('Q')<<8)|('R')
//Start continues Parameter monitering  
#define MN (('M')<<8)|('N')
//harmonic generator enable and disable  
#define HE (('H')<<8)|('E')
//Serial number  
#define SN (('S')<<8)|('N')
//enable and disable the energy sensor continues mode  
#define MO (('M')<<8)|('O')
//read the energy value  
#define AE (('A')<<8)|('E')
//read new energy value state  
#define ND (('N')<<8)|('D')
//Energy sensor threshold  
#define ET (('E')<<8)|('T')
//sample count for average  
#define PS (('P')<<8)|('S')
//continues read the sample  
#define CR (('C')<<8)|('R')
//Optimum data  
#define OD (('O')<<8)|('D')
//Model number set/read  
#define ML (('M')<<8)|('L')
  
//Enable or disable the error  
#define A1 (('A')<<8)|('1')
//load the shutter period  
#define A2 (('A')<<8)|('2')
//load the THG2 period  
#define A3 (('A')<<8)|('3')
//load the SHG2 period  
#define A4 (('A')<<8)|('4')
//EEPROM erase  
#define A7 (('A')<<8)|('7')
//load the SHG1 MID PWM duty cycle  
#define A8 (('A')<<8)|('8')
//load the SHG1 LOW pwm duty cycle  
#define A9 (('A')<<8)|('9')
  
//load the Head service period  
#define B1 (('B')<<8)|('1')
//load the max Head1 rate temperature  
#define B2 (('B')<<8)|('2')
//load the max Head2 rate temperature  
#define B3 (('B')<<8)|('3')
//set the head1 maximum temperature  
#define B4 (('B')<<8)|('4')
//set the head2 maximum temperature  
#define B5 (('B')<<8)|('5')
//set the invert the shutter sensor status  
#define B6 (('B')<<8)|('6')
//load the SHG1 PWM duty cycle  
#define B7 (('B')<<8)|('7')
//set the shutter holding duty cycle  
#define B8 (('B')<<8)|('8')
//Monitoring Parameter load  
#define B9 (('B')<<8)|('9')
  
//load the PYRO3 interface timeout period  
#define D1 (('D')<<8)|('1')
//load the PYRO4 interface timeout period  
#define D2 (('D')<<8)|('2')
//load the Error acceptable range  
#define D3 (('D')<<8)|('3')
//TRI LED test  
#define D4 (('D')<<8)|('4')
//set the External shutter holding duty cycle  
#define D5 (('D')<<8)|('5')
//load the max Head3 rate temperature  
#define D6 (('D')<<8)|('6')
//load the max Head4 rate temperature  
#define D7 (('D')<<8)|('7')
//load the External shutter period  
#define D8 (('D')<<8)|('8')
//set or read the fixed packet mode  
#define D9 (('D')<<8)|('9')
//Set or read the fixed packet size  
#define D0 (('D')<<8)|('0')
  
//set/read the Pre shutter period  
#define PD (('P')<<8)|('D')
//set/read the Post shutter period  
#define DP (('D')<<8)|('P')
  
//Flash program start  
//Boot version read  
//Flash erase  
#define FE (('F')<<8)|('E')
//Flash write  
#define FW (('F')<<8)|('W')
  
//Get/Set Diode driver output voltage  
#define VS (('V')<<8)|('S')
//Get/Set Diode driver output current  
#define IS (('I')<<8)|('S')
//Read Actual Voltage Output  
#define HV (('H')<<8)|('V')
//Read Actual Current Output  
#define HI (('H')<<8)|('I')
//Read Actual pulse Voltage Output  
#define PV (('P')<<8)|('V')
//Read Actual pulse Current Output  
#define PI (('P')<<8)|('I')
//Get/Set Internal fire pulse rate  
#define HZ (('H')<<8)|('Z')
//Get/Set Internal fire pulse width   
#define PW (('P')<<8)|('W')
//Get/Set Internal Q trigger delay   
#define QD (('Q')<<8)|('D')
//Get/Set Internal Q trigger width    
#define QW (('Q')<<8)|('W')
//Get/Set Internal Q Division    
#define DQ (('D')<<8)|('Q')
//Get/Set Internal Q Ramp step    
#define QS (('Q')<<8)|('S')
//Get/Set Internal Q Ramp mode   
#define QM (('Q')<<8)|('M')
//Get/Set Fire source   
#define FS (('F')<<8)|('S')
//Get/Set QSW source   
#define SQ (('S')<<8)|('Q')


//Get/Set Diode driver output voltage maximum   
#define Z1 (('Z')<<8)|('1')
//Get/Set Diode driver output current maximum  
#define Z2 (('Z')<<8)|('2')
//Enable disable the output voltage and current  
#define Z3 (('Z')<<8)|('3')
//Get/Set Diode driver output voltage minimum   
#define Z4 (('Z')<<8)|('4')
//Get/Set Diode driver output current minimum  
#define Z5 (('Z')<<8)|('5')
//Start/Stop fire pulse   
#define Z6 (('Z')<<8)|('6')
//Enable/Disable the LDD output  
#define Z7 (('Z')<<8)|('7')
//Enable/Disable the Q trigger output.   
#define Z8 (('Z')<<8)|('8')
//Get/Set Controller DAC factor.   
#define Z9 (('Z')<<8)|('9')
//Open/Close LddInterlock.   
#define Z0 (('Z')<<8)|('0')

//load the CG Set Temperature
#define CG (('C')<<8)|('G')
//Read the CG temperature
#define WT (('W')<<8)|('T')
//load the maximum internal CG temperature 
#define Y1 (('Y')<<8)|('1')
//load the minimum internal CG temperature
#define Y2 (('Y')<<8)|('2')
//load the internal service period
#define Y3 (('Y')<<8)|('3')

//Front HVPS LED Test 
#define E1 (('E')<<8)|('1')
//Front CHILL LED Test
#define E2 (('E')<<8)|('2')
//Front HEAD LED Test
#define E3 (('E')<<8)|('3')



#define	UserInterfaceWDTOutDefault			0									//Default WDT for the User interface
#define	UserInterfaceWDTOutMax				0x00418937							//((2^32)-1)/1000 maximum wdt timer


//#define PowerSupply	(('P')<<8)|('S')											//powersupply serial number
//#define LaserHead	(('H')<<8)|('D')											//head serial number


//#define SystemModeMask				(1<<0)
//#define ErrorStatusMask				(1<<1)
//#define ErrorwarningMask			(1<<2)
//#define ShutterSenseMask			(1<<3)
//#define QtrigEnMask					(1<<4)
//#define PYRO3ReadingMask			(1<<5)
//#define PYRO4ReadingMask			(1<<6)
//#define QTriggerCountMask			(1<<7)
//#define Head1TemperatureMask		(1<<8)
//#define Head2TemperatureMask		(1<<9)
//#define SHG1temperatureMask			(1<<10)
//#define SHG1CurrentPowerRateMask	(1<<11)
//#define THG1temperatureMask			(1<<12)
//#define SHG2temperatureMask			(1<<13)
//#define THG2temperatureMask			(1<<14)
//#define CavityTemperatureMask		(1<<15)
//#define Head1ratetemperatureMask	(1<<16)
//#define Head2ratetemperatureMask	(1<<17)
//#define CavityHumidityMask			(1<<18)
//#define SystemTickMask				(1<<19)
//#define PYRO3RowReadMask			(1<<20)
//#define PYRO4RowReadMask			(1<<21)


typedef struct USERINTRFACEPACKET
{

	union
	{

		struct
		{
			uint8_t	StartChar;													//Start charachter
			uint8_t	CMD[UserCmdCount];														//command charachters
			uint8_t	Parameter[UserParameterSize];								//parameter
		};

		uint8_t	PacketData[UserBufSize];										//complet packet

	};

	uint16_t	PacketLen;														//Packet length
	uint8_t	ParaCount;															//number of parameter in the command

}_usercmdpacket;

typedef union BYTEARRAYTOINTEGER
{
	uint8_t ByteArray[4];
	uint32_t IntData;
}_bytearraydata;

void UserRX_InterruptHandler(void);
void UserTX_InterruptHandler (void);
void UserFAULT_InterruptHandler (void);
void UserInterfaceInit(void);
void WatchDogTimerService();
//uint8_t LowerToUppercase(uint8_t CharData);
void UserCmdProcessing();
uint8_t UserCmdValidation();
uint8_t UserCmdExec();
void MonParameterTimerService();
void MonParmTimerServicePeriodChange(uint32_t PeriodMS);
uint32_t MonParmTimerServicePeriodRead();

#endif /* __USER_INTERFACE_H_ */

