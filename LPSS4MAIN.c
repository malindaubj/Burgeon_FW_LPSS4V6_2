//#include "SMGConfig.h"
#include    "LPSS4Config/LPSS4HardwareProfile.h"
#include    "API/User_interface.h"
#include    "API/VIctrl.h"
#include    "API/CG_control.h"
#include    "API/DigitalIO.h"

/*********************************************************************//**
 * @brief		IRQ handler for System tick.
 * @param[in]	NONE
 * @return		NONE
 **********************************************************************/
void __ISR(_TIMER_1_VECTOR,IPL4AUTO) SysTick_InterruptHandler(void)
{
    //system tick count
//	SyatemTickCnt();
    //watchDog timer for the user interface
	WatchDogTimerService();
    //monitoring time
	MonParameterTimerService();
    //internal CG service period
    INTCGServicePeriod();
    //CG interface time out
    CGInterfaceTimeout();
    //internal CG level interlock Service
    INTCGLevelIntlkService();
    //internal CG flow interlock Service
    INTCGFlowIntlkService();
    //external CG level interlock Service
    EXTCGLevelIntlkService();
    //external CG flow interlock Service
    EXTCGFlowIntlkService();
    //LDD over temperature interlock Service
    LDDOverTempIntlkService();
    //LDD load fault interlock Service
    LDDLoadFaultIntlkService();
    
    TRILEDServicePeriod();
    
    SMSInterfaceTimeout();
    //clear the flag
    SysTickFlagClr();
    
}

/*********************************************************************//**
 * @brief		Main function.
 * @param[in]	NONE
 * @return		NONE
 **********************************************************************/
void main()
{
    //System initialization 
    SYS_Initialize();								//start the shutter service timer
    
    SysTickInit();
    UserInterfaceInit();
    VIctrlInit();
    CGInterfaceInit();
    SMSRs232Init();
    TriLEDInit();
    
   /* HVPSLEDRedDuty(20000);				
   	//HVPSLEDRedStart();
    
    HVPSLEDGreenDuty(20000);				
   	//HVPSLEDGreenStart();
    
    HVPSLEDBlueDuty(20000);				
   	//HVPSLEDBlueStart();
    
    ChilLEDRedDuty(20000);				
   	//ChilLEDRedStart();
    
    ChilLEDGreenDuty(20000);				
   	//ChilLEDGreenStart();
    
    ChilLEDBlueDuty(20000);				
   	//ChilLEDBlueStart();
    
    HeadLEDRedDuty(20000);				
   	//HeadLEDRedStart();
    
    HeadLEDGreenDuty(20000);				
   	//HeadLEDGreenStart();
    
    HeadLEDBlueDuty(20000);				
   	//HeadLEDBlueStart(); */

    
    while(1)																	//main loop
    {
        UserCmdProcessing();
        //check CG Service over
        if(CGServicePeriodStatus())
        {
            //service the internal CG
            INTCGService();
        }
        

    
        
        /*if(TRILEDServicePeriodStatus())
        {
            TriLEDService();
            TRILEDServicePeriodStart();
        }*/
    }
        
}
