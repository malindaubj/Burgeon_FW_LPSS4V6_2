#include	"SMS_interface.h"

uint8_t		SMSRXBuf[SMSRXBufSize];											//SMS received buffer
uint8_t		SMSUserRXBuf[SMSRXBufSize];										//SMS interface received buffer
uint8_t		SMSTXBuf[SMSTXBufSize];											//SMS interface trnsmission buffer
uint8_t		SMSRXBufPointer=0;												//SMS received buffer pointer
uint8_t		SMSTXBufPointer=0;												//SMS transmission buffer pointer
uint8_t		NewSMSData=0;														//new energy status
uint32_t	SMSEnergy=0;														//energy value
uint32_t	SMSEnergyIntex=0;													//index value
uint16_t	SMSEnergyReadCnt=0;												//energy average count
uint16_t	SMSAverageReadCnt=100;											//average pulse number
uint32_t	SMSEnergyTot=0;													//total energy
uint32_t	SMSEnergyAvg=0;													//average energy
uint32_t	AverageSMSEnergyIntex=0;											//puse index for average
uint8_t		NewAvgSMSData=0;													//status of the avg new data
uint16_t	AverageSMSPeriodCnt=1000;											//Period count of the PYRO 3
uint16_t	AverageSMSPeriod=1000;											//Period of the PYRO 3
uint8_t		SMSCmdStat	=	SMSCmdInit;									//Energy sensor communication state
uint16_t	SMSInterfaceTimeoutCnt=300;										//Period count of the PYRO 3 interface timeout
uint16_t	SMSInterfaceTimeoutPeriod=300;									//Period of the PYRO 3 interface timeout

/*********************************************************************//**
 * @brief       SMS communication RX interrupt handler sub-routine
 * @param[in]   None
 * @return      None
 **********************************************************************/
void __ISR(_UART3_RX_VECTOR,IPL3AUTO) UART3RX_InterruptHandler (void)
{
    uint32_t TempValue1,TempValue2;
    uint8_t TempRX,TempData;
    
    //Clear the RX interrupt flag
    SMSRXIntFlagClr();

    //loop up to read the FIFO
//    for(TempFIFOCnt=0;TempFIFOCnt<SMSDataFIFODep;TempFIFOCnt++)									//check until the depth of the FIFO
//    {
        //check that data available in the buffer
        if(SMSRXLineStatus())	
        {
            //load the data in the temp buffer
            TempRX=SMSRXByte();
            //check that start char is received and type of the packet
            if(TempRX==SMSNormRXStartChar)
            {
                //reset the receiver buffer
                SMSRXBufPointer=0;
            }
            
            //load the data in the SMS processing buffer
            SMSRXBuf[SMSRXBufPointer]=TempRX;
            
            //check that end char is received
            if(TempRX==SMSRXEndChar)
            {
                //check that packet size is more that minium size
                if(SMSRXBufPointer>SMSMinPacketSize)
                {
#ifdef SMSRXPreEndChar
                    //check that previous char is reached
                    if(SMSRXBuf[SMSRXBufPointer-1]==SMSRXPreEndChar)	
                    {
#endif
                        //check that received packet is Continues mode energy packet
                       /* if(SMSRXBuf[PacketStart]==SMSRXStartChar)
                        {
                            //convert the value to decimal for read energy value
                            if(HexCharToDecimal(&SMSRXBuf[ParmerterStart],SMSSEPARATORCHAR,&TempValue1,32)==0)
                            {
                                //Get the length of the parameter
                                TempData = BufferLength(&SMSRXBuf[ParmerterStart],SMSSEPARATORCHAR);
#ifdef SMSRXPreEndChar
                                //read the index value
                                if(HexCharToDecimal(&SMSRXBuf[TempData+2],SMSRXPreEndChar,&TempValue2,32)==0)
#elif SMSRXEndChar
                                //read the index value
                                if(HexCharToDecimal(&SMSRXBuf[TempData+2],SMSRXEndChar,&TempValue2,32)==0)
#endif
				{
                                    //load the energy value in the buffer
                                    //SMSEnergy=TempValue1;
                                    //load the index value
                                    //SMSEnergyIntex=TempValue2;
                                    //indicate that data is ready.
                                    NewSMSData=1;
                                    //count the energy reading
                                    //SMSEnergyReadCnt++;
                                    //get the energy total
                                    //SMSEnergyTot+=SMSEnergy;
                                }
                            
                            }
                        
                        }*/
                        
                        //check that received packet is normal mode communication packet
                        if(SMSRXBuf[PacketStart]==SMSNormRXStartChar)
                        {
                            //check that communication process is response wait
                            if(SMSCmdStat==SMSCmdResponseWait)
                            {
                                //check that buffer size is ok
                                if(SMSRXBufPointer<=SMSRXBufSize)
                                {
                                    //check that response for correct command
                                    if(CompareCharArray(&SMSRXBuf[1],&SMSTXBuf[1],SMSCmdSize))
                                    {
                                        //load tin the rx buffer
                                        for(TempData=1;TempData<=SMSRXBufPointer;TempData++)
                                        {
                                            SMSUserRXBuf[TempData-1]=SMSRXBuf[TempData];
                                        }
                                        
                                        //change the state to response ready state
                                        SMSCmdStat=SMSCmdResponseReady;
                                    }
                                
                                }
                            
                            }
                        
                        }

#ifdef SMSRXPreEndChar
                    }
#endif
                }
                
                //reset the receiver buffer
                SMSRXBufPointer=0;
            }
            
            else
            {
                //point to next
                SMSRXBufPointer++;
                
                //check that buffer pointer is overflow
                if(SMSRXBufPointer>=SMSRXBufSize)				
		{
                    //reset the receiver buffer
                    SMSRXBufPointer=0;
                }
            
            }
        
        }
//    }

}

/*********************************************************************//**
 * @brief       SMS communication TX interrupt handler sub-routine
 * @param[in]   None
 * @return      None
 **********************************************************************/
void __ISR(_UART3_TX_VECTOR,IPL3AUTO) UART3TX_InterruptHandler (void)
{
    uint8_t TempFIFOCnt;
    
    //Clear the TX interrupt flag
    SMSTXIntFlagClr();

    //check that transmission state
    if(SMSCmdStat==SMSCmdSend)
    {
        //check until the depth of the FIFO
        for(TempFIFOCnt=0;TempFIFOCnt<SMSDataFIFODep;TempFIFOCnt++)	
        {
            //check that TX buffer is empty
            if(SMSTXLineStatus())
            {
                //if end char is reached or
                if(SMSTXBuf[SMSTXBufPointer]==SMSTXEndChar)
                {
                    //send the byte data
                    SMSTXByte(SMSTXBuf[SMSTXBufPointer]);
                    //wait for the response
                    SMSCmdStat=SMSCmdResponseWait;
                    //terminate the data loading in the FIFO loop
                    //Disable the TX Interrupt
                    SMSTXIntDisable();
                    break;
                }
                
                //buffer completely send {because reset of the data load from the command
                else if(SMSTXBufPointer>=SMSTXBufSize)
                {
                    //reset the transmission buffer pointer
                    SMSTXBufPointer=0;
                    //rest the communication
                    SMSCmdStat=SMSCmdInit;	
                    //terminate the data loading in the FIFO loop
                    //Disable the TX Interrupt
                    SMSTXIntDisable();
                    break;
                }
                
                else
                {
                    //send the byte data
                    SMSTXByte(SMSTXBuf[SMSTXBufPointer]);
                    //point to next data
                    SMSTXBufPointer++;
                }
            
            }
        
        }
    
    }

}


/*********************************************************************//**
 * @brief       SMS communication Fault interrupt handler sub-routine
 * @param[in]   None
 * @return      None
 **********************************************************************/
void __ISR(_UART3_FAULT_VECTOR,IPL3AUTO) UART3FAULT_InterruptHandler (void)
{
    //Clear the fault interrupt flag
    SMSFaultIntFlagClr();
    //reset the RX error
    SMSErrorReset();
}

/*********************************************************************//**
 * @brief       SMS communication initialze. Baud Rate is115200, Data bit is 8,
 *              No Parity Bit, Stop bit is 1.
 * @param[in]   None
 * @return      None
 **********************************************************************/
void SMSRs232Init()
{
    //Disable the SMS interface
    SMSInterfaceDisable(); 
    //Data rate for the SMS interface
    SMSBaudRate(_SMS_UART_BaudRate);
    //Configure the data width,parity and the number of stop bit
    SMSConfig(_SMS_UART_CharWidth|_SMS_UART_Parity|_SMS_UART_Stopbit);
    //Configure that when the interrupt want to fire
    SMSTRIGGERSET(SMSRXDataFIFOLvl | SMSTXDataFIFOLvl);
    //Set the SMS interface interface priority level 
    SMSINTIPL(_SMS_Int_IPL);
    //Enable the RX Interrupt
    SMSRXIntEnable();
    //Enable the TX Interrupt
   // SMSTXIntEnable();
    //Enable the Fault Interrupt
    SMSFaultIntEnable();
    //Enable the User interface
    SMSInterfaceEnable();
    
    SBRS232RXENABLE;															//enable the User data RX
    SBRS232TXENABLE;
}

/********************************************************************
 * @brief       Count the Energy Sensor average period.
 * @param[in]   NONE
 * @return      Is period over.
 *              - 0=Not over
 *              - 1=Over
 *********************************************************************/
uint8_t SMSAveragePeriod()
{
	if(AverageSMSPeriodCnt)														//check that counter is 0 to avoid to got to negative
	{
		AverageSMSPeriodCnt--;													//decrese the counter.
	}

	if(AverageSMSPeriodCnt==0)													//check that counter is 0
	{
		AverageSMSPeriodCnt=AverageSMSPeriod;										//update the PYRO 3 average period to start the period counter
		return 1;																// return finish
	}

	return 0;																	//return not finish
}

/*********************************************************************//**
 * @brief       Read the new average energy data with index
 * @param[in]   pointer for energy average and energy index
 * @return      New energy flag
 *              1=New data is avaliable
.*              0=Reading already done
 **********************************************************************/
/*uint8_t SMSEnergyReading(uint32_t *EnergyData,uint32_t *EnergyIndex)
{
	uint8_t TempNewDataStat;

	*EnergyData=SMSEnergyAvg;													//Load the average energy value
	*EnergyIndex=AverageSMSEnergyIntex;										//load the index value
	TempNewDataStat=NewAvgSMSData;											//get the new data status back up

	if(NewAvgSMSData)															//check that new data avaliable
	{
		NewAvgSMSData=0;														//indicate that one time read done
	}

	return TempNewDataStat;														//return the data is new or not
}*/

/*********************************************************************//**
 * @brief       Read the new energy row data with index
 * @param[in]   pointer for peack and energy and index
 * @return      New energy flag
 *              1=New data is avaliable
.*              0=Reading already done
 **********************************************************************/
/*uint8_t SMSEnergyRowReading(uint32_t *EnergyData,uint32_t *EnergyIndex)
{
	uint8_t TempNewDataStat;

	*EnergyData=SMSEnergy;													//Load the energy value
	*EnergyIndex=SMSEnergyIntex;												//load the //index value
	TempNewDataStat=NewSMSData;												//get the new data status back up

	if(NewSMSData)															//check that new data avaliable
	{
		NewSMSData=0;															//indicate that one time read done
	}

	return TempNewDataStat;														//return the data is new or not
}*/

/*********************************************************************//**
 * @brief       Read the new energy sensor 3 data with index
 * @param[in]   None
 * @return      Energy value
 **********************************************************************/
/*uint32_t SMSEnergyOnly()
{
	return SMSEnergy;															//Read the energy value
}*/

/*********************************************************************//**
 * @brief       Read the new energy status
 * @param[in]   None
 * @return      Energy value
 **********************************************************************/
/*uint32_t SMSNewEnergyFlagread()
{
	return NewSMSData;															//Read the energy value
}*/

/*********************************************************************//**
 * @brief       Read the Average energy sensor 3 data with index
 * @param[in]   None
 * @return      Energy value
 **********************************************************************/
/*uint32_t SMSEnergyAvgOnly()
{
	return SMSEnergyAvg;														//Read the energy Average value
}*/

/*********************************************************************//**
 * @brief       Average energy sensor 3 data with index
 * @param[in]   None
 * @return      Energy value
 **********************************************************************/
/*void SMSEnergyAvgCal()
{
	if(SMSEnergyReadCnt)
	{
		SMSEnergyAvg=SMSEnergyTot/SMSEnergyReadCnt;						//calculate the average
		NewAvgSMSData=1;														//indicate that data is ready.
	}

	else
	{
		SMSEnergyAvg=0;														//indicate no energy recived
	}
	SMSEnergyTot=0;															//reset the total
	SMSEnergyReadCnt=0;														//reset the count
	AverageSMSEnergyIntex=SMSEnergyIntex;									//load the average index
}*/

/*********************************************************************//**
 * @brief       Energy sensor command sending start
 * @param[in]   Buffer command want to send
 *              length of the buffer
 * @return      0 no error
 *              error number
 **********************************************************************/
uint8_t SMSCmdSendInit(uint8_t *CmdData,uint8_t CmdLen)
{
	uint8_t Tempcnt;
	if(CmdLen>(SMSTXBufSize-3))												//check that buffer is out of range
	{
		return 1;
	}

	if(SMSCmdStat==SMSCmdInit)												//check that SMS com is free
	{
		Tempcnt=0;																//reset the pointer
		SMSTXBuf[Tempcnt++]=SMSTXStartChar;									//load the start char

		while(CmdLen>0)															//load in the tx buffer
		{
			SMSTXBuf[Tempcnt++]=*CmdData;										//load the char in the buffer
			CmdData++;															//point to next data
			CmdLen--;															//count the char
		}

#ifdef SMSTXPreEndChar
		SMSTXBuf[Tempcnt++]=SMSTXPreEndChar;								//load the start char
#endif
		SMSTXBuf[Tempcnt++]=SMSTXEndChar;									//load the start char
		SMSCmdStat=SMSCmdSend;												//start the command send stat
		SMSTXBufPointer=0;													//reset the transmission buffer pointer
		SMSInterfaceStartTimeout();											//start the time out
		//start the transmission
                //Enable the TX Interrupt
                SMSTXIntEnable();
                //SMSTXByte(SMSTXBuf[SMSTXBufPointer]);
                //point to next
               // SMSTXBufPointer++;
                
	}

	else
	{
		return 2;																//indicate that communication is busy
	}

	return 0;																	//indicate that process success
}


/*********************************************************************//**
 * @brief       Read the communication process status
 * @param[in]   None
 * @return      0 idle
 *              1 busy
 *              2 finish communication
 *              255 state is not define
 **********************************************************************/
uint8_t SMSCmdProcessStat()
{
	switch(SMSCmdStat)
	{
		case SMSCmdInit:														//initialization state
			return 0;

		case SMSCmdSend:														//command send state
		case SMSCmdResponseWait:												//response wait state
			return 1;

		case SMSCmdResponseReady:												//response wait state
		case SMSInterfaceError:												//error state
			return 2;
	}

	return 255;
}

/*********************************************************************//**
 * @brief       Reset communication
 * @param[in]   None
 * @return      None
 **********************************************************************/
void SMSCmdProcessReset()
{
	SMSCmdStat	=	SMSCmdInit;											//set the process stat to initi
	SMSTXBufPointer=0;														//reset the tx buffer pointer
}

/*********************************************************************//**
 * @brief       Read the response
 * @param[in]   Buffer for back up
 * @return      0 =error
 *              buffer length
 **********************************************************************/
uint8_t SMSCmdProcessRead(uint8_t *dataBuffer,uint8_t MaxBuflen)
{
	uint8_t TempPointer=0;
	uint8_t Temp=0;

	if(SMSCmdStat==SMSCmdResponseReady)										//check that mode is ready state
	{
#ifdef SMSRXPreEndChar
		while(SMSUserRXBuf[TempPointer]!=SMSRXPreEndChar)					//read until the end of char
#else
		while(SMSUserRXBuf[TempPointer]!=SMSRXEndChar)
#endif
		{
			if(MaxBuflen<=TempPointer)											//check that buffer size more than maximum
			{
				return 0;														//indicate that error
			}

			if((TempPointer==2)&&(SMSUserRXBuf[TempPointer]=='!'))			//wrong command
			{
				Temp=BufferLength((uint8_t*)SMSWrongCmdString, '\0');					//get the length of the char
				Temp+=TempPointer;												//count the command char

				if(MaxBuflen<Temp)												//check that buffer size more than maximum
				{
					return 0;													//indicate that error
				}

				Temp = CharCopy(dataBuffer, (uint8_t*)SMSWrongCmdString, (MaxBuflen-TempPointer));//Copy the data to the TX buffer

				if(Temp==0)														//check that copy has problem
				{
					return 0;													//indicate that error
				}

				TempPointer+=Temp;												//calculate the length
				break;
			}

			else
			{
				*dataBuffer=SMSUserRXBuf[TempPointer++];						//load in the buffer
				dataBuffer++;
			}
		}
	}

	else if(SMSCmdStat==SMSInterfaceError)									//check that mode is error state
	{
		Temp=BufferLength((uint8_t*)SMSComErrorString, '\0');							//get the length of the char
		Temp+=SMSCmdSize;														//count the command char

		if(MaxBuflen<Temp)														//check that buffer size more than maximum
		{
			return 0;															//indicate that error
		}

		*dataBuffer=SMSTXBuf[1];												//copy the command
		dataBuffer++;															//point to next
		*dataBuffer=SMSTXBuf[2];												//copy the command
		dataBuffer++;															//point to next

		TempPointer = CharCopy(dataBuffer, (uint8_t*)SMSComErrorString, (MaxBuflen-SMSCmdSize));//Copy the data to the TX buffer

		if(TempPointer==0)														//check that copy has problem
		{
			return 0;															//indicate that error
		}

		TempPointer+=SMSCmdSize;												//count the command char
	}

	else
	{
		return 0;
	}

	return TempPointer;															//return the length of the buffer
}

/********************************************************************
 * @brief       Count the Energy Sensor interface timeout period.
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
//void SMSInterfaceTimeout()
//{
//	if(SMSInterfaceTimeoutCnt)												//check that counter is 0 to avoid to got to negative
//	{
//		SMSInterfaceTimeoutCnt--;												//decrese the counter.
//	}
//
//	if(SMSInterfaceTimeoutCnt==0)												//check that counter is 0
//	{
//		if((SMSCmdStat==SMSCmdSend)||(SMSCmdStat==SMSCmdResponseWait))	//check operation status as cmd send or response state
//		{
//			SMSCmdStat=SMSInterfaceError;									//put in the error mode
//		}
//	}
//}
void SMSInterfaceTimeout()
{
    //check operation status as command send or response state
    if((SMSCmdStat==SMSCmdSend)||(SMSCmdStat==SMSCmdResponseWait))
    {
        //check that counter is 0 to avoid to got to negative
        if(SMSInterfaceTimeoutCnt)
        {
            //decrease the counter.
            SMSInterfaceTimeoutCnt--;
        }
        
        //check that counter is 0
        else
        {		
            //put in the error mode
        	SMSCmdStat=SMSInterfaceError;
        }
    }
}

/********************************************************************
 * @brief       start the SMS interface timeout.
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void SMSInterfaceStartTimeout()
{
	if((SMSCmdStat==SMSCmdSend)||(SMSCmdStat==SMSCmdResponseWait))		//check operation status as cmd send or response state
	{
		SMSInterfaceTimeoutCnt=SMSInterfaceTimeoutPeriod;					//update the PYRO 3 time out period
	}
}

/********************************************************************
 * @brief       Set the SMS interface timeout period in ms.
 * @param[in]   Period in ms.
 * @return      NONE
*********************************************************************/
void SMSInterfacetTimeoutPeriodChange(uint16_t PeriodMS)
{
	SMSInterfaceTimeoutPeriod	=	PeriodMS;									//set the SMS time out period in ms.
}

/********************************************************************
 * @brief       Read the SMS interface timeout period in ms.
 * @param[in]   NONE.
 * @return      Period in ms
*********************************************************************/
uint16_t SMSInterfacetTimeoutPeriodRead()
{
	return SMSInterfaceTimeoutPeriod;											//return the SMS time out period in ms.
}



























//#include	"SMS_interface.h"
//
//uint8_t		SMSRXBuf[SMSRXBufSize];											//SMS received buffer
//uint8_t		SMSUserRXBuf[SMSRXBufSize];										//SMS interface received buffer
//uint8_t		SMSTXBuf[SMSTXBufSize];											//SMS interface trnsmission buffer
//uint8_t		SMSRXBufPointer=0;												//SMS received buffer pointer
//uint8_t		SMSTXBufPointer=0;												//SMS transmission buffer pointer
//uint8_t		NewSMSData=0;														//new energy status
//uint32_t	SMSEnergy=0;														//energy value
//uint32_t	SMSEnergyIntex=0;													//index value
//uint16_t	SMSEnergyReadCnt=0;												//energy average count
//uint16_t	SMSAverageReadCnt=100;											//average pulse number
//uint32_t	SMSEnergyTot=0;													//total energy
//uint32_t	SMSEnergyAvg=0;													//average energy
//uint32_t	AverageSMSEnergyIntex=0;											//puse index for average
//uint8_t		NewAvgSMSData=0;													//status of the avg new data
//uint16_t	AverageSMSPeriodCnt=1000;											//Period count of the PYRO 3
//uint16_t	AverageSMSPeriod=1000;											//Period of the PYRO 3
//uint8_t		SMSCmdStat	=	SMSCmdInit;									//Energy sensor communication state
//uint16_t	SMSInterfaceTimeoutCnt=300;										//Period count of the PYRO 3 interface timeout
//uint16_t	SMSInterfaceTimeoutPeriod=300;									//Period of the PYRO 3 interface timeout
//
///*********************************************************************//**
// * @brief       SMS communication RX interrupt handler sub-routine
// * @param[in]   None
// * @return      None
// **********************************************************************/
//void __ISR(_UART3_RX_VECTOR,IPL3AUTO) UART3RX_InterruptHandler (void)
//{
//    uint32_t TempValue1,TempValue2;
//    uint8_t TempRX,TempData;
//    
//    //Clear the RX interrupt flag
//    SMSRXIntFlagClr();
//
//    //loop up to read the FIFO
////    for(TempFIFOCnt=0;TempFIFOCnt<SMSDataFIFODep;TempFIFOCnt++)									//check until the depth of the FIFO
////    {
//        //check that data available in the buffer
//        if(SMSRXLineStatus())	
//        {
//            //load the data in the temp buffer
//            TempRX=SMSRXByte();
//            //check that start char is received and type of the packet
//            if(TempRX==SMSNormRXStartChar)
//            {
//                //reset the receiver buffer
//                SMSRXBufPointer=0;
//            }
//            
//            //load the data in the SMS processing buffer
//            SMSRXBuf[SMSRXBufPointer]=TempRX;
//            
//            //check that end char is received
//            if(TempRX==SMSRXEndChar)
//            {
//                //check that packet size is more that minium size
//                if(SMSRXBufPointer>SMSMinPacketSize)
//                {
//#ifdef SMSRXPreEndChar
//                    //check that previous char is reached
//                    if(SMSRXBuf[SMSRXBufPointer-1]==SMSRXPreEndChar)	
//                    {
//#endif
//                        //check that received packet is Continues mode energy packet
//                       /* if(SMSRXBuf[PacketStart]==SMSRXStartChar)
//                        {
//                            //convert the value to decimal for read energy value
//                            if(HexCharToDecimal(&SMSRXBuf[ParmerterStart],SMSSEPARATORCHAR,&TempValue1,32)==0)
//                            {
//                                //Get the length of the parameter
//                                TempData = BufferLength(&SMSRXBuf[ParmerterStart],SMSSEPARATORCHAR);
//#ifdef SMSRXPreEndChar
//                                //read the index value
//                                if(HexCharToDecimal(&SMSRXBuf[TempData+2],SMSRXPreEndChar,&TempValue2,32)==0)
//#elif SMSRXEndChar
//                                //read the index value
//                                if(HexCharToDecimal(&SMSRXBuf[TempData+2],SMSRXEndChar,&TempValue2,32)==0)
//#endif
//				{
//                                    //load the energy value in the buffer
//                                    //SMSEnergy=TempValue1;
//                                    //load the index value
//                                    //SMSEnergyIntex=TempValue2;
//                                    //indicate that data is ready.
//                                    NewSMSData=1;
//                                    //count the energy reading
//                                    //SMSEnergyReadCnt++;
//                                    //get the energy total
//                                    //SMSEnergyTot+=SMSEnergy;
//                                }
//                            
//                            }
//                        
//                        }*/
//                        
//                        //check that received packet is normal mode communication packet
//                        if(SMSRXBuf[PacketStart]==SMSNormRXStartChar)
//                        {
//                            //check that communication process is response wait
//                            if(SMSCmdStat==SMSCmdResponseWait)
//                            {
//                                //check that buffer size is ok
//                                if(SMSRXBufPointer<=SMSRXBufSize)
//                                {
//                                    //check that response for correct command
//                                    if(CompareCharArray(&SMSRXBuf[1],&SMSTXBuf[1],SMSCmdSize))
//                                    {
//                                        //load tin the rx buffer
//                                        for(TempData=1;TempData<=SMSRXBufPointer;TempData++)
//                                        {
//                                            SMSUserRXBuf[TempData-1]=SMSRXBuf[TempData];
//                                        }
//                                        
//                                        //change the state to response ready state
//                                        SMSCmdStat=SMSCmdResponseReady;
//                                    }
//                                
//                                }
//                            
//                            }
//                        
//                        }
//
//#ifdef SMSRXPreEndChar
//                    }
//#endif
//                }
//                
//                //reset the receiver buffer
//                SMSRXBufPointer=0;
//            }
//            
//            else
//            {
//                //point to next
//                SMSRXBufPointer++;
//                
//                //check that buffer pointer is overflow
//                if(SMSRXBufPointer>=SMSRXBufSize)				
//		{
//                    //reset the receiver buffer
//                    SMSRXBufPointer=0;
//                }
//            
//            }
//        
//        }
////    }
//
//}
//
///*********************************************************************//**
// * @brief       SMS communication TX interrupt handler sub-routine
// * @param[in]   None
// * @return      None
// **********************************************************************/
//void __ISR(_UART3_TX_VECTOR,IPL3AUTO) UART3TX_InterruptHandler (void)
//{
//    uint8_t TempFIFOCnt;
//    
//    //Clear the TX interrupt flag
//    SMSTXIntFlagClr();
//
//    //check that transmission state
//    if(SMSCmdStat==SMSCmdSend)
//    {
//        //check until the depth of the FIFO
//        for(TempFIFOCnt=0;TempFIFOCnt<SMSDataFIFODep;TempFIFOCnt++)	
//        {
//            //check that TX buffer is empty
//            if(SMSTXLineStatus())
//            {
//                //if end char is reached or
//                if(SMSTXBuf[SMSTXBufPointer]==SMSTXEndChar)
//                {
//                    //send the byte data
//                    SMSTXByte(SMSTXBuf[SMSTXBufPointer]);
//                    //wait for the response
//                    SMSCmdStat=SMSCmdResponseWait;
//                    //terminate the data loading in the FIFO loop
//                    //Disable the TX Interrupt
//                    SMSTXIntDisable();
//                    break;
//                }
//                
//                //buffer completely send {because reset of the data load from the command
//                else if(SMSTXBufPointer>=SMSTXBufSize)
//                {
//                    //reset the transmission buffer pointer
//                    SMSTXBufPointer=0;
//                    //rest the communication
//                    SMSCmdStat=SMSCmdInit;	
//                    //terminate the data loading in the FIFO loop
//                    //Disable the TX Interrupt
//                    SMSTXIntDisable();
//                    break;
//                }
//                
//                else
//                {
//                    //send the byte data
//                    SMSTXByte(SMSTXBuf[SMSTXBufPointer]);
//                    //point to next data
//                    SMSTXBufPointer++;
//                }
//            
//            }
//        
//        }
//    
//    }
//
//}
//
//
///*********************************************************************//**
// * @brief       SMS communication Fault interrupt handler sub-routine
// * @param[in]   None
// * @return      None
// **********************************************************************/
//void __ISR(_UART3_FAULT_VECTOR,IPL3AUTO) UART3FAULT_InterruptHandler (void)
//{
//    //Clear the fault interrupt flag
//    SMSFaultIntFlagClr();
//    //reset the RX error
//    SMSErrorReset();
//}
//
///*********************************************************************//**
// * @brief       SMS communication initialze. Baud Rate is115200, Data bit is 8,
// *              No Parity Bit, Stop bit is 1.
// * @param[in]   None
// * @return      None
// **********************************************************************/
//void SMSRs232Init()
//{
//    //Disable the SMS interface 
//    SMSInterfaceDisable(); 
//    //Data rate for the SMS interface
//    SMSBaudRate(_SMS_UART_BaudRate);
//    //Configure the data width,parity and the number of stop bit
//    SMSConfig(_SMS_UART_CharWidth|_SMS_UART_Parity|_SMS_UART_Stopbit);
//    //Configure that when the interrupt want to fire
//    SMSTRIGGERSET(SMSRXDataFIFOLvl | SMSTXDataFIFOLvl);
//    //Set the SMS interface interface priority level 
//    SMSINTIPL(_SMS_Int_IPL);
//    //Enable the RX Interrupt
//    SMSRXIntEnable();
//    //Enable the TX Interrupt
//   // SMSTXIntEnable();
//    //Enable the Fault Interrupt
//    SMSFaultIntEnable();
//    //Enable the User interface
//    SMSInterfaceEnable();
//}
//
///********************************************************************
// * @brief       Count the Energy Sensor average period.
// * @param[in]   NONE
// * @return      Is period over.
// *              - 0=Not over
// *              - 1=Over
// *********************************************************************/
//uint8_t SMSAveragePeriod()
//{
//	if(AverageSMSPeriodCnt)														//check that counter is 0 to avoid to got to negative
//	{
//		AverageSMSPeriodCnt--;													//decrese the counter.
//	}
//
//	if(AverageSMSPeriodCnt==0)													//check that counter is 0
//	{
//		AverageSMSPeriodCnt=AverageSMSPeriod;										//update the PYRO 3 average period to start the period counter
//		return 1;																// return finish
//	}
//
//	return 0;																	//return not finish
//}
//
///*********************************************************************//**
// * @brief       Read the new average energy data with index
// * @param[in]   pointer for energy average and energy index
// * @return      New energy flag
// *              1=New data is avaliable
//.*              0=Reading already done
// **********************************************************************/
///*uint8_t SMSEnergyReading(uint32_t *EnergyData,uint32_t *EnergyIndex)
//{
//	uint8_t TempNewDataStat;
//
//	*EnergyData=SMSEnergyAvg;													//Load the average energy value
//	*EnergyIndex=AverageSMSEnergyIntex;										//load the index value
//	TempNewDataStat=NewAvgSMSData;											//get the new data status back up
//
//	if(NewAvgSMSData)															//check that new data avaliable
//	{
//		NewAvgSMSData=0;														//indicate that one time read done
//	}
//
//	return TempNewDataStat;														//return the data is new or not
//}*/
//
///*********************************************************************//**
// * @brief       Read the new energy row data with index
// * @param[in]   pointer for peack and energy and index
// * @return      New energy flag
// *              1=New data is avaliable
//.*              0=Reading already done
// **********************************************************************/
///*uint8_t SMSEnergyRowReading(uint32_t *EnergyData,uint32_t *EnergyIndex)
//{
//	uint8_t TempNewDataStat;
//
//	*EnergyData=SMSEnergy;													//Load the energy value
//	*EnergyIndex=SMSEnergyIntex;												//load the //index value
//	TempNewDataStat=NewSMSData;												//get the new data status back up
//
//	if(NewSMSData)															//check that new data avaliable
//	{
//		NewSMSData=0;															//indicate that one time read done
//	}
//
//	return TempNewDataStat;														//return the data is new or not
//}*/
//
///*********************************************************************//**
// * @brief       Read the new energy sensor 3 data with index
// * @param[in]   None
// * @return      Energy value
// **********************************************************************/
///*uint32_t SMSEnergyOnly()
//{
//	return SMSEnergy;															//Read the energy value
//}*/
//
///*********************************************************************//**
// * @brief       Read the new energy status
// * @param[in]   None
// * @return      Energy value
// **********************************************************************/
///*uint32_t SMSNewEnergyFlagread()
//{
//	return NewSMSData;															//Read the energy value
//}*/
//
///*********************************************************************//**
// * @brief       Read the Average energy sensor 3 data with index
// * @param[in]   None
// * @return      Energy value
// **********************************************************************/
///*uint32_t SMSEnergyAvgOnly()
//{
//	return SMSEnergyAvg;														//Read the energy Average value
//}*/
//
///*********************************************************************//**
// * @brief       Average energy sensor 3 data with index
// * @param[in]   None
// * @return      Energy value
// **********************************************************************/
///*void SMSEnergyAvgCal()
//{
//	if(SMSEnergyReadCnt)
//	{
//		SMSEnergyAvg=SMSEnergyTot/SMSEnergyReadCnt;						//calculate the average
//		NewAvgSMSData=1;														//indicate that data is ready.
//	}
//
//	else
//	{
//		SMSEnergyAvg=0;														//indicate no energy recived
//	}
//	SMSEnergyTot=0;															//reset the total
//	SMSEnergyReadCnt=0;														//reset the count
//	AverageSMSEnergyIntex=SMSEnergyIntex;									//load the average index
//}*/
//
///*********************************************************************//**
// * @brief       Energy sensor command sending start
// * @param[in]   Buffer command want to send
// *              length of the buffer
// * @return      0 no error
// *              error number
// **********************************************************************/
//uint8_t SMSCmdSendInit(uint8_t *CmdData,uint8_t CmdLen)
//{
//	uint8_t Tempcnt;
//	if(CmdLen>(SMSTXBufSize-3))												//check that buffer is out of range
//	{
//		return 1;
//	}
//
//	if(SMSCmdStat==SMSCmdInit)												//check that SMS com is free
//	{
//		Tempcnt=0;																//reset the pointer
//		SMSTXBuf[Tempcnt++]=SMSTXStartChar;									//load the start char
//
//		while(CmdLen>0)															//load in the tx buffer
//		{
//			SMSTXBuf[Tempcnt++]=*CmdData;										//load the char in the buffer
//			CmdData++;															//point to next data
//			CmdLen--;															//count the char
//		}
//
//#ifdef SMSTXPreEndChar
//		SMSTXBuf[Tempcnt++]=SMSTXPreEndChar;								//load the start char
//#endif
//		SMSTXBuf[Tempcnt++]=SMSTXEndChar;									//load the start char
//		SMSCmdStat=SMSCmdSend;												//start the command send stat
//		SMSTXBufPointer=0;													//reset the transmission buffer pointer
//		SMSInterfaceStartTimeout();											//start the time out
//		//start the transmission
//                //Enable the TX Interrupt
//                SMSTXIntEnable();
//                //SMSTXByte(SMSTXBuf[SMSTXBufPointer]);
//                //point to next
//               // SMSTXBufPointer++;
//                
//	}
//
//	else
//	{
//		return 2;																//indicate that communication is busy
//	}
//
//	return 0;																	//indicate that process success
//}
//
//
///*********************************************************************//**
// * @brief       Read the communication process status
// * @param[in]   None
// * @return      0 idle
// *              1 busy
// *              2 finish communication
// *              255 state is not define
// **********************************************************************/
//uint8_t SMSCmdProcessStat()
//{
//	switch(SMSCmdStat)
//	{
//		case SMSCmdInit:														//initialization state
//			return 0;
//
//		case SMSCmdSend:														//command send state
//		case SMSCmdResponseWait:												//response wait state
//			return 1;
//
//		case SMSCmdResponseReady:												//response wait state
//		case SMSInterfaceError:												//error state
//			return 2;
//	}
//
//	return 255;
//}
//
///*********************************************************************//**
// * @brief       Reset communication
// * @param[in]   None
// * @return      None
// **********************************************************************/
//void SMSCmdProcessReset()
//{
//	SMSCmdStat	=	SMSCmdInit;											//set the process stat to initi
//	SMSTXBufPointer=0;														//reset the tx buffer pointer
//}
//
///*********************************************************************//**
// * @brief       Read the response
// * @param[in]   Buffer for back up
// * @return      0 =error
// *              buffer length
// **********************************************************************/
//uint8_t SMSCmdProcessRead(uint8_t *dataBuffer,uint8_t MaxBuflen)
//{
//	uint8_t TempPointer=0;
//	uint8_t Temp=0;
//
//	if(SMSCmdStat==SMSCmdResponseReady)										//check that mode is ready state
//	{
//#ifdef SMSRXPreEndChar
//		while(SMSUserRXBuf[TempPointer]!=SMSRXPreEndChar)					//read until the end of char
//#else
//		while(SMSUserRXBuf[TempPointer]!=SMSRXEndChar)
//#endif
//		{
//			if(MaxBuflen<=TempPointer)											//check that buffer size more than maximum
//			{
//				return 0;														//indicate that error
//			}
//
//			if((TempPointer==2)&&(SMSUserRXBuf[TempPointer]=='!'))			//wrong command
//			{
//				Temp=BufferLength((uint8_t*)SMSWrongCmdString, '\0');					//get the length of the char
//				Temp+=TempPointer;												//count the command char
//
//				if(MaxBuflen<Temp)												//check that buffer size more than maximum
//				{
//					return 0;													//indicate that error
//				}
//
//				Temp = CharCopy(dataBuffer, (uint8_t*)SMSWrongCmdString, (MaxBuflen-TempPointer));//Copy the data to the TX buffer
//
//				if(Temp==0)														//check that copy has problem
//				{
//					return 0;													//indicate that error
//				}
//
//				TempPointer+=Temp;												//calculate the length
//				break;
//			}
//
//			else
//			{
//				*dataBuffer=SMSUserRXBuf[TempPointer++];						//load in the buffer
//				dataBuffer++;
//			}
//		}
//	}
//
//	else if(SMSCmdStat==SMSInterfaceError)									//check that mode is error state
//	{
//		Temp=BufferLength((uint8_t*)SMSComErrorString, '\0');							//get the length of the char
//		Temp+=SMSCmdSize;														//count the command char
//
//		if(MaxBuflen<Temp)														//check that buffer size more than maximum
//		{
//			return 0;															//indicate that error
//		}
//
//		*dataBuffer=SMSTXBuf[1];												//copy the command
//		dataBuffer++;															//point to next
//		*dataBuffer=SMSTXBuf[2];												//copy the command
//		dataBuffer++;															//point to next
//
//		TempPointer = CharCopy(dataBuffer, (uint8_t*)SMSComErrorString, (MaxBuflen-SMSCmdSize));//Copy the data to the TX buffer
//
//		if(TempPointer==0)														//check that copy has problem
//		{
//			return 0;															//indicate that error
//		}
//
//		TempPointer+=SMSCmdSize;												//count the command char
//	}
//
//	else
//	{
//		return 0;
//	}
//
//	return TempPointer;															//return the length of the buffer
//}
//
///********************************************************************
// * @brief       Count the Energy Sensor interface timeout period.
// * @param[in]   NONE
// * @return      NONE
// *********************************************************************/
////void SMSInterfaceTimeout()
////{
////	if(SMSInterfaceTimeoutCnt)												//check that counter is 0 to avoid to got to negative
////	{
////		SMSInterfaceTimeoutCnt--;												//decrese the counter.
////	}
////
////	if(SMSInterfaceTimeoutCnt==0)												//check that counter is 0
////	{
////		if((SMSCmdStat==SMSCmdSend)||(SMSCmdStat==SMSCmdResponseWait))	//check operation status as cmd send or response state
////		{
////			SMSCmdStat=SMSInterfaceError;									//put in the error mode
////		}
////	}
////}
//void SMSInterfaceTimeout()
//{
//    //check operation status as command send or response state
//    if((SMSCmdStat==SMSCmdSend)||(SMSCmdStat==SMSCmdResponseWait))
//    {
//        //check that counter is 0 to avoid to got to negative
//        if(SMSInterfaceTimeoutCnt)
//        {
//            //decrease the counter.
//            SMSInterfaceTimeoutCnt--;
//        }
//        
//        //check that counter is 0
//        else
//        {		
//            //put in the error mode
//        	SMSCmdStat=SMSInterfaceError;
//        }
//    }
//}
//
///********************************************************************
// * @brief       start the SMS interface timeout.
// * @param[in]   NONE
// * @return      NONE
// *********************************************************************/
//void SMSInterfaceStartTimeout()
//{
//	if((SMSCmdStat==SMSCmdSend)||(SMSCmdStat==SMSCmdResponseWait))		//check operation status as cmd send or response state
//	{
//		SMSInterfaceTimeoutCnt=SMSInterfaceTimeoutPeriod;					//update the PYRO 3 time out period
//	}
//}
//
///********************************************************************
// * @brief       Set the SMS interface timeout period in ms.
// * @param[in]   Period in ms.
// * @return      NONE
//*********************************************************************/
//void SMSInterfacetTimeoutPeriodChange(uint16_t PeriodMS)
//{
//	SMSInterfaceTimeoutPeriod	=	PeriodMS;									//set the SMS time out period in ms.
//}
//
///********************************************************************
// * @brief       Read the SMS interface timeout period in ms.
// * @param[in]   NONE.
// * @return      Period in ms
//*********************************************************************/
//uint16_t SMSInterfacetTimeoutPeriodRead()
//{
//	return SMSInterfaceTimeoutPeriod;											//return the SMS time out period in ms.
//}
