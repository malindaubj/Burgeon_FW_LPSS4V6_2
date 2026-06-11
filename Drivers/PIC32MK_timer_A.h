#ifndef __PIC32MK_TIMER_A_H_
#define __PIC32MK_TIMER_A_H_

/* Includes ------------------------------------------------------------------- */
#include "../LPSS4Config/LPSS4HardwareProfile.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* Public Macros -------------------------------------------------------------- */
#define TIMER_A_1_256           0x30
#define TIMER_A_1_64            0x20
#define TIMER_A_1_8             0x10
#define TIMER_A_1_1             0x00
  
#define TIMER_A_IDEL_STOP       0x2000
#define TIMER_A_IDEL_RUN        0x0000
  
#define TMR1CONFIG(x)           {T1CON=0|x;}
#define TMR1START()             {T1CONbits.ON=1;}
#define TMR1STOP()              {T1CONbits.ON=0;}
#define TMR1RESET()             {TMR1=0;}
#define TMR1PERIOD(x)           {PR1=x;}
#define	TMR1INTPRIORITY(x)      {IPC1bits.T1IP=x;}
#define	TMR1INTSUBPRIORITY(x)   {IPC1bits.T1IS=x;}  
#define	TMR1INTERRUPTEN()       {IEC0bits.T1IE=1;}
#define	TMR1INTERRUPTDIS()      {IEC0bits.T1IE=0;}
#define TMR1CLRINTFLAG()        {IFS0bits.T1IF=0;}
  
  
#ifdef __cplusplus
}
#endif


#endif /* __LPC_UART_H_ */

/**
 * @}
 */

/* --------------------------------- End Of File ------------------------------ */
