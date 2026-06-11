#ifndef __SYSTEMHANDLING_H_
#define __SYSTEMHANDLING_H_

//#include "lpc_wwdt.h"
//#include "lpc_types.h"
//#include "lpc_iap.h"
//#include "API\CurrentDriveCtrl.h"
//#include "API\DigitalIO.h"
#include "../Core/Device/MICROCHIP/PIC32MK/Include/device.h"
//#include "CurrentDriveCtrl.h"

//Watchodog time out in 5 seconds
#define	WDT_TIMEOUT			5000000
#define	ProgramDelayTime	10000

typedef enum
{
	ReadyMode=0,																//ready mode
	StandByMode,
	Flashingmode,
	EmissionMode,																//Emission mode
	ErrorMode																	//error mode
}SystemMode;

void SysReboot();
void SyatemTickCnt();
//void SystemProgrammode();
uint32_t SystemTickCnt();
uint8_t SetSystemMode(uint8_t tempSysMode);
uint8_t ReadSystemMode();

#endif /* _SYSTEMHANDLING_H_ */