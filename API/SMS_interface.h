#ifndef __SMS_INTERFACE_H_
#define __SMS_INTERFACE_H_

#include    "../Drivers/PIC32MK_uart.h"
#include    "Utility.h"


/************************** PRIVATE DEFINTIONS *************************/
#define _SMS_UART             UART_3
#define _SMS_UART_BaudRate    115200
#define _SMS_UART_CharWidth   UART_DATABIT_8
#define _SMS_UART_Parity      UART_PARITY_NONE
#define _SMS_UART_Stopbit     UART_STOPBIT_1
#define _SMS_Int_IPL          3
/*
#if (_SMS_Int_IPL == 1)
#define SMSRX_InterruptHandler __ISR(_UART3_RX_VECTOR,IPL1AUTO) UART3RX_InterruptHandler  
#define SMSTX_InterruptHandler __ISR(_UART3_TX_VECTOR,IPL1AUTO) UART3TX_InterruptHandler
#define SMSFAULT_InterruptHandler __ISR(_UART3_FAULT_VECTOR,IPL1AUTO) UART3FAULT_InterruptHandler
#elif (_SMS_Int_IPL == 2)
#define SMSRX_InterruptHandler __ISR(_UART3_RX_VECTOR,IPL2AUTO) UART3RX_InterruptHandler  
#define SMSTX_InterruptHandler __ISR(_UART3_TX_VECTOR,IPL2AUTO) UART3TX_InterruptHandler
#define SMSFAULT_InterruptHandler __ISR(_UART3_FAULT_VECTOR,IPL2AUTO) UART3FAULT_InterruptHandler
#elif (_SMS_Int_IPL == 3)
#define SMSRX_InterruptHandler __ISR(_UART3_RX_VECTOR,IPL3AUTO) UART3RX_InterruptHandler  
#define SMSTX_InterruptHandler __ISR(_UART3_TX_VECTOR,IPL3AUTO) UART3TX_InterruptHandler
#define SMSFAULT_InterruptHandler __ISR(_UART3_FAULT_VECTOR,IPL3AUTO) UART3FAULT_InterruptHandler
#elif (_SMS_Int_IPL == 4)
#define SMSRX_InterruptHandler __ISR(_UART3_RX_VECTOR,IPL4AUTO) UART3RX_InterruptHandler  
#define SMSTX_InterruptHandler __ISR(_UART3_TX_VECTOR,IPL4AUTO) UART3TX_InterruptHandler
#define SMSFAULT_InterruptHandler __ISR(_UART3_FAULT_VECTOR,IPL4AUTO) UART3FAULT_InterruptHandler
#elif (_SMS_Int_IPL == 5)
#define SMSRX_InterruptHandler __ISR(_UART3_RX_VECTOR,IPL5AUTO) UART3RX_InterruptHandler  
#define SMSTX_InterruptHandler __ISR(_UART3_TX_VECTOR,IPL5AUTO) UART3TX_InterruptHandler
#define SMSFAULT_InterruptHandler __ISR(_UART3_FAULT_VECTOR,IPL5AUTO) UART3FAULT_InterruptHandler
#elif (_SMS_Int_IPL == 6)
#define SMSRX_InterruptHandler __ISR(_UART3_RX_VECTOR,IPL6AUTO) UART3RX_InterruptHandler  
#define SMSTX_InterruptHandler __ISR(_UART3_TX_VECTOR,IPL6AUTO) UART3TX_InterruptHandler
#define SMSFAULT_InterruptHandler __ISR(_UART3_FAULT_VECTOR,IPL6AUTO) UART3FAULT_InterruptHandler
#elif (_SMS_Int_IPL == 7)
#define SMSRX_InterruptHandler __ISR(_UART3_RX_VECTOR,IPL7AUTO) UART3RX_InterruptHandler  
#define SMSTX_InterruptHandler __ISR(_UART3_TX_VECTOR,IPL7AUTO) UART3TX_InterruptHandler
#define SMSFAULT_InterruptHandler __ISR(_UART3_FAULT_VECTOR,IPL7AUTO) UART3FAULT_InterruptHandler
#else
#error "Invalid SMS Interrupt priority Level"
#endif
*/
#define SMSRXIntEnable()      UART3RXINTENABLE()
#define SMSRXIntDisable()     UART3RXINTDISABLE()
#define SMSRXIntFlagClr()     UART3RXINTFLAGCLR()
#define SMSINTIPL(x)          UART3INTIPL(x)
#define SMSTXIntEnable()      UART3TXINTENABLE()
#define SMSTXIntDisable()     UART3TXINTDISABLE()
#define SMSTXIntFlagClr()     UART3TXINTFLAGCLR()
#define SMSFaultIntEnable()   UART3FAULTINTENABLE()
#define SMSFaultIntDisable()  UART3FAULTINTDISABLE()
#define SMSFaultIntFlagClr()  UART3FAULTINTFLAGCLR()

//#define	_SMS_IRQ			UART3_IRQn
//#define	_SMS_IRQHander		UART3_IRQHandler
#define	SMSDataFIFODep        UART_FIFO_DEP

#define SMSRXDataFIFOLvl	UART_RX_FIFO_1_TRG//UART_RX_FIFO_1_2_TRG
#define SMSTXDataFIFOLvl	UART_TX_FIFO_BUF_EMPTY

#define SMSBaudRate(x)    	UART3BAUDRATE(x) 
#define SMSConfig(x)      	UART3CONFIG(x)
#define SMSTRIGGERSET(x)  	UART3TRIGGERSET(x)

#define	SMSRXLineStatus()	UART3RXLINESTATUS()
#define SMSTXLineStatus()	UART3TXLINESTATUS()
#define	SMSRXByte()		UART3RXBYTE()
#define	SMSTXByte(x)		UART3TXBYTE(x)
#define	SMSErrorReset()	UART3ERRORRESET()
#define	SMSInterfaceEnable()  UART3ENABLE()
#define	SMSInterfaceDisable() UART3DISABLE()
#define SMSRXIntEnable()      UART3RXINTENABLE() 
#define SMSRXIntDisable()     UART3RXINTDISABLE()
#define SMSTXIntEnable()      UART3TXINTENABLE() 
#define SMSTXIntDisable()     UART3TXINTDISABLE()
#define SMSFAULTIntEnable()   UART3FAULTINTENABLE() 
#define SMSFAULTIntDisable()  UART3FAULTINTDISABLE()

#define SMSRXBufSize		25
#define SMSTXBufSize		SMSRXBufSize
#define SMSMinPacketSize	2
#define SMSCmdSize		2

#define SMSRXStartChar	':'
#define SMSNormRXStartChar	'>'
#define SMSRXEndChar		'\n'
#define SMSRXPreEndChar	'\r'
#define SMSTXStartChar	':'
#define SMSTXEndChar		'\n'
#define SMSTXPreEndChar	'\r'
#define SMSSEPARATORCHAR	','

#define PacketStart		0
#define ParmerterStart		1

#define SMSCmdInit		0
#define SMSCmdSend		1
#define SMSCmdResponseWait	2
#define SMSCmdResponseReady	3
#define SMSInterfaceError	4

#define SMSComErrorString	",E,314"
#define SMSWrongCmdString	",E,313"

void SMSRX_InterruptHandler(void);
void SMSTX_InterruptHandler (void);
void SMSFAULT_InterruptHandler (void);
void SMSRs232Init();
uint8_t SMSAveragePeriod();
uint8_t SMSEnergyReading(uint32_t *EnergyData,uint32_t *EnergyIndex);
uint8_t SMSEnergyRowReading(uint32_t *EnergyData,uint32_t *EnergyIndex);
uint32_t SMSEnergyOnly();
uint32_t SMSNewEnergyFlagread();
uint32_t SMSEnergyAvgOnly();
void SMSEnergyAvgCal();
uint8_t SMSCmdSendInit(uint8_t *CmdData,uint8_t CmdLen);
void SMSCmdProcessReset();
uint8_t SMSCmdProcessRead(uint8_t *dataBuffer,uint8_t MaxBuflen);
uint8_t SMSCmdProcessStat();
void SMSInterfaceTimeout();
void SMSInterfaceStartTimeout();
void SMSInterfacetTimeoutPeriodChange(uint16_t PeriodMS);
uint16_t SMSInterfacetTimeoutPeriodRead();
#endif /* __PYRO_3_INTERFACE_H_ */