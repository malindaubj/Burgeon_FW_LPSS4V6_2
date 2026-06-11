#include "SystemHandling.h"

uint32_t SystmeTickValue;
uint8_t CurrentSystemMode=ReadyMode;

///*********************************************************************//**
// * @brief       Program Mode
// * @param[in]   NONE
// * @return      NONE
// **********************************************************************/
//void SystemProgrammode()
//{
//	uint32_t Endtime;
//
//	Endtime=SystmeTickValue;
//	if((0xFFFFFFFF-Endtime)<ProgramDelayTime)
//	{
//		Endtime=0xFFFFFFFF-Endtime;
//		Endtime=ProgramDelayTime-Endtime;
//	}
//
//	else
//	{
//		Endtime+=ProgramDelayTime;
//	}
//
//	while(Endtime!=SystmeTickValue){}
//	InvokeISP();
//
//}
//
///*********************************************************************//**
// * @brief       Reboot the system by using the WDT.
// * @param[in]   NONE
// * @return      NONE
// **********************************************************************/
void SysReboot()
{
    uint32_t Tempreset;
	SYSKEY=0x00000000;
        SYSKEY=0xAA996655;
        SYSKEY=0x556699AA;
        RSWRST=0x00000001;
        Tempreset=RSWRST;													//reset the processor
	while(1){}
}

/********************************************************************
 * @brief       Count System timing.
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void SyatemTickCnt()
{
	SystmeTickValue++;
}

/********************************************************************
 * @brief       Read the system time Tick.
 * @param[in]   NONE
 * @return      System time tick value
 *********************************************************************/
uint32_t SystemTickCnt()
{
	return SystmeTickValue;
}

/********************************************************************
 * @brief       set the system mode.
 * @param[in]   mode
 * @return      process stat
 *              0=No Error
 *              Error number
 *********************************************************************/
uint8_t SetSystemMode(uint8_t tempSysMode)
{
	switch(tempSysMode)
	{
		case ReadyMode:
			//if(ErrorReset())													//reset the error
			//{
			//	return 1;														//indicate that error can't clear
			//}
			CurrentSystemMode=ReadyMode;										//set the current mode as ready mode
			break;

		case EmissionMode:

			CurrentSystemMode=EmissionMode;										//set to Emission mode
			break;

		case ErrorMode:

			CurrentSystemMode=ErrorMode;										//set to Emission mode
			break;

		default:
			return 3;															//indicate the wrong mode set.
	}
	return 0;
}

/********************************************************************
 * @brief       Read the system mode.
 * @param[in]   mode
 * @return      Current system mode
 *********************************************************************/
uint8_t ReadSystemMode()
{
	return CurrentSystemMode;													//return the ststem mode
}