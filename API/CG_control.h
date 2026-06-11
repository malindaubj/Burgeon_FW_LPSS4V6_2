#ifndef __CG_CONTROL_H_
#define __CG_CONTROL_H_

#include    "../Drivers/PIC32MK_uart.h"
#include    "Utility.h"
#include    "LPSS4ERROR.h"
#include    "Utility.h"


/************************** PRIVATE DEFINTIONS *************************/
#define _CG_UART             UART_2
#define _CG_UART_BaudRate    19200
#define _CG_UART_CharWidth   UART_DATABIT_8
#define _CG_UART_Parity      UART_PARITY_NONE
#define _CG_UART_Stopbit     UART_STOPBIT_1
#define _CG_Int_IPL          3

//#define CGRXIntEnable()      UART2RXINTENABLE()
//#define CGRXIntDisable()     UART2RXINTDISABLE()


//#define CGTXIntEnable()      UART2TXINTENABLE()
//#define CGTXIntDisable()     UART2TXINTDISABLE()

//#define CGFaultIntEnable()   UART2FAULTINTENABLE()
//#define CGFaultIntDisable()  UART2FAULTINTDISABLE()


//#define	_CG_IRQ			UART2_IRQn
//#define	_CG_IRQHander		UART2_IRQHandler
#define	CGDataFIFODep        UART_FIFO_DEP

#define CGRXDataFIFOLvl	UART_RX_FIFO_1_TRG//UART_RX_FIFO_1_2_TRG
#define CGTXDataFIFOLvl	UART_TX_FIFO_BUF_EMPTY

#define CGBaudRate(x)    	UART2BAUDRATE(x) 
#define CGConfig(x)      	UART2CONFIG(x)
#define CGTRIGGERSET(x)  	UART2TRIGGERSET(x)

#define	CGRXLineStatus()        UART2RXLINESTATUS()
#define CGTXLineStatus()        UART2TXLINESTATUS()
#define	CGRXByte()              UART2RXBYTE()
#define	CGTXByte(x)             UART2TXBYTE(x)
#define	CGErrorReset()          UART2ERRORRESET()
#define	CGInterfaceEnable()     UART2ENABLE()
#define	CGInterfaceDisable()    UART2DISABLE()
#define CGRXIntEnable()         UART2RXINTENABLE() 
#define CGRXIntDisable()        UART2RXINTDISABLE()
#define CGRXIntFlagClr()        UART2RXINTFLAGCLR()
#define CGTXIntEnable()         UART2TXINTENABLE() 
#define CGTXIntDisable()        UART2TXINTDISABLE()
#define CGTXIntFlagClr()        UART2TXINTFLAGCLR()
#define CGFAULTIntEnable()      UART2FAULTINTENABLE() 
#define CGFAULTIntDisable()     UART2FAULTINTDISABLE()
#define CGFaultIntFlagClr()     UART2FAULTINTFLAGCLR()
#define CGINTIPL(x)             UART2INTIPL(x)

//CG RS232 RX enable
#define CGRS232RXENABLE			CG_RS232_EN = 0
//CG RS232 RX Disable
#define CGRS232RXDISABLE		CG_RS232_EN = 1							
//CG RS232 TX enable
#define CGRS232TXENABLE			CG_RS232_SHTDN = 1  
//CG RS232 TX Disable
#define CGRS232TXDISABLE		CG_RS232_SHTDN = 0 

#define CGRXBufSize		12
#define CGTXBufSize		CGRXBufSize
#define CGMinPacketSize	5
#define CGCmdSize		2

#define CGRXStartChar	'*'
//#define CGNormRXStartChar	'>'
#define CGRXEndChar		'^'
//#define CGRXPreEndChar	'\r'
#define CGTXStartChar	'*'
#define CGTXEndChar		'\r'
//#define CGTXPreEndChar	'\r'
#define CGSEPARATORCHAR	','
//Disable reading value for temperature for CG
#define	CGDisableValue			-1
#define MinTempearture				0
#define MaxTempearture				100
#define MINTEMPERATURE2DECIMAL		100
#define MAXTEMPERATURE2DECIMAL		MaxTempearture*100

#define PacketStart		0
#define ParmerterStart		1

#define CGCmdInit		0
#define CGCmdSend		1
#define CGCmdResponseWait	2
#define CGCmdResponseReady	3
#define CGInterfaceError	4

#define IntCGIntiOpr                0
#define IntCGSetTempReadOpr         1
#define IntCGSetTempReadwaitOpr     2
#define IntCGSetTempWriteOpr        3
#define IntCGSetTempWritewaitOpr    4
#define IntCGTempReadOpr            5
#define IntCGTempReadwaitOpr        6
#define IntCGSenStstReadOpr         7
#define IntCGSenStstReadwaitOpr     8
#define IntCGOutPowerReadOpr        9
#define IntCGOutPowerReadwaitOpr    10

//pin 12 assign to External CG flow fault
#define EXTCGFlowIntlk()            EXT_H2O_FLO_INTL
//pin 13 assign to External CG level fault
#define EXTCGLevelIntlk()           EXT_H2O_LEL_INTL
//pin 14 assign to internal CG flow fault
#define INTCGFlowIntlk()            INT_H2O_FLO_INTL
//pin 15 assign to internal CG level fault
#define INTCGLevelIntlk()           INT_H2O_LEL_INTL  

#define INTCGFlowClose              0
#define INTCGFlowCloseWait          1
#define INTCGFlowCloseOpenTran      2
#define INTCGFlowOpen               3
#define INTCGFlowOpenWait           4
#define INTCGFlowOpenCloseTran      5

#define INTCGLevelClose             0
#define INTCGLevelCloseWait         1
#define INTCGLevelCloseOpenTran 	2
#define INTCGLevelOpen              3
#define INTCGLevelOpenWait          4
#define INTCGLevelOpenCloseTran     5

#define EXTCGLevelClose             0
#define EXTCGLevelCloseWait         1
#define EXTCGLevelCloseOpenTran 	2
#define EXTCGLevelOpen              3
#define EXTCGLevelOpenWait          4
#define EXTCGLevelOpenCloseTran     5

#define EXTCGFlowClose              0
#define EXTCGFlowCloseWait          1
#define EXTCGFlowCloseOpenTran      2
#define EXTCGFlowOpen               3
#define EXTCGFlowOpenWait           4
#define EXTCGFlowOpenCloseTran      5

//#define INTCGFaultDetectInit()    {IOPORTGCNCONFIG(CNLEVLDETECT|CN_IDEL_STOP);IOPORTGCNLEVLPEDGEEN(0x0000C000);IOPORTGCNNEDGEEN(0x0000C000);IOPORTGCNINTPRIORITY(6);IOPORTGCNINTSUBPRIORITY(3);IOPORTGCNCLRINTFLAG();IOPORTGCNEN();IOPORTGCNINTEN();}
//#define INTCGFaultFlagCLR()       {IOPORTGCNCLRINTFLAG();}
//#define INTCGFaultINTDis()        {IOPORTGCNINTDIS();IOPORTGCNCLRINTFLAG();}
//#define INTCGFaultStat()          IOPORTGINPSTATREAD()


#define CGInternal 0
#define CGExternal 1

#define CGComErrorString	",E,312"
#define CGWrongCmdString	",E,311"

#define GetModelNumber 00
#define GetSensorTemp1 01
#define GetActiveTemp1 02


#define	CGBufSize		300
#define	CGCmdCount		2
#define	CGParameterSize	(CGBufSize - CGCmdCount-1)


#define	MN			(('M')<<8)|('N') // cooling group Model Number

#define	ST			(('S')<<8)|('T') // cooling group Model Number

#define	AT			(('A')<<8)|('T')

typedef struct CGINTRFACEPACKET
{
	union
	{
		struct
		{
			uint8_t	StartChar;													//Start charachter
			uint8_t	CMD[CGCmdCount];														//command charachters
			uint8_t	Parameter[CGParameterSize];								//parameter
		};

		uint8_t	PacketData[CGBufSize];										//complet packet

	};

	uint16_t	PacketLen;														//Packet length
	uint8_t     ParaCount;															//number of parameter in the command

}_cgcmdpacket;

void CGInterfaceInit();
void INTCGServicePeriod();
uint8_t CGServicePeriodStatus();
void CGServicePeriodStart(uint16_t PeriodMS);
void CGServicePeriodChange(uint16_t PeriodMS);
uint16_t CGServicePeriodRead();
int32_t INTCGTemperatureRead();
uint8_t INTCGSetTempChange(uint16_t SetTemperature);
int32_t INTCGSetTempRead();
int32_t INTCGMaxTempRead();
uint8_t INTCGMaxTempChange(uint16_t MaxSetTemperature);
int32_t INTCGMinTempRead();
uint8_t INTCGMinTempChange(uint16_t MinSetTemperature);
uint8_t CGCmdSendInit(uint8_t *CmdData,uint8_t CmdLen);
uint8_t CGCmdProcessStat();
void INTCGService();
void CGCmdProcessReset();
void CGInterfaceTimeout();
void CGInterfaceStartTimeout();
void CGInterfacetTimeoutPeriodChange(uint16_t PeriodMS);
uint16_t CGInterfacetTimeoutPeriodRead();
uint8_t INTCGFlowMonStatRead();
uint8_t SetINTCGFlowEn(uint8_t Stat);
uint8_t ReadINTCGFlowEnState();
void INTCGFlowSampleThresholdChange(uint8_t Thresholdcnt);
uint8_t INTCGFlowSampleThresholdRead();
void INTCGFlowIntlkService();
uint8_t INTCGLevelMonStatRead();
uint8_t SetINTCGLevelEn(uint8_t Stat);
uint8_t ReadINTCGLevelEnState();
void INTCGLevelSampleThresholdChange(uint8_t Thresholdcnt);
uint8_t INTCGLevelSampleThresholdRead();
void INTCGLevelIntlkService();
uint8_t EXTCGLevelMonStatRead();
uint8_t SetEXTCGLevelEn(uint8_t Stat);
uint8_t ReadEXTCGLevelEnState();
void EXTCGLevelSampleThresholdChange(uint8_t Thresholdcnt);
uint8_t EXTCGLevelSampleThresholdRead();
void EXTCGLevelIntlkService();
uint8_t EXTCGFlowMonStatRead();
uint8_t SetEXTCGFlowEn(uint8_t Stat);
uint8_t ReadEXTCGFlowEnState();
void EXTCGFlowSampleThresholdChange(uint8_t Thresholdcnt);
uint8_t EXTCGFlowSampleThresholdRead();
void EXTCGFlowIntlkService();
#endif /* __PYRO_4_INTERFACE_H_ */