#ifndef __PIC32MK_CDAC_H_
#define __PIC32MK_CDAC_H_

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
  
#define REFHAVDD 		0x00000003

//CDAC1  
#define CDAC1REFSEL(x)          {DAC1CONbits.REFSEL=x;} 
#define CDAC1OUTEN()            {DAC1CONbits.DACOE=1;}
#define CDAC1OUTDIS()           {DAC1CONbits.DACOE=0;}
#define CDAC1EN()               {DAC1CONbits.ON=1;}
#define CDAC1DIS()              {DAC1CONbits.ON=0;}
#define CDAC1DATA(x)            {DAC1CONbits.DACDAT=x;}
  
//CDAC2  
#define CDAC2REFSEL(x)          {DAC2CONbits.REFSEL=x;} 
#define CDAC2OUTEN()            {DAC2CONbits.DACOE=1;}
#define CDAC2OUTDIS()           {DAC2CONbits.DACOE=0;}
#define CDAC2EN()               {DAC2CONbits.ON=1;}
#define CDAC2DIS()              {DAC2CONbits.ON=0;}
#define CDAC2DATA(x)            {DAC2CONbits.DACDAT=x;}
  
//CDAC3 
#define CDAC3REFSEL(x)          {DAC3CONbits.REFSEL=x;} 
#define CDAC3OUTEN()            {DAC3CONbits.DACOE=1;}
#define CDAC3OUTDIS()           {DAC3CONbits.DACOE=0;}
#define CDAC3EN()               {DAC3CONbits.ON=1;}
#define CDAC3DIS()              {DAC3CONbits.ON=0;}
#define CDAC3DATA(x)            {DAC3CONbits.DACDAT=x;}
  
#ifdef __cplusplus
}
#endif


#endif /* __PIC32MK_CADC_ */

/**
 * @}
 */

/* --------------------------------- End Of File ------------------------------ */
