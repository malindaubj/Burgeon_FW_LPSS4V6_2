/*******************************************************************************
  SYS CLK Static Functions for Clock System Service

  Company:
    Microchip Technology Inc.

  File Name:
    plib_clk.h

  Summary:
    SYS CLK static function interface for the Clock System Service.

  Description:
    The Clock System Service provides a simple interface to manage the
    oscillators on Microchip microcontrollers. This file defines the static
    implementation for the Clock System Service.

  Remarks:
    Static functions incorporate all system clock configuration settings as
    determined by the user via the Microchip Harmony Configurator GUI.
    It provides static version of the routines, eliminating the need for an
    object ID or object handle.

    Static single-open interfaces also eliminate the need for the open handle.

*******************************************************************************/

/*******************************************************************************
* Copyright (C) 2019 Microchip Technology Inc. and its subsidiaries.
*
* Subject to your compliance with these terms, you may use Microchip software
* and any derivatives exclusively with Microchip products. It is your
* responsibility to comply with third party license terms applicable to your
* use of third party software (including open source software) that may
* accompany Microchip software.
*
* THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES, WHETHER
* EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED
* WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
* PARTICULAR PURPOSE.
*
* IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
* INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
* WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
* BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE
* FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS IN
* ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF ANY,
* THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
*******************************************************************************/

#ifndef PLIB_CLK_H
#define PLIB_CLK_H

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <stddef.h>
#include <stdbool.h> 

// DOM-IGNORE-BEGIN
#ifdef __cplusplus // Provide C++ Compatibility

	extern "C" {

#endif
// DOM-IGNORE-END
          
#define PMBIT0 0xFFFFFFFE
#define PMBIT1 0xFFFFFFFD
#define PMBIT2 0xFFFFFFFB
#define PMBIT3 0xFFFFFFF7
#define PMBIT4 0xFFFFFFEF
#define PMBIT5 0xFFFFFFDF
#define PMBIT6 0xFFFFFFBF
#define PMBIT7 0xFFFFFF7F
#define PMBIT8 0xFFFFFEFF
#define PMBIT9 0xFFFFFDFF
#define PMBIT10 0xFFFFFBFF
#define PMBIT11 0xFFFFF7FF
#define PMBIT12 0xFFFFEFFF
#define PMBIT13 0xFFFFDFFF
#define PMBIT14 0xFFFFBFFF
#define PMBIT15 0xFFFF7FFF
#define PMBIT16 0xFFFEFFFF
#define PMBIT17 0xFFFDFFFF
#define PMBIT18 0xFFFBFFFF
#define PMBIT19 0xFFF7FFFF
#define PMBIT20 0xFFEFFFFF
#define PMBIT21 0xFFDFFFFF
#define PMBIT22 0xFFBFFFFF
#define PMBIT23 0xFF7FFFFF
#define PMBIT24 0xFEFFFFFF
#define PMBIT25 0xFDFFFFFF
#define PMBIT26 0xFBFFFFFF
#define PMBIT27 0xF7FFFFFF
#define PMBIT28 0xEFFFFFFF
#define PMBIT29 0xDFFFFFFF
#define PMBIT30 0xBFFFFFFF
#define PMBIT31 0x7FFFFFFF

#define ALLOFF  0xFFFFFFFF
          
#define ADCPWON PMBIT0
#define DAC1PWON PMBIT4
#define DAC2PWON PMBIT5
#define DAC3PWON PMBIT6
#define CTMU1PWON PMBIT8
#define EEPWON PMBIT9
          
#define PMD1PWON(x) {PMD1=x;}

#define C1PWON PMBIT0
#define C2PWON PMBIT1
#define C3PWON PMBIT2
#define C4PWON PMBIT3
#define C5PWON PMBIT4
#define OPA1PWON PMBIT16
#define OPA2PWON PMBIT17
#define OPA3PWON PMBIT18
#define OPA5PWON PMBIT20
          
#define PMD2PWON(x) {PMD2=x;}

#define IC1PWON PMBIT0
#define IC2PWON PMBIT1
#define IC3PWON PMBIT2
#define IC4PWON PMBIT3
#define IC5PWON PMBIT4
#define IC6PWON PMBIT5
#define IC7PWON PMBIT6
#define IC8PWON PMBIT7
#define IC9PWON PMBIT8
#define IC10PWON PMBIT9
#define IC11PWON PMBIT10
#define IC12PWON PMBIT11
#define IC13PWON PMBIT12
#define IC14PWON PMBIT13
#define IC15PWON PMBIT14
#define IC16PWON PMBIT15
#define OC1PWON PMBIT16
#define OC2PWON PMBIT17
#define OC3PWON PMBIT18
#define OC4PWON PMBIT19
#define OC5PWON PMBIT20
#define OC6PWON PMBIT21
#define OC7PWON PMBIT22
#define OC8PWON PMBIT23
#define OC9PWON PMBIT24
#define OC10PWON PMBIT25
#define OC11PWON PMBIT26
#define OC12PWON PMBIT27
#define OC13PWON PMBIT28
#define OC14PWON PMBIT29
#define OC15PWON PMBIT30
#define OC16PWON PMBIT31

#define PMD3PWON(x) {PMD3=x;}
          
#define T1PWON PMBIT0
#define T2PWON PMBIT1
#define T3PWON PMBIT2
#define T4PWON PMBIT3
#define T5PWON PMBIT4
#define T6PWON PMBIT5
#define T7PWON PMBIT6
#define T8PWON PMBIT7
#define T9PWON PMBIT8
#define PWM1PWON PMBIT16
#define PWM2PWON PMBIT17
#define PWM3PWON PMBIT18
#define PWM4PWON PMBIT19
#define PWM5PWON PMBIT20
#define PWM6PWON PMBIT21
#define PWM7PWON PMBIT22
#define PWM8PWON PMBIT23
#define PWM9PWON PMBIT24
#define PWM10PWON PMBIT25
#define PWM11PWON PMBIT26
#define PWM12PWON PMBIT27

#define PMD4PWON(x) {PMD4=x;}
          
#define I2C1PWON PMBIT16
#define I2C2PWON PMBIT17
#define I2C3PWON PMBIT18
#define I2C4PWON PMBIT19
#define U1PWON PMBIT0
#define U2PWON PMBIT1
#define U3PWON PMBIT2
#define U4PWON PMBIT3
#define U5PWON PMBIT4
#define U6PWON PMBIT5
#define SPI1PWON PMBIT8
#define SPI2PWON PMBIT9
#define SPI3PWON PMBIT10
#define SPI4PWON PMBIT11
#define SPI5PWON PMBIT12
#define SPI6PWON PMBIT13
#define USB1PWON PMBIT24
#define USB2PWON PMBIT25
#define CAN1PWON PMBIT28
#define CAN2PWON PMBIT29
#define CAN3PWON PMBIT30
#define CAN4PWON PMBIT31

#define PMD5PWON(x) {PMD5=x;}
          
#define REFO1PWON PMBIT8
#define REFO2PWON PMBIT9
#define REFO3PWON PMBIT10
#define REFO4PWON PMBIT11
#define PMP1PWON PMBIT16
#define QEI5PWON PMBIT18
#define QEI6PWON PMBIT19
#define QEI1PWON PMBIT24
#define QEI2PWON PMBIT25
#define QEI3PWON PMBIT26
#define QEI4PWON PMBIT27

#define PMD6PWON(x) {PMD6=x;}  
          
#define DMAPWON PMBIT4
          
#define PMD7PWON(x) {PMD7=x;}       

          

 
// *****************************************************************************
// *****************************************************************************
// Section: CLK Module System Interface Routines
// *****************************************************************************
// *****************************************************************************

// *****************************************************************************
/* Function:
    void CLK_Initialize( void )

  Summary:
    Initializes hardware of the System Clock and Peripheral Clock.
    
  Description:
    This function initializes the hardware of System Clock and Peripheral Clocks.

  Precondition:
    None.

  Parameters:
    None.

  Returns:
    None.

  Example:
    <code>
    //Example 1: Do not alter the configuration bit settings
    CLK_Initialize ( );

    </code>

  Remarks:
    None.
*/

void CLK_Initialize( void );

// DOM-IGNORE-BEGIN
#ifdef __cplusplus  // Provide C++ Compatibility

    }

#endif
// DOM-IGNORE-END

#endif //PLIB_CLK_H

