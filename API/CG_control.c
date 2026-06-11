#include "CG_control.h"

//CG received buffer
uint8_t		CGRXBuf[CGRXBufSize];
//CG interface trnsmission buffer
uint8_t		CGTXBuf[CGTXBufSize];
//CG received buffer pointer
uint8_t		CGRXBufPointer=0;
//CG transmission buffer pointer
uint8_t		CGTXBufPointer=0;
//Period count of the CG service
uint16_t	CGServicePeriodCnt=2000;
//Period of the CG service				
uint16_t	CGServicePeriod=1000;	
//CG communication state
uint8_t		CGCmdStat	=	CGCmdInit;
//Internal CG service state	
uint8_t	INTCGServiceStat	=IntCGIntiOpr;
//Internal CG communication retry count
uint8_t	RetryCnt=0;
//set temperature for the CG
uint16_t	IntCGSetTemperature=2500;	
//set maximum temperature for the CG
uint16_t	MaxCGTemperature=3500;
//set minimum temperature for the CG
uint16_t	MinCGTemperature=1500;
//CG interface timeout count
uint16_t	CGInterfaceTimeoutCnt=300;
//Period CG interface timeout
uint16_t	CGInterfaceTimeoutPeriod=300;
//Internal CG Enabled state
uint8_t		INTCGEnabled=1;
//temperature for the internal CG
uint16_t	IntCGTemperature;
//Internal CG flow service
uint8_t INTCGFlowIntlkStatOper=INTCGFlowClose;
//Internal CG flow service de-bounce sample threshold 
uint8_t INTCGFlowIntlkSampleThreshold=5;
//Internal CG flow service de-bounce sample count 
uint8_t INTCGFlowIntlkSampleCnt=5;
//enable the flow interlock
uint8_t INTCGFlowIntlkEn=1;
//Internal CG Level service
uint8_t INTCGLevelIntlkStatOper=INTCGLevelClose;
//Internal CG Level service de-bounce sample threshold 
uint8_t INTCGLevelIntlkSampleThreshold=10;
//Internal CG Level service de-bounce sample count 
uint8_t INTCGLevelIntlkSampleCnt=10;
//enable the Level interlock
uint8_t INTCGLevelIntlkEn=1;
//EXTernal CG Level service
uint8_t EXTCGLevelIntlkStatOper=EXTCGLevelClose;
//External CG Level service de-bounce sample threshold 
uint8_t EXTCGLevelIntlkSampleThreshold=10;
//External CG Level service de-bounce sample count 
uint8_t EXTCGLevelIntlkSampleCnt=10;
//enable the Level interlock
uint8_t EXTCGLevelIntlkEn=0;
//EXTernal CG Flow service
uint8_t EXTCGFlowIntlkStatOper=EXTCGFlowClose;
//External CG Flow service de-bounce sample threshold 
uint8_t EXTCGFlowIntlkSampleThreshold=10;
//External CG Flow service de-bounce sample count 
uint8_t EXTCGFlowIntlkSampleCnt=10;
//enable the Flow interlock
uint8_t EXTCGFlowIntlkEn=0;

/*********************************************************************//**
 * @brief       CG communication RX interrupt handler sub-routine
 * @param[in]   None
 * @return      None
 **********************************************************************/
void __ISR(_UART2_RX_VECTOR,IPL3AUTO) UART2RX_InterruptHandler (void)
{
    uint8_t TempRX,Temp,TempCheckSum;//,TempData;
    uint32_t TempData;
    
    //Clear the RX interrupt flag
    CGRXIntFlagClr();

    //check that data available in the buffer
    if(CGRXLineStatus())	
    {
        //load the data in the temp buffer
        TempRX=CGRXByte();        
        //check that communication process is response wait
        if(CGCmdStat==CGCmdResponseWait)
        {        
            //check that start char is received and type of the packet
            if(TempRX==CGRXStartChar)
            {
                //reset the receiver buffer
                CGRXBufPointer=0;
            }

            //load the data in the CG processing buffer
            CGRXBuf[CGRXBufPointer]=TempRX;

            //check that end char is received
            if(TempRX==CGRXEndChar)
            {
                //check that packet size is more that minium size
                if(CGRXBufPointer>CGMinPacketSize)
                {
                    //check that start character 
                    if(CGRXBuf[PacketStart]==CGRXStartChar)
                    {
                        //Calculate the check sum position
                        Temp=CGRXBufPointer-2;
                        //Convert to hex to decimal 
                        if(HexaCntCharToDecimal(&CGRXBuf[Temp],&TempData,2)==0)
                        {
                            //calculate the check sum
                            Temp=1;
                            TempCheckSum=0;
                            while(Temp<(CGRXBufPointer-2))
                            {
                                TempCheckSum+=CGRXBuf[Temp];
                                //lower to upper
                                CGRXBuf[Temp]=LowerToUppercase(CGRXBuf[Temp]);
                                Temp++;
                            }
                            //check that checksum is correct
                            if(TempCheckSum==TempData)
                            {
                                //remove the check sum from the packet
                                CGRXBuf[Temp]=CGRXEndChar;
                                //change the state to response ready state
                                CGCmdStat=CGCmdResponseReady;
                            }
                            
                        }
                        
                    }
                    
                }
                
                //reset the receiver buffer
                CGRXBufPointer=0;                
            }
            
            else
            {
                //point to next
                CGRXBufPointer++;
            
                //check that buffer pointer is overflow
                if(CGRXBufPointer>=CGRXBufSize)				
                {
                    //reset the receiver buffer
                    CGRXBufPointer=0;
                }
            
            }            
            
        }        
        
    }

}

/*********************************************************************//**
 * @brief       CG communication TX interrupt handler sub-routine
 * @param[in]   None
 * @return      None
 **********************************************************************/
void __ISR(_UART2_TX_VECTOR,IPL3AUTO) UART2TX_InterruptHandler (void)
{
    uint8_t TempFIFOCnt;
    
    //Clear the TX interrupt flag
    CGTXIntFlagClr();

    //check that transmission state
    if(CGCmdStat==CGCmdSend)
    {
        //check until the depth of the FIFO
        for(TempFIFOCnt=0;TempFIFOCnt<CGDataFIFODep;TempFIFOCnt++)	
        {
            //check that TX buffer is empty
            if(CGTXLineStatus())
            {
                //if end char is reached or
                if(CGTXBuf[CGTXBufPointer]==CGTXEndChar)
                {
                    //send the byte data
                    CGTXByte(CGTXBuf[CGTXBufPointer]);
                    //wait for the response
                    CGCmdStat=CGCmdResponseWait;
                    //terminate the data loading in the FIFO loop
                    //Disable the TX Interrupt
                    CGTXIntDisable();
                    break;
                }
                
                //buffer completely send {because reset of the data load from the command
                else if(CGTXBufPointer>=CGTXBufSize)
                {
                    //reset the transmission buffer pointer
                    CGTXBufPointer=0;
                    //rest the communication
                    CGCmdStat=CGCmdInit;	
                    //terminate the data loading in the FIFO loop
                    //Disable the TX Interrupt
                    CGTXIntDisable();
                    break;
                }
                
                else
                {
                    //send the byte data
                    CGTXByte(CGTXBuf[CGTXBufPointer]);
                    //point to next data
                    CGTXBufPointer++;
                }
            
            }
        
        }
    
    }

} 

/*********************************************************************//**
 * @brief       CG communication Fault interrupt handler sub-routine
 * @param[in]   None
 * @return      None
 **********************************************************************/
void __ISR(_UART2_FAULT_VECTOR,IPL3AUTO) UART2FAULT_InterruptHandler (void)
{
    //Clear the fault interrupt flag
    CGFaultIntFlagClr();
    //reset the RX error
    CGErrorReset();
}

/*********************************************************************//**
 * @brief       CG Interface initialize. Baud Rate is115200, Data bit is 8,
 *              No Parity Bit, Stop bit is 1.
 * @param[in]   None
 * @return      None
 **********************************************************************/
void CGInterfaceInit()
{
    //Disable the CG interface
    CGInterfaceDisable(); 
    //Data rate for the CG interface
    CGBaudRate(_CG_UART_BaudRate);
    //Configure the data width,parity and the number of stop bit
    CGConfig(_CG_UART_CharWidth|_CG_UART_Parity|_CG_UART_Stopbit);
    //Configure that when the interrupt want to fire
    CGTRIGGERSET(CGRXDataFIFOLvl | CGTXDataFIFOLvl);
    //Set the CG interface interface priority level 
    CGINTIPL(_CG_Int_IPL);
    //Enable the RX Interrupt
    CGRXIntEnable();
    //Enable the TX Interrupt
    //CGTXIntEnable();
    //Enable the Fault Interrupt
    CGFAULTIntEnable();
    //Enable the User interface
    CGInterfaceEnable();
    //Enable the CG interface Line Enable
    CGRS232RXENABLE;															
    CGRS232TXENABLE;	
    //reset the interface
    CGCmdProcessReset();
    //get the device detail
//    if(EnSMBDeviceRead(INTCGFlowINTERLOCK_ADDR))
//    {
        //next operation is close
        INTCGFlowIntlkStatOper=INTCGFlowClose;
        //set that Internal CG Flow interlock is enabled
        INTCGFlowIntlkEn=1;
//    }
//    
//    else        
//    {
//        //set that Internal CG Flow interlock is disable
//        INTCGFlowIntlkEn=0;
//    }
    
    //clear the Internal CG Flow interlock error
    ErrorDetectClear(ER_INTCGFlowInterrupt);
    //reset count the open state sample
    INTCGFlowIntlkSampleCnt=0;
    
    //get the device detail
//    if(EnSMBDeviceRead(INTCGLevelINTERLOCK_ADDR))
//    {
        //next operation is close
        INTCGLevelIntlkStatOper=INTCGLevelClose;
        //set that Internal CG Level interlock is enabled
        INTCGLevelIntlkEn=1;
//    }
//    
//    else        
//    {
//        //set that Internal CG Level interlock is disable
//        INTCGLevelIntlkEn=0;
//    }
    
    //clear the Internal CG Level interlock error
    ErrorDetectClear(ER_INTCGLevInterlock);
    //reset count the open state sample
    INTCGLevelIntlkSampleCnt=0;
    
    //get the device detail
//    if(EnSMBDeviceRead(EXTCGLevelEXTERLOCK_ADDR))
//    {
        //next operation is close
        EXTCGLevelIntlkStatOper=EXTCGLevelClose;
        //set that External CG Level interlock is disabled
        EXTCGLevelIntlkEn=0;
//    }
//    
//    else        
//    {
//        //set that External CG Level interlock is disable
//        EXTCGLevelIntlkEn=0;
//    }
    
    //clear the External CG Level interlock error
    ErrorDetectClear(ER_EXTCGLevInterlock);
    //reset count the open state sample
    EXTCGLevelIntlkSampleCnt=0;
    
        //get the device detail
//    if(EnSMBDeviceRead(EXTCGFlowEXTERLOCK_ADDR))
//    {
        //next operation is close
        EXTCGFlowIntlkStatOper=EXTCGFlowClose;
        //set that External CG Flow interlock is enabled
        EXTCGFlowIntlkEn=0;
//    }
//    
//    else        
//    {
//        //set that External CG Flow interlock is disable
//        EXTCGFlowIntlkEn=0;
//    }
    
    //clear the External CG Flow interlock error
    ErrorDetectClear(ER_EXTCGFlowInterrupt);
    //reset count the open state sample
    EXTCGFlowIntlkSampleCnt=0;    
}

/********************************************************************
 * @brief       Count the CG service period.
 * @param[in]   NONE
 * @return      Is period over.
 *              - 0=Not over
 *              - 1=Over
 *********************************************************************/
void INTCGServicePeriod()
{
    //check that counter is 0 to avoid to got to negative
	if(CGServicePeriodCnt)
	{
        //decrease the counter.
		CGServicePeriodCnt--;        
	}
}

/********************************************************************
 * @brief       Get the CG service period over state.
 * @param[in]   NONE
 * @return      Is period over.
 *              - 0=Not over
 *              - 1=Over
 *********************************************************************/
uint8_t CGServicePeriodStatus()
{
    //check that counter is not 0
	if(CGServicePeriodCnt)        
	{
        //return not finish
		return 0;        
	}
    //return finish
	return 1;    
}

/********************************************************************
 * @brief       Start the CG service period Counter.
 * @param[in]   Time for service for next time 
 * @return      NONE
 *********************************************************************/
void CGServicePeriodStart(uint16_t PeriodMS)
{
    //update the CG service period to start the period counter
    CGServicePeriodCnt=PeriodMS;
}

/********************************************************************
 * @brief       Set the CG service period in ms.
 * @param[in]   Period in MS.
 * @return      NONE
*********************************************************************/
void CGServicePeriodChange(uint16_t PeriodMS)
{
    //set the CG Service period in MS.
	CGServicePeriod=PeriodMS;    
}

/********************************************************************
 * @brief       Read the CG service period in ms.
 * @param[in]   NONE.
 * @return      Period in MS
*********************************************************************/
uint16_t CGServicePeriodRead()
{
    //return the CG Service period in MS.
	return CGServicePeriod;    
}

/********************************************************************//**
 * @brief       Read the CG Temperature.
 * @param[in]   NONE.
 * @return      Temperature
 *********************************************************************/
int32_t INTCGTemperatureRead()
{
    //check that CG is Enable
	if(INTCGEnabled)												
	{
        //return CG Temperature;
        return IntCGTemperature;											
	}
    
    //return the internal CG is disabled
    return CGDisableValue;    
}

/********************************************************************//**
 * @brief       Set the CG set temperature in C.
 * @param[in]   Temperature in C.
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t INTCGSetTempChange(uint16_t SetTemperature)
{
    //check that CG is Enable
	if(INTCGEnabled)
    {
        //check that set value in the range
		if((SetTemperature<=MaxCGTemperature)&&(SetTemperature>=MinCGTemperature))
		{
            //set the internal CG temperature for the control
			IntCGSetTemperature=SetTemperature;		
            //load in the EEPROM Ram
			//EEPROMRAMWrite(SHG1TEMPSETVALADDR,(uint32_t)SetTemperature);	
            //process is success
			return 1;															
		}
	}
    //process is fault
	return 0;																	
}

/********************************************************************//**
 * @brief       Read the CG set temperature in C.
 * @param[in]   NONE.
 * @return      Temperature in C.
 *********************************************************************/
int32_t INTCGSetTempRead()
{
    //check that CG is Enable
	if(INTCGEnabled)												
	{
        //return the set CG temperature for the control
		return IntCGSetTemperature;													
	}
    
    //return the internal CG is disabled
    return CGDisableValue;
}

/********************************************************************//**
 * @brief       Read the maximum CG temperature in C.
 * @param[in]   NONE.
 * @return      Maximum Temperature in C.
 *********************************************************************/
int32_t INTCGMaxTempRead()
{
    //check that CG is Enable
	if(INTCGEnabled)												
	{
        //return the set maximum CG temperature
		return MaxCGTemperature;											
	}
    //return the internal CG is disabled
    return CGDisableValue;
}

/********************************************************************//**
 * @brief       Set the maximum CG temperature in C.
 * @param[in]   Maximum Temperature in C.
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t INTCGMaxTempChange(uint16_t MaxSetTemperature)
{
    //check that CG is Enable
	if(INTCGEnabled)												
	{
        //check that set value in range
		if((MaxSetTemperature<=MAXTEMPERATURE2DECIMAL)&&(MaxSetTemperature>MinCGTemperature))
		{
            //set the maximum CG temperature
			MaxCGTemperature	=	MaxSetTemperature;	
            //load in the EEPROM Ram
			//EEPROMRAMWrite(SHG1MAXTEMPADDR,(uint32_t)MaxSetTemperature);
            //process is success
			return 1;															
		}
	}
    //process is fault
	return 0;																	
}

/********************************************************************//**
 * @brief       Read the minimum CG temperature in C.
 * @param[in]   NONE.
 * @return      Minimum Temperature in C.
 *********************************************************************/
int32_t INTCGMinTempRead()
{
    //check that CG is Enable
	if(INTCGEnabled)												
	{
        //return the set minimum CG temperature
		return MinCGTemperature;											
	}
    //return the internal CG is disabled
    return CGDisableValue;											
}

/********************************************************************//**
 * @brief       Set the minimum CG temperature in C.
 * @param[in]   Minimum Temperature in C.
 * @return      Success or not
 *              - 1=success
 *              - 0=fault
 *********************************************************************/
uint8_t INTCGMinTempChange(uint16_t MinSetTemperature)
{
    //check that CG is Enable
	if(INTCGEnabled)												
	{
        //check that set value in range
		if((MinSetTemperature>=MINTEMPERATURE2DECIMAL)&&(MinSetTemperature<MaxCGTemperature))
		{
            //set the minimum CG temperature
			MinCGTemperature	=	MinSetTemperature;		
            //load in the EEPROM Ram
			//EEPROMRAMWrite(SHG1MINTEMPADDR,(uint32_t)MinSetTemperature);
            //process is success
			return 1;															
		}
	}
    //process is fault
	return 0;																	
}

/*********************************************************************//**
 * @brief       Energy sensor command sending start
 * @param[in]   Buffer command want to send
 *              length of the buffer
 * @return      0 no error
 *              error number
 **********************************************************************/
uint8_t CGCmdSendInit(uint8_t *CmdData,uint8_t CmdLen)
{
	uint8_t Tempcnt,TempTX;
    uint8_t CheckSumcal=0;
    
    //check that buffer is out of range
	if(CmdLen>(CGTXBufSize-1))        
	{
        //indicate that command is wrong
		return 1;
	}

    //check that CG com is free
	if(CGCmdStat==CGCmdInit)        
	{
        //reset the pointer
		Tempcnt=0;      
        //load the start char
		CGTXBuf[Tempcnt++]=CGTXStartChar;
               
        //load in the TX buffer
		while(CmdLen>0)            
		{
            //load in temp buffer
            TempTX=*CmdData;
            //upper to lower
            TempTX=UppercaseToLower(TempTX);
            //load the char in the buffer
			CGTXBuf[Tempcnt++]=TempTX;
            //calculate the Check sum
            CheckSumcal+=TempTX;
            //point to next data
			CmdData++;
            //count the char
			CmdLen--;            
		}

#ifdef CGTXPreEndChar
        //load the pre end char
		CGTXBuf[Tempcnt++]=CGTXPreEndChar;
        
#endif
        //convert to hex char
        if(DecimaltoHexChar((uint32_t)CheckSumcal, &CGTXBuf[Tempcnt], 2))
        {
            //point to end char location
            Tempcnt+=2;
            //load the start char
            CGTXBuf[Tempcnt++]=CGTXEndChar;  
            //start the command send state
            CGCmdStat=CGCmdSend;
            //reset the transmission buffer pointer
            CGTXBufPointer=0;
            //start the time out
            CGInterfaceStartTimeout();
            //Enable the TX Interrupt
            CGTXIntEnable();  
        }
        
        else
        {
            //indicate that conversion
            return 3; 
        }
	}

	else
	{
        //indicate that communication is busy
		return 2;        
	}

    //indicate that process success
	return 0;
    
}

/*********************************************************************//**
 * @brief       Read the communication process status
 * @param[in]   None
 * @return      0 idle
 *              1 busy
 *              2 finish communication
 *              255 state is not define
 **********************************************************************/
uint8_t CGCmdProcessStat()
{
	switch(CGCmdStat)
	{
		case CGCmdInit:														//init state
			return 0;

		case CGCmdSend:														//command send state
		case CGCmdResponseWait:												//response wait state
			return 1;

		case CGCmdResponseReady:												//response wait state
		case CGInterfaceError:												//error state
			return 2;
	}

	return 255;
}

/********************************************************************//**
 * @brief       Service the CG control algorithm.
 * @param[in]   None
 * @return      NONE
 *********************************************************************/
void INTCGService()
{
    uint8_t Temp;
    uint32_t decimalVal;
    uint8_t TempCGBuf[CGRXBufSize];   
    
    switch(INTCGServiceStat)
    {       
        case IntCGIntiOpr:            
            //reset the communication
            CGCmdProcessReset();
            //goto Set temperature read
            INTCGServiceStat=IntCGSetTempReadOpr; 
            break;
            
        case IntCGSetTempReadOpr:
            //initialize the communication
            Temp=CGCmdSendInit((uint8_t*)"02",2);
            //check that communication is busy
            if(Temp==2)
            {
                CGServicePeriodStart(25);
                //count the retry
                RetryCnt++;
                //check that retry count reach to threshold 
                if(RetryCnt>10)
                {
                    //setup the CG cooling communication error
                    ErrorDetectSetup(ER_INTCGCOMFault);
                    //goto temperature read state
                    INTCGServiceStat=IntCGTempReadOpr;
                    //reset the communication
                    CGCmdProcessReset();
                }                
            }
            
            else
            {
                //goto response wait state
                INTCGServiceStat=IntCGSetTempReadwaitOpr;                
            }
            break;
            
        case IntCGSetTempReadwaitOpr:
            //check that command response ready
            if(CGCmdStat==CGCmdResponseReady)
            { 
                //clear the cooling communication error
                ErrorDetectClear(ER_INTCGCOMFault);
                //reset the communication
                CGCmdProcessReset();
                //convert to hex to decimal
                if(HexaCntCharToDecimal(&CGRXBuf[1],&decimalVal,4)!=0)
                {
                    //setup the CG cooling communication error
                    ErrorDetectSetup(ER_INTCGCOMFault);
                    //goto temperature read state
                    INTCGServiceStat=IntCGTempReadOpr;
                }    
                
                else
                {
                    if(IntCGSetTemperature!=decimalVal)
                    {
                        //goto Set temperature write state
                        INTCGServiceStat=IntCGSetTempWriteOpr; 
                    }
                    
                    else
                    {
                        //goto temperature read state
                        INTCGServiceStat=IntCGTempReadOpr; 
                    }
                }
            }
            
            else if(CGCmdStat==CGInterfaceError)
            {
                //goto temperature read state
                INTCGServiceStat=IntCGTempReadOpr;
                //reset the communication
                CGCmdProcessReset();
                //setup the CG cooling communication error
                ErrorDetectSetup(ER_INTCGCOMFault);
            }
            
            break;
            
        case IntCGSetTempWriteOpr:
            //copy the command to the buffer
            Temp=CharCopy(TempCGBuf,(uint8_t*)"60",2);
            //check that there is a error on copy
            if(Temp!=0)
            {                
                //copy the set value to array
                if(DecimaltoHexChar(IntCGSetTemperature, &TempCGBuf[Temp],4))
                {
                    //calculate the length
                    Temp+=4;
                    //initialize the communication
                    Temp=CGCmdSendInit(TempCGBuf,Temp);
                    
                    //check that communication is busy
                    if(Temp==2)
                    {
                        CGServicePeriodStart(25);
                        //count the retry
                        RetryCnt++;
                        //check that retry count reach to threshold 
                        if(RetryCnt>10)
                        {
                            //setup the CG cooling communication error
                            ErrorDetectSetup(ER_INTCGCOMFault);
                            //goto temperature read state
                            INTCGServiceStat=IntCGTempReadOpr;
                            //reset the communication
                            CGCmdProcessReset();
                        }                
                    }
            
                    else
                    {
                        //goto response wait state
                        INTCGServiceStat=IntCGSetTempWritewaitOpr;                
                    }
                }
            }
            break;
            
        case IntCGSetTempWritewaitOpr :
            //check that command response ready
            if(CGCmdStat==CGCmdResponseReady)
            {
                //reset the communication
                CGCmdProcessReset();
                //convert to hex to decimal
                if(HexaCntCharToDecimal(&CGRXBuf[1],&decimalVal,4)!=0)
                {
                    //setup the CG cooling communication error
                    ErrorDetectSetup(ER_INTCGCOMFault);
                }    
                
                else
                {
                    if(IntCGSetTemperature!=decimalVal)
                    {
                        //setup the CG cooling communication error
                        ErrorDetectSetup(ER_INTCGCOMFault);
                    }                    
                }
                
                //goto temperature read state
                INTCGServiceStat=IntCGTempReadOpr;
            }
            
            else if(CGCmdStat==CGInterfaceError)
            {
                //goto temperature read state
                INTCGServiceStat=IntCGTempReadOpr;
                //reset the communication
                CGCmdProcessReset();
                //setup the CG cooling communication error
                ErrorDetectSetup(ER_INTCGCOMFault);
            }
            
            break;
            
        case IntCGTempReadOpr :
            //initialize the communication
            Temp=CGCmdSendInit((uint8_t*)"01",2);
            //check that communication is busy
            if(Temp==2)
            {
                CGServicePeriodStart(25);
                //count the retry
                RetryCnt++;
                //check that retry count reach to threshold 
                if(RetryCnt>10)
                {
                    //setup the CG cooling communication error
                    ErrorDetectSetup(ER_INTCGCOMFault);
                    //goto temperature sensor state read state
                    INTCGServiceStat=IntCGSenStstReadOpr ;
                    //reset the communication
                    CGCmdProcessReset();
                }                
            }
            
            else
            {
                //goto response wait state
                INTCGServiceStat=IntCGTempReadwaitOpr;                
            }
            break;
            
        case IntCGTempReadwaitOpr:
            //check that command response ready
            if(CGCmdStat==CGCmdResponseReady)
            {
                //clear the cooling communication error
                ErrorDetectClear(ER_INTCGCOMFault);
                //reset the communication
                CGCmdProcessReset();
                //convert to hex to decimal
                if(HexaCntCharToDecimal(&CGRXBuf[1],&decimalVal,4)!=0)
                {
                    //setup the CG cooling communication error
                    ErrorDetectSetup(ER_INTCGCOMFault);
                }    
                
                else
                {
                    //Read the CG temperature
                    IntCGTemperature=decimalVal;
                    //check that temperature is out of limit
                    if(MaxCGTemperature<=decimalVal)
                    {
                        //setup the CG cooling Over temperature error
                        ErrorDetectSetup(ER_INTCGOverTemp);
                    }
                    
                    if(MinCGTemperature>=decimalVal)
                    {
                        //setup the CG cooling under temperature error
                        ErrorDetectSetup(ER_INTCGUnderTemp);
                    }
                    
                    else
                    {
                        //clear the CG cooling Over temperature error
                        ErrorDetectClear(ER_INTCGOverTemp);
                        //clear the CG cooling under temperature error
                        ErrorDetectClear(ER_INTCGUnderTemp);
                    }
                }
                
                //goto sensor state read state
                INTCGServiceStat=IntCGSenStstReadOpr ; 
            }
            
            else if(CGCmdStat==CGInterfaceError)
            {
                //goto sensor state read state
                INTCGServiceStat=IntCGSenStstReadOpr ; 
                //reset the communication
                CGCmdProcessReset();
                //setup the CG cooling communication error
                ErrorDetectSetup(ER_INTCGCOMFault);
            }
            
            break;
            
        case IntCGSenStstReadOpr:
            //initialize the communication
            Temp=CGCmdSendInit((uint8_t*)"04",2);
            //check that communication is busy
            if(Temp==2)
            {
                CGServicePeriodStart(25);
                //count the retry
                RetryCnt++;
                //check that retry count reach to threshold 
                if(RetryCnt>10)
                {
                    //setup the CG cooling communication error
                    ErrorDetectSetup(ER_INTCGCOMFault);
                    //goto output power read state
                    INTCGServiceStat=IntCGOutPowerReadOpr ;
                    //reset the communication
                    CGCmdProcessReset();
                }                
            }
            
            else
            {
                //goto response wait state
                INTCGServiceStat=IntCGSenStstReadwaitOpr;                
            }
            break;
            
        case IntCGSenStstReadwaitOpr:
            //check that command response ready
            if(CGCmdStat==CGCmdResponseReady)
            {
                //clear the cooling communication error
                ErrorDetectClear(ER_INTCGCOMFault);
                //reset the communication
                CGCmdProcessReset();                
                //convert to hex to decimal
                if(HexaCntCharToDecimal(&CGRXBuf[1],&decimalVal,4)!=0)
                {
                    //setup the CG cooling communication error
                    ErrorDetectSetup(ER_INTCGCOMFault);
                }    
                
                else
                {
                    if(decimalVal==1)
                    {
                        //setup the CG cooling sensor error
                        ErrorDetectSetup(ER_INTCGSenFault);                        
                    }
                    
                    else
                    {
                        //clear the CG cooling sensor error
                        ErrorDetectClear(ER_INTCGSenFault);
                    }
                }
                
                //goto temperature Output Power state
                INTCGServiceStat=IntCGOutPowerReadOpr; 
            }
            
            else if(CGCmdStat==CGInterfaceError)
            {
                //goto temperature Output Power state
                INTCGServiceStat=IntCGOutPowerReadOpr;
                //reset the communication
                CGCmdProcessReset();
                //setup the CG cooling communication error
                ErrorDetectSetup(ER_INTCGCOMFault);
            }
            
            break;
            
        case IntCGOutPowerReadOpr:
            //initialize the communication
            Temp=CGCmdSendInit((uint8_t*)"07",2);
            //check that communication is busy
            if(Temp==2)
            {
                CGServicePeriodStart(25);
                //count the retry
                RetryCnt++;
                //check that retry count reach to threshold 
                if(RetryCnt>10)
                {
                    //setup the CG cooling communication error
                    ErrorDetectSetup(ER_INTCGCOMFault);
                    //goto initialization state
                    INTCGServiceStat=IntCGIntiOpr;
                    //reset the communication
                    CGCmdProcessReset();
                }                
            }
            
            else
            {
                //goto response wait state
                INTCGServiceStat=IntCGOutPowerReadwaitOpr;                
            }
            break;
            
        case IntCGOutPowerReadwaitOpr:
            //check that command response ready
            if(CGCmdStat==CGCmdResponseReady)
            {
                //clear the cooling communication error
                ErrorDetectClear(ER_INTCGCOMFault);
                //reset the communication
                CGCmdProcessReset();                
                //convert to hex to decimal
                if(HexaCntCharToDecimal(&CGRXBuf[1],&decimalVal,4)!=0)
                {
                    //setup the CG cooling communication error
                    ErrorDetectSetup(ER_INTCGCOMFault);
                }    
                
                else
                {
                    if(decimalVal==1)
                    {
                        //setup the CG cooling power error
                        ErrorDetectSetup(ER_INTCGOutPowerFault);
                    }
                    
                    else
                    {
                        //clear the CG cooling power  error
                        ErrorDetectClear(ER_INTCGOutPowerFault);
                    }
                }
                
                //goto initialization state
                INTCGServiceStat=IntCGIntiOpr; 
                //set the service period 
                CGServicePeriodStart(CGServicePeriod);
            }
            
            else if(CGCmdStat==CGInterfaceError)
            {
                //set the service period 
                CGServicePeriodStart(CGServicePeriod);
                //goto initialization state
                INTCGServiceStat=IntCGIntiOpr;
                //reset the communication
                CGCmdProcessReset();
                //setup the CG cooling communication error
                ErrorDetectSetup(ER_INTCGCOMFault);
            }
            
            break;  
            
        default:
            //goto initialization state
            INTCGServiceStat=IntCGIntiOpr;
    }
}

/*********************************************************************//**
 * @brief       Reset communication
 * @param[in]   None
 * @return      None
 **********************************************************************/
void CGCmdProcessReset()
{
    //goto initialization state
	CGCmdStat	=	CGCmdInit;
    //reset the retry count
    RetryCnt=0;
}

/********************************************************************
 * @brief       Count the CG interface timeout period.
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void CGInterfaceTimeout()
{
    //check operation status as Command send or response state
    if((CGCmdStat==CGCmdSend)||(CGCmdStat==CGCmdResponseWait))        
    {
         //check that counter is 0 to avoid to got to negative
        if(CGInterfaceTimeoutCnt)           
        {
            //decrease the counter.
            CGInterfaceTimeoutCnt--;            
        }

        else
        {
            //put in the error mode
        	CGCmdStat=CGInterfaceError;            
        }
    }
}

/********************************************************************
 * @brief       start the CG interface timeout.
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void CGInterfaceStartTimeout()
{
    //check operation status as Command send or response state
	if((CGCmdStat==CGCmdSend)||(CGCmdStat==CGCmdResponseWait))		
	{
        //update the CG interface time out period
		CGInterfaceTimeoutCnt=CGInterfaceTimeoutPeriod;	
        
	}
}

/********************************************************************
 * @brief       Set the CG interface timeout period in ms.
 * @param[in]   Period in ms.
 * @return      NONE
*********************************************************************/
void CGInterfacetTimeoutPeriodChange(uint16_t PeriodMS)
{
	CGInterfaceTimeoutPeriod	=	PeriodMS;									//set the CG time out period in ms.
}

/********************************************************************
 * @brief       Read the CG interface timeout period in ms.
 * @param[in]   NONE.
 * @return      Period in ms
*********************************************************************/
uint16_t CGInterfacetTimeoutPeriodRead()
{
	return CGInterfaceTimeoutPeriod;											//return the PYRO4 time out period in ms.
}

/********************************************************************
* @brief       check the hardware status of the Internal CG Flow interlock
* @param[in]   NONE
* @return      status of the pin
*********************************************************************/
uint8_t INTCGFlowMonStatRead()
{
    if(INTCGFlowIntlk())
    {
        return 1;
    }
    
    return 0;
}

/********************************************************************//**
 * @brief       Internal CG Flow interlock enable/disable.
 * @param[in]   Set 
 *              0=Disable
 *              1=Enable
 * @return      1=success
 *              0=failed 
 *********************************************************************/
uint8_t SetINTCGFlowEn(uint8_t Stat)
{
    //check the state
	if(Stat==1)        
	{
        //check that Internal CG Flow interlock enabled
        if(INTCGFlowIntlkEn)
        {
            //terminate the process
            return 1;
        }
        
        else
        {
//            //load the enable state in EEPROM Ram
//            EnSMBDevice(INTCGFlowINTERLOCK_ADDR,1);
            //next operation is open
            INTCGFlowIntlkStatOper=INTCGFlowClose;
            //enable the interlock
            INTCGFlowIntlkEn=1;   
            //clear the Internal CG Flow interlock error
            ErrorDetectClear(ER_INTCGFlowInterrupt);
//            //reset count the open state sample
//            INTCGFlowIntlkSampleCnt=0;            
        }
        
    }
    
    else
    {
        //check that Internal CG Flow interlock enabled
        if(INTCGFlowIntlkEn)
        {
//            //load the Disable state in EEPROM Ram
//            EnSMBDevice(INTCGFlowINTERLOCK_ADDR,0);
            //disable the interlock
            INTCGFlowIntlkEn=0; 
            //clear the Internal CG Flow interlock error
            ErrorDetectClear(ER_INTCGFlowInterrupt);
            //reset count the open state sample
            INTCGFlowIntlkSampleCnt=0;
        }
   
    }
    return 1;
}

/********************************************************************//**
 * @brief       Read Internal CG Flow interlock enable/disable state .
 * @param[in]   NONE.
 * @return      Enable state.
 *              - 1=Enabled
 *              - 0=disabled
 *********************************************************************/
uint8_t ReadINTCGFlowEnState()
{
    //check that Internal CG Flow interlock is enable
	if(INTCGFlowIntlkEn)
    {
        //return the status
		return 1;        
	}

	return 0;
}

/********************************************************************
 * @brief       Set the Internal CG Flow interlock Sample Threshold.
 * @param[in]   Threshold count
 * @return      NONE
*********************************************************************/
void INTCGFlowSampleThresholdChange(uint8_t Thresholdcnt)
{
    //set the Internal CG Flow interlock Sample Threshold.
	INTCGFlowIntlkSampleThreshold	=	Thresholdcnt;													
}

/********************************************************************
 * @brief       Read the Internal CG Flow interlock Sample Threshold.
 * @param[in]   NONE.
 * @return      Threshold count
*********************************************************************/
uint8_t INTCGFlowSampleThresholdRead()
{
    //return the Internal CG Flow interlock Sample Threshold.
	return INTCGFlowIntlkSampleThreshold;															
}

/********************************************************************//**
 * @brief       Service the Internal CG Flow interlock monitoring algorithm.
 * @param[in]   None
 * @return      NONE
 *********************************************************************/
void INTCGFlowIntlkService()
{
    //check that Internal CG Flow interlock enabled
	if(INTCGFlowIntlkEn)												
	{
        switch(INTCGFlowIntlkStatOper)
        {
            //the interlock is close properly detect
            case INTCGFlowClose:
                //clear the Internal CG Flow interlock error
                ErrorDetectClear(ER_INTCGFlowInterrupt);
                //check that Internal CG Flow interlock is open
                if(INTCGFlowIntlk())
                {
                    //next operation is close to open transition
                    INTCGFlowIntlkStatOper=INTCGFlowCloseOpenTran;
                    //start count the open state sample
                    INTCGFlowIntlkSampleCnt=1;
                }
                
                else
                {
                    //next operation is wait in close state
                    INTCGFlowIntlkStatOper=INTCGFlowCloseWait;
                }  
                
                break;
                
            //the interlock is in close state
            case INTCGFlowCloseWait:                
                //check that Internal CG Flow interlock is open
                if(INTCGFlowIntlk())
                {
                    //next operation is close to open transition
                    INTCGFlowIntlkStatOper=INTCGFlowCloseOpenTran;
                    //start count the open state sample
                    INTCGFlowIntlkSampleCnt=1;
                }
                
                break;
                
            //the interlock is close to open transition
            case INTCGFlowCloseOpenTran:
                //check that Internal CG Flow interlock is open
                if(INTCGFlowIntlk())
                {
                    //count the open state sample
                    INTCGFlowIntlkSampleCnt++;
                    //check that filter threshold reached
                    if(INTCGFlowIntlkSampleCnt>=INTCGFlowIntlkSampleThreshold)
                    {
                        //next operation is open
                        INTCGFlowIntlkStatOper=INTCGFlowOpen;
                    }
                }
                
                else
                {
                    //next operation is wait in close state
                    INTCGFlowIntlkStatOper=INTCGFlowCloseWait;
                }
                
                break;
                
            //the interlock is Open properly detect
            case INTCGFlowOpen:
                //setup the Internal CG Flow interlock error
                ErrorDetectSetup(ER_INTCGFlowInterrupt);
                //check that Internal CG Flow interlock is open
                if(INTCGFlowIntlk())
                {
                    //next operation is wait in Open state
                    INTCGFlowIntlkStatOper=INTCGFlowOpenWait;
                }
                
                else
                {                    
                    //next operation is Open to close transition
                    INTCGFlowIntlkStatOper=INTCGFlowOpenCloseTran;
                    //start count the close state sample
                    INTCGFlowIntlkSampleCnt=1;
                }  
                
                break;
                
            //the interlock is in Open state
            case INTCGFlowOpenWait:                
                //check that Internal CG Flow interlock is open
                if(!INTCGFlowIntlk())
                {
                    //next operation is open to close transition
                    INTCGFlowIntlkStatOper=INTCGFlowOpenCloseTran;
                    //start count the close state sample
                    INTCGFlowIntlkSampleCnt=1;
                }
                
                break;
                
            //the interlock is open to close transition
            case INTCGFlowOpenCloseTran:
                //check that Internal CG Flow interlock is open
                if(INTCGFlowIntlk())
                {
                    //next operation is wait in Open state
                    INTCGFlowIntlkStatOper=INTCGFlowOpenWait;
                }
                
                else
                {                    
                    //count the close state sample
                    INTCGFlowIntlkSampleCnt++;
                    //check that filter threshold reached
                    if(INTCGFlowIntlkSampleCnt>=INTCGFlowIntlkSampleThreshold)
                    {
                        //next operation is close
                        INTCGFlowIntlkStatOper=INTCGFlowClose;
                    }
                }    
                
                break;
                
            default:
                //next operation is close
                INTCGFlowIntlkStatOper=INTCGFlowClose;
        }
    }
}

/********************************************************************
* @brief       check the hardware status of the Internal CG Level interlock
* @param[in]   NONE
* @return      status of the pin
*********************************************************************/
uint8_t INTCGLevelMonStatRead()
{
    if(INTCGLevelIntlk())
    {
        return 1;
    }
    
    return 0;
}

/********************************************************************//**
 * @brief       Internal CG Level interlock enable/disable.
 * @param[in]   Set 
 *              0=Disable
 *              1=Enable
 * @return      1=success
 *              0=failed 
 *********************************************************************/
uint8_t SetINTCGLevelEn(uint8_t Stat)
{
    //check the state
	if(Stat==1)        
	{
        //check that Internal CG Level interlock enabled
        if(INTCGLevelIntlkEn)
        {
            //terminate the process
            return 1;
        }
        
        else
        {
//            //load the enable state in EEPROM Ram
//            EnSMBDevice(INTCGLevelINTERLOCK_ADDR,1);
            //next operation is open
            INTCGLevelIntlkStatOper=INTCGLevelClose;
            //enable the interlock
            INTCGLevelIntlkEn=1;   
            //clear the Internal CG Level interlock error
            ErrorDetectClear(ER_INTCGLevInterlock);
//            //reset count the open state sample
//            INTCGLevelIntlkSampleCnt=0;            
        }
        
    }
    
    else
    {
        //check that Internal CG Level interlock enabled
        if(INTCGLevelIntlkEn)
        {
//            //load the Disable state in EEPROM Ram
//            EnSMBDevice(INTCGLevelINTERLOCK_ADDR,0);
            //disable the interlock
            INTCGLevelIntlkEn=0; 
            //clear the Internal CG Level interlock error
            ErrorDetectClear(ER_INTCGLevInterlock);
            //reset count the open state sample
            INTCGLevelIntlkSampleCnt=0;
        }
   
    }
    return 1;
}

/********************************************************************//**
 * @brief       Read Internal CG Level interlock enable/disable state .
 * @param[in]   NONE.
 * @return      Enable state.
 *              - 1=Enabled
 *              - 0=disabled
 *********************************************************************/
uint8_t ReadINTCGLevelEnState()
{
    //check that Internal CG Level interlock is enable
	if(INTCGLevelIntlkEn)
    {
        //return the status
		return 1;        
	}

	return 0;
}

/********************************************************************
 * @brief       Set the Internal CG Level interlock Sample Threshold.
 * @param[in]   Threshold count
 * @return      NONE
*********************************************************************/
void INTCGLevelSampleThresholdChange(uint8_t Thresholdcnt)
{
    //set the Internal CG Level interlock Sample Threshold.
	INTCGLevelIntlkSampleThreshold	=	Thresholdcnt;													
}

/********************************************************************
 * @brief       Read the Internal CG Level interlock Sample Threshold.
 * @param[in]   NONE.
 * @return      Threshold count
*********************************************************************/
uint8_t INTCGLevelSampleThresholdRead()
{
    //return the Internal CG Level interlock Sample Threshold.
	return INTCGLevelIntlkSampleThreshold;															
}

/********************************************************************//**
 * @brief       Service the Internal CG Level interlock monitoring algorithm.
 * @param[in]   None
 * @return      NONE
 *********************************************************************/
void INTCGLevelIntlkService()
{
    //check that Internal CG Level interlock enabled
	if(INTCGLevelIntlkEn)												
	{
        switch(INTCGLevelIntlkStatOper)
        {
            //the interlock is close properly detect
            case INTCGLevelClose:
                //clear the Internal CG Level interlock error
                ErrorDetectClear(ER_INTCGLevInterlock);
                //check that Internal CG Level interlock is open
                if(INTCGLevelIntlk())
                {
                    //next operation is close to open transition
                    INTCGLevelIntlkStatOper=INTCGLevelCloseOpenTran;
                    //start count the open state sample
                    INTCGLevelIntlkSampleCnt=1;
                }
                
                else
                {
                    //next operation is wait in close state
                    INTCGLevelIntlkStatOper=INTCGLevelCloseWait;
                }  
                
                break;
                
            //the interlock is in close state
            case INTCGLevelCloseWait:                
                //check that Internal CG Level interlock is open
                if(INTCGLevelIntlk())
                {
                    //next operation is close to open transition
                    INTCGLevelIntlkStatOper=INTCGLevelCloseOpenTran;
                    //start count the open state sample
                    INTCGLevelIntlkSampleCnt=1;
                }
                
                break;
                
            //the interlock is close to open transition
            case INTCGLevelCloseOpenTran:
                //check that Internal CG Level interlock is open
                if(INTCGLevelIntlk())
                {
                    //count the open state sample
                    INTCGLevelIntlkSampleCnt++;
                    //check that filter threshold reached
                    if(INTCGLevelIntlkSampleCnt>=INTCGLevelIntlkSampleThreshold)
                    {
                        //next operation is open
                        INTCGLevelIntlkStatOper=INTCGLevelOpen;
                    }
                }
                
                else
                {
                    //next operation is wait in close state
                    INTCGLevelIntlkStatOper=INTCGLevelCloseWait;
                }
                
                break;
                
            //the interlock is Open properly detect
            case INTCGLevelOpen:
                //setup the Internal CG Level interlock error
                ErrorDetectSetup(ER_INTCGLevInterlock);
                //check that Internal CG Level interlock is open
                if(INTCGLevelIntlk())
                {
                    //next operation is wait in Open state
                    INTCGLevelIntlkStatOper=INTCGLevelOpenWait;
                }
                
                else
                {                    
                    //next operation is Open to close transition
                    INTCGLevelIntlkStatOper=INTCGLevelOpenCloseTran;
                    //start count the close state sample
                    INTCGLevelIntlkSampleCnt=1;
                }  
                
                break;
                
            //the interlock is in Open state
            case INTCGLevelOpenWait:                
                //check that Internal CG Level interlock is open
                if(!INTCGLevelIntlk())
                {
                    //next operation is open to close transition
                    INTCGLevelIntlkStatOper=INTCGLevelOpenCloseTran;
                    //start count the close state sample
                    INTCGLevelIntlkSampleCnt=1;
                }
                
                break;
                
            //the interlock is open to close transition
            case INTCGLevelOpenCloseTran:
                //check that Internal CG Level interlock is open
                if(INTCGLevelIntlk())
                {
                    //next operation is wait in Open state
                    INTCGLevelIntlkStatOper=INTCGLevelOpenWait;
                }
                
                else
                {                    
                    //count the close state sample
                    INTCGLevelIntlkSampleCnt++;
                    //check that filter threshold reached
                    if(INTCGLevelIntlkSampleCnt>=INTCGLevelIntlkSampleThreshold)
                    {
                        //next operation is close
                        INTCGLevelIntlkStatOper=INTCGLevelClose;
                    }
                }    
                
                break;
                
            default:
                //next operation is close
                INTCGLevelIntlkStatOper=INTCGLevelClose;
        }
    }
}

/********************************************************************
* @brief       check the hardware status of the External CG Level interlock
* @param[in]   NONE
* @return      status of the pin
*********************************************************************/
uint8_t EXTCGLevelMonStatRead()
{
    if(EXTCGLevelIntlk())
    {
        return 1;
    }
    
    return 0;
}

/********************************************************************//**
 * @brief       External CG Level interlock enable/disable.
 * @param[in]   Set 
 *              0=Disable
 *              1=Enable
 * @return      1=success
 *              0=failed 
 *********************************************************************/
uint8_t SetEXTCGLevelEn(uint8_t Stat)
{
    //check the state
	if(Stat==1)        
	{
        //check that External CG Level interlock enabled
        if(EXTCGLevelIntlkEn)
        {
            //terminate the process
            return 1;
        }
        
        else
        {
//            //load the enable state in EEPROM Ram
//            EnSMBDevice(EXTCGLevelEXTERLOCK_ADDR,1);
            //next operation is open
            EXTCGLevelIntlkStatOper=EXTCGLevelClose;
            //enable the interlock
            EXTCGLevelIntlkEn=1;   
            //clear the External CG Level interlock error
            ErrorDetectClear(ER_EXTCGLevInterlock);
//            //reset count the open state sample
//            EXTCGLevelIntlkSampleCnt=0;            
        }
        
    }
    
    else
    {
        //check that External CG Level interlock enabled
        if(EXTCGLevelIntlkEn)
        {
//            //load the Disable state in EEPROM Ram
//            EnSMBDevice(EXTCGLevelEXTERLOCK_ADDR,0);
            //disable the interlock
            EXTCGLevelIntlkEn=0; 
            //clear the External CG Level interlock error
            ErrorDetectClear(ER_EXTCGLevInterlock);
            //reset count the open state sample
            EXTCGLevelIntlkSampleCnt=0;
        }
   
    }
    return 1;
}

/********************************************************************//**
 * @brief       Read External CG Level interlock enable/disable state .
 * @param[in]   NONE.
 * @return      Enable state.
 *              - 1=Enabled
 *              - 0=disabled
 *********************************************************************/
uint8_t ReadEXTCGLevelEnState()
{
    //check that External CG Level interlock is enable
	if(EXTCGLevelIntlkEn)
    {
        //return the status
		return 1;        
	}

	return 0;
}

/********************************************************************
 * @brief       Set the External CG Level interlock Sample Threshold.
 * @param[in]   Threshold count
 * @return      NONE
*********************************************************************/
void EXTCGLevelSampleThresholdChange(uint8_t Thresholdcnt)
{
    //set the External CG Level interlock Sample Threshold.
	EXTCGLevelIntlkSampleThreshold	=	Thresholdcnt;													
}

/********************************************************************
 * @brief       Read the External CG Level interlock Sample Threshold.
 * @param[in]   NONE.
 * @return      Threshold count
*********************************************************************/
uint8_t EXTCGLevelSampleThresholdRead()
{
    //return the External CG Level interlock Sample Threshold.
	return EXTCGLevelIntlkSampleThreshold;															
}

/********************************************************************//**
 * @brief       Service the External CG Level interlock monitoring algorithm.
 * @param[in]   None
 * @return      NONE
 *********************************************************************/
void EXTCGLevelIntlkService()
{
    //check that External CG Level interlock enabled
	if(EXTCGLevelIntlkEn)												
	{
        switch(EXTCGLevelIntlkStatOper)
        {
            //the interlock is close properly detect
            case EXTCGLevelClose:
                //clear the External CG Level interlock error
                ErrorDetectClear(ER_EXTCGLevInterlock);
                //check that External CG Level interlock is open
                if(EXTCGLevelIntlk())
                {
                    //next operation is close to open transition
                    EXTCGLevelIntlkStatOper=EXTCGLevelCloseOpenTran;
                    //start count the open state sample
                    EXTCGLevelIntlkSampleCnt=1;
                }
                
                else
                {
                    //next operation is wait in close state
                    EXTCGLevelIntlkStatOper=EXTCGLevelCloseWait;
                }  
                
                break;
                
            //the interlock is in close state
            case EXTCGLevelCloseWait:                
                //check that External CG Level interlock is open
                if(EXTCGLevelIntlk())
                {
                    //next operation is close to open transition
                    EXTCGLevelIntlkStatOper=EXTCGLevelCloseOpenTran;
                    //start count the open state sample
                    EXTCGLevelIntlkSampleCnt=1;
                }
                
                break;
                
            //the interlock is close to open transition
            case EXTCGLevelCloseOpenTran:
                //check that External CG Level interlock is open
                if(EXTCGLevelIntlk())
                {
                    //count the open state sample
                    EXTCGLevelIntlkSampleCnt++;
                    //check that filter threshold reached
                    if(EXTCGLevelIntlkSampleCnt>=EXTCGLevelIntlkSampleThreshold)
                    {
                        //next operation is open
                        EXTCGLevelIntlkStatOper=EXTCGLevelOpen;
                    }
                }
                
                else
                {
                    //next operation is wait in close state
                    EXTCGLevelIntlkStatOper=EXTCGLevelCloseWait;
                }
                
                break;
                
            //the interlock is Open properly detect
            case EXTCGLevelOpen:
                //setup the External CG Level interlock error
                ErrorDetectSetup(ER_EXTCGLevInterlock);
                //check that External CG Level interlock is open
                if(EXTCGLevelIntlk())
                {
                    //next operation is wait in Open state
                    EXTCGLevelIntlkStatOper=EXTCGLevelOpenWait;
                }
                
                else
                {                    
                    //next operation is Open to close transition
                    EXTCGLevelIntlkStatOper=EXTCGLevelOpenCloseTran;
                    //start count the close state sample
                    EXTCGLevelIntlkSampleCnt=1;
                }  
                
                break;
                
            //the interlock is in Open state
            case EXTCGLevelOpenWait:                
                //check that External CG Level interlock is open
                if(!EXTCGLevelIntlk())
                {
                    //next operation is open to close transition
                    EXTCGLevelIntlkStatOper=EXTCGLevelOpenCloseTran;
                    //start count the close state sample
                    EXTCGLevelIntlkSampleCnt=1;
                }
                
                break;
                
            //the interlock is open to close transition
            case EXTCGLevelOpenCloseTran:
                //check that External CG Level interlock is open
                if(EXTCGLevelIntlk())
                {
                    //next operation is wait in Open state
                    EXTCGLevelIntlkStatOper=EXTCGLevelOpenWait;
                }
                
                else
                {                    
                    //count the close state sample
                    EXTCGLevelIntlkSampleCnt++;
                    //check that filter threshold reached
                    if(EXTCGLevelIntlkSampleCnt>=EXTCGLevelIntlkSampleThreshold)
                    {
                        //next operation is close
                        EXTCGLevelIntlkStatOper=EXTCGLevelClose;
                    }
                }    
                
                break;
                
            default:
                //next operation is close
                EXTCGLevelIntlkStatOper=EXTCGLevelClose;
        }
    }
}

/********************************************************************
* @brief       check the hardware status of the External CG Flow interlock
* @param[in]   NONE
* @return      status of the pin
*********************************************************************/
uint8_t EXTCGFlowMonStatRead()
{
    if(EXTCGFlowIntlk())
    {
        return 1;
    }
    
    return 0;
}

/********************************************************************//**
 * @brief       External CG Flow interlock enable/disable.
 * @param[in]   Set 
 *              0=Disable
 *              1=Enable
 * @return      1=success
 *              0=failed 
 *********************************************************************/
uint8_t SetEXTCGFlowEn(uint8_t Stat)
{
    //check the state
	if(Stat==1)        
	{
        //check that External CG Flow interlock enabled
        if(EXTCGFlowIntlkEn)
        {
            //terminate the process
            return 1;
        }
        
        else
        {
//            //load the enable state in EEPROM Ram
//            EnSMBDevice(EXTCGFlowEXTERLOCK_ADDR,1);
            //next operation is open
            EXTCGFlowIntlkStatOper=EXTCGFlowClose;
            //enable the interlock
            EXTCGFlowIntlkEn=1;   
            //clear the External CG Flow interlock error
            ErrorDetectClear(ER_EXTCGLevInterlock);
//            //reset count the open state sample
//            EXTCGFlowIntlkSampleCnt=0;            
        }
        
    }
    
    else
    {
        //check that External CG Flow interlock enabled
        if(EXTCGFlowIntlkEn)
        {
//            //load the Disable state in EEPROM Ram
//            EnSMBDevice(EXTCGFlowEXTERLOCK_ADDR,0);
            //disable the interlock
            EXTCGFlowIntlkEn=0; 
            //clear the External CG Flow interlock error
            ErrorDetectClear(ER_EXTCGLevInterlock);
            //reset count the open state sample
            EXTCGFlowIntlkSampleCnt=0;
        }
   
    }
    return 1;
}

/********************************************************************//**
 * @brief       Read External CG Flow interlock enable/disable state .
 * @param[in]   NONE.
 * @return      Enable state.
 *              - 1=Enabled
 *              - 0=disabled
 *********************************************************************/
uint8_t ReadEXTCGFlowEnState()
{
    //check that External CG Flow interlock is enable
	if(EXTCGFlowIntlkEn)
    {
        //return the status
		return 1;        
	}

	return 0;
}

/********************************************************************
 * @brief       Set the External CG Flow interlock Sample Threshold.
 * @param[in]   Threshold count
 * @return      NONE
*********************************************************************/
void EXTCGFlowSampleThresholdChange(uint8_t Thresholdcnt)
{
    //set the External CG Flow interlock Sample Threshold.
	EXTCGFlowIntlkSampleThreshold	=	Thresholdcnt;													
}

/********************************************************************
 * @brief       Read the External CG Flow interlock Sample Threshold.
 * @param[in]   NONE.
 * @return      Threshold count
*********************************************************************/
uint8_t EXTCGFlowSampleThresholdRead()
{
    //return the External CG Flow interlock Sample Threshold.
	return EXTCGFlowIntlkSampleThreshold;															
}

/********************************************************************//**
 * @brief       Service the External CG Flow interlock monitoring algorithm.
 * @param[in]   None
 * @return      NONE
 *********************************************************************/
void EXTCGFlowIntlkService()
{
    //check that External CG Flow interlock enabled
	if(EXTCGFlowIntlkEn)												
	{
        switch(EXTCGFlowIntlkStatOper)
        {
            //the interlock is close properly detect
            case EXTCGFlowClose:
                //clear the External CG Flow interlock error
                ErrorDetectClear(ER_EXTCGLevInterlock);
                //check that External CG Flow interlock is open
                if(EXTCGFlowIntlk())
                {
                    //next operation is close to open transition
                    EXTCGFlowIntlkStatOper=EXTCGFlowCloseOpenTran;
                    //start count the open state sample
                    EXTCGFlowIntlkSampleCnt=1;
                }
                
                else
                {
                    //next operation is wait in close state
                    EXTCGFlowIntlkStatOper=EXTCGFlowCloseWait;
                }  
                
                break;
                
            //the interlock is in close state
            case EXTCGFlowCloseWait:                
                //check that External CG Flow interlock is open
                if(EXTCGFlowIntlk())
                {
                    //next operation is close to open transition
                    EXTCGFlowIntlkStatOper=EXTCGFlowCloseOpenTran;
                    //start count the open state sample
                    EXTCGFlowIntlkSampleCnt=1;
                }
                
                break;
                
            //the interlock is close to open transition
            case EXTCGFlowCloseOpenTran:
                //check that External CG Flow interlock is open
                if(EXTCGFlowIntlk())
                {
                    //count the open state sample
                    EXTCGFlowIntlkSampleCnt++;
                    //check that filter threshold reached
                    if(EXTCGFlowIntlkSampleCnt>=EXTCGFlowIntlkSampleThreshold)
                    {
                        //next operation is open
                        EXTCGFlowIntlkStatOper=EXTCGFlowOpen;
                    }
                }
                
                else
                {
                    //next operation is wait in close state
                    EXTCGFlowIntlkStatOper=EXTCGFlowCloseWait;
                }
                
                break;
                
            //the interlock is Open properly detect
            case EXTCGFlowOpen:
                //setup the External CG Flow interlock error
                ErrorDetectSetup(ER_EXTCGLevInterlock);
                //check that External CG Flow interlock is open
                if(EXTCGFlowIntlk())
                {
                    //next operation is wait in Open state
                    EXTCGFlowIntlkStatOper=EXTCGFlowOpenWait;
                }
                
                else
                {                    
                    //next operation is Open to close transition
                    EXTCGFlowIntlkStatOper=EXTCGFlowOpenCloseTran;
                    //start count the close state sample
                    EXTCGFlowIntlkSampleCnt=1;
                }  
                
                break;
                
            //the interlock is in Open state
            case EXTCGFlowOpenWait:                
                //check that External CG Flow interlock is open
                if(!EXTCGFlowIntlk())
                {
                    //next operation is open to close transition
                    EXTCGFlowIntlkStatOper=EXTCGFlowOpenCloseTran;
                    //start count the close state sample
                    EXTCGFlowIntlkSampleCnt=1;
                }
                
                break;
                
            //the interlock is open to close transition
            case EXTCGFlowOpenCloseTran:
                //check that External CG Flow interlock is open
                if(EXTCGFlowIntlk())
                {
                    //next operation is wait in Open state
                    EXTCGFlowIntlkStatOper=EXTCGFlowOpenWait;
                }
                
                else
                {                    
                    //count the close state sample
                    EXTCGFlowIntlkSampleCnt++;
                    //check that filter threshold reached
                    if(EXTCGFlowIntlkSampleCnt>=EXTCGFlowIntlkSampleThreshold)
                    {
                        //next operation is close
                        EXTCGFlowIntlkStatOper=EXTCGFlowClose;
                    }
                }    
                
                break;
                
            default:
                //next operation is close
                EXTCGFlowIntlkStatOper=EXTCGFlowClose;
        }
    }
}


