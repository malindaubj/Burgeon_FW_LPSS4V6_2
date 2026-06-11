#ifndef __LPSS4HARDWAREPROFILE_H_
#define __LPSS4HARDWAREPROFILE_H_

#include    "../Core/Device/MICROCHIP/PIC32MK/Include/p32mk1024gpk100.h"
#include    "../Drivers/plib_clk.h"
#include    "../Drivers/plib_power.h"
#include    "../Drivers/plib_evic.h"
#include    "../Drivers/PIC32MK_adc.h"
#include    "../Drivers/PIC32MK_GPIO.h"
#include    "../Drivers/PIC32MK_timer_A.h"




//SB RS232 RX control
#define SB_RS232_EN                 LATDbits.LATD14	
//User RS232 RX enable
#define SBRS232RXENABLE             SB_RS232_EN = 0
//User RS232 RX Disable
#define SBRS232RXDISABLE			SB_RS232_EN = 1							

//User RS232 TX control
#define SB_RS232_SHTDN              LATDbits.LATD15 	
//User RS232 TX enable
#define SBRS232TXENABLE             SB_RS232_SHTDN = 1  
//User RS232 TX Disable
#define SBRS232TXDISABLE			SB_RS232_SHTDN = 0    						

//Laser Diode driver enable control
#define LDDENABLECTRL               LATAbits.LATA14
//Laser Diode driver Load mismatch fault
#define LDDLOADFAULTSTAT            LATDbits.LATD2
//Laser Diode driver Over Temperature fault
#define LDDTEMPFAULTSTAT            LATDbits.LATD5

//Fire Source selection
#define FIRE_SOURCE_SEL             LATEbits.LATE8
//Fire Source Selection Enable
#define FIRE_SOURCE_EN              LATEbits.LATE9

//QSW Gate selection
#define QSW_GATE_SEL                LATDbits.LATD13
//QSW Source selection
#define QSW_SOURCE_SEL              LATDbits.LATD12
//QSW Source Selection Enable
#define QSW_SOURCE_EN               LATFbits.LATF9
//LDD interlock out
#define LDD_INTL_CTRL               LATGbits.LATG10   

//internal CG level switch 
#define INT_H2O_LEL_INTL            PORTGbits.RG15
//internal CG flow switch 
#define INT_H2O_FLO_INTL            PORTGbits.RG14
//external CG level switch 
#define EXT_H2O_LEL_INTL            PORTGbits.RG13
//external CG flow switch
#define EXT_H2O_FLO_INTL            PORTGbits.RG12

//LDD load fault switch
#define LDDLOADFAULT                PORTDbits.RD2
//LDD Over temperature fault switch
#define LDDTEMPFAULT                PORTDbits.RD5

#define GetPeripheralClk()      40000000ul
#define GetSysClk()             80000000ul

#define LDDOUTVOLTMONADC        0
#define LDDOUTCURNTMONADC       1
#define LDDOUTVOLTMONADCCHN     0
#define LDDOUTCURNTMONADCCHN    1
//Internal CG communication Control
#define CG_RS232_EN             LATAbits.LATA10
#define CG_RS232_SHTDN          LATCbits.LATC0
#define CG_RS485TX_EN           LATDbits.LATD3
#define CG_RS485RX_EN           LATCbits.LATC11

// Tri color LED common
#define FRONTLED_COM                            LATBbits.LATB5

// HVPS LED Control 1
#define HVPS_LED_CTRL1                          LATBbits.LATB6

// HVPS LED Control 2
#define HVPS_LED_CTRL2                          LATBbits.LATB13

// HVPS LED Control 3
#define HVPS_LED_CTRL3                          LATCbits.LATC2

// Chiller LED Control 1
#define CHIL_LED_CTRL1                          LATCbits.LATC1

// Chiller LED Control 2
#define CHIL_LED_CTRL2                          LATBbits.LATB9

// Chiller LED Control 3
#define CHIL_LED_CTRL3                          LATBbits.LATB1

// HEAD LED Control 1
#define HEAD_LED_CTRL1                          LATBbits.LATB15

// HEAD LED Control 2
#define HEAD_LED_CTRL2                          LATAbits.LATA7

// HEAD LED Control 3
#define HEAD_LED_CTRL3                          LATEbits.LATE15

//create the external interlock
#define EXT_INTL_CTRL LATEbits.LATE1

#define SysTickInit()           {TMR1CONFIG(TIMER_A_IDEL_STOP|TIMER_A_1_1);TMR1RESET();TMR1PERIOD(40000);TMR1INTPRIORITY(4);TMR1INTSUBPRIORITY(2);TMR1INTERRUPTEN();TMR1START();}
#define SysTickFlagClr()        TMR1CLRINTFLAG()


void SYS_Initialize ();
void LPSS4Assignment(void);
void LPSS4Assignment1(void);

#endif /* __LPSS4HARDWAREPROFILE_H_ */
