#include "VIctrl.h"

uint16_t    MaximumCtrlVoltage=DefaultMaxVoltage;
uint16_t    MaximumCtrlCurrent=DefaultMaxCurrent;
uint16_t    VIDACFactor=4000;
uint16_t    CtrlSetVoltage=0;
uint16_t    CtrlSetCurrent=0;
uint16_t    CtrlSetOutCurrent=0;
uint16_t    CtrlSetOutVoltage=0;
uint16_t    LastVoltPulse=0; 
uint16_t    LastCurrentPulse=0;
uint32_t    QPulseWidthCnt=(GetPeripheralClk()/1000000)*MinQPulseWidth;
uint32_t    QPulseWidth=MinQPulseWidth;
uint32_t    QDelayCnt=(GetPeripheralClk()/1000000)*MinQDelay;
uint32_t    QDelay=MinQDelay;
uint32_t    QDelayStepCnt=(GetPeripheralClk()/1000000)*MinQDelayStep;
uint32_t    QDelayStep=MinQDelayStep;
uint32_t    QCurrentDelayCnt=0;
uint16_t    QDivisionCnt=1;
uint16_t    QDivision=MinQDivision;
uint16_t    FirePulseRate=MinFirePulseRate;
uint32_t    FirePulsePeriodCnt=(GetPeripheralClk()/MinFirePulseRate)-1;
uint32_t    FirePulseWidth=MinFirePulseWidth;
uint32_t    FirePulseWidthCnt=(GetPeripheralClk()/1000000)*MinFirePulseWidth;
uint32_t    FireCnt=0;
uint8_t     QTriggerMode=0;
uint8_t     FireTriggerMode=0;
uint8_t     QRampMode=1;
uint8_t     QTriggerEnabled=0;
//LDD Over Temperature service
uint8_t LDDOverTempIntlkStatOper=LDDOverTempClose;
//LDD Over Temperature service de-bounce sample threshold 
uint8_t LDDOverTempIntlkSampleThreshold=5;
//LDD Over Temperature service de-bounce sample count 
uint8_t LDDOverTempIntlkSampleCnt=5;
//enable the flow interlock
uint8_t LDDOverTempIntlkEn=1;
//LDD Load Fault service
uint8_t LDDLoadFaultIntlkStatOper=LDDLoadFaultClose;
//LDD Load Fault service de-bounce sample threshold 
uint8_t LDDLoadFaultIntlkSampleThreshold=5;
//LDD Load Fault service de-bounce sample count 
uint8_t LDDLoadFaultIntlkSampleCnt=5;
//enable the LDD Load Fault interlock
uint8_t LDDLoadFaultIntlkEn=1;

/*********************************************************************//**
 * @brief       Diode driver voltage and current control initialize
 * @param       None
 * @return      None
 ***********************************************************************/
void VIctrlInit()
{
    //initial the timer for pulse out V & I monitor that with generate 50us delay
    VICtrlVIReadTmrInit();
    //voltage control initialize 
    VoltageCTRLInit();
    //Current control initialize
    CurrentCTRLInit();
    //internal fire pulse initialization
    FirePulseFormerInit();
    //internal Q pulse initialization
    QPulseFormerInit();
    
    //get the device detail
//    if(EnSMBDeviceRead(LDDOverTempINTERLOCK_ADDR))
//    {
        //next operation is close
        LDDOverTempIntlkStatOper=LDDOverTempClose;
        //set that LDD Over Temperature is enabled
        LDDOverTempIntlkEn=1;
//    }
//    
//    else        
//    {
//        //set that LDD Over Temperature is disable
//        LDDOverTempIntlkEn=0;
//    }
    
    //clear the LDD Over Temperature error
    ErrorDetectClear(ER_LDDOverTemp);
    //reset count the open state sample
    LDDOverTempIntlkSampleCnt=0;
    
    //get the device detail
//    if(EnSMBDeviceRead(LDDLoadFaultINTERLOCK_ADDR))
//    {
        //next operation is close
        LDDLoadFaultIntlkStatOper=LDDLoadFaultClose;
        //set that LDD Load Fault is enabled
        LDDLoadFaultIntlkEn=1;
//    }
//    
//    else        
//    {
//        //set that LDD Load Fault is disable
//        LDDLoadFaultIntlkEn=0;
//    }
    
    //clear the LDD Load Fault error
    ErrorDetectClear(ER_LDDLoadFault);
    //reset count the open state sample
    LDDLoadFaultIntlkSampleCnt=0;
    
    
    //Disable the LDD power supply
    LDDDISABLE();
    INTERQSWGATESEL();
}

/********************************************************************
 * @brief       Read the Maximum Controller Voltage.
 * @param[in]   NONE.
 * @return      Maximum Controller Voltage
*********************************************************************/
uint16_t ReadMaxCtrlVoltage()
{
	return MaximumCtrlVoltage;															//return the RH %
}

/********************************************************************//**
 * @brief       Set the maximum control voltage.
 * @param[in]   Maximum control voltage.
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t SetMaxCtrlVoltage(uint16_t TempMaxVoltage)
{
    //set the maximum voltage.
    MaximumCtrlVoltage=TempMaxVoltage;
    //process is success
    return 1;															//process is fault
}

/********************************************************************
 * @brief       Read the Maximum Controller Current.
 * @param[in]   NONE.
 * @return      Maximum Controller Current
*********************************************************************/
uint16_t ReadMaxCtrlCurrent()
{
	return MaximumCtrlCurrent;															//return the RH %
}

/********************************************************************//**
 * @brief       Set the maximum control Current.
 * @param[in]   Maximum control current.
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t SetMaxCtrlCurrent(uint16_t TempMaxCurrent)
{

    //set the maximum Current.
    MaximumCtrlCurrent=TempMaxCurrent;
    //process is success
    return 1;																//process is fault
}

/********************************************************************
 * @brief       Read the Controller set output Current.
 * @param[in]   NONE.
 * @return      Controller set output Current
*********************************************************************/
uint16_t ReadCtrlSetOutCurrent()
{
	return CtrlSetOutCurrent;															//return the RH %
}

/********************************************************************//**
 * @brief       Set the Controller set output Current.
 * @param[in]   Maximum control current.
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t SetCtrlOutCurrent(uint16_t TempCurrent)
{
    //check that current is not more than maximum current 
    if(TempCurrent<=MaximumCtrlCurrent)
    {
        //set the maximum Current.
        CtrlSetOutCurrent=TempCurrent;        
        //process is success
        return 1;											
    }
    
    //process is fail
    return 0;																	//process is fault
}

/********************************************************************
 * @brief       Read the Controller set output Voltage.
 * @param[in]   NONE.
 * @return      Controller set output Voltage
*********************************************************************/
uint16_t ReadCtrlSetOutVoltage()
{
	return CtrlSetOutVoltage;															//return the RH %
}

/********************************************************************//**
 * @brief       Set the Controller set output VOltage.
 * @param[in]   Maximum control Voltage.
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t SetCtrlOutVoltage(uint16_t TempVoltage)
{
    //check that voltage is not more than maximum voltage 
    if(TempVoltage<=MaximumCtrlVoltage)
    {
        //set the maximum Voltage.
        CtrlSetOutVoltage=TempVoltage;        
        //process is success
        return 1;											
    }
    
    //process is fail
    return 0;																	//process is fault
}

/********************************************************************
 * @brief       Read the Controller DAC factor.
 * @param[in]   NONE.
 * @return      Controller DAC factor
*********************************************************************/
uint16_t ReadVIDACFactor()
{
	return VIDACFactor;															//return the RH %
}

/********************************************************************//**
 * @brief       Set the Controller DAC factor.
 * @param[in]   Controller DAC factor.
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t SetVIDACFactor(uint16_t TempFactor)
{
    //check that Factor is not more than maximum DAC count value 
    if(TempFactor<=MaximumDACCNTVAlue)
    {
        //set the Controller DAC factor.
        VIDACFactor=TempFactor;        
        //process is success
        return 1;											
    }
    
    //process is fail
    return 0;																	//process is fault
}

/********************************************************************
 * @brief       Generate the set voltage and current output.
 * @param[in]   NONE.
 * @return      None
*********************************************************************/
void StartVIOut()
{
    uint32_t TempDACvalue;
    //Calculate the DAC value for controller set output current 
    //TempDACvalue=4095*CtrlSetOutCurrent;
    TempDACvalue=VIDACFactor*CtrlSetOutCurrent;
    //TempDACvalue/=AdjMaxCurrent;
    TempDACvalue/=MaximumCtrlCurrent;    
    //load the DAC value in the current DAC
    CurrentData(TempDACvalue);
    //Calculate the DAC value for controller set output voltage 
    //TempDACvalue=4095*CtrlSetOutVoltage;
    TempDACvalue=VIDACFactor*CtrlSetOutVoltage;
    //TempDACvalue/=AdjMaxVoltage;
    TempDACvalue/=MaximumCtrlVoltage;
    //load the DAC value in the voltage DAC
    VoltageData(TempDACvalue);   
}

/********************************************************************
 * @brief       Stop the set voltage and current output.
 * @param[in]   NONE.
 * @return      None
*********************************************************************/
void StopVIOut()
{
    //change the output current to 0
    CurrentData(0);
    //change the output voltage to 0
    VoltageData(0);   
}

/********************************************************************
 * @brief       Start the pulsing.
 * @param[in]   NONE.
 * @return      None
*********************************************************************/
void StartPulsing()
{
    //check that LDD can start
    //check that firing is internal
    if(FireTriggerMode==0)
    {
        //Load the fire start timer count value 
        FireDutyStartCnt(FirePulseDelayStart);
        //Load the fire end timer count value 
        FireDutyEndCnt(FirePulseDelayStart+FirePulseWidthCnt);
        //Load the period 
        FirePulsePeriod(FirePulsePeriodCnt);
        //Enabling the Pulsing
        FirePulseStart();
    }
}

/********************************************************************
 * @brief       Stop the pulsing.
 * @param[in]   NONE.
 * @return      None
*********************************************************************/
void StopPulsing()
{
    //check that firing is internal
    if(FireTriggerMode==0)
    {
        //Disabling the Pulsing
        FirePulseStop();
    }
}

/********************************************************************
 * @brief       Enabled the Power supply Start the pulsing.
 * @param[in]   NONE.
 * @return      None
*********************************************************************/
void LDDOutEnable()
{
    //check that LDD can start
    //Enabled the fire capture interrupt
    FireCaptureINTEnable();   
    //Enabled the LDD 
    LDDENABLE();
}

/********************************************************************
 * @brief       Disable the Power Supply to Stop the pulse.
 * @param[in]   NONE.
 * @return      None
*********************************************************************/
void LDDOutDisable()
{
    //Laser Diode driver Disable
    LDDDISABLE();
    //Disabled the fire capture interrupt
    FireCaptureINTDisable();  
}

/********************************************************************
 * @brief       Enabled the Q trigger.
 * @param[in]   NONE.
 * @return      None
*********************************************************************/
void QTRIOutEnable()
{
    //check that LDD can start
    //ON the gate
    //check that Internal Q trigger
    if(QTriggerMode==0)
    {
        //check that Q ramp want to done
        if(QRampMode)
        {
            //reset the Q current delay 
            QCurrentDelayCnt=0;
        }
        
        else
        {
            //load the Q delay in the Q current delay to avoid the ramping
            QCurrentDelayCnt=QDelayCnt;
        }
        
        //Q trigger is enable
        QTriggerEnabled=1;  
    }
}

/********************************************************************
 * @brief       Disabled the Q trigger.
 * @param[in]   NONE.
 * @return      None
*********************************************************************/
void QTRIOutDisable()
{
    //Off the gate
    //check that Internal Q trigger
    if(QTriggerMode==0)
    {
        //Q trigger Disable
        QTriggerEnabled=0;  
    }
}

/********************************************************************
 * @brief       Read the Actual output voltage of the driver.
 * @param[in]   NONE.
 * @return      Actual output voltage of the driver.
*********************************************************************/
uint16_t ReadLDDActualVOut()
{
    uint16_t    TempData;
    //read check that the filter data  
    ReadFilterADC(LDDActualVOut,&TempData);
    return TempData;
}

/********************************************************************
 * @brief       Read the Actual output Current of the driver.
 * @param[in]   NONE.
 * @return      Actual output current of the driver.
*********************************************************************/
uint16_t ReadLDDActualIOut()
{
    uint16_t    TempData;
    //read check that the filter data  
    ReadFilterADC(LDDActualIOut,&TempData);
    return TempData;
}

//void External Interrupt(void)
void __ISR(_EXTERNAL_3_VECTOR,IPL7AUTO) EINT3_InterruptHandler(void)
{
    uint32_t    TempData;
    
    //count the number of fire shoot       
    FireCnt++;  
    //start the timer to read the actual current out
    VICtrlVIReadTmrStart();
    //check that Q trigger is enable
    if(QTriggerEnabled)
    {
        //Stop the timer and OC
        QPulseStop();
        //check that Q division reached
        if(QDivisionCnt>=QDivision)
        {
            //check that Q current delay reach to Q delay || Q ramp not required
            if((QCurrentDelayCnt+QDelayStepCnt)>=QDelayCnt)
            {
                //load the Q delay count
                QCurrentDelayCnt=QDelayCnt;
            }
            
            else
            {
                //increased the Q delay count
                QCurrentDelayCnt+=QDelayStepCnt;
            }
            
            //check that fire is internal
            if(FireTriggerMode==0)
            {
                //Get the current timer 
                TempData=FireTimerRead();
                //calculate the delay from the fire pulse
                TempData-=FirePulseDelayStart;
                //check that there some time to delay
                if(QCurrentDelayCnt>=TempData)
                {
                    //remove the delay due to the firmware from the Q delay and load in the comparator                
                    TempData=QCurrentDelayCnt-TempData;
                }
                
                else
                {
                    //remove the delay               
                    TempData=0;
                }
            }
            
            else
            {
                //external fire can't calculate the delay
                TempData=QCurrentDelayCnt;
            }
            
            QDutyStartCnt(TempData);
            //load the pulse stop count
            QDutyEndCnt(TempData+QPulseWidthCnt);
            //Start the Q delay
            QPulseStart();
            //reset the Q division count 
            QDivisionCnt=1;
        }
        
        else
        {
            //count up the Q division
            QDivisionCnt++;
        }
    }
    
    //clear the interrupt flag
    FireCaptureINTCLRFLAG();
}

//V & I read interrupt
void __ISR(_TIMER_9_VECTOR,IPL4AUTO) VIPulseRead_InterruptHandler(void)
{  
    //read check that the filter data  
    ReadFilterADC(LDDActualVOut,&LastVoltPulse);
    //read check that the filter data  
    ReadFilterADC(LDDActualIOut,&LastCurrentPulse);
    //stop the timer to wait until next pulse come
    VICtrlVIReadTmrStop();
}

/********************************************************************
 * @brief       Read the Actual output last voltage pulse of the driver.
 * @param[in]   NONE.
 * @return      Actual output last voltage pulse of the driver.
*********************************************************************/
uint16_t ReadLDDLastVPulseOut()
{
    return LastVoltPulse;
}

/********************************************************************
 * @brief       Read the Actual output last Current pulse of the driver.
 * @param[in]   NONE.
 * @return      Actual output last current pulse of the driver.
*********************************************************************/
uint16_t ReadLDDLastIPulseOut()
{
    return LastCurrentPulse;
}

/********************************************************************
 * @brief       Read the Internal Fire pulse rate.
 * @param[in]   NONE.
 * @return      Fire pulse rate (Hz)
*********************************************************************/
uint16_t ReadInternalFirePulseRate()
{
	return FirePulseRate;															//return the RH %
}

/********************************************************************//**
 * @brief       Set the Fire pulse rate (Hz).
 * @param[in]   Fire pulse rate (Hz).
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t SetInternalFirePulseRate(uint16_t TempRate)
{
    uint32_t    TempData,TempData1;
    //check that Fire pulse rate is not more than maximum and minimum 
    if((TempRate<=MaxFirePulseRate)&&(MinFirePulseRate<=TempRate))
    {        
        //Calculate the fire pulse count
        TempData1=GetPeripheralClk();
        TempData1/=TempRate;
        TempData=GetPeripheralClk()%TempRate;
        if(TempData>=(TempRate/2))
        {
            TempData1++;
        }  
        
        TempData1--;
        
        //check that fire pulse width is not over flow then the period
        if(TempData1>=(FirePulseWidthCnt+FirePulseDelayStart))
        {
            //load the internal fire pulse rate count 
            FirePulsePeriodCnt=TempData1;
            //load the internal fire pulse rate
            FirePulseRate=TempRate;
            //process is success            
            return 1;		
        }
    }    
    //process is fail
    return 0;																	//process is fault
}

/********************************************************************
 * @brief       Read the Internal Fire pulse width.
 * @param[in]   NONE.
 * @return      Fire pulse width (us)
*********************************************************************/
uint32_t ReadInternalFirePulseWidth()
{
	return FirePulseWidth;															//return the RH %
}

/********************************************************************//**
 * @brief       Set the Fire pulse width (us).
 * @param[in]   Fire pulse width (us).
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t SetInternalFirePulseWidth(uint32_t TempWidth)
{
    uint32_t    TempData,TempData1;
    //check that Fire pulse width is not more than maximum and minimum 
    if((TempWidth<=MaxFirePulseWidth)&&(MinFirePulseWidth<=TempWidth))
    {        
        //Calculate the fire pulse width count
        TempData1=GetPeripheralClk();
        TempData1/=1000000;
        TempData=GetPeripheralClk()%1000000;
        if(TempData>=500000)
        {
            TempData1++;
        }     
        
        TempData1*=TempWidth;
        //check that fire pulse width is not over flow then the period
        if(TempData1<=FirePulsePeriodCnt)
        {
            //load the internal fire pulse width count
            FirePulseWidthCnt=TempData1;
            //load the internal fire pulse width
            FirePulseWidth=TempWidth;
            //process is success
            return 1;
        }        											
    }    
    //process is fail
    return 0;																	//process is fault
}

/********************************************************************
 * @brief       Read the Internal Q trigger Delay.
 * @param[in]   NONE.
 * @return      Internal Q trigger Delay (us)
*********************************************************************/
uint32_t ReadInternalQTriDelay()
{
	return QDelay;															//return the RH %
}

/********************************************************************//**
 * @brief       Set the Internal Q trigger Delay (us).
 * @param[in]   Internal Q trigger Delay (us).
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t SetInternalQTriDelay(uint32_t TempQDelay)
{
    uint32_t    TempData,TempData1;
    //check that Q delay is not more than maximum and minimum 
    if((TempQDelay<=MaxQDelay)&&(MinQDelay<=TempQDelay))
    {
        //Calculate the Q delay count
        TempData1=GetPeripheralClk();
        TempData1/=1000000;
        TempData=GetPeripheralClk()%1000000;
        if(TempData>=500000)
        {
            TempData1++;
        }     
        TempData1*=TempQDelay;
        //check that q delay is not over flow then the period
        if(((TempData1+QPulseWidthCnt)<=FirePulsePeriodCnt)&&(TempData1>=QDelayStepCnt))
        {
            //load the Q delay count
            QDelayCnt=TempData1;
            //load the internal Q delay
            QDelay=TempQDelay;
            //process is success
            return 1;            
        }
        											
    }    
    //process is fail
    return 0;																	//process is fault
}

/********************************************************************
 * @brief       Read the Internal Q pulse width.
 * @param[in]   NONE.
 * @return      Q pulse width (us)
*********************************************************************/
uint32_t ReadInternalQPulseWidth()
{
	return QPulseWidth;															//return the RH %
}

/********************************************************************//**
 * @brief       Set the Q pulse width (us).
 * @param[in]   Q pulse width (us).
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t SetInternalQPulseWidth(uint32_t TempWidth)
{
    uint32_t    TempData,TempData1;
    //check that Q pulse width is not more than maximum and minimum 
    if((TempWidth<=MaxQPulseWidth)&&(MinQPulseWidth<=TempWidth))
    {        
        //Calculate the Q pulse width count
        TempData1=GetPeripheralClk();
        TempData1/=1000000;
        TempData=GetPeripheralClk()%1000000;
        if(TempData>=500000)
        {
            TempData1++;
        }     
        TempData1*=TempWidth;
        
        //check that q width is not over flow then the period
        if((TempData1+QDelayCnt)<=FirePulsePeriodCnt)
        {
            //load the Q width count
            QPulseWidthCnt=TempData1;
            //load the internal Q pulse width
            QPulseWidth=TempWidth;
            //process is success
            return 1;
        }  
        											
    }    
    //process is fail
    return 0;																	//process is fault
}

/********************************************************************
 * @brief       Read the Q division.
 * @param[in]   NONE.
 * @return      Q Division
*********************************************************************/
uint16_t ReadInternalQDivision()
{
	return QDivision;															//return the RH %
}

/********************************************************************//**
 * @brief       Set the Q Division.
 * @param[in]   Q Division.
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t SetInternalQDivision(uint16_t TempDivision)
{
    //check that Q Division is not more than maximum and minimum 
    if((TempDivision<=MaxQDivision)&&(MinQDivision<=TempDivision))
    {
        //load the internal Q Division
        QDivision=TempDivision;
        //process is success
        return 1;											
    }    
    //process is fail
    return 0;																	//process is fault
}

/********************************************************************
 * @brief       Read the Internal Q trigger Delay step.
 * @param[in]   NONE.
 * @return      Internal Q trigger Delay step (us)
*********************************************************************/
uint32_t ReadInternalQTriDelayStep()
{
	return QDelayStep;															//return the RH %
}

/********************************************************************//**
 * @brief       Set the Internal Q trigger Delay step (us).
 * @param[in]   Internal Q trigger Delay step (us).
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t SetInternalQTriDelayStep(uint32_t TempQDelaystep)
{
    uint32_t    TempData,TempData1;
    //check that Q delay is not more than maximum and minimum 
    if((TempQDelaystep<=MaxQDelaySetp)&&(MinQDelayStep<=TempQDelaystep))
    {
        //Calculate the Q delay count
        TempData1=GetPeripheralClk();
        TempData1/=1000000;
        TempData=GetPeripheralClk()%1000000;
        if(TempData>=500000)
        {
            TempData1++;
        }     
        TempData1*=TempQDelaystep;
        //check that q delay step is not over flow then the delay
        if(TempData1<=QDelayCnt)
        {
            //load the Q delay step count
            QDelayStepCnt=TempData1;
            //load the internal Q delay
            QDelayStep=TempQDelaystep;
            //process is success
            return 1;            
        }
        											
    }    
    //process is fail
    return 0;																	//process is fault
}

/********************************************************************
 * @brief       Read the Q Ramp mode.
 * @param[in]   NONE.
 * @return      Q Ramp Mode
*********************************************************************/
uint8_t ReadInternalQRampMode()
{
	return QRampMode;															//return the RH %
}

/********************************************************************//**
 * @brief       Set the Q Ramp mode.
 * @param[in]   Q Ramp mode.
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t SetInternalQRampMode(uint8_t Temp)
{
    //check that Q ramp mode is correct 
    if(Temp<=1)
    {
        //load the internal Q Ramp mode.
        QRampMode=Temp;
        //process is success
        return 1;											
    }    
    //process is fail
    return 0;																	//process is fault
}

/********************************************************************
 * @brief       Read the Fire source.
 * @param[in]   NONE.
 * @return      Fire source
 *                  0=External
 *                  1=Internal
*********************************************************************/
uint8_t ReadFireSource()
{
    //check that fire source select is set
    if(FIRESOURCESEL)
    {
        //indicate that it is a internal fire
        return 1;
    }
    
    //indicate that it is a external fire
    return 0;  
}

/********************************************************************//**
 * @brief       Set the Fire source.
 * @param[in]   fire source selection
 *              0=External
 *              1=Internal 
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t SetFireSource(uint8_t Temp)
{    
    //check that status is correct
    if(Temp<=1)
    {
        //disable the fire source 
        FIRESOURCEDISABLE();
        //check that source is internal 
        if(Temp)
        {
            //set to internal fire
            INTERFIRESOURCESEL();            
        }
        
        else
        {
            //set to external fire
            EXTFIRESOURCESEL();
        }
        
        //enable the fire source 
        FIRESOURCEENABLE();    
        //indicate that process is success
        return 1; 
    }
    
    //indicate that process is failed
    return 0;
}

/********************************************************************
 * @brief       Read the Q source.
 * @param[in]   NONE.
 * @return      Q source
 *                  0=External
 *                  1=Internal
*********************************************************************/
uint8_t ReadQSWSource()
{
    //check that QSW source select is set
    if(QSWSOURCESEL)
    {
        //indicate that it is a internal QSW
        return 1;
    }
    
    //indicate that it is a external QSW
    return 0;  
}

/********************************************************************//**
 * @brief       Set the QSW source.
 * @param[in]   QSW source selection
 *              0=External
 *              1=Internal 
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t SetQSWSource(uint8_t Temp)
{    
    //check that status is correct
    if(Temp<=1)
    {
        //disable the QSW source 
        QSWSOURCEDISABLE();
        //check that source is internal 
        if(Temp)
        {
            //set to internal QSW
            INTERQSWSOURCESEL();            
        }
        
        else
        {
            //set to external QSW
            EXTQSWSOURCESEL();
        }
        
        //enable the QSW source 
        QSWSOURCEENABLE();    
        //indicate that process is success
        return 1; 
    }
    
    //indicate that process is failed
    return 0;
}

/********************************************************************
* @brief       check the hardware status of the LDD Over Temperature interlock
* @param[in]   NONE
* @return      status of the pin
*********************************************************************/
uint8_t LDDOverTempMonStatRead()
{
    if(LDDOverTempIntlk())
    {
        return 1;
    }
    
    return 0;
}

/********************************************************************//**
 * @brief       LDD Over Temperature interlock enable/disable.
 * @param[in]   Set 
 *              0=Disable
 *              1=Enable
 * @return      1=success
 *              0=failed 
 *********************************************************************/
uint8_t SetLDDOverTempEn(uint8_t Stat)
{
    //check the state
	if(Stat==1)        
	{
        //check that LDD Over Temperature interlock enabled
        if(LDDOverTempIntlkEn)
        {
            //terminate the process
            return 1;
        }
        
        else
        {
//            //load the enable state in EEPROM Ram
//            EnSMBDevice(LDDOverTempINTERLOCK_ADDR,1);
            //next operation is open
            LDDOverTempIntlkStatOper=LDDOverTempClose;
            //enable the interlock
            LDDOverTempIntlkEn=1;   
            //clear the LDD Over Temperature interlock error
            ErrorDetectClear(ER_LDDOverTemp);
//            //reset count the open state sample
//            LDDOverTempIntlkSampleCnt=0;            
        }
        
    }
    
    else
    {
        //check that LDD Over Temperature interlock enabled
        if(LDDOverTempIntlkEn)
        {
//            //load the Disable state in EEPROM Ram
//            EnSMBDevice(LDDOverTempINTERLOCK_ADDR,0);
            //disable the interlock
            LDDOverTempIntlkEn=0; 
            //clear the LDD Over Temperature interlock error
            ErrorDetectClear(ER_LDDOverTemp);
            //reset count the open state sample
            LDDOverTempIntlkSampleCnt=0;
        }
   
    }
    return 1;
}

/********************************************************************//**
 * @brief       Read LDD Over Temperature interlock enable/disable state .
 * @param[in]   NONE.
 * @return      Enable state.
 *              - 1=Enabled
 *              - 0=disabled
 *********************************************************************/
uint8_t ReadLDDOverTempEnState()
{
    //check that LDD Over Temperature interlock is enable
	if(LDDOverTempIntlkEn)
    {
        //return the status
		return 1;        
	}

	return 0;
}

/********************************************************************
 * @brief       Set the LDD Over Temperature interlock Sample Threshold.
 * @param[in]   Threshold count
 * @return      NONE
*********************************************************************/
void LDDOverTempSampleThresholdChange(uint8_t Thresholdcnt)
{
    //set the LDD Over Temperature interlock Sample Threshold.
	LDDOverTempIntlkSampleThreshold	=	Thresholdcnt;													
}

/********************************************************************
 * @brief       Read the LDD Over Temperature interlock Sample Threshold.
 * @param[in]   NONE.
 * @return      Threshold count
*********************************************************************/
uint8_t LDDOverTempSampleThresholdRead()
{
    //return the LDD Over Temperature interlock Sample Threshold.
	return LDDOverTempIntlkSampleThreshold;															
}

/********************************************************************//**
 * @brief       Service the LDD Over Temperature interlock monitoring algorithm.
 * @param[in]   None
 * @return      NONE
 *********************************************************************/
void LDDOverTempIntlkService()
{
    //check that LDD Over Temperature interlock enabled
	if(LDDOverTempIntlkEn)												
	{
        switch(LDDOverTempIntlkStatOper)
        {
            //the interlock is close properly detect
            case LDDOverTempClose:
                //clear the LDD Over Temperature interlock error
                ErrorDetectClear(ER_LDDOverTemp);
                //check that LDD Over Temperature interlock is open
                if(LDDOverTempIntlk())
                {
                    //next operation is wait in close state
                    LDDOverTempIntlkStatOper=LDDOverTempCloseWait;
                }
                
                else
                {
                    //next operation is close to open transition
                    LDDOverTempIntlkStatOper=LDDOverTempCloseOpenTran;
                    //start count the open state sample
                    LDDOverTempIntlkSampleCnt=1;
                }  
                
                break;
                
            //the interlock is in close state
            case LDDOverTempCloseWait:                
                //check that LDD Over Temperature interlock is open
                if(!LDDOverTempIntlk())
                {
                    //next operation is close to open transition
                    LDDOverTempIntlkStatOper=LDDOverTempCloseOpenTran;
                    //start count the open state sample
                    LDDOverTempIntlkSampleCnt=1;
                }
                
                break;
                
            //the interlock is close to open transition
            case LDDOverTempCloseOpenTran:
                //check that LDD Over Temperature interlock is open
                if(LDDOverTempIntlk())
                {
                    //next operation is wait in close state
                    LDDOverTempIntlkStatOper=LDDOverTempCloseWait;
                }
                
                else
                {
                    //count the open state sample
                    LDDOverTempIntlkSampleCnt++;
                    //check that filter threshold reached
                    if(LDDOverTempIntlkSampleCnt>=LDDOverTempIntlkSampleThreshold)
                    {
                        //next operation is open
                        LDDOverTempIntlkStatOper=LDDOverTempOpen;
                    }
                }
                
                break;
                
            //the interlock is Open properly detect
            case LDDOverTempOpen:
                //setup the LDD Over Temperature interlock error
                ErrorDetectSetup(ER_LDDOverTemp);
                //check that LDD Over Temperature interlock is open
                if(LDDOverTempIntlk())
                {
                    //next operation is Open to close transition
                    LDDOverTempIntlkStatOper=LDDOverTempOpenCloseTran;
                    //start count the close state sample
                    LDDOverTempIntlkSampleCnt=1;
                }
                
                else
                {                    
                    //next operation is wait in Open state
                    LDDOverTempIntlkStatOper=LDDOverTempOpenWait;
                }  
                
                break;
                
            //the interlock is in Open state
            case LDDOverTempOpenWait:                
                //check that LDD Over Temperature interlock is open
                if(LDDOverTempIntlk())
                {
                    //next operation is open to close transition
                    LDDOverTempIntlkStatOper=LDDOverTempOpenCloseTran;
                    //start count the close state sample
                    LDDOverTempIntlkSampleCnt=1;
                }
                
                break;
                
            //the interlock is open to close transition
            case LDDOverTempOpenCloseTran:
                //check that LDD Over Temperature interlock is open
                if(LDDOverTempIntlk())
                {
                    //count the close state sample
                    LDDOverTempIntlkSampleCnt++;
                    //check that filter threshold reached
                    if(LDDOverTempIntlkSampleCnt>=LDDOverTempIntlkSampleThreshold)
                    {
                        //next operation is close
                        LDDOverTempIntlkStatOper=LDDOverTempClose;
                    }
                }
                
                else
                {                    
                    //next operation is wait in Open state
                    LDDOverTempIntlkStatOper=LDDOverTempOpenWait;
                }    
                
                break;
                
            default:
                //next operation is close
                LDDOverTempIntlkStatOper=LDDOverTempClose;
        }
    }
}

/********************************************************************
* @brief       check the hardware status of the LDD Load Fault interlock
* @param[in]   NONE
* @return      status of the pin
*********************************************************************/
uint8_t LDDLoadFaultMonStatRead()
{
    if(LDDLoadFaultIntlk())
    {
        return 1;
    }
    
    return 0;
}

/********************************************************************//**
 * @brief       LDD Load Fault interlock enable/disable.
 * @param[in]   Set 
 *              0=Disable
 *              1=Enable
 * @return      1=success
 *              0=failed 
 *********************************************************************/
uint8_t SetLDDLoadFaultEn(uint8_t Stat)
{
    //check the state
	if(Stat==1)        
	{
        //check that LDD Load Fault interlock enabled
        if(LDDLoadFaultIntlkEn)
        {
            //terminate the process
            return 1;
        }
        
        else
        {
//            //load the enable state in EEPROM Ram
//            EnSMBDevice(LDDLoadFaultINTERLOCK_ADDR,1);
            //next operation is open
            LDDLoadFaultIntlkStatOper=LDDLoadFaultClose;
            //enable the interlock
            LDDLoadFaultIntlkEn=1;   
            //clear the LDD Load Fault interlock error
            ErrorDetectClear(ER_LDDLoadFault);
//            //reset count the open state sample
//            LDDLoadFaultIntlkSampleCnt=0;            
        }
        
    }
    
    else
    {
        //check that LDD Load Fault interlock enabled
        if(LDDLoadFaultIntlkEn)
        {
//            //load the Disable state in EEPROM Ram
//            EnSMBDevice(LDDLoadFaultINTERLOCK_ADDR,0);
            //disable the interlock
            LDDLoadFaultIntlkEn=0; 
            //clear the LDD Load Fault interlock error
            ErrorDetectClear(ER_LDDLoadFault);
            //reset count the open state sample
            LDDLoadFaultIntlkSampleCnt=0;
        }
   
    }
    return 1;
}

/********************************************************************//**
 * @brief       Read LDD Load Fault interlock enable/disable state .
 * @param[in]   NONE.
 * @return      Enable state.
 *              - 1=Enabled
 *              - 0=disabled
 *********************************************************************/
uint8_t ReadLDDLoadFaultEnState()
{
    //check that LDD Load Fault interlock is enable
	if(LDDLoadFaultIntlkEn)
    {
        //return the status
		return 1;        
	}

	return 0;
}

/********************************************************************
 * @brief       Set the LDD Load Fault interlock Sample Threshold.
 * @param[in]   Threshold count
 * @return      NONE
*********************************************************************/
void LDDLoadFaultSampleThresholdChange(uint8_t Thresholdcnt)
{
    //set the LDD Load Fault interlock Sample Threshold.
	LDDLoadFaultIntlkSampleThreshold	=	Thresholdcnt;													
}

/********************************************************************
 * @brief       Read the LDD Load Fault interlock Sample Threshold.
 * @param[in]   NONE.
 * @return      Threshold count
*********************************************************************/
uint8_t LDDLoadFaultSampleThresholdRead()
{
    //return the LDD Load Fault interlock Sample Threshold.
	return LDDLoadFaultIntlkSampleThreshold;															
}

/********************************************************************//**
 * @brief       Service the LDD Load Fault interlock monitoring algorithm.
 * @param[in]   None
 * @return      NONE
 *********************************************************************/
void LDDLoadFaultIntlkService()
{
    //check that LDD Load Fault interlock enabled
	if(LDDLoadFaultIntlkEn)												
	{
        switch(LDDLoadFaultIntlkStatOper)
        {
            //the interlock is close properly detect
            case LDDLoadFaultClose:
                //clear the LDD Load Fault interlock error
                ErrorDetectClear(ER_LDDLoadFault);
                //check that LDD Load Fault interlock is open
                if(LDDLoadFaultIntlk())
                {
                    //next operation is wait in close state
                    LDDLoadFaultIntlkStatOper=LDDLoadFaultCloseWait;
                }
                
                else
                {
                    //next operation is close to open transition
                    LDDLoadFaultIntlkStatOper=LDDLoadFaultCloseOpenTran;
                    //start count the open state sample
                    LDDLoadFaultIntlkSampleCnt=1;
                }  
                
                break;
                
            //the interlock is in close state
            case LDDLoadFaultCloseWait:                
                //check that LDD Load Fault interlock is open
                if(!LDDLoadFaultIntlk())
                {
                    //next operation is close to open transition
                    LDDLoadFaultIntlkStatOper=LDDLoadFaultCloseOpenTran;
                    //start count the open state sample
                    LDDLoadFaultIntlkSampleCnt=1;
                }
                
                break;
                
            //the interlock is close to open transition
            case LDDLoadFaultCloseOpenTran:
                //check that LDD Load Fault interlock is open
                if(LDDLoadFaultIntlk())
                {
                    //next operation is wait in close state
                    LDDLoadFaultIntlkStatOper=LDDLoadFaultCloseWait;
                }
                
                else
                {
                    //count the open state sample
                    LDDLoadFaultIntlkSampleCnt++;
                    //check that filter threshold reached
                    if(LDDLoadFaultIntlkSampleCnt>=LDDLoadFaultIntlkSampleThreshold)
                    {
                        //next operation is open
                        LDDLoadFaultIntlkStatOper=LDDLoadFaultOpen;
                    }
                }
                
                break;
                
            //the interlock is Open properly detect
            case LDDLoadFaultOpen:
                //setup the LDD Load Fault interlock error
                ErrorDetectSetup(ER_LDDLoadFault);
                //check that LDD Load Fault interlock is open
                if(LDDLoadFaultIntlk())
                {
                    //next operation is Open to close transition
                    LDDLoadFaultIntlkStatOper=LDDLoadFaultOpenCloseTran;
                    //start count the close state sample
                    LDDLoadFaultIntlkSampleCnt=1;
                }
                
                else
                {                    
                    //next operation is wait in Open state
                    LDDLoadFaultIntlkStatOper=LDDLoadFaultOpenWait;
                }  
                
                break;
                
            //the interlock is in Open state
            case LDDLoadFaultOpenWait:                
                //check that LDD Load Fault interlock is open
                if(LDDLoadFaultIntlk())
                {
                    //next operation is open to close transition
                    LDDLoadFaultIntlkStatOper=LDDLoadFaultOpenCloseTran;
                    //start count the close state sample
                    LDDLoadFaultIntlkSampleCnt=1;
                }
                
                break;
                
            //the interlock is open to close transition
            case LDDLoadFaultOpenCloseTran:
                //check that LDD Load Fault interlock is open
                if(LDDLoadFaultIntlk())
                {
                    //count the close state sample
                    LDDLoadFaultIntlkSampleCnt++;
                    //check that filter threshold reached
                    if(LDDLoadFaultIntlkSampleCnt>=LDDLoadFaultIntlkSampleThreshold)
                    {
                        //next operation is close
                        LDDLoadFaultIntlkStatOper=LDDLoadFaultClose;
                    }
                }
                
                else
                {                    
                    //next operation is wait in Open state
                    LDDLoadFaultIntlkStatOper=LDDLoadFaultOpenWait;
                }    
                
                break;
                
            default:
                //next operation is close
                LDDLoadFaultIntlkStatOper=LDDLoadFaultClose;
        }
    }
}