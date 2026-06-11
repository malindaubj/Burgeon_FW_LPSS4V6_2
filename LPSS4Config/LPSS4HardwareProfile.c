#include "LPSS4HardwareProfile.h"

// ****************************************************************************
// ****************************************************************************
// Section: Configuration Bits
// ****************************************************************************
// ****************************************************************************

/*** DEVCFG0 ***/
#pragma config DEBUG = OFF              // Background Debugger Enable (Debugger is disabled)
#pragma config JTAGEN = OFF              // JTAG Enable (JTAG Port Enabled)
#pragma config ICESEL = ICS_PGx1        // ICE/ICD Comm Channel Select (Communicate on PGEC1/PGED1)
#pragma config TRCEN = OFF               // Trace Enable (Trace features in the CPU are enabled)
#pragma config BOOTISA = MIPS32         // Boot ISA Selection (Boot code and Exception code is MIPS32)
#pragma config FECCCON = ECC_DECC_DISABLE_ECCON_WRITABLE// Dynamic Flash ECC Configuration Bits (ECC and Dynamic ECC are disabled (ECCCON<1:0> bits are writable))
#pragma config FSLEEP = OFF             // Flash Sleep Mode (Flash is powered down when the device is in Sleep mode)
#pragma config DBGPER = PG_ALL          // Debug Mode CPU Access Permission (Allow CPU access to all permission regions)
#pragma config SMCLR = MCLR_NORM        // Soft Master Clear Enable (MCLR pin generates a normal system Reset)
#pragma config SOSCGAIN = G2            // Secondary Oscillator Gain Control bits (Gain is G2)
#pragma config SOSCBOOST = ON           // Secondary Oscillator Boost Kick Start Enable bit (Boost the kick start of the oscillator)
#pragma config POSCGAIN = G3            // Primary Oscillator Coarse Gain Control bits (Gain Level 3 (highest))
#pragma config POSCBOOST = ON           // Primary Oscillator Boost Kick Start Enable bit (Boost the kick start of the oscillator)
#pragma config POSCFGAIN = G3           // Primary Oscillator Fine Gain Control bits (Gain is G3)
#pragma config POSCAGCDLY = AGCRNG_x_25ms// AGC Gain Search Step Settling Time Control (Settling time = 25ms x AGCRNG)
#pragma config POSCAGCRNG = ONE_X       // AGC Lock Range bit (Range 1x)
#pragma config POSCAGC = Automatic      // Primary Oscillator Gain Control bit (Automatic Gain Control for Oscillator)
#pragma config EJTAGBEN = NORMAL        // EJTAG Boot Enable (Normal EJTAG functionality)

// DEVCFG1
#pragma config FNOSC = SPLL             // Oscillator Selection Bits (Low Power RC Osc (LPRC))
#pragma config DMTINTV = WIN_127_128    // DMT Count Window Interval (Window/Interval value is 127/128 counter value)
#pragma config FSOSCEN = ON             // Secondary Oscillator Enable (Enable Secondary Oscillator)
#pragma config IESO = ON                // Internal/External Switch Over (Enabled)
#pragma config POSCMOD = HS            // Primary Oscillator Configuration (Primary osc disabled)
#pragma config OSCIOFNC = OFF           // CLKO Output Signal Active on the OSCO Pin (Disabled)
#pragma config FCKSM = CSECME           // Clock Switching and Monitor Selection (Clock Switch Enabled, FSCM Enabled)
#pragma config WDTPS = PS1048576        // Watchdog Timer Postscaler (1:1048576)
#pragma config WDTSPGM = STOP           // Watchdog Timer Stop During Flash Programming (WDT stops during Flash programming)
#pragma config WINDIS = NORMAL          // Watchdog Timer Window Mode (Watchdog Timer is in non-Window mode)
#pragma config FWDTEN = OFF             // Watchdog Timer Enable (WDT Disabled)
#pragma config FWDTWINSZ = WINSZ_25     // Watchdog Timer Window Size (Window size is 25%)
#pragma config DMTCNT = DMT31           // Deadman Timer Count Selection (2^31 (2147483648))
#pragma config FDMTEN = OFF              // Deadman Timer Enable (Deadman Timer is enabled)

// DEVCFG2
#pragma config FPLLIDIV = DIV_3         // System PLL Input Divider (1x Divider)
#pragma config FPLLRNG = RANGE_8_16_MHZ	// System PLL Input Range (8-16 MHz Input)
#pragma config FPLLICLK = PLL_POSC       // System PLL Input Clock Selection (POSC is input to the System PLL)
#pragma config FPLLMULT = MUL_40       // System PLL Multiplier (PLL Multiply by 10)
#pragma config FPLLODIV = DIV_2        // System PLL Output Clock Divider (2x Divider)
#pragma config BORSEL = HIGH            // Brown-out trip voltage (BOR trip voltage 2.1v (Non-OPAMP deviced operation))
#pragma config UPLLEN = OFF             // USB PLL Enable (USB PLL Disabled)

// DEVCFG3
#pragma config USERID = 0xFFFF          // Enter Hexadecimal value (Enter Hexadecimal value)
#pragma config FUSBIDIO2 = ON           // USB2 USBID Selection (USBID pin is controlled by the USB2 module)
#pragma config FVBUSIO2 = ON            // USB2 VBUSON Selection bit (VBUSON pin is controlled by the USB2 module)
#pragma config PGL1WAY = ON             // Permission Group Lock One Way Configuration bit (Allow only one reconfiguration)
#pragma config PMDL1WAY = ON            // Peripheral Module Disable Configuration (Allow only one reconfiguration)
#pragma config IOL1WAY = ON             // Peripheral Pin Select Configuration (Allow only one reconfiguration)
#pragma config FUSBIDIO1 = ON           // USB1 USBID Selection (USBID pin is controlled by the USB1 module)
#pragma config FVBUSIO1 = ON            // USB2 VBUSON Selection bit (VBUSON pin is controlled by the USB1 module)

// DEVCP
#pragma config CP = OFF                 // Code Protect (Protection Disabled)

// SEQ
#pragma config TSEQ = 0xFFFF            // Boot Flash True Sequence Number (Enter Hexadecimal value)
#pragma config CSEQ = 0xFFFF            // Boot Flash Complement Sequence Number (Enter Hexadecimal value)

/*******************************************************************************
  Function:
    void SYS_Initialize ( void *data )

  Summary:
    Initializes the board, services, drivers, application and other modules.

  Remarks:
 */

void SYS_Initialize ()
{

    /* Start out with interrupts disabled before configuring any modules */
    __builtin_disable_interrupts();


//    CLK_Initialize();
    
    /* Configure CP0.K0 for optimal performance (cached instruction pre-fetch) */
    __builtin_mtc0(16, 0,(__builtin_mfc0(16, 0) | 0x3));

    /* Configure Wait States and Prefetch */
    CHECONbits.PFMWS = 3;
    CHECONbits.PREFEN = 0;

    LPSS4Assignment();
    POWER_Initialize();

    EVIC_Initialize();

    //ADC_Init();

	/* Enable global interrupts */
    __builtin_enable_interrupts();

}

void LPSS4Assignment(void)
{
    /* Unlock system for PPS configuration */
    SYSKEY = 0x00000000;
    SYSKEY = 0xAA996655;
    SYSKEY = 0x556699AA;
    
    /*Peripheral Module Enable Lock */
    CFGCONbits.PMDLOCK = 0;
    //CDAC2,CTMU,EEPROM                 =   ON
    //ADC,CDAC1,CDAC3                   =   OFF
    PMD1PWON(ADCPWON&DAC1PWON&DAC3PWON);
    //COMPAR1,COMPAR2,COMPAR3,COMPAR4   =   OFF
    //COMPAR5,OPAMP1,OPAMP2,OPAMP3      =   OFF
    //OPAMP5                            =   OFF
    PMD2PWON(ALLOFF);
    //OC1,OC8,OC9                       =   ON
    //IC1,IC2,IC3,IC4,IC5,IC6,IC7,IC8   =   OFF
    //IC9,IC10,IC11,IC12,IC13,IC14,IC15 =   OFF
    //IC16,OC2,OC3,OC4,OC5,OC6,OC7,OC10 =   OFF
    //OC11,OC12,OC13,OC14,OC15,OC16     =   OFF
    PMD3PWON(OC1PWON&OC2PWON&OC3PWON&OC4PWON&OC5PWON&OC6PWON&OC7PWON&OC8PWON&OC9PWON&OC10PWON&OC11PWON&OC14PWON);
    //TMR1,TMR4,TMR6,TMR9               =   ON
    //TMR2,TMR3,TMR5,TMR7,TMR8,PWM1,PWM2=   OFF
    //PWM3,PWM4,PWM5,PWM6,PWM7,PWM8,PWM9=   OFF
    //PWM10,PWM11,PWM12                 =   OFF
    PMD4PWON(T1PWON&T2PWON&T4PWON&T6PWON&T9PWON);
    //UART1,UART2,UART3,UART4           =   ON
    //UART5,UART6,SPI1,SPI2,SPI3,SPI4   =   OFF
    //SPI5,SPI6,I2C1,I2C2,I2C3,I2C4,USB1=   OFF
    //USB2,CAN1,CAN2,CAN3,CAN4          =   OFF    
    PMD5PWON(U1PWON&U2PWON&U3PWON&U4PWON);
    //REFCLK1,REFCLK2,REFCLK3,REFCLK4   =   OFF
    //PMP,QEI5,QEI6,QEI1,QEI2,QEI3,QEI4 =   OFF
    PMD6PWON(ALLOFF);
    //DMA                               =   OFF
    PMD7PWON(ALLOFF);
    /*Peripheral Module Disable Lock */
    CFGCONbits.PMDLOCK = 1;    
    
    CFGCONbits.IOLOCK = 0;
    /* PPS Input Re-mapping */
    INT4R = RPA11;
    T2CKR = NA;
    T6CKR = NA;
    IC4R = NA;
    IC7R = NA;
    IC12R = NA;
    IC15R = NA;
    U3RXR = RPF1;
    U4CTSR = NA;
    U6RXR = RPA15;
    SDI1R = NA;
    SDI3R = RPG6;
    SCK4R = NA;
    SDI5R = NA;
    SS6R = NA;
    C3RXR = NA;
    REFIR = NA;

    INT3R = RPC8;
    T3CKR = NA;
    T7CKR = NA;
    IC3R = NA;
    IC8R = NA;
    IC11R = NA;
    IC16R = NA;
    U1CTSR = NA;
    U2RXR = RPG0;
    U5CTSR = NA;
    SDI2R = NA;
    SDI4R = NA;
    SCK6R = NA;
    C2RXR = RPD6;

    INT2R = RPD4;
    T4CKR = NA;
    T8CKR = NA;
    IC1R = NA;
    IC5R = NA;
    IC9R = NA;
    IC13R = NA;
    U1RXR = RPC6;
    U2CTSR = NA;
    U5RXR = NA;
    SS1R = NA;
    SS3R = NA;
    SS4R = NA;
    SS5R = NA;
    C1RXR = NA;
    OCFBR = NA;

    INT1R = RPB14;
    T5CKR = NA;
    T9CKR = NA;
    IC2R = NA;
    IC6R = NA;
    IC10R = NA;
    IC14R = NA;
    U3CTSR = NA;
    U4RXR = RPB10;
    U6CTSR = NA;
    SS2R = NA;
    SCK3R = NA;
    SCK5R = NA;
    SDI6R = NA;
    C4RXR = NA;
    OCFAR = NA;

    
    /* PPS Output Re-mapping */
    RPA0R = PPSOFF;
    RPB3R = PPSOFF;
    RPB4R = OC1;
    RPB15R = OC7;
    RPB7R = PPSOFF;
    RPC7R = U1TX;
    RPC0R = PPSOFF;
    RPA11R = PPSOFF;
    RPD5R = PPSOFF;
    RPG6R = PPSOFF;
    RPF1R = PPSOFF;
    RPE0R = PPSOFF;
    RPA15R = PPSOFF;

    RPA1R = PPSOFF;
    RPB5R = PPSOFF;
    RPB1R = OC2;
    //RPB1R = PPSOFF;
    RPB11R = U4TX;
    RPA8R = PPSOFF;
    RPC8R = PPSOFF;
    RPB12R = OC8;
    RPA12R = OC9;
    RPD6R = PPSOFF;
    RPG7R = SDO3;
    //RPG7R = OC2;
    RPG0R = PPSOFF;
    RPE1R = PPSOFF;
    RPA14R = PPSOFF;

    RPB6R = OC4;
    RPC15R = PPSOFF;
    RPA4R = PPSOFF;
    RPB13R = OC5;
    RPB2R = PPSOFF;
    RPC6R = PPSOFF;
    RPC1R = OC10;
    RPA7R = OC14;
    RPE14R = U6TX;
    RPG8R = SS3;
    RPF0R = U3TX;
    RPD4R = PPSOFF;

    RPB14R = PPSOFF;
    RPC12R = PPSOFF;
    RPB0R = PPSOFF;
    RPB10R = PPSOFF;
    RPB9R = OC6;
    RPC9R = C2TX;
    RPC2R = OC3;
    RPE15R = OC11;
    RPC10R = PPSOFF;
    RPG9R = SCK3;
    //RPG9R = OC3;
    RPG12R = PPSOFF;
    RPG1R = U2TX;
    RPD3R = PPSOFF;

    /* Peripheral Pin Select Lock */
    CFGCONbits.IOLOCK = 1;

    /*OC clock configure as alternative*/
    CFGCONbits.OCACLK=0;

    /* Lock system since done with clock configuration */
    SYSKEY = 0x33333333;
    
    /* PORTA Initialization */
    //0,1,4,8                       =   Analog
    //7,10,11,12,14,15              =   Digital    
    IOPORTATYPE(IOBIT0|IOBIT1|IOBIT4|IOBIT8);
    //0,1,11,15                     =   INPUT
    //4,7,8,10,12,14                =   OUTPUT
    IOPORTADIR(IOBIT0|IOBIT1|IOBIT11|IOBIT15);
    /* PORTB Initialization */
    //0                             =   Analog
    //1,4,5,6,7,9,10,11,12,13,14,15 =   Digital    
    IOPORTBTYPE(IOBIT0);
    //0,7,10,14                     =   INPUT
    //1,4,5,6,9,11,12,13,15         =   OUTPUT
    IOPORTBDIR(IOBIT0|IOBIT7|IOBIT10|IOBIT14);
    /* PORTC Initialization */
    //10                            =   Analog
    //0,1,2,6,7,8,9,11              =   Digital    
    IOPORTCTYPE(IOBIT10);
    //6,8                           =   INPUT
    //0,1,2,7,9,10,11               =   OUTPUT
    IOPORTCDIR(IOBIT6|IOBIT8);
    /* PORTD Initialization */
    //                              =   Analog
    //1,2,3,4,5,6,12,13,14,15       =   Digital    
    IOPORTDTYPE(0);
    //2,4,5,6                       =   INPUT
    //1,3,12,13,14,15               =   OUTPUT
    IOPORTDDIR(IOBIT2|IOBIT4|IOBIT5|IOBIT6);
    /* PORTE Initialization */
    //                              =   Analog
    //0,1,8,9,12,13,14,15           =   Digital    
    IOPORTETYPE(0);
    //0,12,13                       =   INPUT
    //1,8,9,14,15                   =   OUTPUT
    IOPORTEDIR(IOBIT0|IOBIT12|IOBIT13);
    /* PORTF Initialization */
    //                              =   Analog
    //0,1,5,6,7,12,13               =   Digital    
    IOPORTFTYPE(0);
    //1,6                           =   INPUT
    //0,5,7,12,13                   =   OUTPUT
    IOPORTFDIR(IOBIT1|IOBIT6);
    /* PORTG Initialization */
    //                              =   Analog
    //0,1,6,7,8,9,10,11,12,13,14,15 =   Digital    
    IOPORTGTYPE(0);
    //0,6,8,9,12,13,14,15           =   INPUT
    //1,7,10,11                     =   OUTPUT
    //IOPORTGDIR(IOBIT0|IOBIT6|IOBIT8|IOBIT9|IOBIT12|IOBIT13|IOBIT14|IOBIT15);
    IOPORTGDIR(IOBIT0|IOBIT6|IOBIT8|IOBIT12|IOBIT13|IOBIT14|IOBIT15);
}

