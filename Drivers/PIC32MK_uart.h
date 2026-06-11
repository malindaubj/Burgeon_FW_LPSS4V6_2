#ifndef __PIC32MK_UART_H_
#define __PIC32MK_UART_H_

/* Includes ------------------------------------------------------------------- */
#include <xc.h>
#include <sys/attribs.h>
#include "../LPSS4Config/LPSS4HardwareProfile.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* Public Macros -------------------------------------------------------------- */
/** @defgroup UART_Public_Macros  UART Public Macros
 * @{
 */

/** UART time-out definitions in case of using Read() and Write function
 * with Blocking Flag mode
 */ 
  
#define UART_DATABIT_9 		0x00000006
#define UART_DATABIT_8 		0x00000000
#define	UART_FIFO_DEP		8

#define UART_PARITY_ODD    	0x00000004
#define UART_PARITY_EVEN   	0x00000002
#define UART_PARITY_NONE   	0x00000000
  
#define UART_STOPBIT_2          0x00000001
#define UART_STOPBIT_1          0x00000000

#define UART_RX_FIFO_3_4_TRG	0x00000080
#define UART_RX_FIFO_1_2_TRG	0x00000040	
#define UART_RX_FIFO_1_TRG	0x00000000
	
#define UART_TX_FIFO_BUF_EMPTY	0x00008000
#define UART_TX_COPLETE		0x00004000 
#define UART_TX_ONE_SPACE	0x00000000 

//UART1  
#define UART1CONFIG(x)          {U1MODE=0x8|x;} 
#define UART1TRIGGERSET(x)	{U1STA=0x00001400|x;}
#define UART1RXENABLE()         {U1STAbits.URXEN=1;}
#define UART1RXDISABLE()        {U1STAbits.URXEN=0;}  
#define UART1TXENABLE()         {U1STAbits.UTXEN=1;}
#define UART1TXDISABLE()        {U1STAbits.UTXEN=0;} 
#define UART1TXLINESTATUS()     (U1STAbits.UTXBF    ^   1) 
#define UART1TXOPERSTAT()       U1STAbits.TRMT
#define UART1IDELSTAT()         U1STAbits.RIDLE
#define UART1PARITYERROR()      U1STAbits.PERR
#define UART1FRAMINGERROR()     U1STAbits.FERR
#define UART1OVERRUNERROR()     U1STAbits.OERR  
#define UART1ERRORRESET()       {U1STAbits.OERR=0;}
#define UART1RXLINESTATUS()     U1STAbits.URXDA  
#define UART1BAUDRATE(x)        {U1BRG=(GetPeripheralClk()/(4*x))-1;}
#define UART1ENABLE()           {U1MODEbits.ON=1;}
#define UART1DISABLE()          {U1MODEbits.ON=0;}
  
#define UART1RXINTENABLE()      {IEC1bits.U1RXIE=1;}
#define UART1RXINTDISABLE()     {IEC1bits.U1RXIE=0;}
#define UART1TXINTENABLE()      {IEC1bits.U1TXIE=1;}
#define UART1TXINTDISABLE()     {IEC1bits.U1TXIE=0;}
#define UART1FAULTINTENABLE()   {IEC1bits.U1EIE=1;}
#define UART1FAULTINTDISABLE()  {IEC1bits.U1EIE=0;}
  
#define UART1RXINTFLAGCLR()     {IFS1bits.U1RXIF=0;}
#define UART1TXINTFLAGCLR()     {IFS1bits.U1TXIF=0;}
#define UART1FAULTINTFLAGCLR()  {IFS1bits.U1EIF=0;}

#define UART1INTIPL(x)        	{IPC9bits.U1RXIP=x;IPC10bits.U1TXIP=x;IPC9bits.U1EIP=x;}

#define UART1RXBYTE()           U1RXREG
#define UART1TXBYTE(x)         	U1TXREG=x
  
//UART2
#define UART2CONFIG(x)          {U2MODE=0x8|x;} 
#define UART2TRIGGERSET(x)	{U2STA=0x00001400|x;}
#define UART2RXENABLE()         {U2STAbits.URXEN=1;}
#define UART2RXDISABLE()        {U2STAbits.URXEN=0;}  
#define UART2TXENABLE()         {U2STAbits.UTXEN=1;}
#define UART2TXDISABLE()        {U2STAbits.UTXEN=0;} 
#define UART2TXLINESTATUS()     (U2STAbits.UTXBF    ^   1) 
#define UART2TXOPERSTAT()       U2STAbits.TRMT
#define UART2IDELSTAT()         U2STAbits.RIDLE
#define UART2PARITYERROR()      U2STAbits.PERR
#define UART2FRAMINGERROR()     U2STAbits.FERR
#define UART2OVERRUNERROR()     U2STAbits.OERR  
#define UART2ERRORRESET()       {U2STAbits.OERR=0;}
#define UART2RXLINESTATUS()     U2STAbits.URXDA  
#define UART2BAUDRATE(x)        {U2BRG=(GetPeripheralClk()/(4*x))-1;}
#define UART2ENABLE()           {U2MODEbits.ON=1;}
#define UART2DISABLE()          {U2MODEbits.ON=0;}
  
#define UART2RXINTENABLE()      {IEC1bits.U2RXIE=1;}
#define UART2RXINTDISABLE()     {IEC1bits.U2RXIE=0;}
#define UART2TXINTENABLE()      {IEC1bits.U2TXIE=1;}
#define UART2TXINTDISABLE()     {IEC1bits.U2TXIE=0;}
#define UART2FAULTINTENABLE()   {IEC1bits.U2EIE=1;}
#define UART2FAULTINTDISABLE()  {IEC1bits.U2EIE=0;}
  
#define UART2RXINTFLAGCLR()     {IFS1bits.U2RXIF=0;}
#define UART2TXINTFLAGCLR()     {IFS1bits.U2TXIF=0;}
#define UART2FAULTINTFLAGCLR()  {IFS1bits.U2EIF=0;}

#define UART2INTIPL(x)        	{IPC14bits.U2RXIP=x;IPC14bits.U2TXIP=x;IPC14bits.U2EIP=x;}

#define UART2RXBYTE()           U2RXREG
#define UART2TXBYTE(x)         	U2TXREG=x
  
//UART3
#define UART3CONFIG(x)          {U3MODE=0x8|x;} 
#define UART3TRIGGERSET(x)	{U3STA=0x00001400|x;}
#define UART3RXENABLE()         {U3STAbits.URXEN=1;}
#define UART3RXDISABLE()        {U3STAbits.URXEN=0;}  
#define UART3TXENABLE()         {U3STAbits.UTXEN=1;}
#define UART3TXDISABLE()        {U3STAbits.UTXEN=0;} 
#define UART3TXLINESTATUS()     (U3STAbits.UTXBF    ^   1) 
#define UART3TXOPERSTAT()       U3STAbits.TRMT
#define UART3IDELSTAT()         U3STAbits.RIDLE
#define UART3PARITYERROR()      U3STAbits.PERR
#define UART3FRAMINGERROR()     U3STAbits.FERR
#define UART3OVERRUNERROR()     U3STAbits.OERR  
#define UART3ERRORRESET()       {U3STAbits.OERR=0;}
#define UART3RXLINESTATUS()     U3STAbits.URXDA  
#define UART3BAUDRATE(x)        {U3BRG=(GetPeripheralClk()/(4*x))-1;}
#define UART3ENABLE()           {U3MODEbits.ON=1;}
#define UART3DISABLE()          {U3MODEbits.ON=0;}
  
#define UART3RXINTENABLE()      {IEC1bits.U3RXIE=1;}
#define UART3RXINTDISABLE()     {IEC1bits.U3RXIE=0;}
#define UART3TXINTENABLE()      {IEC2bits.U3TXIE=1;}
#define UART3TXINTDISABLE()     {IEC2bits.U3TXIE=0;}
#define UART3FAULTINTENABLE()   {IEC1bits.U3EIE=1;}
#define UART3FAULTINTDISABLE()  {IEC1bits.U3EIE=0;}
  
#define UART3RXINTFLAGCLR()     {IFS1bits.U3RXIF=0;}
#define UART3TXINTFLAGCLR()     {IFS2bits.U3TXIF=0;}
#define UART3FAULTINTFLAGCLR()  {IFS1bits.U3EIF=0;}

#define UART3INTIPL(x)        	{IPC15bits.U3RXIP=x;IPC16bits.U3TXIP=x;IPC15bits.U3EIP=x;}

#define UART3RXBYTE()           U3RXREG
#define UART3TXBYTE(x)         	U3TXREG=x
  
//UART4
#define UART4CONFIG(x)          {U4MODE=0x8|x;} 
#define UART4TRIGGERSET(x)	{U4STA=0x00001400|x;}
#define UART4RXENABLE()         {U4STAbits.URXEN=1;}
#define UART4RXDISABLE()        {U4STAbits.URXEN=0;}  
#define UART4TXENABLE()         {U4STAbits.UTXEN=1;}
#define UART4TXDISABLE()        {U4STAbits.UTXEN=0;} 
#define UART4TXLINESTATUS()     (U4STAbits.UTXBF    ^   1) 
#define UART4TXOPERSTAT()       U4STAbits.TRMT
#define UART4IDELSTAT()         U4STAbits.RIDLE
#define UART4PARITYERROR()      U4STAbits.PERR
#define UART4FRAMINGERROR()     U4STAbits.FERR
#define UART4OVERRUNERROR()     U4STAbits.OERR  
#define UART4ERRORRESET()       {U4STAbits.OERR=0;}
#define UART4RXLINESTATUS()     U4STAbits.URXDA  
#define UART4BAUDRATE(x)        {U4BRG=(GetPeripheralClk()/(4*x))-1;}
#define UART4ENABLE()           {U4MODEbits.ON=1;}
#define UART4DISABLE()          {U4MODEbits.ON=0;}
  
#define UART4RXINTENABLE()      {IEC2bits.U4RXIE=1;}
#define UART4RXINTDISABLE()     {IEC2bits.U4RXIE=0;}
#define UART4TXINTENABLE()      {IEC2bits.U4TXIE=1;}
#define UART4TXINTDISABLE()     {IEC2bits.U4TXIE=0;}
#define UART4FAULTINTENABLE()   {IEC2bits.U4EIE=1;}
#define UART4FAULTINTDISABLE()  {IEC2bits.U4EIE=0;}
  
#define UART4RXINTFLAGCLR()     {IFS2bits.U4RXIF=0;}
#define UART4TXINTFLAGCLR()     {IFS2bits.U4TXIF=0;}
#define UART4FAULTINTFLAGCLR()  {IFS2bits.U4EIF=0;}

#define UART4INTIPL(x)        	{IPC16bits.U4RXIP=x;IPC16bits.U4TXIP=x;IPC16bits.U4EIP=x;}

#define UART4RXBYTE()           U4RXREG
#define UART4TXBYTE(x)         	U4TXREG=x
  
//UART5
#define UART5CONFIG(x)          {U5MODE=0x8|x;} 
#define UART5TRIGGERSET(x)	{U5STA=0x00001400|x;}
#define UART5RXENABLE()         {U5STAbits.URXEN=1;}
#define UART5RXDISABLE()        {U5STAbits.URXEN=0;}  
#define UART5TXENABLE()         {U5STAbits.UTXEN=1;}
#define UART5TXDISABLE()        {U5STAbits.UTXEN=0;} 
#define UART5TXLINESTATUS()     (U5STAbits.UTXBF    ^   1) 
#define UART5TXOPERSTAT()       U5STAbits.TRMT
#define UART5IDELSTAT()         U5STAbits.RIDLE
#define UART5PARITYERROR()      U5STAbits.PERR
#define UART5FRAMINGERROR()     U5STAbits.FERR
#define UART5OVERRUNERROR()     U5STAbits.OERR  
#define UART5ERRORRESET()       {U5STAbits.OERR=0;}
#define UART5RXLINESTATUS()     U5STAbits.URXDA  
#define UART5BAUDRATE(x)        {U5BRG=(GetPeripheralClk()/(4*x))-1;}
#define UART5ENABLE()           {U5MODEbits.ON=1;}
#define UART5DISABLE()          {U5MODEbits.ON=0;}
  
#define UART5RXINTENABLE()      {IEC1bits.U5RXIE=1;}
#define UART5RXINTDISABLE()     {IEC1bits.U5RXIE=0;}
#define UART5TXINTENABLE()      {IEC1bits.U5TXIE=1;}
#define UART5TXINTDISABLE()     {IEC1bits.U5TXIE=0;}
#define UART5FAULTINTENABLE()   {IEC1bits.U5EIE=1;}
#define UART5FAULTINTDISABLE()  {IEC1bits.U5EIE=0;}
  
#define UART5RXINTFLAGCLR()     {IFS1bits.U5RXIF=0;}
#define UART5TXINTFLAGCLR()     {IFS1bits.U5TXIF=0;}
#define UART5FAULTINTFLAGCLR()  {IFS1bits.U5EIF=0;}

#define UART5INTIPL(x)        	{IPC9bits.U5RXIP=x;IPC10bits.U5TXIP=x;IPC9bits.U5EIP=x;}

#define UART5RXBYTE()           U5RXREG
#define UART5TXBYTE(x)         	U5TXREG=x
  
//UART6
#define UART6CONFIG(x)          {U6MODE=0x8|x;} 
#define UART6TRIGGERSET(x)	{U6STA=0x00001400|x;}
#define UART6RXENABLE()         {U6STAbits.URXEN=1;}
#define UART6RXDISABLE()        {U6STAbits.URXEN=0;}  
#define UART6TXENABLE()         {U6STAbits.UTXEN=1;}
#define UART6TXDISABLE()        {U6STAbits.UTXEN=0;} 
#define UART6TXLINESTATUS()     (U6STAbits.UTXBF    ^   1) 
#define UART6TXOPERSTAT()       U6STAbits.TRMT
#define UART6IDELSTAT()         U6STAbits.RIDLE
#define UART6PARITYERROR()      U6STAbits.PERR
#define UART6FRAMINGERROR()     U6STAbits.FERR
#define UART6OVERRUNERROR()     U6STAbits.OERR  
#define UART6ERRORRESET()       {U6STAbits.OERR=0;}
#define UART6RXLINESTATUS()     U6STAbits.URXDA  
#define UART6BAUDRATE(x)        {U6BRG=(GetPeripheralClk()/(4*x))-1;}
#define UART6ENABLE()           {U6MODEbits.ON=1;}
#define UART6DISABLE()          {U6MODEbits.ON=0;}
  
#define UART6RXINTENABLE()      {IEC1bits.U6RXIE=1;}
#define UART6RXINTDISABLE()     {IEC1bits.U6RXIE=0;}
#define UART6TXINTENABLE()      {IEC1bits.U6TXIE=1;}
#define UART6TXINTDISABLE()     {IEC1bits.U6TXIE=0;}
#define UART6FAULTINTENABLE()   {IEC1bits.U6EIE=1;}
#define UART6FAULTINTDISABLE()  {IEC1bits.U6EIE=0;}
  
#define UART6RXINTFLAGCLR()     {IFS1bits.U6RXIF=0;}
#define UART6TXINTFLAGCLR()     {IFS1bits.U6TXIF=0;}
#define UART6FAULTINTFLAGCLR()  {IFS1bits.U6EIF=0;}

#define UART6INTIPL(x)        	{IPC9bits.U6RXIP=x;IPC10bits.U6TXIP=x;IPC9bits.U6EIP=x;}

#define UART6RXBYTE()           U6RXREG
#define UART6TXBYTE(x)         	U6TXREG=x

#ifdef __cplusplus
}
#endif


#endif /* __LPC_UART_H_ */

/**
 * @}
 */

/* --------------------------------- End Of File ------------------------------ */
