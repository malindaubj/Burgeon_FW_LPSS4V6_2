#ifndef __PIC32MK_GPIO_H_
#define __PIC32MK_GPIO_H_

/* Includes ------------------------------------------------------------------- */
#include <xc.h>
#include <sys/attribs.h>
#include "../LPSS4Config/LPSS4HardwareProfile.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* Public Macros -------------------------------------------------------------- */
/** @defgroup GPIO_Public_Macros  GPIO Public Macros
 * @{
 */

/** GPIO time-out definitions in case of using Read() and Write function
 * with Blocking Flag mode
 */ 
  
/*Input pin Peripheral definition*/
#define NA 0x0000000F
  
#define RPA0 0x00000000
#define RPB3 0x00000001
#define RPB4 0x00000002
#define RPB15 0x00000003
#define RPB7 0x00000004
#define RPC7 0x00000005
#define RPC0 0x00000006
#define RPA11 0x00000008
#define RPD5 0x00000009
#define RPG6 0x0000000A
#define RPF1 0x0000000B
#define RPE0 0x0000000C
#define RPA15 0x0000000D

#define RPA1 0x00000000
#define RPB5 0x00000001
#define RPB1 0x00000002
#define RPB11 0x00000003
#define RPB8 0x00000004
#define RPA8 0x00000005
#define RPC8 0x00000006
#define RPB12 0x00000007
#define RPA12 0x00000008
#define RPD6 0x00000009
#define RPG7 0x0000000A
#define RPG0 0x0000000B
#define RPE1 0x0000000C
#define RPA14 0x0000000D
  
#define RPB6 0x00000000
#define RPC15 0x00000001
#define RPA4 0x00000002
#define RPB13 0x00000003
#define RPB2 0x00000004
#define RPC6 0x00000005
#define RPC1 0x00000006
#define RPA7 0x00000007
#define RPE14 0x00000008
#define RPC13 0x00000009
#define RPG8 0x0000000A
#define RPF0 0x0000000C
#define RPD4 0x0000000D
  
#define RPB14 0x00000000
#define RPC12 0x00000001
#define RPB0 0x00000002
#define RPB10 0x00000003
#define RPB9 0x00000004
#define RPC9 0x00000005
#define RPC2 0x00000006
#define RPE15 0x00000008
#define RPC10 0x00000009
#define RPG9 0x0000000A
#define RPG12 0x0000000B
#define RPG1 0x0000000C
#define RPD3 0x0000000D
  
/*Peripheral output pin definition*/
#define PPSOFF 0x00000000
#define U1TX 0x00000001
#define U2RTS 0x00000002
#define SDO1 0x00000003
#define SDO2 0x00000004
#define OC1 0x00000005
#define OC7 0x00000006
#define C2OUT 0x00000007
#define C4OUT 0x00000008
#define OC13 0x00000009
#define U5RTS 0x0000000B
#define C1TX 0x0000000C
#define SDO3 0x0000000E
#define SCK4 0x0000000F
#define SDO5 0x00000010
#define SS6 0x00000011
#define REFCLKO4 0x00000012
#define QEICMP1 0x00000014
#define QEICMP5 0x00000015

#define U3RTS 0x00000001
#define U4TX 0x00000002
#define SDO1 0x00000003
#define SDO2 0x00000004
#define OC2 0x00000005
#define OC8 0x00000006
#define C3OUT 0x00000007
#define OC9 0x00000008
#define OC12 0x00000009
#define OC16 0x0000000A
#define U6RTS 0x0000000B
#define C4TX 0x0000000C
#define SDO3 0x0000000E
#define SDO4 0x0000000F
#define SDO5 0x00000010
#define SCK6 0x00000011
#define REFCLKO3 0x00000012
#define QEICMP2 0x00000014
#define QEICMP6 0x00000015

#define U3TX 0x00000001
#define U4RTS 0x00000002
#define SS1 0x00000003
#define OC4 0x00000005
#define OC5 0x00000006
#define REFCLKO1 0x00000007
#define C5OUT 0x00000008
#define OC10 0x00000009
#define OC14 0x0000000A
#define U6TX 0x0000000B
#define C3TX 0x0000000C
#define SS3 0x0000000E
#define SS4 0x0000000F
#define SS5 0x00000010
#define SDO6 0x00000011
#define REFCLKO2 0x00000012
#define QEICMP3 0x00000014

#define U1RTS 0x00000001
#define U2TX 0x00000002
#define SS2 0x00000004
#define OC3 0x00000005
#define OC6 0x00000006
#define C1OUT 0x00000007
#define OC11 0x00000009
#define OC15 0x0000000A
#define U5TX 0x0000000B
#define C2TX 0x0000000C
#define SCK3 0x0000000E
#define SDO4 0x0000000F
#define SCK5 0x00000010
#define SDO6 0x00000011
#define CTPLS 0x00000012
#define QEICMP4 0x00000014
  
//Pin position
#define IOBIT0 0x00000001
#define IOBIT1 0x00000002
#define IOBIT2 0x00000004
#define IOBIT3 0x00000008
#define IOBIT4 0x00000010
#define IOBIT5 0x00000020
#define IOBIT6 0x00000040
#define IOBIT7 0x00000080
#define IOBIT8 0x00000100
#define IOBIT9 0x00000200
#define IOBIT10 0x00000400
#define IOBIT11 0x00000800
#define IOBIT12 0x00001000
#define IOBIT13 0x00002000
#define IOBIT14 0x00004000
#define IOBIT15 0x00008000
#define IOBIT16 0x00010000
#define IOBIT17 0x00020000
#define IOBIT18 0x00040000
#define IOBIT19 0x00080000
#define IOBIT20 0x00100000
#define IOBIT21 0x00200000
#define IOBIT22 0x00400000
#define IOBIT23 0x00800000
#define IOBIT24 0x01000000
#define IOBIT25 0x02000000
#define IOBIT26 0x04000000
#define IOBIT27 0x08000000
#define IOBIT28 0x10000000
#define IOBIT29 0x20000000
#define IOBIT30 0x40000000
#define IOBIT31 0x80000000
  
#define CNEDGEDETECT		0x00000800
#define CNLEVLDETECT		0x00000000

#define CN_IDEL_STOP     	0x00002000
#define CN_IDEL_RUN      	0x00000000

//PORTA  
#define IOPORTATYPE(x)              {ANSELA=x;}
#define IOPORTADIR(x)               {TRISA=x;}
#define IOPORTAINPSTATREAD()        PORTA
#define IOPORTAOUTPSTATWRITE()      {LATA=x;}
#define IOPORTAOUTPSTATREAD()       LATA
#define IOPORTADRAIN(x)             {ODCA=x;}
#define IOPORTACNPULLUP(x)          {CNPUA=x;}
#define IOPORTACNPULLDOWN(x)        {CNPDA=x;}
#define IOPORTACNCONFIG(x)          {CNCONA=x;}
#define IOPORTACNEN()               {CNCONAbits.ON=1;}
#define IOPORTACNDIS()              {CNCONAbits.ON=0;}
#define IOPORTACNLEVLPEDGEEN(x)     {CNENA=x;}
#define IOPORTACNSTAT()             CNSTATA 
#define IOPORTACNNEDGEEN(x)         {CNNEA=x;}
#define IOPORTACHANGETYPE()         CNFA
#define IOPORTASLEWRATE(x,y)        {SRCON0A=x;SRCON1A=y;}
#define	IOPORTACNINTPRIORITY(x)     {IPC11bits.CNAIP=x;}
#define	IOPORTACNINTSUBPRIORITY(x)  {IPC11bits.CNAIS=x;}
#define IOPORTACNINTEN()            {IEC1bits.CNAIE=1;}
#define IOPORTACNINTDIS()           {IEC1bits.CNAIE=0;}
#define IOPORTACNCLRINTFLAG()       {IFS1bits.CNAIF=0;}
  
//PORTB  
#define IOPORTBTYPE(x)              {ANSELB=x;}
#define IOPORTBDIR(x)               {TRISB=x;}
#define IOPORTBINPSTATREAD()        PORTB
#define IOPORTBOUTPSTATWRITE()      {LATB=x;}
#define IOPORTBOUTPSTATREAD()       LATB
#define IOPORTBDRAIN(x)             {ODCB=x;}
#define IOPORTBCNPULLUP(x)          {CNPUB=x;}
#define IOPORTBCNPULLDOWN(x)        {CNPDB=x;}
#define IOPORTBCNCONFIG(x)          {CNCONB=x;}
#define IOPORTBCNEN()               {CNCONBbits.ON=1;}
#define IOPORTBCNDIS()              {CNCONBbits.ON=0;}
#define IOPORTBCNLEVLPEDGEEN(x)     {CNENB=x;}
#define IOPORTBCNSTAT()             CNSTATB
#define IOPORTBCNNEDGEEN(x)         {CNNEB=x;}
#define IOPORTBCHANGETYPE()         CNFB
#define IOPORTBSLEWRATE(x,y)        {SRCON0B=x;SRCON1B=y;}  
#define	IOPORTBCNINTPRIORITY(x)     {IPC11bits.CNBIP=x;}
#define	IOPORTBCNINTSUBPRIORITY(x)  {IPC11bits.CNBIS=x;}
#define IOPORTBCNINTEN()            {IEC1bits.CNBIE=1;}
#define IOPORTBCNINTDIS()           {IEC1bits.CNBIE=0;}
#define IOPORTBCNCLRINTFLAG()       {IFS1bits.CNBIF=0;}
  
//PORTC
#define IOPORTCTYPE(x)              {ANSELC=x;}
#define IOPORTCDIR(x)               {TRISC=x;}
#define IOPORTCINPSTATREAD()        PORTC
#define IOPORTCOUTPSTATWRITE()      {LATC=x;}
#define IOPORTCOUTPSTATREAD()       LATC
#define IOPORTCDRAIN(x)             {ODCC=x;}
#define IOPORTCCNPULLUP(x)          {CNPUC=x;}
#define IOPORTCCNPULLDOWN(x)        {CNPDC=x;}
#define IOPORTCCNCONFIG(x)          {CNCONC=x;}
#define IOPORTCCNEN()               {CNCONCbits.ON=1;}
#define IOPORTCCNDIS()              {CNCONCbits.ON=0;}
#define IOPORTCCNLEVLPEDGEEN(x)     {CNENC=x;}
#define IOPORTCCNSTAT()             CNSTATC
#define IOPORTCCNNEDGEEN(x)         {CNNEC=x;}
#define IOPORTCCHANGETYPE()         CNFC
#define IOPORTCSLEWRATE(x,y)        {SRCON0C=x;SRCON1C=y;}  
#define	IOPORTCCNINTPRIORITY(x)     {IPC11bits.CNCIP=x;}
#define	IOPORTCCNINTSUBPRIORITY(x)  {IPC11bits.CNCIS=x;}
#define IOPORTCCNINTEN()            {IEC1bits.CNCIE=1;}
#define IOPORTCCNINTDIS()           {IEC1bits.CNCIE=0;}
#define IOPORTCCNCLRINTFLAG()       {IFS1bits.CNCIF=0;}
  
//PORTD
#define IOPORTDTYPE(x)              {ANSELD=x;}
#define IOPORTDDIR(x)               {TRISD=x;}
#define IOPORTDINPSTATREAD()        PORTD
#define IOPORTDOUTPSTATWRITE()      {LATD=x;}
#define IOPORTDOUTPSTATREAD()       LATD
#define IOPORTDDRAIN(x)             {ODCD=x;}
#define IOPORTDCNPULLUP(x)          {CNPUD=x;}
#define IOPORTDCNPULLDOWN(x)        {CNPDD=x;}
#define IOPORTDCNCONFIG(x)          {CNCOND=x;}
#define IOPORTDCNEN()               {CNCONDbits.ON=1;}
#define IOPORTDCNDIS()              {CNCONDbits.ON=0;}
#define IOPORTDCNLEVLPEDGEEN(x)     {CNEND=x;}
#define IOPORTDCNSTAT()             CNSTATD
#define IOPORTDCNNEDGEEN(x)         {CNNED=x;}
#define IOPORTDCHANGETYPE()         CNFD
#define IOPORTDSLEWRATE(x,y)        {SRCON0D=x;SRCON1D=y;}
#define	IOPORTDCNINTPRIORITY(x)     {IPC11bits.CNDIP=x;}
#define	IOPORTDCNINTSUBPRIORITY(x)  {IPC11bits.CNDIS=x;}
#define IOPORTDCNINTEN()            {IEC1bits.CNDIE=1;}
#define IOPORTDCNINTDIS()           {IEC1bits.CNDIE=0;}
#define IOPORTDCNCLRINTFLAG()       {IFS1bits.CNDIF=0;}  
//PORTE
#define IOPORTETYPE(x)              {ANSELE=x;}
#define IOPORTEDIR(x)               {TRISE=x;}
#define IOPORTEINPSTATREAD()        PORTE
#define IOPORTEOUTPSTATWRITE()      {LATE=x;}
#define IOPORTEOUTPSTATREAD()       LATE
#define IOPORTEDRAIN(x)             {ODCE=x;}
#define IOPORTECNPULLUP(x)          {CNPUE=x;}
#define IOPORTECNPULLDOWN(x)        {CNPDE=x;}
#define IOPORTECNCONFIG(x)          {CNCONE=x;}
#define IOPORTECNEN()               {CNCONEbits.ON=1;}
#define IOPORTECNDIS()              {CNCONEbits.ON=0;}
#define IOPORTECNLEVLPEDGEEN(x)     {CNENE=x;}
#define IOPORTECNSTAT()             CNSTATE
#define IOPORTECNNEDGEEN(x)         {CNNEE=x;}
#define IOPORTECHANGETYPE()         CNFE
#define IOPORTESLEWRATE(x,y)        {SRCON0E=x;SRCON1E=y;}  
#define	IOPORTECNINTPRIORITY(x)     {IPC12bits.CNEIP=x;}
#define	IOPORTECNINTSUBPRIORITY(x)  {IPC12bits.CNEIS=x;}
#define IOPORTECNINTEN()            {IEC1bits.CNEIE=1;}
#define IOPORTECNINTDIS()           {IEC1bits.CNEIE=0;}
#define IOPORTECNCLRINTFLAG()       {IFS1bits.CNEIF=0;}
  
//PORTF
#define IOPORTFTYPE(x)              {ANSELF=x;}
#define IOPORTFDIR(x)               {TRISF=x;}
#define IOPORTFINPSTATREAD()        PORTF
#define IOPORTFOUTPSTATWRITE()      {LATF=x;}
#define IOPORTFOUTPSTATREAD()       LATF
#define IOPORTFDRAIN(x)             {ODCF=x;}
#define IOPORTFCNPULLUP(x)          {CNPUF=x;}
#define IOPORTFCNPULLDOWN(x)        {CNPDF=x;}
#define IOPORTFCNCONFIG(x)          {CNCONF=x;}
#define IOPORTFCNEN()               {CNCONFbits.ON=1;}
#define IOPORTFCNDIS()              {CNCONFbits.ON=0;}
#define IOPORTFCNLEVLPEDGEEN(x)     {CNENF=x;}
#define IOPORTFCNSTAT()             CNSTATF
#define IOPORTFCNNEDGEEN(x)         {CNNEF=x;}
#define IOPORTFCHANGETYPE()         CNFF
#define IOPORTFSLEWRATE(x,y)        {SRCON0F=x;SRCON1F=y;}  
#define	IOPORTFCNINTPRIORITY(x)     {IPC12bits.CNFIP=x;}
#define	IOPORTFCNINTSUBPRIORITY(x)  {IPC12bits.CNFIS=x;}
#define IOPORTFCNINTEN()            {IEC1bits.CNFIE=1;}
#define IOPORTFCNINTDIS()           {IEC1bits.CNFIE=0;}
#define IOPORTFCNCLRINTFLAG()       {IFS1bits.CNFIF=0;}
  
//PORTG
#define IOPORTGTYPE(x)              {ANSELG=x;}
#define IOPORTGDIR(x)               {TRISG=x;}
#define IOPORTGINPSTATREAD()        PORTG
#define IOPORTGOUTPSTATWRITE()      {LATG=x;}
#define IOPORTGOUTPSTATREAD()       LATG
#define IOPORTGDRAIN(x)             {ODCG=x;}
#define IOPORTGCNPULLUP(x)          {CNPUG=x;}
#define IOPORTGCNPULLDOWN(x)        {CNPDG=x;}
#define IOPORTGCNCONFIG(x)          {CNCONG=x;}
#define IOPORTGCNEN()               {CNCONGbits.ON=1;}
#define IOPORTGCNDIS()              {CNCONGbits.ON=0;}
#define IOPORTGCNLEVLPEDGEEN(x)     {CNENG=x;}
#define IOPORTGCNSTAT()             CNSTATG
#define IOPORTGCNNEDGEEN(x)         {CNNEG=x;}
#define IOPORTGCHANGETYPE()         CNFG 
#define	IOPORTGCNINTPRIORITY(x)     {IPC12bits.CNGIP=x;}
#define	IOPORTGCNINTSUBPRIORITY(x)  {IPC12bits.CNGIS=x;}
#define IOPORTGCNINTEN()            {IEC1bits.CNGIE=1;}
#define IOPORTGCNINTDIS()           {IEC1bits.CNGIE=0;}
#define IOPORTGCNCLRINTFLAG()       {IFS1bits.CNGIF=0;}
  
#ifdef __cplusplus
}
#endif


#endif /* __PIC32MK_GPIO_ */

/**
 * @}
 */

/* --------------------------------- End Of File ------------------------------ */
