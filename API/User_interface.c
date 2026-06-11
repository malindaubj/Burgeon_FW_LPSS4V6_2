#include "User_interface.h"

uint16_t UserRXBufPointer=0;													//user received buffer pointer
uint16_t UserTXBufPointer=0;													//user transmitter buffer pointer
uint32_t UserIntfWDTPeriod=UserInterfaceWDTOutDefault;
uint32_t UserIntfWDTPeriodCnt=0;
uint8_t  UserIntfWDTPeriodUpdate=0;
uint8_t  UserDataReady=0;
uint8_t  UserDataFinish=0;
uint8_t  UserComState=ComExeStat;
uint32_t MonPeriodCnt=0;
uint32_t MonPeriod=25;
uint32_t MonReadCount=0;
uint32_t MonDataMask=0;

_usercmdpacket UserRXPacket;
_usercmdpacket UserTXPacket;

/*********************************************************************//**
 * @brief       User communication RX interrupt handler sub-routine
 * @param[in]   None
 * @return      None
 **********************************************************************/
//void UserRX_InterruptHandler(void)
void __ISR(_UART4_RX_VECTOR,IPL3AUTO) UART4RX_InterruptHandler(void)
{
    uint8_t TempRX;	
    //check that data available in the buffer
    if(UserRXLineStatus())	
    {
        //load the data in the temp buffer
        TempRX=UserRXByte();
        //lower to upper
        TempRX=LowerToUppercase(TempRX);
        //check that there is no Packet transmission in process
        if(UserDataFinish==0)
        {
            //ECO the char
            UserTXByte(TempRX);
        }

        //check that user buffer is processed
        if(UserDataReady==0)	
        {
            //check that start char is received
            if(TempRX==UserRXStartChar)
            {
                //reset the receiver buffer
                UserRXBufPointer=0;	
            }

            //load the data in the user processing buffer
            UserRXPacket.PacketData[UserRXBufPointer]=TempRX;	

            //check that end char is received
            if(TempRX==UserRXEndChar)
            {
                //check that packet size is more that minium size && start char is correctly received
                if((UserRXBufPointer>=(UserMinPacketSize-1))&&(UserRXPacket.StartChar==UserRXStartChar))
                {
#ifdef UserRXPreEndChar
                    //check that previous char is received correctly
                    if(UserRXPacket.PacketData[UserRXBufPointer-1]==UserRXPreEndChar)
                    {
#endif
                        //indicate that data is ready
                        UserDataReady=1;
                        //load the length of the packet
                        UserRXPacket.PacketLen=UserRXBufPointer+1;		
#ifdef UserRXPreEndChar
                    }
#endif
                }

                //reset the receiver buffer
                UserRXBufPointer=0;
            }

            else
            {
                //Point to next buffer point
                UserRXBufPointer++;

                //check that buffer pointer is overflow
                if(UserRXBufPointer>=UserBufSize)
                {
                    //reset the receiver buffer
                    UserRXBufPointer=0;
                }

            }

        }

    }
    
    //Clear the RX interrupt flag
    UserRXIntFlagClr();    
}

/*********************************************************************//**
 * @brief       User communication TX interrupt handler sub-routine
 * @param[in]   None
 * @return      None
 **********************************************************************/
void __ISR(_UART4_TX_VECTOR,IPL3AUTO) UART4TX_InterruptHandler (void)
{
    uint8_t TempFIFOCnt;
	   
    //check that there is Packet want to transmission
    if(UserDataFinish)
    {
        //reset the FIFo counter
        TempFIFOCnt=0;
        //check until the depth of the FIFO
        while(TempFIFOCnt<UserDataFIFODep)	
        {
            //count the FIFO buffer depth
            TempFIFOCnt++;
            //check that TX buffer is empty
            if(UserTXLineStatus())
            {
                //if end char is reached or
                if(UserTXPacket.PacketData[UserTXBufPointer]==UserTXEndChar)
                {
                    //send the byte data
                    UserTXByte(UserTXPacket.PacketData[UserTXBufPointer]);
                    //indicate that Packet does not want to transmission
                    UserDataFinish=0;
                    //terminate the data loading in the FIFO loop
                    //Disable the TX Interrupt
                    UserTXIntDisable();
                    break;
                }
                
                //buffer completely send because rest of the data load from the command
                else if(UserTXBufPointer>=UserBufSize)						
                {
                    //indicate that Packet does not want to transmission
                    UserDataFinish=0;
                    //terminate the data loading in the FIFO loop
                    //Disable the TX Interrupt
                    UserTXIntDisable();
                    break;
                }
                
                else
                {
                    //send the byte data
                    UserTXByte(UserTXPacket.PacketData[UserTXBufPointer]);
                    //point to next char
                    UserTXBufPointer++;
                }
                
            }
        
        }
        
    }
    
    //Clear the TX interrupt flag
    UserTXIntFlagClr();
}

/*********************************************************************//**
 * @brief       User communication Fault interrupt handler sub-routine
 * @param[in]   None
 * @return      None
 **********************************************************************/
void __ISR(_UART4_FAULT_VECTOR,IPL3AUTO) UART4FAULT_InterruptHandler (void)
{
	//Clear the fault interrupt flag
    UserFaultIntFlagClr();
    //reset the RX error
    UserErrorREset();
}

/*********************************************************************//**
 * @brief       User communication initialize. Baud Rate is115200, Data bit is 8,
 *              No Parity Bit, Stop bit is 1.
 * @param[in]   None
 * @return      None
 **********************************************************************/
void UserInterfaceInit(void)
{
    //Disable the User interface
    UserInterfaceDisable();    
    //Data rate for the user interface
    UserBaudRate(_User_UART_BaudRate);
    //Configure the data width,parity and the number of stop bit
    UserConfig(_User_UART_CharWidth|_User_UART_Parity|_User_UART_Stopbit);
    //Configure that when the interrupt want to fire
    UserTRIGGERSET(UserRXDataFIFOLvl | UserTXDataFIFOLvl);
    //Set the User interface interface priority level 
    UserINTIPL(_User_Int_IPL);
    //Enable the RX Interrupt
    UserRXIntEnable();
    //Enable the TX Interrupt
//    UserTXIntEnable();
    //Enable the Fault Interrupt
    UserFaultIntEnable();
    //Enable the User interface
    UserInterfaceEnable();

//    //Enable the User interface Line Enable
//    USERRS232RXENABLE;															//enable the User data RX
//    USERRS232TXENABLE;															//enable the User data TX
//
//    if(!EEPROMRAMRead(USERINTFWDTADDR))											//Check that eeprom data for user interface WDT out
//    {
//	EEPROMRAMWrite(USERINTFWDTADDR,UserInterfaceWDTOutDefault);				//Assign the default value to EEPROM RAM array
//    }
//
//	UserIntfWDTPeriod	=	EEPROMRAMRead(USERINTFWDTADDR);						//load in the veriable
}

/*********************************************************************//**
 * @brief       Service the WDT of the user interface.
 * @param[in]   NONE
 * @return      NONE
 **********************************************************************/

void WatchDogTimerService()
{
    //check that user interface WDT is enabled
	if(UserIntfWDTPeriod)        
	{
        //check that WDT want to update
		if(UserIntfWDTPeriodUpdate)            
		{
            //update the counter with the WDT period
			UserIntfWDTPeriodCnt=UserIntfWDTPeriod;            
//			ErrorDetectClear(ER_UserIntfWDTOut);								//clear the user interface WDT out error
            //clear the Update flag
			UserIntfWDTPeriodUpdate=0;            
		}

        //Check user interface watch dog timer reach to 0
		else if(UserIntfWDTPeriodCnt)            
		{
            //Decreased the User Interface watch timer out count
			UserIntfWDTPeriodCnt--;            
		}

		else
		{
//			ErrorDetectSetup(ER_UserIntfWDTOut);								//setup the user interface WDT out error
		}
	}
}

/*********************************************************************//**
 * @brief       Service the Monitoring parameter service.
 * @param[in]   NONE
 * @return      NONE
 **********************************************************************/

void MonParameterTimerService()
{
    //check that Monitor period count reach 0
	if(MonPeriodCnt)        
	{
        //count the monitoring period
		MonPeriodCnt--;        
	}
}

/********************************************************************
 * @brief       Set the Monitoring parameter service period in MS.
 * @param[in]   Period in MS.
 * @return      NONE
*********************************************************************/
void MonParmTimerServicePeriodChange(uint32_t PeriodMS)
{
    //set the Head Service period in MS
	MonPeriod	=	PeriodMS;    
}

/********************************************************************
 * @brief       Read the Monitoring parameter service period in MS.
 * @param[in]   NONE.
 * @return      Period in MS
*********************************************************************/
uint32_t MonParmTimerServicePeriodRead()
{
    //return the Head Service period in MS.
	return MonPeriod;    
}

///*********************************************************************//**
// * @brief       Convert the lower case letter to upper case letter.
// * @param[in]   Lower case Char
// * @return      Uppercase char
// **********************************************************************/
//
//uint8_t LowerToUppercase(uint8_t CharData)
//{
//    //check that char is lower case letter
//	if((CharData>='a')&&(CharData<='z'))        
//	{
//        //convert to  uppercase
//		CharData-=32;        
//	}
//    //return the converted value
//	return CharData;    
//}


void UserCmdProcessing()
{
	uint8_t Temp=0;
	uint8_t TempCmdExecuitState=0;
	uint8_t TempData3;
	uint8_t TempTXParameterPointer;
	uint32_t TempData2;
	uint32_t TempData5;
	uint64_t TempData6;
	uint16_t TempData;
	int32_t TempData4;

	switch(UserComState)
	{
		case ComInitstate:
		case ComExeStat:
            //check that command want process
			if((UserDataReady)&&(UserDataFinish==0))                
			{
                //Set the Update flag
				UserIntfWDTPeriodUpdate=1;
                //load the start char in the TX packet
				UserTXPacket.StartChar=UserTXStartChar;
                //load the command with upper case letter
				UserTXPacket.CMD[0]=UserRXPacket.CMD[0];
                //load the command with upper case letter
				UserTXPacket.CMD[1]=UserRXPacket.CMD[1];
                //validate the command
				Temp=UserCmdValidation();
                
                //check command hasn't error
				if(Temp==0)                    
				{
                    //get the User command execution status
					TempCmdExecuitState=UserCmdExec();                    
                    //set the next to state
					UserComState=TempCmdExecuitState;                    
                    //response required
					if(TempCmdExecuitState & ResponseMask)						
					{
						UserRXPacket.StartChar=0;
                        //indicate that data processing is over
						UserDataReady=0;                        
						break;
					}

					if(TempCmdExecuitState)
					{
                        //load the separator in the parameter
						UserTXPacket.Parameter[0]=USERSEPARATORCHAR;                        
					}

					else
					{
                        //load wrong command indication
						UserTXPacket.Parameter[0]=UserWrongCMDChar;
                        //indicate that one char
						UserTXPacket.PacketLen=1;                        
					}

				}

				else
				{
                    //load wrong command indication
					UserTXPacket.Parameter[0]=UserWrongCMDChar;
					//indicate that one char
					UserTXPacket.PacketLen=1;                    
				}

#ifdef UserTXPreEndChar
                //load the PreEnd char
				UserTXPacket.Parameter[UserTXPacket.PacketLen++]=UserTXPreEndChar;                
#endif
                //load the PreEnd char
				UserTXPacket.Parameter[UserTXPacket.PacketLen++]=UserTXEndChar;
                //put the complete packet length
				UserTXPacket.PacketLen+=(UserMinPacketSize-2);
                //indicate that data processing is over                
				UserDataReady=0;
                //set the flag to start the transmission
				UserDataFinish=1;
                //reset the transmission buffer pointer
				UserTXBufPointer=0;
                //Enable the TX Interrupt
                UserTXIntEnable();
			}

			break;

		case WaitReBoot:
            //wait until the transmission is over
			if(UserDataFinish==0)                
			{
				//check that transmission is over
                if(UserTXOperStat()) 
				{
                    //reboot the controller
//					SysReboot();
				}
			}

			break;
            
            
		case SMSComWait:
			UserIntfWDTPeriodUpdate=1;											//Set the Update flage
			TempData3=SMSCmdProcessStat();									//get the SMS process state

			if((TempData3==0)||(TempData3==255))
			{
				UserComState=ComExeStat;										//goto init
				break;
			}

			else if(TempData3==1)												//waitfor the response
			{
				if(UserRXPacket.StartChar==UserRXStartChar)						//check that ens char is recived
				{
					UserComState=ComExeStat;									//goto init
					SMSCmdProcessReset();										//reset the communication
				}
				break;
			}

            else if(TempData3==2)
			{
				UserTXPacket.PacketLen=1;										//load the length of the buffer
				TempTXParameterPointer=SMSCmdProcessRead(&UserTXPacket.Parameter[0],UserParameterSize);//get the PYRO data
                //TempTXParameterPointer=SMSCmdProcessRead(&UserTXPacket.Parameter[1],UserParameterSize-2);//get the PYRO data
				if(TempTXParameterPointer==0)
				{
					UserTXPacket.PacketLen += CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
				}

				else
				{
					UserTXPacket.PacketLen=TempTXParameterPointer;//Point to next char
				}


                
                for(TempTXParameterPointer = 0 ; TempTXParameterPointer<UserTXPacket.PacketLen ; TempTXParameterPointer++)
                {
                    UserTXPacket.Parameter[TempTXParameterPointer] = UserTXPacket.Parameter[TempTXParameterPointer+UserCmdCount];
                    
                    if(UserTXPacket.Parameter[TempTXParameterPointer]==SMSSEPARATORCHAR)//check that pyro septator is there
					{
						UserTXPacket.Parameter[TempTXParameterPointer]=USERSEPARATORCHAR;//convert to user intefae septator
					}
                }
                UserTXPacket.PacketLen -= UserCmdCount;

				SMSCmdProcessReset();											//reset the communication
				UserTXPacket.Parameter[0]=USERSEPARATORCHAR;					//load the seprater
#ifdef UserTXPreEndChar
				UserTXPacket.Parameter[UserTXPacket.PacketLen++]=UserTXPreEndChar;//load the PreEnd char
#endif
				UserTXPacket.Parameter[UserTXPacket.PacketLen++]=UserTXEndChar;	//load the PreEnd char

				UserTXPacket.PacketLen+=(UserCmdCount+UserStartCharCount);		//put the complet packet length
				UserComState=ComExeStat;										//goto init
				UserDataFinish=1;												//set the flag to start the trnsmission
				UserTXBufPointer=0;												//reset the transmission buffer pointer
				//Enable the TX Interrupt
                UserTXIntEnable();
                //UART_SendByte(_User_UART, UserTXPacket.PacketData[UserTXBufPointer++]);//start the transmission

			}
            
			break;            
            
            
        /*case CGComWait:
			UserIntfWDTPeriodUpdate=1;											//Set the Update flage
			TempData3=CGCmdProcessStat();									//get the Pyro3 process state

			if((TempData3==0)||(TempData3==255))
			{
				UserComState=ComExeStat;										//goto init
				break;
			}

			else if(TempData3==1)												//waitfor the response
			{
				if(UserRXPacket.StartChar==UserRXStartChar)						//check that ens char is recived
				{
					UserComState=ComExeStat;									//goto init
					CGCmdProcessReset();										//reset the communication
				}
				break;
			}

			else if(TempData3==2)
			{
				UserTXPacket.PacketLen=1;										//load the length of the buffer
				//Temp = DecimalDigitCount(PYRO3Address);							//count the digit
                Temp = DecimalDigitCount(1);
				TempTXParameterPointer=CGCmdProcessRead(&UserTXPacket.Parameter[Temp-1],UserParameterSize-Temp-2);//get the PYRO data

				if(TempTXParameterPointer==0)
				{
					UserTXPacket.PacketLen += CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
				}

				else
				{
					TempData3=DecimaltoChar(1,&UserTXPacket.Parameter[1],Temp,0);//convert the decimal to char

					if(TempData3==0)											//check that there is a error in the value
					{
						UserTXPacket.PacketLen+=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
					}

					else
					{
						UserTXPacket.PacketLen += TempData3;					//get the address length
						UserTXPacket.PacketLen+=(TempTXParameterPointer-UserCmdCount);//Point to next char
					}
				}

				for(TempTXParameterPointer=0;TempTXParameterPointer<UserTXPacket.PacketLen;TempTXParameterPointer++)
				{
					if(UserTXPacket.Parameter[TempTXParameterPointer]==CGSEPARATORCHAR)//check that pyro septator is there
					{
						UserTXPacket.Parameter[TempTXParameterPointer]=USERSEPARATORCHAR;//convert to user intefae septator
					}
				}

				CGCmdProcessReset();											//reset the communication
				UserTXPacket.Parameter[0]=USERSEPARATORCHAR;					//load the seprater
#ifdef UserTXPreEndChar
				UserTXPacket.Parameter[UserTXPacket.PacketLen++]=UserTXPreEndChar;//load the PreEnd char
#endif
				UserTXPacket.Parameter[UserTXPacket.PacketLen++]=UserTXEndChar;	//load the PreEnd char

				UserTXPacket.PacketLen+=(UserCmdCount+UserStartCharCount);		//put the complet packet length
				UserComState=ComExeStat;										//goto init
				UserDataFinish=1;												//set the flag to start the trnsmission
				UserTXBufPointer=0;												//reset the transmission buffer pointer
				//Enable the TX Interrupt
                                UserTXIntEnable();
//                                UART_SendByte(_User_UART, UserTXPacket.PacketData[UserTXBufPointer++]);//start the transmission

			}
			break;   
          */  
            
            

//		case FlashReadTX:
//			UserIntfWDTPeriodUpdate=1;											//Set the Update flage
//			if(UserDataFinish==0)												//wait until the transmission is over
//			{
//				if(UART_GetLineStatus(_User_UART) & UART_LSR_THRE)				//check that TX buffer is empty
//				{
//					if(ContinuesReadStatRead()==0)									//check that continue read is over
//					{
//						UserComState=ComExeStat;								//goto init
//						break;
//					}
//
//					if(UserRXPacket.StartChar==UserRXStartChar)						//check that ens char is recived
//					{
//						UserComState=ComExeStat;									//goto init
//						break;
//					}
//
//					UserTXPacket.StartChar=UserHexStartChar;					//load the start char in the TX packet
//					UserTXPacket.PacketLen=1;									//load the length of the buffer
//					Temp=FlashRead(&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserBufSize-3),&TempData3);//convert the decimal to char
//
//					if(Temp==0)
//					{
//						UserComState=ComExeStat;								//goto end
//						break;
//					}
//
//					if(TempData3)
//					{
//						UserTXPacket.PacketLen+=Temp;
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++]=UserHexPreEndChar;//load the PreEnd char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++]=UserHexEndChar;//load the PreEnd char
//						UserDataFinish=1;											//set the flag to start the trnsmission
//						UserTXBufPointer=0;											//reset the transmission buffer pointer
//						UART_SendByte(_User_UART, UserTXPacket.PacketData[UserTXBufPointer++]);//start the transmission
//					}
//				}
//			}
//
//			break;
//
//		case MonDataTX:
//			UserIntfWDTPeriodUpdate=1;											//Set the Update flage
//			if((UserDataFinish==0)&&(MonPeriodCnt==0))							//wait until the transmission is over
//			{
//				if(UART_GetLineStatus(_User_UART) & UART_LSR_THRE)				//check that TX buffer is empty
//				{
//					MonPeriodCnt=MonPeriod;										//load the period of the monitoring
//
//					if(MonReadCount!=0xFFFFFFFF)
//					{
//						if(MonReadCount==0)											//check that monitering is over
//						{
//							UserComState=ComExeStat;								//goto init
//							break;
//						}
//
//						MonReadCount--;												//count the reading count
//					}
//
//					if(UserRXPacket.StartChar==UserRXStartChar)					//check that command start recived
//					{
//						UserComState=ComExeStat;								//goto init
//						break;
//					}
//
//					UserTXPacket.StartChar=UserTXStartChar;						//load the start char in the TX packet
//					UserTXPacket.PacketLen=1;									//load the length of the buffer
//
//					if(MonDataMask&SystemModeMask)								//read the system mode
//					{
//						TempData3=ReadSystemMode();								//Read the system mode
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&ErrorStatusMask)								//read the error state
//					{
//						TempTXParameterPointer =ErrorStateRegDisplay(&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Load the error status
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&ErrorwarningMask)							//resd the error service
//					{
//						TempTXParameterPointer =ErrorServiceRegDisplay(&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Load the error status
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&ShutterSenseMask)							//read the shutter sensor
//					{
//						TempData3=ShutterSenStatus();							//Read the shutter sen status
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&QtrigEnMask)									//Q trigger enable state
//					{
//						TempData3=ReadQTrigEnState();							//Read the Q trigger status
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&PYRO3ReadingMask)							//Pyro 3 reading
//					{
//						TempData3=PYRO3EnergyReading(&TempData2,&TempData5);	//Read energy data with index
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&PYRO4ReadingMask)							//Pyro 4 reading
//					{
//						TempData3=PYRO4EnergyReading(&TempData2,&TempData5);	//Read energy data with index
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&QTriggerCountMask)							//qTIGGER count
//					{
//						TempData6=ReadQtrigCount();								//Read the Q count
//						TempTXParameterPointer = DecimaltoChar(TempData6,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&Head1TemperatureMask)						//Head 1 temperature
//					{
//						TempData=TemperatureCenti(TEMP_HEAD1);					//Read the head1 temperature
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&Head2TemperatureMask)						//head 2 temperature
//					{
//						TempData=TemperatureCenti(TEMP_HEAD2);					//Read the head2 temperature
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&SHG1temperatureMask)							//shg1 temperature
//					{
//						TempData4=SHG1TemperatureRead();						//Read the SHG1 temperature
//
//						if(TempData4<0)
//						{
//							UserTXPacket.PacketData[UserTXPacket.PacketLen++] = '-';//Load the negative
//							TempData4*=-1;										//convert to positive
//						}
//
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData4,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&SHG1CurrentPowerRateMask)					//shg1 current Power Rate
//					{
//						TempData4=SHG1CurrentPowerRateRead();					//Read the SHG1 current Power Rate
//
//						if(TempData4<0)
//						{
//							UserTXPacket.PacketData[UserTXPacket.PacketLen++] = '-';//Load the negative
//							TempData4*=-1;										//convert to positive
//						}
//
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData4,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&THG1temperatureMask)							//thg1 temperature
//					{
//						TempData=TemperatureCenti(TEMP_THG1);					//Read the THG1 temperature
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&SHG2temperatureMask)							//shg2 temperature
//					{
//						TempData=TemperatureCenti(TEMP_SHG2);					//Read the SHG2 temperature
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&THG2temperatureMask)							//read the Thg2 temperature
//					{
//						TempData=TemperatureCenti(TEMP_THG2);					//Read the THG2 temperature
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&CavityTemperatureMask)						//cavity temperature
//					{
//						TempData4=CavityTempRead();								//Read the cavity temperature
//						if(TempData4<0)											//check that it is negetive temperature
//						{
//							UserTXPacket.PacketData[UserTXPacket.PacketLen++]='-';//assign -
//							TempData4*=-1;										//make to positive
//						}
//
//						else
//						{
//							UserTXPacket.PacketData[UserTXPacket.PacketLen++]='+';//assign +
//						}
//
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData4,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&Head1ratetemperatureMask)					//Head 1 temperature rate
//					{
//						TempData2=Head1RateTempRead();								//Read the head1 rate temperature
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;			//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&Head2ratetemperatureMask)					//Head 2 temperature rate
//					{
//						TempData2=Head2RateTempRead();							//Read the head2 rate temperature
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&CavityHumidityMask)							//cavity humidity
//					{
//						TempData2=CavityHumiRead();								//Read the cavity humidty
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&SystemTickMask)								//system tick count in ms
//					{
//						TempData2=SystemTickCnt();								//Read the system tick time in 1ms
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//					}
//
//					if(MonDataMask&PYRO3RowReadMask)							//system tick count in ms
//					{
//						Temp=PYRO3EnergyRowReading(&TempData2,&TempData5);		//read the pyro3 energy
//
//			/*read only the Pyro 3 reading then transmit if new data is avaliable.*/
//
//						if((Temp)||(MonDataMask!=PYRO3RowReadMask))				//check that can transmit the data
//						{
//							if(MonDataMask!=PYRO3RowReadMask)					//check that other parametes also want transmit
//							{
//								TempTXParameterPointer = DecimaltoChar((uint64_t)Temp,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//								UserTXPacket.PacketLen += TempTXParameterPointer;//Point to next char
//								UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//							}
//
//
//							TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//							UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//							UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//							TempTXParameterPointer = DecimaltoChar((uint64_t)TempData5,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//							UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//							UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						}
//
//						else
//						{
//							break;												//avoid transmission
//						}
//
//					}
//
//					if(MonDataMask&PYRO4RowReadMask)							//system tick count in ms
//					{
//						Temp=PYRO4EnergyRowReading(&TempData2,&TempData5);		//read the pyro3 energy
//
//			/*read only the Pyro 4 reading then transmit if new data is avaliable.*/
//
//						if((Temp)||(MonDataMask!=PYRO4RowReadMask))				//check that can transmit the data
//						{
//							if(MonDataMask!=PYRO4RowReadMask)					//check that other parametes also want transmit
//							{
//								TempTXParameterPointer = DecimaltoChar((uint64_t)Temp,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//								UserTXPacket.PacketLen += TempTXParameterPointer;//Point to next char
//								UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//							}
//
//							TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//							UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//							UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//							TempTXParameterPointer = DecimaltoChar((uint64_t)TempData5,&UserTXPacket.PacketData[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//							UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//							UserTXPacket.PacketData[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						}
//
//						else
//						{
//							break;												//avoid transmission
//						}
//
//					}
//
//					UserTXPacket.PacketLen--;									//remove the last seprator
//					UserTXPacket.PacketData[UserTXPacket.PacketLen++]=UserHexPreEndChar;//load the PreEnd char
//					UserTXPacket.PacketData[UserTXPacket.PacketLen++]=UserHexEndChar;//load the PreEnd char
//					UserDataFinish=1;											//set the flag to start the trnsmission
//					UserTXBufPointer=0;											//reset the transmission buffer pointer
//					UART_SendByte(_User_UART, UserTXPacket.PacketData[UserTXBufPointer++]);//start the transmission
//				}
//
//			}
//
//			break;
//
//		case PYRO3ComWait:
//			UserIntfWDTPeriodUpdate=1;											//Set the Update flage
//			TempData3=PYRO3CmdProcessStat();									//get the Pyro3 process state
//
//			if((TempData3==0)||(TempData3==255))
//			{
//				UserComState=ComExeStat;										//goto init
//				break;
//			}
//
//			else if(TempData3==1)												//waitfor the response
//			{
//				if(UserRXPacket.StartChar==UserRXStartChar)						//check that ens char is recived
//				{
//					UserComState=ComExeStat;									//goto init
//					PYRO3CmdProcessReset();										//reset the communication
//				}
//				break;
//			}
//
//			else if(TempData3==2)
//			{
//				UserTXPacket.PacketLen=1;										//load the length of the buffer
//				Temp = DecimalDigitCount(PYRO3Address);							//count the digit
//				TempTXParameterPointer=PYRO3CmdProcessRead(&UserTXPacket.Parameter[Temp-1],UserParameterSize-Temp-2);//get the PYRO data
//
//				if(TempTXParameterPointer==0)
//				{
//					UserTXPacket.PacketLen += CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				}
//
//				else
//				{
//					TempData3=DecimaltoChar(PYRO3Address,&UserTXPacket.Parameter[1],Temp,0);//convert the decimal to char
//
//					if(TempData3==0)											//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen+=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//					}
//
//					else
//					{
//						UserTXPacket.PacketLen += TempData3;					//get the address length
//						UserTXPacket.PacketLen+=(TempTXParameterPointer-UserCmdCount);//Point to next char
//					}
//				}
//
//				for(TempTXParameterPointer=0;TempTXParameterPointer<UserTXPacket.PacketLen;TempTXParameterPointer++)
//				{
//					if(UserTXPacket.Parameter[TempTXParameterPointer]==PYRO3SEPARATORCHAR)//check that pyro septator is there
//					{
//						UserTXPacket.Parameter[TempTXParameterPointer]=USERSEPARATORCHAR;//convert to user intefae septator
//					}
//				}
//
//				PYRO3CmdProcessReset();											//reset the communication
//				UserTXPacket.Parameter[0]=USERSEPARATORCHAR;					//load the seprater
//#ifdef UserTXPreEndChar
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++]=UserTXPreEndChar;//load the PreEnd char
//#endif
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++]=UserTXEndChar;	//load the PreEnd char
//
//				UserTXPacket.PacketLen+=(UserCmdCount+UserStartCharCount);		//put the complet packet length
//				UserComState=ComExeStat;										//goto init
//				UserDataFinish=1;												//set the flag to start the trnsmission
//				UserTXBufPointer=0;												//reset the transmission buffer pointer
//				UART_SendByte(_User_UART, UserTXPacket.PacketData[UserTXBufPointer++]);//start the transmission
//
//			}
//			break;
//
//		case PYRO4ComWait:
//			UserIntfWDTPeriodUpdate=1;											//Set the Update flage
//			TempData3=PYRO4CmdProcessStat();									//get the Pyro4 process state
//
//			if((TempData3==0)||(TempData3==255))
//			{
//				UserComState=ComExeStat;										//goto init
//				break;
//			}
//
//			else if(TempData3==1)												//waitfor the response
//			{
//				if(UserRXPacket.StartChar==UserRXStartChar)						//check that ens char is recived
//				{
//					UserComState=ComExeStat;									//goto init
//					PYRO4CmdProcessReset();										//reset the communication
//				}
//				break;
//			}
//
//			else if(TempData3==2)
//			{
//				UserTXPacket.PacketLen=1;										//load the length of the buffer
//				Temp = DecimalDigitCount(PYRO4Address);							//count the digit
//				TempTXParameterPointer=PYRO4CmdProcessRead(&UserTXPacket.Parameter[Temp-1],UserParameterSize-Temp-2);//get the PYRO data
//
//				if(TempTXParameterPointer==0)
//				{
//					UserTXPacket.PacketLen += CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				}
//
//				else
//				{
//					TempData3=DecimaltoChar(PYRO4Address,&UserTXPacket.Parameter[1],Temp,0);//convert the decimal to char
//
//					if(TempData3==0)											//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen+=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//					}
//
//					else
//					{
//						UserTXPacket.PacketLen += TempData3;					//get the address length
//						UserTXPacket.PacketLen+=(TempTXParameterPointer-UserCmdCount);//Point to next char
//					}
//				}
//
//				for(TempTXParameterPointer=0;TempTXParameterPointer<UserTXPacket.PacketLen;TempTXParameterPointer++)
//				{
//					if(UserTXPacket.Parameter[TempTXParameterPointer]==PYRO4SEPARATORCHAR)//check that pyro septator is there
//					{
//						UserTXPacket.Parameter[TempTXParameterPointer]=USERSEPARATORCHAR;//convert to user intefae septator
//					}
//				}
//
//				PYRO4CmdProcessReset();											//reset the communication
//				UserTXPacket.Parameter[0]=USERSEPARATORCHAR;					//load the seprater
//#ifdef UserTXPreEndChar
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++]=UserTXPreEndChar;//load the PreEnd char
//#endif
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++]=UserTXEndChar;	//load the PreEnd char
//
//				UserTXPacket.PacketLen+=(UserCmdCount+UserStartCharCount);		//put the complet packet length
//				UserComState=ComExeStat;										//goto init
//				UserDataFinish=1;												//set the flag to start the trnsmission
//				UserTXBufPointer=0;												//reset the transmission buffer pointer
//				UART_SendByte(_User_UART, UserTXPacket.PacketData[UserTXBufPointer++]);//start the transmission
//
//			}
//			break;

		default:
			UserDataReady=0;													//indicate that data processing is over
			UserComState=ComExeStat;											//goto init

	}

}

/*********************************************************************//**
 * @brief       Validate the user command packet is correct and count the parameter in the packet.
 * @param[in]   None
 * @return      Packet Error
 *              0=No error
 *              1=packet overflow
 *              2=wrong packet structure
 **********************************************************************/
uint8_t UserCmdValidation()
{
	uint16_t TempUserBufPointer=0;												//user received buffer pointer
	uint8_t TempParaCount=0;													//parameter count

	if(UserRXPacket.Parameter[TempUserBufPointer]==USERSEPARATORCHAR)			//check that packet contain the parameter by check that start character of the parameter is seprater
	{
		TempUserBufPointer++;													//point to next charachter

#ifdef UserRXPreEndChar

		while(UserRXPacket.Parameter[TempUserBufPointer]!=UserRXPreEndChar)		//check until the end of packet
#else
		while(UserRXPacket.Parameter[TempUserBufPointer]!=UserRXEndChar)
#endif
		{
			if(UserRXPacket.Parameter[TempUserBufPointer]== USERSEPARATORCHAR)	//check that parameter seprator is there
			{
				TempParaCount++;
			}
			TempUserBufPointer++;												//point to next character

			if(TempUserBufPointer>=UserParameterSize)							//check that packet array is overflow
			{
				return 1;														//indicate that Packet has overflow issue
			}
		}

		UserRXPacket.ParaCount=TempParaCount+1;									//load the parameter count with last parameter
	}

#ifdef UserRXPreEndChar
	else if(UserRXPacket.Parameter[TempUserBufPointer]==UserRXPreEndChar)		//check that packet is ended without parameter

#else
	else if(UserRXPacket.Parameter[TempUserBufPointer]==UserRXEndChar)			//check that packet is ended without parameter
#endif
	{
		UserRXPacket.ParaCount=0;												//indicate that there is no parameter
	}

	else
	{
		return 2;																//indicate that packet is wrong
	}

	return 0;																	//there is no error in the packet
}

/*********************************************************************//**
 * @brief       Execut the User command.
 * @param[in]   None
 * @return      Lengh of the Transmission char loaded in the parameter.
 *              0=Error
 *              1=command is sucess
.*				2=command is success and reboot required
 **********************************************************************/
uint8_t UserCmdExec()
{
    uint16_t CmdNumber=CMDCONCATENATE(UserRXPacket.CMD[0],UserRXPacket.CMD[1]);	//calculate the command number
    uint8_t TempTXParameterPointer;
    uint8_t TempDatapointer;
    uint16_t TempData;
    uint32_t TempData2;
    uint32_t TempData5;
    uint64_t TempData6;
    int32_t TempData4;
    uint8_t TempData3;
    _bytearraydata TempModelnum;
    
    switch(CmdNumber)
    {
        //Firmware version
        case VE:
            //check that no parameter
            if(UserRXPacket.ParaCount==0)										
            {
                UserTXPacket.PacketLen=1;                
//		TempTXParameterPointer= FlashProgVerRead(&UserTXPacket.Parameter[UserTXPacket.PacketLen], (UserParameterSize-UserTXPacket.PacketLen-2));//get the version detail
                //copy the data to the TX buffer
                TempTXParameterPointer= CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)LPSS4_SW_VER,(UserParameterSize-UserTXPacket.PacketLen-2));
                //point to next char
                UserTXPacket.PacketLen+=TempTXParameterPointer;	
                //check that there is a error in the value
                if(TempTXParameterPointer==0)
                {
                    //copy the data to the TX buffer
                    UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
                    //indicate operation is not required for response the user
                    return 1;
                }
                //load the separator
                UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;
//		TempTXParameterPointer= FlashProgBuildDateRead(&UserTXPacket.Parameter[UserTXPacket.PacketLen], (UserParameterSize-UserTXPacket.PacketLen-2));//get the build date detail
		//copy the data to the TX buffer
                TempTXParameterPointer= CharCopy(&UserTXPacket.Parameter[UserTXPacket.PacketLen],(uint8_t*)LPSS4_SW_BUILD,(UserParameterSize-UserTXPacket.PacketLen-2));
                //point to next char
                UserTXPacket.PacketLen+=TempTXParameterPointer;
                
                //check that there is a error in the value
                if(TempTXParameterPointer==0)
                {
                    //copy the data to the TX buffer
                    UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
                }
                
                //indicate no ther operation is not required for response the user
                return 1;
            }
            
            //check that one parameter
            else if(UserRXPacket.ParaCount==1)
            {
#ifdef  UserRXPreEndChar
                //convert to char to decimal
		if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,8))
#else
                //convert to char to decimal
		if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,8))
#endif
		{
                    //indicate wrong command
                    return 0;
		}

#ifdef  UserRXPreEndChar
                //Get the length of the parameter
		TempDatapointer = BufferLength(&UserRXPacket.Parameter[1],UserRXPreEndChar);
#else
                //Get the length of the parameter
		TempDatapointer = BufferLength(&UserRXPacket.Parameter[1],UserRXEndChar);
#endif
            }
            
            else
            {
                //indicate that it is a wrong command
                return 0;
            }
            
            //check that buffer length calculation has problem
            if(TempDatapointer==0)
            {
                //Indicate there is error
                return 0;
            }
            
            //load the second char for device interface
            UserRXPacket.Parameter[TempDatapointer--]=UserRXPacket.CMD[1];
            //load the first char for device interface
            UserRXPacket.Parameter[TempDatapointer]=UserRXPacket.CMD[0];
            
            //UserRXPacket.Parameter[2]=TempData2;
            
#ifdef  UserRXPreEndChar
            //Get the length of the parameter
            TempData3 = BufferLength(&UserRXPacket.Parameter[TempDatapointer],UserRXPreEndChar);
#else
            //Get the length of the parameter
            TempData3 = BufferLength(&UserRXPacket.Parameter[TempDatapointer],UserRXEndChar);
#endif
            
            //check that buffer length calculation has problem
            if(TempData3==0)
            {
                //Indicate there is error
                return 0;
            }
            
            switch(TempData2)
            {

				case SMSAddress:

                    //initialize the communication
					TempData=SMSCmdSendInit(&UserRXPacket.Parameter[TempDatapointer],TempData3);
                    //check that initialize is not problem
					if(TempData==0)                        
					{
                        //wait for the Energy sensor 3 communication
						return SMSComWait;                        
					}
                    
                    else
                    {
                        UserTXPacket.PacketLen=1;
                        //copy the data to the TX buffer to indicate that communication starting problem.
                        UserTXPacket.PacketLen+=CharCopy(&UserTXPacket.Parameter[UserTXPacket.PacketLen],(uint8_t*)"E,312",(UserParameterSize-3));
                        return 1;
                    }
                    break;
                    
                case PYRO3Address:
                   //initialize the communication
                    UserRXPacket.Parameter[2]=SMSSEPARATORCHAR;
                    UserRXPacket.Parameter[3]='3';
                    UserRXPacket.Parameter[4]=UserRXPreEndChar;
                    UserRXPacket.Parameter[5]=UserRXEndChar;
                    TempData3 = BufferLength(&UserRXPacket.Parameter[TempDatapointer],UserRXPreEndChar);
					TempData=SMSCmdSendInit(&UserRXPacket.Parameter[TempDatapointer],TempData3);
                    //check that initialize is not problem
					if(TempData==0)                        
					{
                        //wait for the Energy sensor 3 communication
						return SMSComWait;                        
					}
                    
                    else
                    {
                        UserTXPacket.PacketLen=1;
                        //copy the data to the TX buffer to indicate that communication starting problem.
                        UserTXPacket.PacketLen+=CharCopy(&UserTXPacket.Parameter[UserTXPacket.PacketLen],(uint8_t*)"E,312",(UserParameterSize-3));
                        return 1;
                    }
                    break;
                case PYRO4Address:
                    //initialize the communication
                    UserRXPacket.Parameter[2]=SMSSEPARATORCHAR;
                    UserRXPacket.Parameter[3]='4';
                    UserRXPacket.Parameter[4]=UserRXPreEndChar;
                    UserRXPacket.Parameter[5]=UserRXEndChar;
                    TempData3 = BufferLength(&UserRXPacket.Parameter[TempDatapointer],UserRXPreEndChar);
					TempData=SMSCmdSendInit(&UserRXPacket.Parameter[TempDatapointer],TempData3);
                    //check that initialize is not problem
					if(TempData==0)                        
					{
                        //wait for the Energy sensor 3 communication
						return SMSComWait;                        
					}
                    
                    else
                    {
                        UserTXPacket.PacketLen=1;
                        //copy the data to the TX buffer to indicate that communication starting problem.
                        UserTXPacket.PacketLen+=CharCopy(&UserTXPacket.Parameter[UserTXPacket.PacketLen],(uint8_t*)"E,312",(UserParameterSize-3));
                        return 1;
                    }
                    break;  
                    
                default:
                    return 0;
                    
            }
            
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            //point to next char
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value            
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
                //indicate operation is not required for response the user
                return 1;
            }
            
            //load the separator
            UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;
            
            //check that buffer overflow error
            if(TempData==1)
            {
                //Copy the data to the TX buffer
                TempTXParameterPointer = CharCopy(&UserTXPacket.Parameter[UserTXPacket.PacketLen], (uint8_t*)"E, 312", (UserParameterSize-UserTXPacket.PacketLen-2));
                
                //check that there is a error in the value
                if(TempTXParameterPointer==0)
                {
                    //copy the data to the TX buffer
                    UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
                    //indicate operation is not required for response the user
                    return 1;
                }
                
                UserTXPacket.PacketLen+=TempTXParameterPointer;
                return 1;
            }
            
            //check busy
            else if(TempData==2)
            {
                //Copy the data to the TX buffer
                TempTXParameterPointer = CharCopy(&UserTXPacket.Parameter[UserTXPacket.PacketLen], (uint8_t*)"E, 308", (UserParameterSize-UserTXPacket.PacketLen-2));
		
                //check that there is a error in the value
                if(TempTXParameterPointer==0)
                {
                    //copy the data to the TX buffer
                    UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
                    //indicate operation is not required for response the user
                    return 1;
                }
                
                UserTXPacket.PacketLen+=TempTXParameterPointer;
                return 1;
            }
            
            //return command is wrong
            return 0;
            
        //Get/Set Diode driver output voltage    
        case VS:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>1)
            {
                //indicate that it is a wrong command
                return 0;
            }
            
            //check that there is a parameter
            else if(UserRXPacket.ParaCount==1)
            {
#ifdef  UserRXPreEndChar
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))
#else
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
                {
                    //indicate that it is a wrong command
                    return 0;                    
                }
                
                //load the Laser diode driver output voltage
                if(SetCtrlOutVoltage((uint16_t)TempData2)==0)
                {
                    //indicate there is error
                    return 0;
                }
            
            }
            
            //Read the Controller set output Voltage
            TempData=ReadCtrlSetOutVoltage();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;
            
        //Get/Set Diode driver output current    
        case IS:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>1)
            {
                //indicate that it is a wrong command
                return 0;
            }
            
            //check that there is a parameter
            else if(UserRXPacket.ParaCount==1)
            {
#ifdef  UserRXPreEndChar
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))
#else
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
                {
                    //indicate that it is a wrong command
                    return 0;                    
                }
                
                //load the Laser diode driver output current
                if(SetCtrlOutCurrent((uint16_t)TempData2)==0)
                {
                    //indicate there is error
                    return 0;
                }
            
            }
            
            //Read the Controller set output current
            TempData=ReadCtrlSetOutCurrent();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;
            
        //Read Actual Voltage Output   
        case HV:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>0)
            {
                //indicate that it is a wrong command
                return 0;
            }            
            //Read the Actual Voltage Output
            TempData=ReadLDDActualVOut();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;
            
        //Read Actual Current Output  
        case HI:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>0)
            {
                //indicate that it is a wrong command
                return 0;
            }            
            //Read the Actual Current Output 
            TempData=ReadLDDActualIOut();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;
            
        //Read Actual pulse Voltage Output 
        case PV:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>0)
            {
                //indicate that it is a wrong command
                return 0;
            }            
            //Read the pulse Voltage Output 
            TempData=ReadLDDLastVPulseOut();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;
            
        //Read Actual pulse Current Output 
        case PI:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>0)
            {
                //indicate that it is a wrong command
                return 0;
            }            
            //Read the pulse Current Output 
            TempData=ReadLDDLastIPulseOut();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;
            
        //Get/Set Internal fire pulse rate    
        case HZ:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>1)
            {
                //indicate that it is a wrong command
                return 0;
            }
            
            //check that there is a parameter
            else if(UserRXPacket.ParaCount==1)
            {
#ifdef  UserRXPreEndChar
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))
#else
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
                {
                    //indicate that it is a wrong command
                    return 0;                    
                }
                
                //load the Internal fire pulse rate
                if(SetInternalFirePulseRate((uint16_t)TempData2)==0)
                {
                    //indicate there is error
                    return 0;
                }
            
            }
            
            //Read the Internal Fire pulse rate
            TempData=ReadInternalFirePulseRate();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;
            
        //Get/Set Internal fire pulse width   
        case PW:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>1)
            {
                //indicate that it is a wrong command
                return 0;
            }
            
            //check that there is a parameter
            else if(UserRXPacket.ParaCount==1)
            {
#ifdef  UserRXPreEndChar
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,32))
#else
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
                {
                    //indicate that it is a wrong command
                    return 0;                    
                }
                
                //load the Internal fire pulse width 
                if(SetInternalFirePulseWidth(TempData2)==0)
                {
                    //indicate there is error
                    return 0;
                }
            
            }
            
            //Read the Internal Fire pulse width
            TempData2=ReadInternalFirePulseWidth();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;
            
        //Get/Set Internal Q trigger delay   
        case QD:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>1)
            {
                //indicate that it is a wrong command
                return 0;
            }
            
            //check that there is a parameter
            else if(UserRXPacket.ParaCount==1)
            {
#ifdef  UserRXPreEndChar
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,32))
#else
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
                {
                    //indicate that it is a wrong command
                    return 0;                    
                }
                
                //load the Internal Q trigger delay
                if(SetInternalQTriDelay(TempData2)==0)
                {
                    //indicate there is error
                    return 0;
                }
            
            }
            
            //Read the Internal Q trigger Delay
            TempData2=ReadInternalQTriDelay();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;
            
        //Get/Set Internal Q trigger width    
        case QW:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>1)
            {
                //indicate that it is a wrong command
                return 0;
            }
            
            //check that there is a parameter
            else if(UserRXPacket.ParaCount==1)
            {
#ifdef  UserRXPreEndChar
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,32))
#else
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
                {
                    //indicate that it is a wrong command
                    return 0;                    
                }
                
                //load the Internal Q trigger width 
                if(SetInternalQPulseWidth(TempData2)==0)
                {
                    //indicate there is error
                    return 0;
                }
            
            }
            
            //Read the Internal Q pulse width.
            TempData2=ReadInternalQPulseWidth();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;
            
        //Get/Set Internal Q Division    
        case DQ:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>1)
            {
                //indicate that it is a wrong command
                return 0;
            }
            
            //check that there is a parameter
            else if(UserRXPacket.ParaCount==1)
            {
#ifdef  UserRXPreEndChar
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))
#else
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
                {
                    //indicate that it is a wrong command
                    return 0;                    
                }
                
                //load the Internal Q Division
                if(SetInternalQDivision((uint16_t)TempData2)==0)
                {
                    //indicate there is error
                    return 0;
                }
            
            }
            
            //Read the Internal Q Division.
            TempData=ReadInternalQDivision();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;
            
        //Get/Set Internal Q Ramp step    
        case QR:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>1)
            {
                //indicate that it is a wrong command
                return 0;
            }
            
            //check that there is a parameter
            else if(UserRXPacket.ParaCount==1)
            {
#ifdef  UserRXPreEndChar
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,32))
#else
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
                {
                    //indicate that it is a wrong command
                    return 0;                    
                }
                
                //load the Internal Q trigger Delay step 
                if(SetInternalQTriDelayStep(TempData2)==0)
                {
                    //indicate there is error
                    return 0;
                }
            
            }
            
            //Read the Internal Q trigger Delay step.
            TempData2=ReadInternalQTriDelayStep();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;
            
        ///Get/Set Internal Q Ramp mode    
        case QM:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>1)
            {
                //indicate that it is a wrong command
                return 0;
            }
            
            //check that there is a parameter
            else if(UserRXPacket.ParaCount==1)
            {
#ifdef  UserRXPreEndChar
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,8))
#else
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
                {
                    //indicate that it is a wrong command
                    return 0;                    
                }
                
                //load the Q Ramp mode 
                if(SetInternalQRampMode((uint8_t)TempData2)==0)
                {
                    //indicate there is error
                    return 0;
                }
            
            }
            
            //Read the Q Ramp mode.
            TempData2=ReadInternalQRampMode();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;
            
        //Get/Set Fire source    
        case FS:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>1)
            {
                //indicate that it is a wrong command
                return 0;
            }
            
            //check that there is a parameter
            else if(UserRXPacket.ParaCount==1)
            {
#ifdef  UserRXPreEndChar
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,8))
#else
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
                {
                    //indicate that it is a wrong command
                    return 0;                    
                }
                
                //load the fire source
                if(SetFireSource((uint8_t)TempData2)==0)
                {
                    //indicate there is error
                    return 0;
                }
            
            }
            
            //Read the fire source
            TempData2=ReadFireSource();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1; 
            
        //Get/Set QSW source    
        case SQ:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>1)
            {
                //indicate that it is a wrong command
                return 0;
            }
            
            //check that there is a parameter
            else if(UserRXPacket.ParaCount==1)
            {
#ifdef  UserRXPreEndChar
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,8))
#else
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
                {
                    //indicate that it is a wrong command
                    return 0;                    
                }
                
                //load the QSW source
                if(SetQSWSource((uint8_t)TempData2)==0)
                {
                    //indicate there is error
                    return 0;
                }
            
            }
            
            //Read the QSW source
            TempData2=ReadQSWSource();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;             
            
        //Load the rate of change of temperature
        case ER:
            
			UserTXPacket.PacketLen = 1;
			if(UserRXPacket.ParaCount==1)
			{
#ifdef  UserRXPreEndChar
                //Convert char to  decimal
				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXPreEndChar,&TempData2,8))                    
#else
				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXEndChar, &TempData2,8)
#endif
				{
                    //Indicate there is error
					return 0;                    
				}

                //Convert to the decimal to char
				TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
                //Point to next char
				UserTXPacket.PacketLen += TempTXParameterPointer;
				//Check that there is a error in the value
				if(TempTXParameterPointer == 0)                    
				{
                    //Copy the data to the TX Buffer
					UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));
					return 1;                    
				}

                //Load the separator
				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR; 
                //Load the error description
				TempTXParameterPointer =ErrorDisplay(&UserTXPacket.Parameter[UserTXPacket.PacketLen],(uint8_t)TempData2,(UserParameterSize-UserTXPacket.PacketLen-2));
                
				if(TempTXParameterPointer==0)                    
				{
                    //Indicate there is error
					return 0;                    
				}
                //load the length of the TX parameter
				UserTXPacket.PacketLen+=TempTXParameterPointer;                
			}

			else if(UserRXPacket.ParaCount == 0)
			{
                //get the error in the system
				TempData3=ErrorDetectState();
                //Convert to the decimal to char
				TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
                //Check that there is a error in the value
				if(TempTXParameterPointer == 0)                    
				{
                    //Copy the data to the TX Buffer
					UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));                    
					return 1;                    
				}
                //Point to next char
				UserTXPacket.PacketLen += TempTXParameterPointer;                
			}

			else
			{
                //Indicate there is error
				return 0;                
			}

            //Indicate no other operation is not required for response the user
			return 1;
            
        //Error reset
        case EB:
            //check that no parameter
			if(UserRXPacket.ParaCount!=0)                
			{
                //indicate that it is a wrong command
				return 0;                
			}

            //reset the error
			if(ErrorReset())                
			{
                //indicate that it is a wrong command
				return 0;                
			}

            //indicate that number of parameter char
			UserTXPacket.PacketLen=0;
            //return the success status
			return 1;            

        //load the CG Set Temperature
		case CG:
            //check that no parameter is wrong
			if(UserRXPacket.ParaCount>1)                
			{
                //indicate that it is a wrong command
				return 0;                
			}

            //check that there is a parameter
			else if(UserRXPacket.ParaCount==1)                
			{

#ifdef  UserRXPreEndChar
                //convert to char to decimal
				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))                    
#else
				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
				{
                    //indicate that it is a wrong command
					return 0;                    
				}

                //load the CG set temperature
				if(INTCGSetTempChange((uint16_t)TempData2)==0)					
				{
                    //indicate there is error
					return 0;                    
				}
			}

            //Read the Set temperature
			TempData4=INTCGSetTempRead();            
			UserTXPacket.PacketLen=1;
			if(TempData4<0)
			{
                //Load the negative
				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';
                //convert to positive
				TempData4*=-1;                
			}
            
            //convert the decimal to char
			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;  
            //check that there is a error in the value
			if(TempTXParameterPointer==0)
			{
                //copy the data to the TX buffer
				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));                
			}     
            //indicate no there operation is not required for response the user
			return 1;
            
        //Read the CG temperature
        case WT:
            //check that no parameter is wrong
			if(UserRXPacket.ParaCount)                
			{
                //indicate that it is a wrong command
				return 0;                
			}
            //Read the SHG1 temperature
			TempData4=INTCGTemperatureRead();            
			UserTXPacket.PacketLen=1;
			if(TempData4<0)
			{
                //Load the negative
				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';
                //convert to positive
				TempData4*=-1;                
			}
            
            //convert the decimal to char
			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);            
			UserTXPacket.PacketLen+=TempTXParameterPointer;            
            //check that there is a error in the value
			if(TempTXParameterPointer==0)                
			{
                //copy the data to the TX buffer
				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));                
			}

            //indicate no there operation is not required for response the user
            return 1;
            
        //load the maximum internal CG temperature 
        case Y1:
            //check that no parameter is wrong
			if(UserRXPacket.ParaCount>1)                
			{
                //indicate that it is a wrong command
				return 0;                
			}

            //check that there is a parameter
			else if(UserRXPacket.ParaCount==1)                
			{

#ifdef  UserRXPreEndChar
                //convert to char to decimal
				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))                    
#else
				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
				{
                    //indicate that it is a wrong command
					return 0;                    
				}

                //load the CG temperature maximum
				if(INTCGMaxTempChange((uint16_t)TempData2)==0)					
				{
                    //indicate there is error
					return 0;                    
				}
			}

            //Read the CG temperature maximum
			TempData4=INTCGMaxTempRead();            
			UserTXPacket.PacketLen=1;
			if(TempData4<0)
			{
                //Load the negative
				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';
                //convert to positive
				TempData4*=-1;                
			}
            
            //convert the decimal to char
			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;  
            //check that there is a error in the value
			if(TempTXParameterPointer==0)
			{
                //copy the data to the TX buffer
				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));                
			}     
            //indicate no there operation is not required for response the user
			return 1;
            
            
        //load the minimum internal CG temperature 
        case Y2:
            //check that no parameter is wrong
			if(UserRXPacket.ParaCount>1)                
			{
                //indicate that it is a wrong command
				return 0;                
			}

            //check that there is a parameter
			else if(UserRXPacket.ParaCount==1)                
			{

#ifdef  UserRXPreEndChar
                //convert to char to decimal
				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))                    
#else
				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
				{
                    //indicate that it is a wrong command
					return 0;                    
				}

                //load the CG temperature minimum
				if(INTCGMinTempChange((uint16_t)TempData2)==0)					
				{
                    //indicate there is error
					return 0;                    
				}
			}

            //Read the CG temperature minimum
			TempData4=INTCGMinTempRead();            
			UserTXPacket.PacketLen=1;
			if(TempData4<0)
			{
                //Load the negative
				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';
                //convert to positive
				TempData4*=-1;                
			}
            
            //convert the decimal to char
			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;  
            //check that there is a error in the value
			if(TempTXParameterPointer==0)
			{
                //copy the data to the TX buffer
				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));                
			}     
            //indicate no there operation is not required for response the user
			return 1;
            
        //load the internal service period
        case Y3:
            //check that no parameter is wrong
			if(UserRXPacket.ParaCount>1)                
			{
                //indicate that it is a wrong command
				return 0;                
			}

            //check that there is a parameter
			else if(UserRXPacket.ParaCount==1)                
			{

#ifdef  UserRXPreEndChar
                //convert to char to decimal
				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))                    
#else
				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
				{
                    //indicate that it is a wrong command
					return 0;
                    
				}
                //load the period
				CGServicePeriodChange((uint16_t)TempData2);                
			}
            //Read the period
			TempData=CGServicePeriodRead(); 
            //convert the decimal to char
			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0); 
            //check that there is a error in the value
			if(UserTXPacket.PacketLen==0)               
			{
                //copy the data to the TX buffer
				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));                
			}

			UserTXPacket.PacketLen+=1;
            //indicate no there operation is not required for response the user
			return 1;
            
        //Get/Set Diode driver output voltage maximum    
        case Z1:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>1)
            {
                //indicate that it is a wrong command
                return 0;
            }
            
            //check that there is a parameter
            else if(UserRXPacket.ParaCount==1)
            {
#ifdef  UserRXPreEndChar
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))
#else
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
                {
                    //indicate that it is a wrong command
                    return 0;                    
                }
                
                //load the Laser diode driver output voltage
                if(SetMaxCtrlVoltage((uint16_t)TempData2)==0)
                {
                    //indicate there is error
                    return 0;
                }
            
            }
            
            //Read the Controller set output Voltage
            TempData=ReadMaxCtrlVoltage();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;
            
        //Get/Set Diode driver output current maximum    
        case Z2:
            //check that no parameter is wrong
            if(UserRXPacket.ParaCount>1)
            {
                //indicate that it is a wrong command
                return 0;
            }
            
            //check that there is a parameter
            else if(UserRXPacket.ParaCount==1)
            {
#ifdef  UserRXPreEndChar
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))
#else
                //convert to char to decimal
                if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
                {
                    //indicate that it is a wrong command
                    return 0;                    
                }
                
                //load the Laser diode driver output Maximum current
                if(SetMaxCtrlCurrent((uint16_t)TempData2)==0)
                {
                    //indicate there is error
                    return 0;
                }
            
            }
            
            //Read the Controller set output Maximum current
            TempData=ReadMaxCtrlCurrent();
            UserTXPacket.PacketLen=1;
            //convert the decimal to char
            TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
            UserTXPacket.PacketLen+=TempTXParameterPointer;
            
            //check that there is a error in the value
            if(TempTXParameterPointer==0)
            {
                //copy the data to the TX buffer
                UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
            }
            
            return 1;
            
            //Enable disable the output voltage and current  
            case Z3:
                //check number of parameter is correct
                if(UserRXPacket.ParaCount!=1)
                {
                    //indicate that it is a wrong command
                    return 0;
                }
                
                
#ifdef  UserRXPreEndChar
                //check that parameter contain unwanted character
		if(BufferLength(&UserRXPacket.Parameter[1], UserRXPreEndChar)>1)
#else
                //check that parameter contain unwanted character
                if(BufferLength(&UserRXPacket.Parameter[1], UserRXEndChar)>1)
#endif
                {
                    //indicate that it is a wrong command
                    return 0;
                }
                
                else
                {
                    //check output want to enable
                    if(UserRXPacket.Parameter[1]=='1')
                    {
                        //Enable the output
                        StartVIOut();
                        //response back to user
                        UserTXPacket.Parameter[1]='1';                                                
                    }
                    
                    //check output want to disable
                    else if(UserRXPacket.Parameter[1]=='0')
                    {
                        //Disable the output
                        StopVIOut();                        
                        //response back to user
                        UserTXPacket.Parameter[1]='0';
                    }
                    
                    else
                    {
                        //indicate that it is a wrong command
                        return 0;
                    }
                    
                }
                
                //indicate that number of parameter char
                UserTXPacket.PacketLen=2;
                return 1;
                
            //Start/Stop fire pulse  
            case Z6:
                //check number of parameter is correct
                if(UserRXPacket.ParaCount!=1)
                {
                    //indicate that it is a wrong command
                    return 0;
                }                
                
#ifdef  UserRXPreEndChar
                //check that parameter contain unwanted character
		if(BufferLength(&UserRXPacket.Parameter[1], UserRXPreEndChar)>1)
#else
                //check that parameter contain unwanted character
                if(BufferLength(&UserRXPacket.Parameter[1], UserRXEndChar)>1)
#endif
                {
                    //indicate that it is a wrong command
                    return 0;
                }
                
                else
                {
                    //check output want to enable
                    if(UserRXPacket.Parameter[1]=='1')
                    {
                        //Start the pulsing
                        StartPulsing();
                        //response back to user
                        UserTXPacket.Parameter[1]='1';                                                
                    }
                    
                    //check output want to disable
                    else if(UserRXPacket.Parameter[1]=='0')
                    {
                        //Stop the pulsing
                        StopPulsing();                        
                        //response back to user
                        UserTXPacket.Parameter[1]='0';
                    }
                    
                    else
                    {
                        //indicate that it is a wrong command
                        return 0;
                    }
                    
                }
                
                //indicate that number of parameter char
                UserTXPacket.PacketLen=2;
                return 1;
                
                //Enable/Disable the LDD output 
                case Z7:
                    //check number of parameter is correct
                    if(UserRXPacket.ParaCount!=1)
                    {
                        //indicate that it is a wrong command
                        return 0;
                    }                
                
#ifdef  UserRXPreEndChar
                    //check that parameter contain unwanted character
                    if(BufferLength(&UserRXPacket.Parameter[1], UserRXPreEndChar)>1)
#else
                    //check that parameter contain unwanted character
                    if(BufferLength(&UserRXPacket.Parameter[1], UserRXEndChar)>1)
#endif
                    {
                        //indicate that it is a wrong command
                        return 0;
                    }

                    else
                    {
                        //check output want to enable
                        if(UserRXPacket.Parameter[1]=='1')
                        {
                            //Enabled the Power supply Start the pulsing
                            LDDOutEnable();
                            //response back to user
                            UserTXPacket.Parameter[1]='1';                                                
                        }

                        //check output want to disable
                        else if(UserRXPacket.Parameter[1]=='0')
                        {
                            //Disable the Power Supply to Stop the pulse
                            LDDOutDisable();                        
                            //response back to user
                            UserTXPacket.Parameter[1]='0';
                        }

                        else
                        {
                            //indicate that it is a wrong command
                            return 0;
                        }

                    }

                    //indicate that number of parameter char
                    UserTXPacket.PacketLen=2;
                    return 1;
                
                //Enable/Disable the Q trigger output 
                case Z8:
                    //check number of parameter is correct
                    if(UserRXPacket.ParaCount!=1)
                    {
                        //indicate that it is a wrong command
                        return 0;
                    }                
                
#ifdef  UserRXPreEndChar
                    //check that parameter contain unwanted character
                    if(BufferLength(&UserRXPacket.Parameter[1], UserRXPreEndChar)>1)
#else
                    //check that parameter contain unwanted character
                    if(BufferLength(&UserRXPacket.Parameter[1], UserRXEndChar)>1)
#endif
                    {
                        //indicate that it is a wrong command
                        return 0;
                    }

                    else
                    {
                        //check output want to enable
                        if(UserRXPacket.Parameter[1]=='1')
                        {
                            //Enabled the Q trigger
                            QTRIOutEnable();
                            //response back to user
                            UserTXPacket.Parameter[1]='1';                                                
                        }

                        //check output want to disable
                        else if(UserRXPacket.Parameter[1]=='0')
                        {
                            //Disabled the Q trigger
                            QTRIOutDisable();                        
                            //response back to user
                            UserTXPacket.Parameter[1]='0';
                        }

                        else
                        {
                            //indicate that it is a wrong command
                            return 0;
                        }

                    }

                    //indicate that number of parameter char
                    UserTXPacket.PacketLen=2;
                    return 1;
                
                //Get/Set Controller DAC factor.    
                case Z9:
                    //check that no parameter is wrong
                    if(UserRXPacket.ParaCount>1)
                    {
                        //indicate that it is a wrong command
                        return 0;
                    }

                    //check that there is a parameter
                    else if(UserRXPacket.ParaCount==1)
                    {
#ifdef  UserRXPreEndChar
                        //convert to char to decimal
                        if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))
#else
                        //convert to char to decimal
                        if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))
#endif
                        {
                            //indicate that it is a wrong command
                            return 0;                    
                        }

                        //load the Controller DAC factor.
                        if(SetVIDACFactor((uint16_t)TempData2)==0)
                        {
                            //indicate there is error
                            return 0;
                        }

                    }

                    //Read the Controller DAC factor.
                    TempData=ReadVIDACFactor();
                    UserTXPacket.PacketLen=1;
                    //convert the decimal to char
                    TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);
                    UserTXPacket.PacketLen+=TempTXParameterPointer;

                    //check that there is a error in the value
                    if(TempTXParameterPointer==0)
                    {
                        //copy the data to the TX buffer
                        UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));
                    }

                    return 1;
            
                //Open/Close LddInterlock. 
                case Z0:
                    //check number of parameter is correct
                    if(UserRXPacket.ParaCount!=1)
                    {
                        //indicate that it is a wrong command
                        return 0;
                    }                
                
#ifdef  UserRXPreEndChar
                    //check that parameter contain unwanted character
                    if(BufferLength(&UserRXPacket.Parameter[1], UserRXPreEndChar)>1)
#else
                    //check that parameter contain unwanted character
                    if(BufferLength(&UserRXPacket.Parameter[1], UserRXEndChar)>1)
#endif
                    {
                        //indicate that it is a wrong command
                        return 0;
                    }
                
                    else
                    {
                        //check output want to close
                        if(UserRXPacket.Parameter[1]=='1')
                        {
                            //close the LDD interlock
                            LDDINTLClose();
                            //response back to user
                            UserTXPacket.Parameter[1]='1';                                                
                        }
                    
                        //check output want to open
                        else if(UserRXPacket.Parameter[1]=='0')
                        {
                            //Open the LDD interlock
                            LDDINTLOpen();                        
                            //response back to user
                            UserTXPacket.Parameter[1]='0';
                        }

                        else
                        {
                            //indicate that it is a wrong command
                            return 0;
                        }

                    }
                
                    //indicate that number of parameter char
                    UserTXPacket.PacketLen=2;
                    return 1;
                    
                    
                    
                    
                    
            
                            
            
                        
		case E1:																//harmonic generator enable and disable
			UserTXPacket.PacketLen=1;											//point to parameter
            
			if(UserRXPacket.ParaCount==2)									//check that there is a parameter
			{
				if(CharToDecimal(&UserRXPacket.Parameter[1],USERSEPARATORCHAR,&TempData2,8))//convert to char to decimal
				{
					return 0;													//indicate there is error
				}

				TempDatapointer=(uint8_t)TempData2;								//get the harmonic generator address
				TempData3=BufferLength(&UserRXPacket.Parameter[1], USERSEPARATORCHAR);//get the length of the parameter

				if(TempData3==0)												//check that 0 length parameter
				{
					return 0;													//indicate there is error
				}

				TempData3+=2;													//point to parameter

#ifdef  UserRXPreEndChar
				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
#else
				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXEndChar,&TempData2,16))//convert to char to decimal
#endif
				{
					return 0;													//indicate there is error
				}

				switch(TempDatapointer)
				{
					case 1:
						if((uint8_t)TempData2==1)			//load the head 1 minimum head temperature
						{
							HVPSRedLEDON();
						}else
                        {
                            HVPSLED_OFF();
                        }
						break;

					case 2:
						if((uint8_t)TempData2==1)			//load the head 1 minimum head temperature
						{
							HVPSGreenLEDON();
						}else
                        {
                            HVPSLED_OFF();
                        }
						break;

					case 3:
						if((uint8_t)TempData2==1)			//load the head 1 minimum head temperature
						{
							HVPSBlueLEDON();
						}else
                        {
                            HVPSLED_OFF();
                        }
                    case 4:
						if((uint8_t)TempData2==1)			//load the head 1 minimum head temperature
						{
							HVPSYellowLEDON();
						}else
                        {
                            HVPSLED_OFF();
                        }
						break;
                        
                    case 5:
						if((uint8_t)TempData2==1)			//load the head 1 minimum head temperature
						{
							HVPSOrangeLEDON();
						}else
                        {
                            HVPSLED_OFF();
                        }
						break;
					default:
						return 0;												//indicate there is error
				}

			}

			else
			{
				return 0;														//indicate there is error
			}

			switch(TempDatapointer)
			{
				case 1:
                    UserTXPacket.Parameter[1] = 1;
					TempData=(uint8_t)TempData2;								//read the head 1 minimum temperature
                    
					break;

				case 2:
                    UserTXPacket.Parameter[1] = 2;
					TempData=(uint8_t)TempData2;								//read the head 2 minimum temperature
                  
					break;

				case 3:
                    UserTXPacket.Parameter[1] = 3;
					TempData=(uint8_t)TempData2;								//read enable or disable the SHG1 ctrl
                    
					break;
                    
                case 4:
                    UserTXPacket.Parameter[1] = 3;
					TempData=(uint8_t)TempData2;								//read enable or disable the SHG1 ctrl
                    
					break;
                
                case 5:
                    UserTXPacket.Parameter[1] = 3;
					TempData=(uint8_t)TempData2;								//read enable or disable the SHG1 ctrl
                    
					break; 
				default:
					return 0;													//indicate there is error
			}
			TempTXParameterPointer=DecimaltoChar((uint64_t)TempDatapointer,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
			UserTXPacket.PacketLen+=TempTXParameterPointer;						//point to next char

			if(TempTXParameterPointer==0)										//check that there is a error in the value
			{
				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
				return 1;														//indicate no ther operation is not required for responce the user
			}

			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;	//load the seprator
			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
			UserTXPacket.PacketLen+=TempTXParameterPointer;						//point to next char

			if(TempTXParameterPointer==0)										//check that there is a error in the value
			{
				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
				return 1;														//indicate no ther operation is not required for responce the user
			}

			return 1;															//indicate no ther operation is not required for responce the user
         
            
		case E2:																//harmonic generator enable and disable
			UserTXPacket.PacketLen=1;											//point to parameter
			if(UserRXPacket.ParaCount==2)									//check that there is a parameter
			{
				if(CharToDecimal(&UserRXPacket.Parameter[1],USERSEPARATORCHAR,&TempData2,8))//convert to char to decimal
				{
					return 0;													//indicate there is error
				}

				TempDatapointer=(uint8_t)TempData2;								//get the harmonic generator address
				TempData3=BufferLength(&UserRXPacket.Parameter[1], USERSEPARATORCHAR);//get the length of the parameter

				if(TempData3==0)												//check that 0 length parameter
				{
					return 0;													//indicate there is error
				}

				TempData3+=2;													//point to parameter

#ifdef  UserRXPreEndChar
				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
#else
				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXEndChar,&TempData2,16))//convert to char to decimal
#endif
				{
					return 0;													//indicate there is error
				}

				switch(TempDatapointer)
				{
					case 1:
						if((uint8_t)TempData2==1)			//load the head 1 minimum head temperature
						{
							CHILRedLEDON();
						}else
                        {
                            CHILLED_OFF();
                        }
						break;

					case 2:
						if((uint8_t)TempData2==1)			//load the head 1 minimum head temperature
						{
							CHILGreenLEDON();
						}else
                        {
                            CHILLED_OFF();
                        }
						break;

					case 3:
						if((uint8_t)TempData2==1)			//load the head 1 minimum head temperature
						{
							CHILBlueLEDON();
						}else
                        {
                            CHILLED_OFF();
                        }
						break;
                        
                    case 4:
						if((uint8_t)TempData2==1)			//load the head 1 minimum head temperature
						{
							CHILYellowLEDON();
						}else
                        {
                            CHILLED_OFF();
                        }
						break;
                        
                    case 5:
						if((uint8_t)TempData2==1)			//load the head 1 minimum head temperature
						{
							CHILOrangeLEDON();
						}else
                        {
                            CHILLED_OFF();
                        }
						break;                        
					default:
						return 0;												//indicate there is error
				}

			}

			else
			{
				return 0;														//indicate there is error
			}
            
			switch(TempDatapointer)
			{
				case 1:
                    UserTXPacket.Parameter[1] = 1;
					TempData=(uint8_t)TempData2;								//read the head 1 minimum temperature
                    
					break;

				case 2:
                    UserTXPacket.Parameter[1] = 2;
					TempData=(uint8_t)TempData2;								//read the head 2 minimum temperature
                  
					break;

				case 3:
                    UserTXPacket.Parameter[1] = 3;
					TempData=(uint8_t)TempData2;								//read enable or disable the SHG1 ctrl
                    
					break;
                    
                case 4:
                    UserTXPacket.Parameter[1] = 3;
					TempData=(uint8_t)TempData2;								//read enable or disable the SHG1 ctrl
                    
					break;
                    
                case 5:
                    UserTXPacket.Parameter[1] = 3;
					TempData=(uint8_t)TempData2;								//read enable or disable the SHG1 ctrl
                    
					break;
                    
				default:
					return 0;													//indicate there is error
			}

			TempTXParameterPointer=DecimaltoChar((uint64_t)TempDatapointer,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
			UserTXPacket.PacketLen+=TempTXParameterPointer;						//point to next char

			if(TempTXParameterPointer==0)										//check that there is a error in the value
			{
				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
				return 1;														//indicate no ther operation is not required for responce the user
			}

			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;	//load the seprator
			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
			UserTXPacket.PacketLen+=TempTXParameterPointer;						//point to next char

			if(TempTXParameterPointer==0)										//check that there is a error in the value
			{
				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
				return 1;														//indicate no ther operation is not required for responce the user
			}

			return 1;															//indicate no ther operation is not required for responce the user            
            
            
		case E3:																//harmonic generator enable and disable
			UserTXPacket.PacketLen=1;											//point to parameter

			if(UserRXPacket.ParaCount==2)									//check that there is a parameter
			{
				if(CharToDecimal(&UserRXPacket.Parameter[1],USERSEPARATORCHAR,&TempData2,8))//convert to char to decimal
				{
					return 0;													//indicate there is error
				}

				TempDatapointer=(uint8_t)TempData2;								//get the harmonic generator address
				TempData3=BufferLength(&UserRXPacket.Parameter[1], USERSEPARATORCHAR);//get the length of the parameter

				if(TempData3==0)												//check that 0 length parameter
				{
					return 0;													//indicate there is error
				}

				TempData3+=2;													//point to parameter

#ifdef  UserRXPreEndChar
				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
#else
				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXEndChar,&TempData2,16))//convert to char to decimal
#endif
				{
					return 0;													//indicate there is error
				}

				switch(TempDatapointer)
				{
					case 1:
						if((uint8_t)TempData2==1)			//load the head 1 minimum head temperature
						{
							HEADRedLEDON();
						}else
                        {
                            HEADLED_OFF();
                        }
						break;

					case 2:
						if((uint8_t)TempData2==1)			//load the head 1 minimum head temperature
						{
							HEADGreenLEDON();
						}else
                        {
                            HEADLED_OFF();
                        }
						break;

					case 3:
						if((uint8_t)TempData2==1)			//load the head 1 minimum head temperature
						{
							HEADBlueLEDON();
						}else
                        {
                            HEADLED_OFF();
                        }
						break;
                        
                    case 4:
						if((uint8_t)TempData2==1)			//load the head 1 minimum head temperature
						{
							HEADYellowLEDON();
						}else
                        {
                            HEADLED_OFF();
                        }
						break;
                        
                    case 5:
						if((uint8_t)TempData2==1)			//load the head 1 minimum head temperature
						{
							HEADOrangeLEDON();
						}else
                        {
                            HEADLED_OFF();
                        }
						break;
					default:
						return 0;												//indicate there is error
				}

			}

			else
			{
				return 0;														//indicate there is error
			}
			switch(TempDatapointer)
			{
				case 1:
                    UserTXPacket.Parameter[1] = 1;
					TempData=(uint8_t)TempData2;								//read the head 1 minimum temperature
                    
					break;

				case 2:
                    UserTXPacket.Parameter[1] = 2;
					TempData=(uint8_t)TempData2;								//read the head 2 minimum temperature
                  
					break;

				case 3:
                    UserTXPacket.Parameter[1] = 3;
					TempData=(uint8_t)TempData2;								//read enable or disable the SHG1 ctrl
                    
					break;
                    
                case 4:
                    UserTXPacket.Parameter[1] = 3;
					TempData=(uint8_t)TempData2;								//read enable or disable the SHG1 ctrl
                    
					break;
                    
                case 5:
                    UserTXPacket.Parameter[1] = 3;
					TempData=(uint8_t)TempData2;								//read enable or disable the SHG1 ctrl
                    
					break;
                    
				default:
					return 0;													//indicate there is error
			}

			TempTXParameterPointer=DecimaltoChar((uint64_t)TempDatapointer,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
			UserTXPacket.PacketLen+=TempTXParameterPointer;						//point to next char

			if(TempTXParameterPointer==0)										//check that there is a error in the value
			{
				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
				return 1;														//indicate no ther operation is not required for responce the user
			}

			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;	//load the seprator
			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
			UserTXPacket.PacketLen+=TempTXParameterPointer;						//point to next char

			if(TempTXParameterPointer==0)										//check that there is a error in the value
			{
				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
				return 1;														//indicate no ther operation is not required for responce the user
			}

			return 1;															//indicate no ther operation is not required for responce the user          
            
            
        case SH:
        case S1:
        case RB:    
        case H1:    
		case H2:
        case H3:
        case H4:
        case R1:
        case R2:
        case R3:
        case R4:
        case X1:
        case X2:
        case X3:
        case X4:
        case ZT:
        case ZL:
        case ZR:
        case CT:
        case CH:
        case SA:
        case P3:
        case P4:
        //case EB:
        case QE:
        case C1:
        case C2:
        case C3:
        case C4:
        case TM:
        case TL:
        case HM:
        case HL:
        case WD:
        case ES:
        case EW:
        case PR:
        case BR:
        case FR:
        case BW:
        case BE:
        case BB:
        case BV:
        case LB:
        case MD:
        case M0:
        case M1:
        case M2:
        case M3:
        case WE:
        case RE:
        case QC:
        //case QR:
        case MN:
        case HE:
        case SN:
        case MO:
        case AE:
        case ND:
        case ET:
        case PS:
        case CR:
        case OD:
        case ML:
        case A1:
        case A2:
        case A3:
        case A4:
        case A7:
        case A8:
        case A9:
        case B1:
        case B2:
        case B3:
        case B4:
        case B5:
        case B6:
        case B7:
        case B8:
        case B9:
        case D0:
        case D1:
        case D2:
        case D3:
        case D4:
        case D5:
        case D6:
        case D7:
        case D8:
        case D9:
        case PD:
        case DP:

            UserTXPacket.PacketLen=1;											//point to parameter

            TempData3 = BufferLength(&UserRXPacket.CMD[0],UserRXPreEndChar);
            
            TempData=SMSCmdSendInit(&UserRXPacket.CMD[0],TempData3);//init the communication
					if(TempData==0)												//check that initalization is not problem
					{
						return SMSComWait;									//wait for the PYRo3 communication
					}
        		

			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
			UserTXPacket.PacketLen+=TempTXParameterPointer;						//point to next char

			if(TempTXParameterPointer==0)										//check that there is a error in the value
			{
				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
				return 1;														//indicate no ther operation is not required for responce the user
			}

			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator

			if(TempData==1)														//check that buffer overflow error
			{
				TempTXParameterPointer = CharCopy(&UserTXPacket.Parameter[UserTXPacket.PacketLen], (uint8_t*)"E, 312", (UserParameterSize-UserTXPacket.PacketLen-2));//Copy the data to the TX buffer
				if(TempTXParameterPointer==0)										//check that there is a error in the value
				{
					UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
					return 1;														//indicate no ther operation is not required for responce the user
				}

				UserTXPacket.PacketLen+=TempTXParameterPointer;
				return 1;
			}

			else if(TempData==2)												//check busy
			{
				TempTXParameterPointer = CharCopy(&UserTXPacket.Parameter[UserTXPacket.PacketLen], (uint8_t*)"E, 308", (UserParameterSize-UserTXPacket.PacketLen-2));//Copy the data to the TX buffer
				if(TempTXParameterPointer==0)										//check that there is a error in the value
				{
					UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
					return 1;														//indicate no ther operation is not required for responce the user
				}

				UserTXPacket.PacketLen+=TempTXParameterPointer;
				return 1;
			}

			return 0;															//return command is wrong

            
            
            
            
            
            
            
            
            
            
            
            
//		case RB:																//Reboot command
////		case rb:																//Reboot command
//
//			if(UserRXPacket.ParaCount==0)										//check that no parameter
//			{
//				UserTXPacket.PacketLen=0;										//indicate that number of parameter char
//				return WaitReBoot;														//return the success status
//			}
//
//			return 0;
//
//		case ZT:																//List Max temperature for thermistor
////		case zt:																//List Max Temperatuer for thermistor
//			UserTXPacket.PacketLen=1;											//point to parameter
//
//			if(UserRXPacket.ParaCount==1)										//no parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,8))	//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,8))	//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempDatapointer=(uint8_t)TempData2;								//get the temesitor address
//			}
//
//			else if(UserRXPacket.ParaCount==2)									//check that there is a parameter
//			{
//				if(CharToDecimal(&UserRXPacket.Parameter[1],USERSEPARATORCHAR,&TempData2,8))//convert to char to decimal
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempDatapointer=(uint8_t)TempData2;								//get the temesitor address
//				TempData3=BufferLength(&UserRXPacket.Parameter[1], USERSEPARATORCHAR);//get the length of the parameter
//
//				if(TempData3==0)												//check that 0 length parameter
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempData3+=2;													//point to parameter
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate there is error
//				}
//
//				switch(TempDatapointer)
//				{
//					case 1:
//						if(Head1MaxTempChange((uint16_t)TempData2)==0)			//load the head 1 maximum head temperature
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					case 2:
//						if(Head2MaxTempChange((uint16_t)TempData2)==0)			//load the head 1 maximum head temperature
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					case 5:
//						if(SHG1MaxTempChange((uint16_t)TempData2)==0)			//load the SHG 1 maximum head temperature
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					case 6:
//						if(THG1MaxTempChange((uint16_t)TempData2)==0)			//load the THG 1 maximum head temperature
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					case 7:
//						if(SHG2MaxTempChange((uint16_t)TempData2)==0)			//load the SHG 1 maximum head temperature
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					case 8:
//						if(THG2MaxTempChange((uint16_t)TempData2)==0)			//load the THG 1 maximum head temperature
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					default:
//						return 0;												//indicate there is error
//				}
//
//			}
//
//			else
//			{
//				return 0;														//indicate there is error
//			}
//
//			switch(TempDatapointer)
//			{
//				case 1:
//					TempData4=Head1MaxTempRead();								//read the head 1 maximum temperature
//					break;
//
//				case 2:
//					TempData4=Head2MaxTempRead();								//read the head 2 maximum temperature
//					break;
//
//				case 5:
//					TempData4=SHG1MaxTempRead();									//maximumhead temperature SHG1
//					break;
//
//				case 6:
//					TempData4=THG1MaxTempRead();									//maximumhead temperature THG1
//					break;
//
//				case 7:
//					TempData4=SHG2MaxTempRead();									//maximumhead temperature SHG2
//					break;
//
//				case 8:
//					TempData4=THG2MaxTempRead();									//maximumhead temperature THG2
//					break;
//
//				default:
//					return 0;													//indicate there is error
//			}
//
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempDatapointer,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;						//point to next char
//
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
//				return 1;														//indicate no ther operation is not required for responce the user
//			}
//
//			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//
//			if(TempData4<0)
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';			//Load the negative
//				TempData4*=-1;													//convert to positive
//			}
//
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;						//point to next char
//
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
//				return 1;														//indicate no ther operation is not required for responce the user
//			}
//
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case ZL:																//List Min temperature for thermistor
////		case zl:																//List Min Temperatuer for thermistor
//			UserTXPacket.PacketLen=1;											//point to parameter
//
//			if(UserRXPacket.ParaCount==1)										//no parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,8))	//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,8))	//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempDatapointer=(uint8_t)TempData2;								//get the temesitor address
//			}
//
//			else if(UserRXPacket.ParaCount==2)									//check that there is a parameter
//			{
//				if(CharToDecimal(&UserRXPacket.Parameter[1],USERSEPARATORCHAR,&TempData2,8))//convert to char to decimal
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempDatapointer=(uint8_t)TempData2;								//get the temesitor address
//				TempData3=BufferLength(&UserRXPacket.Parameter[1], USERSEPARATORCHAR);//get the length of the parameter
//
//				if(TempData3==0)												//check that 0 length parameter
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempData3+=2;													//point to parameter
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate there is error
//				}
//
//				switch(TempDatapointer)
//				{
//					case 1:
//						if(Head1MinTempChange((uint16_t)TempData2)==0)			//load the head 1 minimum head temperature
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					case 2:
//						if(Head2MinTempChange((uint16_t)TempData2)==0)			//load the head 1 minimum head temperature
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					case 5:
//						if(SHG1MinTempChange((uint16_t)TempData2)==0)			//load the SHG 1 minimum head temperature
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					case 6:
//						if(THG1MinTempChange((uint16_t)TempData2)==0)			//load the THG 1 minimum head temperature
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					case 7:
//						if(SHG2MinTempChange((uint16_t)TempData2)==0)			//load the SHG 1 minimum head temperature
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					case 8:
//						if(THG2MinTempChange((uint16_t)TempData2)==0)			//load the THG 1 minimum head temperature
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					default:
//						return 0;												//indicate there is error
//				}
//
//			}
//
//			else
//			{
//				return 0;														//indicate there is error
//			}
//
//			switch(TempDatapointer)
//			{
//				case 1:
//					TempData4=Head1MinTempRead();								//read the head 1 minimum temperature
//					break;
//
//				case 2:
//					TempData4=Head2MinTempRead();								//read the head 2 minimum temperature
//					break;
//
//				case 5:
//					TempData4=SHG1MinTempRead();									//minimumhead temperature SHG1
//					break;
//
//				case 6:
//					TempData4=THG1MinTempRead();									//minimumhead temperature THG1
//					break;
//
//				case 7:
//					TempData4=SHG2MinTempRead();									//minimumhead temperature SHG2
//					break;
//
//				case 8:
//					TempData4=THG2MinTempRead();									//minimumhead temperature THG2
//					break;
//
//				default:
//					return 0;													//indicate there is error
//			}
//
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempDatapointer,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;						//point to next char
//
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
//				return 1;														//indicate no ther operation is not required for responce the user
//			}
//
//			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;	//load the seprator
//
//			if(TempData4<0)
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';		//Load the negative
//				TempData4*=-1;										//convert to positive
//			}
//
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;						//point to next char
//
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
//				return 1;														//indicate no ther operation is not required for responce the user
//			}
//
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case HE:																//harmonic generator enable and disable
////		case he:																//harmonic generator enable and disable
//			UserTXPacket.PacketLen=1;											//point to parameter
//
//			if(UserRXPacket.ParaCount==1)										//no parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,8))	//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,8))	//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempDatapointer=(uint8_t)TempData2;								//get the harmonic generator address
//			}
//
//			else if(UserRXPacket.ParaCount==2)									//check that there is a parameter
//			{
//				if(CharToDecimal(&UserRXPacket.Parameter[1],USERSEPARATORCHAR,&TempData2,8))//convert to char to decimal
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempDatapointer=(uint8_t)TempData2;								//get the harmonic generator address
//				TempData3=BufferLength(&UserRXPacket.Parameter[1], USERSEPARATORCHAR);//get the length of the parameter
//
//				if(TempData3==0)												//check that 0 length parameter
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempData3+=2;													//point to parameter
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate there is error
//				}
//
//				switch(TempDatapointer)
//				{
////					case 1:
////						if(Head1MinTempChange((uint_t)TempData2)==0)			//load the head 1 minimum head temperature
////						{
////							return 0;											//indicate there is error
////						}
////						break;
////
////					case 2:
////						if(Head2MinTempChange((uint16_t)TempData2)==0)			//load the head 1 minimum head temperature
////						{
////							return 0;											//indicate there is error
////						}
////						break;
//
//					case 5:
//						if(EnSHG1CtrlStat((uint8_t)TempData2)==0)				//enable or disable the SHG1 ctrl
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					case 6:
//						if(EnTHG1CtrlStat((uint8_t)TempData2)==0)				//enable or disable the THG1 ctrl
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					case 7:
//						if(EnSHG2CtrlStat((uint8_t)TempData2)==0)				//enable or disable the SHG2 ctrl
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					case 8:
//						if(EnTHG2CtrlStat((uint8_t)TempData2)==0)				//enable or disable the THG2 ctrl
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					default:
//						return 0;												//indicate there is error
//				}
//
//			}
//
//			else
//			{
//				return 0;														//indicate there is error
//			}
//
//			switch(TempDatapointer)
//			{
////				case 1:
////					TempData=Head1MinTempRead();								//read the head 1 minimum temperature
////					break;
////
////				case 2:
////					TempData=Head2MinTempRead();								//read the head 2 minimum temperature
////					break;
//
//				case 5:
//					TempData=SHG1CtrlStatRead();								//read enable or disable the SHG1 ctrl
//					break;
//
//				case 6:
//					TempData=THG1CtrlStatRead();								//read enable or disable the THG1 ctrl
//					break;
//
//				case 7:
//					TempData=SHG2CtrlStatRead();								//read enable or disable the SHG2 ctrl
//					break;
//
//				case 8:
//					TempData=THG2CtrlStatRead();								//read enable or disable the THG2 ctrl
//					break;
//
//				default:
//					return 0;													//indicate there is error
//			}
//
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempDatapointer,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;						//point to next char
//
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
//				return 1;														//indicate no ther operation is not required for responce the user
//			}
//
//			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;	//load the seprator
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;						//point to next char
//
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
//				return 1;														//indicate no ther operation is not required for responce the user
//			}
//
//			return 1;															//indicate no ther operation is not required for responce the user
//
//
//		case ZR:																//Load the Max rate of change of temperature
////		case zr:																//Load the Max rate of change of temperature
//			UserTXPacket.PacketLen = 1;
//
//			if(UserRXPacket.ParaCount==1)
//			{
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXPreEndChar,&TempData2,8))	//Convert char to  decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXEndChar, &TempData2,8)		//Convert to char to deccimal
//#endif
//				{
//					return 0;													//Indicate there is error
//				}
//
//				TempDatapointer=(uint8_t)TempData2;								//Get the thermistor address
//			}
//
//			else if(UserRXPacket.ParaCount == 2)
//			{
//				if(CharToDecimal(&UserRXPacket.Parameter[1],USERSEPARATORCHAR,&TempData2,8))	//Convert char to  decimal
//				{
//					return 0;													//Indicate there is error
//				}
//
//				TempDatapointer=(uint8_t)TempData2;								//Get the thermistor address
//				TempData3 = BufferLength(&UserRXPacket.Parameter[1],USERSEPARATORCHAR);	//Get the length of the parameter
//
//				if(TempData3==0)
//				{
//					return 0;													//Indicate there is error
//				}
//				TempData3 += 2;
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3], UserRXPreEndChar,&TempData2,32))	//Convert char to  decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3], UserRXEndChar,&TempData2,32))		//Convert char to  decimal
//#endif
//				{
//					return 0;													//Indicate there is error
//				}
//
//				switch(TempDatapointer)
//				{
//					case 1:
//						Head1MaxRateTempChange(TempData2);						//set the maximum head1 rate of chang of temperature
//						break;
//
//					case 2:
//						Head2MaxRateTempChange(TempData2);						//set the maximum head1 rate of chang of temperature
//						break;
//
//					default:
//						return 0;												//Indicate there is error
//				}
//
//			}
//
//			else
//			{
//				return 0;														//Indicate there is error
//			}
//
//			switch(TempDatapointer)
//			{
//				case 1:
//					TempData2 = Head1MaxRateTempRead();							//Read the head 1 maximum rate of change of temperature
//					break;
//
//				case 2:
//					TempData2 = Head2MaxRateTempRead();							//Read the head 2 maximum rate of change of temperature
//					break;
//
//				default:
//					return 0;													//Indicate there is error
//			}
//
//			TempTXParameterPointer = DecimaltoChar((uint64_t)TempDatapointer,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//Convert to the decimal to char
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));	//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;	//Load the separator
//			TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen], (UserParameterSize - UserTXPacket.PacketLen - 2),0);	//Convert the decimal to char
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E, 300", (UserParameterSize - 3));	//Copy the data to the TX buffer
//				return 1;														//Indicate no other  operation is not required for response the user
//			}
//
//			return 1;															//Indicate no other operation is not required for response the user
//
//		case ER:																//Load the rate of change of temperature
////		case er:																//Load the rate of change of temperature
//			UserTXPacket.PacketLen = 1;
//
//			if(UserRXPacket.ParaCount==1)
//			{
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXPreEndChar,&TempData2,8))	//Convert char to  decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXEndChar, &TempData2,8)		//Convert to char to deccimal
//#endif
//				{
//					return 0;													//Indicate there is error
//				}
//
//				TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//				UserTXPacket.PacketLen += TempTXParameterPointer;				//Point to next char
//
//				if(TempTXParameterPointer == 0)									//Check that there is a error in the value
//				{
//					UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//					return 1;
//				}
//
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//
//				TempTXParameterPointer =ErrorDisplay(&UserTXPacket.Parameter[UserTXPacket.PacketLen],(uint8_t)TempData2,(UserParameterSize-UserTXPacket.PacketLen-2));//Load the error description
//
//				if(TempTXParameterPointer==0)
//				{
//					return 0;													//Indicate there is error
//				}
//
//				UserTXPacket.PacketLen+=TempTXParameterPointer;					//load the length of the TX parameter
//			}
//
//			else if(UserRXPacket.ParaCount == 0)
//			{
//				TempData3=ErrorDetectState();									//get the error in the syatem
//				TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//Convert to the decimal to char
//
//				if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//				{
//					UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));	//Copy the data to the TX Buffer
//					return 1;
//				}
//
//				UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//			}
//
//			else
//			{
//				return 0;														//Indicate there is error
//			}
//
//			return 1;															//Indicate no other operation is not required for response the user
//
//		case H1:																//Read the head1 temperature
////		case h1:																//Read the head1 temperature
//			if(UserRXPacket.ParaCount)											//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			TempData=Head1TemperatureRead();								//Read the head1 temperature
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);	//convert the decimal to char
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case H2:																//Read the head12temperature
////		case h2:																//Read the head12temperature
//			if(UserRXPacket.ParaCount)											//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			TempData=Head2TemperatureRead();								//Read the head2 temperature
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);	//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case X1:																//Read the SHG1 temperature
////		case x1:																//Read the SHG1 temperature
//			if(UserRXPacket.ParaCount)											//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			TempData4=SHG1TemperatureRead();									//Read the SHG1 temperature
//			UserTXPacket.PacketLen=1;
//			if(TempData4<0)
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';			//Load the negative
//				TempData4*=-1;													//convert to positive
//			}
//
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;
//
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
////			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case X2:																//Read the THG1 temperature
////		case x2:																//Read the THG1 temperature
//			if(UserRXPacket.ParaCount)											//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
////			TempData=TemperatureCenti(TEMP_THG1);								//Read the THG1 temperature
//			TempData4=THG1TemperatureRead();									//Read the THG1 temperature
//			UserTXPacket.PacketLen=1;
//
//			if(TempData4<0)
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';			//Load the negative
//				TempData4*=-1;													//convert to positive
//			}
//
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;
//
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
////			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case X3:																//Read the SHG2 temperature
////		case x3:																//Read the SHG2 temperature
//			if(UserRXPacket.ParaCount)											//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
////			TempData=TemperatureCenti(TEMP_SHG2);								//Read the SHG2 temperature
//			TempData4=SHG2TemperatureRead();									//Read the SHG2 temperature
//			UserTXPacket.PacketLen=1;
//
//			if(TempData4<0)
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';			//Load the negative
//				TempData4*=-1;													//convert to positive
//			}
//
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;
//
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
////			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case X4:																//Read the THG2 temperature
////		case x4:																//Read the THG2 temperature
//			if(UserRXPacket.ParaCount)											//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
////			TempData=TemperatureCenti(TEMP_THG2);								//Read the THG2 temperature
//			TempData4=THG2TemperatureRead();									//Read the THG2 temperature
//			UserTXPacket.PacketLen=1;
//
//			if(TempData4<0)
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';			//Load the negative
//				TempData4*=-1;													//convert to positive
//			}
//
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;
//
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
////			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case R1:																//Read the Rate head1 temperature
////		case r1:																//Read the Rate head1 temperature
//			if(UserRXPacket.ParaCount)											//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			TempData2=Head1RateTempRead();										//Read the head1 rate temperature
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case R2:																//Read the rate head12 temperature
////		case r2:																//Read the rate head12 temperature
//			if(UserRXPacket.ParaCount)											//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			TempData2=Head2RateTempRead();										//Read the head2 rate temperature
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case CT:																//Read the cavity temperature
////		case ct:																//Read the cavity temperature
//			UserTXPacket.PacketLen=1;											//load the init pointer for tx parameter
//
//			if(UserRXPacket.ParaCount)											//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			TempData4=CavityTempRead();											//Read the cavity temperature
//
//			if(TempData4<0)														//check that it is negetive temperature
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++]='-';			//assign -
//				TempData4*=-1;													//make to positive
//			}
//
//			else
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++]='+';			//assign +
//			}
//
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			UserTXPacket.PacketLen+=TempTXParameterPointer;									//load the length
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case CH:																//Read the cavity humidity
////		case ch:																//Read the cavity humidity
//			UserTXPacket.PacketLen=1;											//load the init pointer for tx parameter
//
//			if(UserRXPacket.ParaCount)											//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			TempData2=CavityHumiRead();											//Read the cavity humidty
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			UserTXPacket.PacketLen+=TempTXParameterPointer;						//load the length
//			return 1;															//indicate no ther operation is not required for responce the user
//
///*		case P1:																//Read the Pyro sensor 1 energy reading
//		case p1:																//Read the Pyro sensor 1 energy reading
//			UserTXPacket.PacketLen=1;											//load the init pointer for tx parameter
//
//			if(UserRXPacket.ParaCount)											//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			TempData3=PYRO1EnergyReading(&TempData2,&TempData5);				//Read energy data with index
//			TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Convert to the decimal to char
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], "E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//			TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Convert to the decimal to char
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], "E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//			TempTXParameterPointer = DecimaltoChar((uint64_t)TempData5,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Convert to the decimal to char
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], "E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case P2:																//Read the Pyro sensor 2 energy reading
//		case p2:																//Read the Pyro sensor 2 energy reading
//			UserTXPacket.PacketLen=1;											//load the init pointer for tx parameter
//
//			if(UserRXPacket.ParaCount)											//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			TempData3=PYRO2EnergyReading(&TempData2,&TempData5);				//Read energy data with index
//			TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Convert to the decimal to char
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], "E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//			TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Convert to the decimal to char
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], "E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//			TempTXParameterPointer = DecimaltoChar((uint64_t)TempData5,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Convert to the decimal to char
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], "E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			return 1;															//indicate no ther operation is not required for responce the user
//*/
//		case P3:																//Read the Pyro sensor 3 energy reading
////		case p3:																//Read the Pyro sensor 3 energy reading
//			UserTXPacket.PacketLen=1;											//load the init pointer for tx parameter
//
//			if(UserRXPacket.ParaCount)											//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			TempData3=PYRO3EnergyReading(&TempData2,&TempData5);				//Read energy data with index
//			TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//			TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//			TempTXParameterPointer = DecimaltoChar((uint64_t)TempData5,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case P4:																//Read the Pyro sensor 4 energy reading
////		case p4:																//Read the Pyro sensor 4 energy reading
//			UserTXPacket.PacketLen=1;											//load the init pointer for tx parameter
//
//			if(UserRXPacket.ParaCount)											//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			TempData3=PYRO4EnergyReading(&TempData2,&TempData5);				//Read energy data with index
//			TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//			TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//			TempTXParameterPointer = DecimaltoChar((uint64_t)TempData5,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case EB:																//Error reset
////		case eb:																//Error reset
//			if(UserRXPacket.ParaCount!=0)										//check that no parameter
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			if(ErrorReset())													//reset the error
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			UserTXPacket.PacketLen=0;											//indicate that number of parameter char
//			return 1;															//return the success status
//
//		case QE:																//Enable the Q trig signal
////		case qe:																//Enable the Q trig signal
//			if(UserRXPacket.ParaCount>1)										//check that more parameter
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if (UserRXPacket.ParaCount==1)									//one parameter
//			{
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,8))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,8))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				if(SetQTrigEn((uint8_t)TempData2)==0)								//set q trigger enable stat
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//			}
//
//			UserTXPacket.Parameter[1]=ReadQTrigEnState()+'0';					//send to Q trigger enable state
//			UserTXPacket.PacketLen=2;											//indicate that number of parameter char
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case C1:																//load the set SHG1 Temperature
////		case c1:																//load the set SHG1 Temperature
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				if(SHG1SetTempChange((uint16_t)TempData2)==0)					//load the period
//				{
//					return 0;													//indicate there is error
//				}
//			}
//
//			TempData4=SHG1SetTempRead();											//Read the Set temperature
//			UserTXPacket.PacketLen=1;
//			if(TempData4<0)
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';			//Load the negative
//				TempData4*=-1;													//convert to positive
//			}
//
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
////			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;
//
//		case C2:																//load the set THG1 Temperature
////		case c2:																//load the set THG1 Temperature
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				if(THG1SetTempChange((uint16_t)TempData2)==0)					//load the period
//				{
//					return 0;													//indicate there is error
//				}
//			}
//
//			TempData4=THG1SetTempRead();										//Read the Set temperature
//			UserTXPacket.PacketLen=1;
//			if(TempData4<0)
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';			//Load the negative
//				TempData4*=-1;													//convert to positive
//			}
//
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
////			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;
//
//		case C3:																//load the set SHG2 Temperature
////		case c3:																//load the set SHG2 Temperature
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				if(SHG2SetTempChange((uint16_t)TempData2)==0)					//load the period
//				{
//					return 0;													//indicate there is error
//				}
//			}
//
//			TempData4=SHG2SetTempRead();											//Read the Set temperature
//			UserTXPacket.PacketLen=1;
//			if(TempData4<0)
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';			//Load the negative
//				TempData4*=-1;													//convert to positive
//			}
//
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
////			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;
//
//		case C4:																//load the set THG2 Temperature
////		case c4:																//load the set THG2 Temperature
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				if(THG2SetTempChange((uint16_t)TempData2)==0)					//load the period
//				{
//					return 0;													//indicate there is error
//				}
//			}
//
//			TempData4=THG2SetTempRead();										//Read the Set temperature
//			UserTXPacket.PacketLen=1;
//			if(TempData4<0)
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';			//Load the negative
//				TempData4*=-1;													//convert to positive
//			}
//
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
////			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;
//
//		case TM:																//Load the cavity max temperature
////		case tm:																//Load the cavity max temperature
//			UserTXPacket.PacketLen = 1;											//Tx parameter start point
//
//			if(UserRXPacket.ParaCount>1)
//			{
//				return 0;														//Indicate there is error
//			}
//
//			else if(UserRXPacket.ParaCount==1)
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[2], UserRXPreEndChar,&TempData2,32))//Convert char to  decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[2], UserRXEndChar, &TempData2,32)//Convert to char to deccimal
//#endif
//				{
//					return 0;													//Indicate there is error
//				}
//
//				TempData4=(int32_t)TempData2;									//load the value in buffer
//
//				if(UserRXPacket.Parameter[1]=='-')								//check that temperature is negative
//				{
//					TempData4*=-1;												//create the negative value
//				}
//
//				else if(UserRXPacket.Parameter[1]!='+')							//check there is wrong char
//				{
//					return 0;													//Indicate there is error
//				}
//
//				if(CavityMaxTempChange(TempData4)==0)							//load the Max temperature
//				{
//					return 0;													//Indicate there is error
//				}
//
//			}
//
//			TempData4=CavityMaxTempRead();										//Read the cavity Max temperature
//
//			if(TempData4<0)														//check that it is negetive temperature
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++]='-';			//assign -
//				TempData4*=-1;													//make to positive
//			}
//
//			else
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++]='+';			//assign +
//			}
//
//			TempData3=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//			UserTXPacket.PacketLen+=TempData3;									//load the length
//			return 1;															//Indicate no other operation is not required for response the user
//
//		case TL:																//Load the cavity min temperature
////		case tl:																//Load the cavity min temperature
//			UserTXPacket.PacketLen = 1;											//Tx parameter start point
//
//			if(UserRXPacket.ParaCount>1)
//			{
//				return 0;														//Indicate there is error
//			}
//
//			else if(UserRXPacket.ParaCount==1)
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[2], UserRXPreEndChar,&TempData2,32))//Convert char to  decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[2], UserRXEndChar, &TempData2,32)//Convert to char to deccimal
//#endif
//				{
//					return 0;													//Indicate there is error
//				}
//
//				TempData4=(int32_t)TempData2;									//load the value in buffer
//
//				if(UserRXPacket.Parameter[1]=='-')								//check that temperature is negative
//				{
//					TempData4*=-1;												//create the negative value
//				}
//
//				else if(UserRXPacket.Parameter[1]!='+')							//check there is wrong char
//				{
//					return 0;													//Indicate there is error
//				}
//
//				if(CavityMinTempChange(TempData4)==0)							//load the Min temperature
//				{
//					return 0;													//Indicate there is error
//				}
//
//			}
//
//			TempData4=CavityMinTempRead();										//Read the cavity Min temperature
//
//			if(TempData4<0)														//check that it is negetive temperature
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++]='-';			//assign -
//				TempData4*=-1;													//make to positive
//			}
//
//			else
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++]='+';			//assign +
//			}
//
//			TempData3=DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//			UserTXPacket.PacketLen+=TempData3;									//load the length
//			return 1;															//Indicate no other operation is not required for response the user
//
//		case HM:																//Load the cavity Maximim Humidity
////		case hm:																//Load the cavity Maximim Humidity
//			UserTXPacket.PacketLen = 1;											//Tx parameter start point
//
//			if(UserRXPacket.ParaCount>1)
//			{
//				return 0;														//Indicate there is error
//			}
//
//			else if(UserRXPacket.ParaCount==1)
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXPreEndChar,&TempData2,32))	//Convert char to  decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXEndChar, &TempData2,32)		//Convert to char to deccimal
//#endif
//				{
//					return 0;													//Indicate there is error
//				}
//
//				if(CavityMaxHumidityChange(TempData2)==0)						//load the Max humidity
//				{
//					return 0;													//Indicate there is error
//				}
//
//			}
//
//			TempData2=CavityMaxHumidityRead();									//Read the cavity Max humidity
//			TempData3=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//			UserTXPacket.PacketLen+=TempData3;									//load the length
//			return 1;															//Indicate no other operation is not required for response the user
//
//		case HL:																//Load the cavity Minimim Humidity
////		case hl:																//Load the cavity Minimim Humidity
//			UserTXPacket.PacketLen = 1;											//Tx parameter start point
//
//			if(UserRXPacket.ParaCount>1)
//			{
//				return 0;														//Indicate there is error
//			}
//
//			else if(UserRXPacket.ParaCount==1)
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXPreEndChar,&TempData2,32))	//Convert char to  decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXEndChar, &TempData2,32)		//Convert to char to deccimal
//#endif
//				{
//					return 0;													//Indicate there is error
//				}
//
//				if(CavityMinHumidityChange(TempData2)==0)						//load the Min humidity
//				{
//					return 0;													//Indicate there is error
//				}
//
//			}
//
//			TempData2=CavityMinHumidityRead();									//Read the cavity Min humidity
//			TempData3=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//			UserTXPacket.PacketLen+=TempData3;									//load the length
//			return 1;															//Indicate no other operation is not required for response the user
//
//		case WD:																//Watch dog timer
////		case wd:																//Watch dog timer
//			UserTXPacket.PacketLen = 1;											//Tx parameter start point
//
//			if(UserRXPacket.ParaCount>1)
//			{
//				return 0;														//Indicate there is error
//			}
//
//			else if(UserRXPacket.ParaCount==1)
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXPreEndChar,&TempData2,32))//Convert char to  decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXEndChar, &TempData2,32)//Convert to char to deccimal
//#endif
//				{
//					return 0;													//Indicate there is error
//				}
//
//				if(UserInterfaceWDTOutMax<TempData2)							//check that user wDT  more than maximum
//				{
//					return 0;													//Indicate there is error
//				}
//
//				UserIntfWDTPeriod=TempData2*1000;								//load the User interface WDT time out in ms
//				EEPROMRAMWrite(USERINTFWDTADDR,UserIntfWDTPeriod);				//load the User interface WDT time out to EEPROM RAM array
//			}
//
//			TempData2=UserIntfWDTPeriod/1000;									//Read the User interface WDT time out in s
//			TempData3=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//			UserTXPacket.PacketLen+=TempData3;									//load the length
//			return 1;															//Indicate no other operation is not required for response the user
//
//		case ES:																//Error status bit
////		case es:																//Error status bit
//			UserTXPacket.PacketLen = 1;
//			if(UserRXPacket.ParaCount!=0)
//			{
//				return 0;														//Indicate there is error
//			}
//
//			TempTXParameterPointer =ErrorStateRegDisplay(&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Load the error status
//
//			if(TempTXParameterPointer == 0)									//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//
//			return 1;															//Indicate no other operation is not required for response the user
//
//		case EW:																//Error status bit
////		case ew:																//Error status bit
//			UserTXPacket.PacketLen = 1;
//			if(UserRXPacket.ParaCount!=0)
//			{
//				return 0;														//Indicate there is error
//			}
//
//			TempTXParameterPointer =ErrorServiceRegDisplay(&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Load the error status
//
//			if(TempTXParameterPointer == 0)									//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//
//			return 1;															//Indicate no other operation is not required for response the user
//
//		case LB:																//Bulk command
////		case lb:																//Bulk command
//			UserTXPacket.PacketLen = 1;											//point to first tx char
//			if(UserRXPacket.ParaCount==1)
//			{
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXPreEndChar,&TempData5,8))//Convert char to  decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXEndChar, &TempData5,8)//Convert to char to deccimal
//#endif
//				{
//					return 0;													//Indicate there is error
//				}
//
//				switch(TempData5)
//				{
//					case 1:
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData5,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempData3=ReadSystemMode();								//Read the system mode
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempTXParameterPointer =ErrorStateRegDisplay(&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Load the error status
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempTXParameterPointer =ErrorServiceRegDisplay(&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Load the error status
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
////						TempData3=ShutterSenStatus();							//Read the shutter sen status
//						TempData3=ReadProcessShutterSenState();
//
//						if(TempData3>1)
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempData3=ReadQTrigEnState();							//Read the Q trigger status
//
//						if(TempData3>1)
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempData3=PYRO3EnergyReading(&TempData2,&TempData5);	//Read energy data with index
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempData3=PYRO4EnergyReading(&TempData2,&TempData5);	//Read energy data with index
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
////						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
////						TempData2=PYRO1EnergyOnly();							//Read the Pyro1
////						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Convert to the decimal to char
////						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
////
////						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
////						{
////							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], "E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
////							return 1;
////						}
////
////						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
////						TempData2=PYRO2EnergyOnly();							//Read the Pyro2
////						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Convert to the decimal to char
////						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
////
////						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
////						{
////							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], "E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
////							return 1;
////						}
////
////						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
////						TempData2=PYRO3EnergyAvgOnly();							//Read the Pyro3
////						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Convert to the decimal to char
////						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
////
////						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
////						{
////							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], "E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
////							return 1;
////						}
////
////						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
////						TempData2=PYRO4EnergyOnly();							//Read the Pyro4
////						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));//Convert to the decimal to char
////						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
////
////						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
////						{
////							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], "E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
////							return 1;
////						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempData6=ReadQtrigCount();								//Read the Q count
//						TempTXParameterPointer = DecimaltoChar(TempData6,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempData2=SystemTickCnt();								//Read the system tick time in 1ms
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						break;
//
//					case 4:
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData5,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempData=Head1TemperatureRead();					//Read the head1 temperature
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempData=Head2TemperatureRead();					//Read the head2 temperature
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempData4=SHG1TemperatureRead();					//Read the SHG1 temperature
//
//						if(TempData4<0)
//						{
//							UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';//Load the negative
//							TempData4*=-1;										//convert to positive
//						}
//
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
////						TempData=TemperatureCenti(TEMP_THG1);					//Read the THG1 temperature
//						TempData4=THG1TemperatureRead();						//Read the THG1 temperature
//
//						if(TempData4<0)
//						{
//							UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';//Load the negative
//							TempData4*=-1;										//convert to positive
//						}
//
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
////						TempData=TemperatureCenti(TEMP_SHG2);					//Read the SHG2 temperature
//						TempData4=SHG2TemperatureRead();						//Read the SHG2 temperature
//
//						if(TempData4<0)
//						{
//							UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';//Load the negative
//							TempData4*=-1;										//convert to positive
//						}
//
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
////						TempData=TemperatureCenti(TEMP_THG2);					//Read the THG2 temperature
//						TempData4=THG2TemperatureRead();						//Read the THG2 temperature
//
//						if(TempData4<0)
//						{
//							UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '-';//Load the negative
//							TempData4*=-1;										//convert to positive
//						}
//
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempData4=CavityTempRead();								//Read the cavity temperature
//						if(TempData4<0)											//check that it is negetive temperature
//						{
//							UserTXPacket.Parameter[UserTXPacket.PacketLen++]='-';//assign -
//							TempData4*=-1;										//make to positive
//						}
//
//						else
//						{
//							UserTXPacket.Parameter[UserTXPacket.PacketLen++]='+';//assign +
//						}
//
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData4,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempData2=Head1RateTempRead();							//Read the head1 rate temperature
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempData2=Head2RateTempRead();							//Read the head2 rate temperature
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempData2=CavityHumiRead();								//Read the cavity humidty
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));	//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//						TempData2=SystemTickCnt();								//Read the system tick time in 1ms
//						TempTXParameterPointer = DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//Convert to the decimal to char
//						UserTXPacket.PacketLen += TempTXParameterPointer;		//Point to next char
//
//						if(TempTXParameterPointer == 0)							//Check that there is a error in the value
//						{
//							UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));//Copy the data to the TX Buffer
//							return 1;
//						}
//
//						break;
//
//
//					default:
//						return 0;												//return command is wrong
//				}
//
//				return 1;
//			}
//
//			return 0;															//return command is wrong
//
//		case MN:																//Monitering command
////		case mn:																//Monitering command
//			UserTXPacket.PacketLen = 1;											//point to first tx char
//			if(UserRXPacket.ParaCount==2)
//			{
//				if(CharToDecimal(&UserRXPacket.Parameter[1],USERSEPARATORCHAR,&TempData2,32))//convert to char to decimal
//				{
//					return 0;													//indicate there is error
//				}
//
//				MonDataMask=TempData2;											//get the mask of the monitering data
//
//				if(MonDataMask==0)												//check mask is 0
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempData3=BufferLength(&UserRXPacket.Parameter[1], USERSEPARATORCHAR);//get the length of the parameter
//
//				if(TempData3==0)												//check that 0 length parameter
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempData3+=2;													//point to parameter
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3], UserRXPreEndChar,&TempData5,32))//Convert char to  decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3], UserRXEndChar, &TempData5,32)//Convert to char to deccimal
//#endif
//				{
//					return 0;													//Indicate there is error
//				}
//
//				if(TempData5==0)												//check that wrong param
//				{
//					return 0;
//				}
//
//				MonReadCount=TempData5;
//				return MonDataTX;
//			}
//
//			return 0;															//return command is wrong
//
//		case MD:																//Load The mode
////		case md:																//Load The mode
//			UserTXPacket.PacketLen=1;											//point to parameter
//
//			if(UserRXPacket.ParaCount>1)										//wrong number of parameter
//			{
//				return 0;														//
//			}
//
//			if(UserRXPacket.ParaCount==1)										//one parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,8))	//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,8))	//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempDatapointer=(uint8_t)TempData2;								//load the mode number
//
//				switch(TempDatapointer)
//				{
//					case 0:														//mode 0
//						if(SetSystemMode(0))											//set the mode to 0
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					case 3:
//						if(SetSystemMode(3))											//set the mode to 3
//						{
//							return 0;											//indicate there is error
//						}
//						break;
//
//					default:
//						return 0;												//indicate there is error
//				}
//
//			}
//
//			TempDatapointer=ReadSystemMode();											//get the mode number
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempDatapointer,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;						//point to next char
//
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
//				return 1;														//indicate no ther operation is not required for responce the user
//			}
//
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case M0:																//go to mode 0
////		case m0:																//go to mode 0
//			if(UserRXPacket.ParaCount==0)										//check that no parameter
//			{
//				UserTXPacket.PacketLen=0;										//indicate that number of parameter char
//				if(SetSystemMode(0)==0)												//set the mode to 0
//				{
//					return 1;													//indicate there is error
//				}
//			}
//
//			return 0;
//
//		case M3:																//go to mode 3
////		case m3:																//go to mode 3
//			if(UserRXPacket.ParaCount==0)										//check that no parameter
//			{
//				UserTXPacket.PacketLen=0;										//indicate that number of parameter char
//				if(SetSystemMode(3)==0)												//set the mode to 3
//				{
//					return 1;													//indicate there is error
//				}
//			}
//
//			return 0;
//
//		case WE:																//write the data to the eeprom
////		case we:																//write the data to the eeprom
//			UserTXPacket.PacketLen=1;											//load the start loacation od the data send
//
//			if(UserRXPacket.ParaCount == 2)										//check there is 2 parameter
//			{
//
//				if(CharToDecimal(&UserRXPacket.Parameter[1],USERSEPARATORCHAR,&TempData2,16))//convert to char to decimal for the address
//				{
//					return 0;													//indicate there is error in convertion
//				}
//
//				TempData = (uint16_t)TempData2;									//Get the eeprom memory location
//				TempData3=BufferLength(&UserRXPacket.Parameter[1], USERSEPARATORCHAR);//get the length of the memory loation
//
//				if(TempData3==0)												//check that 0 length parameter
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempData3 += 2;													//point to next parameter
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXPreEndChar,&TempData2,32))//convert to char to decimal for data
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXEndChar,&TempData2,32))//convert to char to decimal  for data
//#endif
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempData3=EEPROMWrite(TempData, &TempData2);					//write the dat to the eeprom
//
//				if(TempData3==0)												//process sucess
//				{
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//						return 1;												//indicate no ther operation is not required for responce the user
//					}
//
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0); //convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//						return 1;												//indicate no ther operation is not required for responce the user
//					}
//				}
//
//				else
//				{
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]='E';		//error state
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//						return 1;												//indicate no ther operation is not required for responce the user
//					}
//				}
//
//				return 1;
//			}
//
//			return 0;															//return wrong command
//
//		case RE:																//Reading EEPROM
////		case re:																//Reading EEPROM
//			UserTXPacket.PacketLen=1;											//load the start loacation od the data send
//
//			if(UserRXPacket.ParaCount == 1)										//check that address is avaliable
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal for data
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal  for data
//#endif
//				{
//					return 0;													//return wrong command
//				}
//
//				TempData = (uint16_t)TempData2;									//get the address
//				TempData3=EEPROMRead(TempData, &TempData2);						//read the EEprom
//
//				if(TempData3==0)												//check there is no error
//				{
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//						return 1;												//indicate no ther operation is not required for responce the user
//					}
//
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//						return 1;												//indicate no ther operation is not required for responce the user
//					}
//				}
//
//				else
//				{
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]='E';		//error state
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//						return 1;												//indicate no ther operation is not required for responce the user
//					}
//
//					if((TempData3==2)||(TempData3==3))
//					{
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//						TempTXParameterPointer=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0); //convert the decimal to char
//						UserTXPacket.PacketLen+=TempTXParameterPointer;			//point to next char
//
//						if(TempTXParameterPointer==0)							//check that there is a error in the value
//						{
//							UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//							return 1;											//indicate no ther operation is not required for responce the user
//						}
//
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//						TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0); //convert the decimal to char
//						UserTXPacket.PacketLen+=TempTXParameterPointer;			//point to next char
//
//						if(TempTXParameterPointer==0)							//check that there is a error in the value
//						{
//							UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//							return 1;											//indicate no ther operation is not required for responce the user
//						}
//					}
//				}
//			}
//
//			else
//			{
//				return 0;														//return wrong command
//			}
//
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case QC:																//Read Q switch count
////		case qc:																//Read Q switch count
//			UserTXPacket.PacketLen=1;											//load the start loacation to the data send
//
//			if(UserRXPacket.ParaCount)											//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			TempData6=ReadQtrigCount();											//Read the Q count
//			TempTXParameterPointer=DecimaltoChar(TempData6,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;
//
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case QR:																//Reset the Q count
////		case qr:																//Reset the Q count
//			//UserTXPacket.PacketLen = 1;											//point the first char
//			if(UserRXPacket.ParaCount==0)										//check that no parameter
//			{
//				QShotReset();													//reset the q trigger
//				UserTXPacket.PacketLen=0;										//indicate that number of parameter char
//				return 1;														//return the success status
//			}
//			return 0;															//return command is wrong
//
//		case MO:
//		case AE:
//		case ND:
//		case ET:
//		case PS:
//		case CR:
//			UserTXPacket.PacketLen=1;											//point to parameter
//			if(UserRXPacket.ParaCount==0)										//check that no parameter
//			{
//				return 0;														//indicate wrong cmd
//			}
//
//			else if(UserRXPacket.ParaCount==1)										//check that one parameter
//			{
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,8))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,8))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate wrong cmd
//				}
//
//#ifdef  UserRXPreEndChar
//				TempDatapointer = BufferLength(&UserRXPacket.Parameter[1],UserRXPreEndChar);//Get the length of the parameter
//#else
//				TempDatapointer = BufferLength(&UserRXPacket.Parameter[1],UserRXEndChar);//Get the length of the parameter
//#endif
//			}
//
//			else
//			{
//				if(CharToDecimal(&UserRXPacket.Parameter[1],USERSEPARATORCHAR,&TempData2,8))//Convert char to  decimal
//				{
//					return 0;													//Indicate there is error
//				}
//
//				TempDatapointer = BufferLength(&UserRXPacket.Parameter[1],USERSEPARATORCHAR);//Get the length of the parameter
//			}
//
//			if(TempDatapointer==0)												//check that buffer length calculation has problem
//			{
//				return 0;														//Indicate there is error
//			}
//
//			UserRXPacket.Parameter[TempDatapointer--]=UserRXPacket.CMD[1];		//load the second char for device interface
//			UserRXPacket.Parameter[TempDatapointer]=UserRXPacket.CMD[0];		//load the first char for device interface
//
//#ifdef  UserRXPreEndChar
//			TempData3 = BufferLength(&UserRXPacket.Parameter[TempDatapointer],UserRXPreEndChar);//Get the length of the parameter
//#else
//			TempData3 = BufferLength(&UserRXPacket.Parameter[TempDatapointer],UserRXEndChar);//Get the length of the parameter
//#endif
//
//			if(TempData3==0)													//check that buffer length calculation has problem
//			{
//				return 0;														//Indicate there is error
//			}
//
//			switch(TempData2)
//			{
//				case PYRO3Address:															//pyro 3 communication
//					TempData=PYRO3CmdSendInit(&UserRXPacket.Parameter[TempDatapointer],TempData3);//init the communication
//					if(TempData==0)												//check that initalization is not problem
//					{
//						return PYRO3ComWait;									//wait for the PYRo3 communication
//					}
//
//					break;
//
//				case PYRO4Address:															//pyro 4 communication
//					TempData=PYRO4CmdSendInit(&UserRXPacket.Parameter[TempDatapointer],TempData3);//init the communication
//					if(TempData==0)												//check that initalization is not problem
//					{
//						return PYRO4ComWait;									//wait for the PYRo4 communication
//					}
//
//					break;
//
//				default:
//					return 0;
//			}
//
//			TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//			UserTXPacket.PacketLen+=TempTXParameterPointer;						//point to next char
//
//			if(TempTXParameterPointer==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
//				return 1;														//indicate no ther operation is not required for responce the user
//			}
//
//			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//
//			if(TempData==1)														//check that buffer overflow error
//			{
//				TempTXParameterPointer = CharCopy(&UserTXPacket.Parameter[UserTXPacket.PacketLen], (uint8_t*)"E, 312", (UserParameterSize-UserTXPacket.PacketLen-2));//Copy the data to the TX buffer
//				if(TempTXParameterPointer==0)										//check that there is a error in the value
//				{
//					UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
//					return 1;														//indicate no ther operation is not required for responce the user
//				}
//
//				UserTXPacket.PacketLen+=TempTXParameterPointer;
//				return 1;
//			}
//
//			else if(TempData==2)												//check busy
//			{
//				TempTXParameterPointer = CharCopy(&UserTXPacket.Parameter[UserTXPacket.PacketLen], (uint8_t*)"E, 308", (UserParameterSize-UserTXPacket.PacketLen-2));//Copy the data to the TX buffer
//				if(TempTXParameterPointer==0)										//check that there is a error in the value
//				{
//					UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));	//copy the data to the TX buffer
//					return 1;														//indicate no ther operation is not required for responce the user
//				}
//
//				UserTXPacket.PacketLen+=TempTXParameterPointer;
//				return 1;
//			}
//
//			return 0;															//return command is wrong
//
//		case PR:																//Programming mode
////		case pr:																//Programming mode
//			if(UserRXPacket.ParaCount==0)										//check that no parameter
//			{
//				UserTXPacket.PacketLen=0;										//start location
//				TempData3=BootStartConditionCheck();							//boot operation can start
//
//				if(TempData3==0)
//				{
//					asm("CPSID i");												//disable the interrupt
//					NVIC_SetVTOR(FLASH_CONFIG_USER_CODE_AREA_START);			//remap the interrupt verctor
//					asm("CPSIE i");												//enable the interrupt
//					TempData3=BootInit();										//boot initiat
//				}
//
//				if(TempData3)												//check the process success
//				{
//					UserTXPacket.PacketLen++;								//start location
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]='E';	//error state indiction
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;			//point to next char
//
//					if(TempTXParameterPointer==0)							//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,100",(UserParameterSize-3));//copy the data to the TX buffer
//					}
//
//					return 1;
//				}
//
//				return WaitReBoot;
//			}
//
//			return 0;															//return command is wrong
//
//		case BE:																//Boot location erase
////		case be:																//Boot location erase
//			if(UserRXPacket.ParaCount==0)										//check that no parameter
//			{
//				TempData3=FlashWriteReset();									//flash erase process
//				UserTXPacket.PacketLen=0;										//start location
//
//				if(TempData3)													//check the process success
//				{
//					UserTXPacket.PacketLen++;									//start location
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]='E';		//error state indiction
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,100",(UserParameterSize-3));//copy the data to the TX buffer
//					}
//				}
//
//				else
//				{
//					FlashWriteReset();
//				}
//
//				return 1;														//Indicate no other operation is not required for response the user
//
//			}
//
//			return 0;															//return command is wrong
//
////		case BB:																//Boot location Blank check
//////		case bb:																//Boot location Blank check
////			if(UserRXPacket.ParaCount==0)										//check that no parameter
////			{
////				TempData3=FlashProcess(FlashBlankOper);							//flash blanka check process
////				UserTXPacket.PacketLen=0;										//start location
////
////				if(TempData3)													//check the process success
////				{
////					UserTXPacket.PacketLen++;									//start location
////					UserTXPacket.Parameter[UserTXPacket.PacketLen++]='E';		//error state indiction
////					UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
////					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
////					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
////
////					if(TempTXParameterPointer==0)								//check that there is a error in the value
////					{
////						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],"E,100",(UserParameterSize-3));//copy the data to the TX buffer
////					}
////				}
////
////				return 1;														//Indicate no other operation is not required for response the user
////
////			}
////
////			return 0;															//return command is wrong
//
//		case BR:																//Boot location read
////		case br:																//Boot location read
//			if(UserRXPacket.ParaCount==0)										//check that no parameter
//			{
//				ContinuesReadStart(BootCode);									//start the continues reading
//				return FlashReadTX;
//			}
//
//			return 0;															//return command is wrong
//
//		case FR:																//User location read
////		case fr:																//User location read
//			if(UserRXPacket.ParaCount==0)										//check that no parameter
//			{
//				ContinuesReadStart(UserCode);									//start the continues reading
//				return FlashReadTX;
//			}
//
//			return 0;															//return command is wrong
//
//		case BW:																//firmware write
////		case bw:																//firmware write
//			if(UserRXPacket.ParaCount==1)										//no parameter
//			{
//#ifdef	UserRXPreEndChar
//				TempData3=FlashWrite(&UserRXPacket.Parameter[1], UserRXPreEndChar);//convert to char to decimal
//#else
//				TempData3=FlashWrite(&UserRXPacket.Parameter[1], UserRXEndChar);//convert to char to decimal
//#endif
//				UserTXPacket.PacketLen=0;										//start location
//				if(TempData3)													//check the process success
//				{
//					UserTXPacket.PacketLen++;									//start location
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]='E';		//error state indiction
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,100",(UserParameterSize-3));//copy the data to the TX buffer
//					}
//
//				}
//
//				return 1;
//			}
//
//			return 0;															//wrong command
//
//		case BV:																//Boot firmware Version
////		case bv:																//Boot firmware Version
//			if(UserRXPacket.ParaCount==0)										//no parameter
//			{
//				UserTXPacket.PacketLen=1;										//start location
//				TempData3=BootVerRead(&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-3),&TempDatapointer);//read the version
//
//				if(TempData3)													//check the process success
//				{
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]='E';		//error state indiction
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//					}
//				}
//
//				else
//				{
//					UserTXPacket.PacketLen+=TempDatapointer;					//packet length
//				}
//
//				return 1;
//			}
//
//			return 0;															//wrong command
//
////		case FV:																//User firmware Version
//////		case fv:																//User firmware Version
////			if(UserRXPacket.ParaCount==0)										//no parameter
////			{
////				UserTXPacket.PacketLen=1;										//start location
////				TempData3=BootVerRead(&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-3),UserVer);//read the version
////
////				if(TempData3)													//check the process success
////				{
////					UserTXPacket.Parameter[UserTXPacket.PacketLen++]='E';		//error state indiction
////					UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
////					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2));	//convert the decimal to char
////					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
////
////					if(TempTXParameterPointer==0)								//check that there is a error in the value
////					{
////						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],"E,300",(UserParameterSize-3));//copy the data to the TX buffer
////					}
////				}
////
////				else
////				{
////					UserTXPacket.PacketLen+=VerDataArraySize;					//packet length
////				}
////
////				return 1;
////			}
////
////			return 0;															//wrong command
//
//		case SN:																//Serial number
////		case sn:																//Serial number
//			UserTXPacket.PacketLen=1;											//load the start loacation od the data send
//
//			if(UserRXPacket.ParaCount == 1)										//check there is 1 parameter
//			{
//
//#ifdef	UserRXPreEndChar
//				TempData3=BufferLength(&UserRXPacket.Parameter[1], UserRXPreEndChar);//get the length of the memory loation
//#else
//				TempData3=BufferLength(&UserRXPacket.Parameter[1], UserRXEndChar);//get the length of the memory loation
//#endif
//				if(TempData3!=2)												//check parameter size is 2
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempData=CMDCONCATANATE(UserRXPacket.Parameter[1],UserRXPacket.Parameter[2]);//get the command
//			}
//
//			else if(UserRXPacket.ParaCount == 2)										//check there is 2 parameter
//			{
//				TempData3=BufferLength(&UserRXPacket.Parameter[1], USERSEPARATORCHAR);//get the length of the memory loation
//
//				if(TempData3!=2)												//check parameter size is 2
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempData=CMDCONCATANATE(UserRXPacket.Parameter[1],UserRXPacket.Parameter[2]);//get the command
//
//				TempData3 += 2;													//point to next parameter
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXPreEndChar,&TempData2,32))//convert to char to decimal for data
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXEndChar,&TempData2,32))//convert to char to decimal  for data
//#endif
//				{
//					return 0;													//indicate there is error
//				}
//
//				switch(TempData)
//				{
//					case PowerSupply:																//power supply serial number
//						TempData3=EEPROMWrite(SYSPWRSPSERIALNUMADDR, &TempData2);					//write the dat to the eeprom
//						break;
//
//					case LaserHead:																	//laser head serial number
//						TempData3=EEPROMWrite(SYSHEADSERIALNUMADDR, &TempData2);					//write the dat to the eeprom
//						break;
//
//					default:
//						return 0;
//				}
//
//				if(TempData3)																		//process sucess
//				{
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]='E';		//error state
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//					}
//
//					return 1;												//indicate no ther operation is not required for responce the user
//				}
//			}
//
//			else if(UserRXPacket.ParaCount == 0)										//check there is 0 parameter
//			{
//				TempData=0;
//			}
//
//			else
//			{
//				return 0;																//indicate error command
//			}
//
//			switch(TempData)
//			{
//				case PowerSupply:																		//power supply serial number
//					TempData3=EEPROMRead(SYSPWRSPSERIALNUMADDR, &TempData2);							//read the EEprom
//					break;
//
//				case LaserHead:																			//laser head serial number
//					TempData3=EEPROMRead(SYSHEADSERIALNUMADDR, &TempData2);								//read the EEprom
//					break;
//
//				case 0:
//					TempData3=EEPROMRead(SYSPWRSPSERIALNUMADDR, &TempData5);							//read the power supply
//					if(TempData3)																		//check there is no error
//					{
//						break;
//					}
//
//					TempData3=EEPROMRead(SYSHEADSERIALNUMADDR, &TempData2);							//read the power supply
//					break;
//
//				default:
//					return 0;
//			}
//
//			if(TempData3==0)												//check there is no error
//			{
//				if(TempData)																				//check that address is specified
//				{
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=(uint8_t)(TempData>>8);				//load the serila address
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=(uint8_t)(TempData);
//				}
//
//				else
//				{
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData5,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),4);//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//						return 1;												//indicate no ther operation is not required for responce the user
//					}
//				}
//
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++]=USERSEPARATORCHAR;//load the seprator
//
//				TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),4);//convert the decimal to char
//				UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//				if(TempTXParameterPointer==0)								//check that there is a error in the value
//				{
//					UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//					return 1;												//indicate no ther operation is not required for responce the user
//				}
//			}
//
//			else
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++]='E';		//error state
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//				TempTXParameterPointer=DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//				UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//				if(TempTXParameterPointer==0)								//check that there is a error in the value
//				{
//					UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//					return 1;												//indicate no ther operation is not required for responce the user
//				}
//			}
//
//			return 1;															//indicate no ther operation is not required for responce the user
//
//
//		case OD:																//Optimum data
//			UserTXPacket.PacketLen=1;											//load the start loacation od the data send
//
//			if(UserRXPacket.ParaCount == 1)										//check there is 1 parameter
//			{
//
//#ifdef	UserRXPreEndChar
//				TempData3=BufferLength(&UserRXPacket.Parameter[1], UserRXPreEndChar);//get the length of the memory loation
//#else
//				TempData3=BufferLength(&UserRXPacket.Parameter[1], UserRXEndChar);//get the length of the memory loation
//#endif
//				if(TempData3!=1)												//check parameter size is 1
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempData=UserRXPacket.Parameter[1];								//get the command
//			}
//
//			else if(UserRXPacket.ParaCount == 2)										//check there is 2 parameter
//			{
//				TempData3=BufferLength(&UserRXPacket.Parameter[1], USERSEPARATORCHAR);//get the length of the memory loation
//
//				if(TempData3!=1)												//check parameter size is 1
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempData=UserRXPacket.Parameter[1];								//get the command
//				TempData3 += 2;													//point to next parameter
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXPreEndChar,&TempData2,32))//convert to char to decimal for data
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3],UserRXEndChar,&TempData2,32))//convert to char to decimal  for data
//#endif
//				{
//					return 0;													//indicate there is error
//				}
//
//				switch(TempData)
//				{
//					case 'C':													//Optimum energy current
//						TempData3=EEPROMWrite(OPTIMUMENERGYCURRENT, &TempData2);//write the optimum laser energy current
//						break;
//
//					case 'Q':													//Optimum energy Q delay
//						TempData3=EEPROMWrite(OPTIMUMENERGYQDELAY, &TempData2);//write the optimum laser energy q delay
//						break;
//
//					case 'I':													//Optimum IR energy
//						TempData3=EEPROMWrite(OPTIMUMIRENERGY, &TempData2);		//write the optimum IR laser energy
//						break;
//
//					case 'S':													//Optimum SHG energy
//						TempData3=EEPROMWrite(OPTIMUMSHGENERGY, &TempData2);	//write the optimum SHG laser energy
//						break;
//
//					default:
//						return 0;
//				}
//
//				if(TempData3)													//process sucess
//				{
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=(uint8_t)TempData;//load type
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=USERSEPARATORCHAR;//load the seprator
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]='E';		//error state
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//					}
//
//					return 1;												//indicate no ther operation is not required for responce the user
//				}
//			}
//
//			else if(UserRXPacket.ParaCount == 0)										//check there is 0 parameter
//			{
//				TempData=0;
//			}
//
//			else
//			{
//				return 0;																//indicate error command
//			}
//
//			switch(TempData)
//			{
//				case 'C':														//Optimum laser energy current
//					TempData3=EEPROMRead(OPTIMUMENERGYCURRENT, &TempData2);		//read the EEprom
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=(uint8_t)TempData;//load type
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=USERSEPARATORCHAR;//load the seprator
//
//					if(TempData3==0)											//check there is no error
//					{
//						TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//						UserTXPacket.PacketLen+=TempTXParameterPointer;			//point to next char
//
//						if(TempTXParameterPointer==0)							//check that there is a error in the value
//						{
//							UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//							return 1;											//indicate no ther operation is not required for responce the user
//						}
//					}
//
//					break;
//
//				case 'Q':														//Optimum laser energy Q delay
//					TempData3=EEPROMRead(OPTIMUMENERGYQDELAY, &TempData2);		//read the EEprom
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=(uint8_t)TempData;//load type
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=USERSEPARATORCHAR;//load the seprator
//
//					if(TempData3==0)											//check there is no error
//					{
//						TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//						UserTXPacket.PacketLen+=TempTXParameterPointer;			//point to next char
//
//						if(TempTXParameterPointer==0)							//check that there is a error in the value
//						{
//							UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//							return 1;											//indicate no ther operation is not required for responce the user
//						}
//					}
//
//					break;
//
//				case 'I':														//Optimum IR energy
//					TempData3=EEPROMRead(OPTIMUMIRENERGY, &TempData2);			//read the EEprom
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=(uint8_t)TempData;//load type
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=USERSEPARATORCHAR;//load the seprator
//
//					if(TempData3==0)											//check there is no error
//					{
//						TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//						UserTXPacket.PacketLen+=TempTXParameterPointer;			//point to next char
//
//						if(TempTXParameterPointer==0)							//check that there is a error in the value
//						{
//							UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//							return 1;											//indicate no ther operation is not required for responce the user
//						}
//					}
//
//					break;
//
//				case 'S':														//Optimum SHG energy
//					TempData3=EEPROMRead(OPTIMUMSHGENERGY, &TempData2);			//read the EEprom
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=(uint8_t)TempData;//load type
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=USERSEPARATORCHAR;//load the seprator
//
//					if(TempData3==0)											//check there is no error
//					{
//						TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//						UserTXPacket.PacketLen+=TempTXParameterPointer;			//point to next char
//
//						if(TempTXParameterPointer==0)							//check that there is a error in the value
//						{
//							UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//							return 1;											//indicate no ther operation is not required for responce the user
//						}
//					}
//
//					break;
//
//				case 0:
//					TempData3=EEPROMRead(OPTIMUMENERGYCURRENT, &TempData2);		//optimum laser energy current
//					if(TempData3)												//check there is no error
//					{
//						UserTXPacket.PacketLen=1;
//						break;
//					}
//
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//						return 1;											//indicate no ther operation is not required for responce the user
//					}
//
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=USERSEPARATORCHAR;//load the seprator
//
//					TempData3=EEPROMRead(OPTIMUMENERGYQDELAY, &TempData2);		//optimum laser energy Q delay
//					if(TempData3)												//check there is no error
//					{
//						UserTXPacket.PacketLen=1;
//						break;
//					}
//
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//						return 1;											//indicate no ther operation is not required for responce the user
//					}
//
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=USERSEPARATORCHAR;//load the seprator
//
//					TempData3=EEPROMRead(OPTIMUMIRENERGY, &TempData2);			//optimum IR laser energy
//					if(TempData3)												//check there is no error
//					{
//						UserTXPacket.PacketLen=1;
//						break;
//					}
//
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//						return 1;											//indicate no ther operation is not required for responce the user
//					}
//
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=USERSEPARATORCHAR;//load the seprator
//
//					TempData3=EEPROMRead(OPTIMUMSHGENERGY, &TempData2);			//optimum SHG laser energy
//					if(TempData3)												//check there is no error
//					{
//						UserTXPacket.PacketLen=1;
//						break;
//					}
//
//					TempTXParameterPointer=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//					UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//
//					if(TempTXParameterPointer==0)								//check that there is a error in the value
//					{
//						UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//						return 1;											//indicate no ther operation is not required for responce the user
//					}
//
//					break;
//
//				default:
//					return 0;
//			}
//
//			if(TempData3)														//check there is error
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++]='E';		//error state
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//				TempTXParameterPointer=DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//				UserTXPacket.PacketLen+=TempTXParameterPointer;				//point to next char
//				if(TempTXParameterPointer==0)								//check that there is a error in the value
//				{
//					UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//					return 1;												//indicate no ther operation is not required for responce the user
//				}
//			}
//
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case ML:																//Model number
//			UserTXPacket.PacketLen=1;											//load the start loacation od the data send
//
//			if(UserRXPacket.ParaCount > 1)										//check that number of parameter is more
//			{
//				return 0;														//indicate error command
//			}
//
//			else if(UserRXPacket.ParaCount == 1)								//check there is 1 parameter
//			{
//
//#ifdef	UserRXPreEndChar
//				TempData3=BufferLength(&UserRXPacket.Parameter[1], UserRXPreEndChar);//get the length of the memory loation
//#else
//				TempData3=BufferLength(&UserRXPacket.Parameter[1], UserRXEndChar);//get the length of the memory loation
//#endif
//				if((TempData3==0)||(TempData3>60))								//check parameter size is correct
//				{
//					return 0;													//indicate there is error
//				}
//
//				TempData=MODELNO1;												//initialize the model numuber location
//				TempModelnum.IntData=0;											//reset the eeprom buffer
//				TempDatapointer=0;												//reset the parameter buffer
//				while(TempDatapointer<60)										//load data in the eeprom
//				{
//					if(TempDatapointer<TempData3)								//load only the avaliable data
//					{
//						TempModelnum.ByteArray[TempDatapointer%4]=UserRXPacket.Parameter[TempDatapointer+1];//load in the temp array
//					}
//					TempDatapointer++;											//point to next
//					if(TempDatapointer%4==0)									//check the word aligned
//					{
//						TempData5=EEPROMWrite(TempData, &TempModelnum.IntData);	//write the dat to the eeprom
//						if(TempData5)											//process sucess
//						{
//							UserTXPacket.Parameter[UserTXPacket.PacketLen++]='E';//error state
//							UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//							TempTXParameterPointer=DecimaltoChar((uint64_t)TempData5,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//							UserTXPacket.PacketLen+=TempTXParameterPointer;		//point to next char
//
//							if(TempTXParameterPointer==0)						//check that there is a error in the value
//							{
//								UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//							}
//
//							return 1;											//indicate no ther operation is not required for responce the user
//						}
//						TempModelnum.IntData=0;									//reset the parameter buffer
//						TempData++;												//point to next eeprom location
//					}
//				}
//
//			}
//
//			TempData=MODELNO1;													//initialize the model numuber location
//			for(TempDatapointer=0;TempDatapointer<60;TempDatapointer++)			//read data in the eeprom
//			{
//				if(TempDatapointer%4==0)										//check the word aligned
//				{
//					TempData5=EEPROMRead(TempData, &TempModelnum.IntData);		//read the EEprom
//					if(TempData5)												//process sucess
//					{
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++]='E';	//error state
//						UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//load the seprator
//						TempTXParameterPointer=DecimaltoChar((uint64_t)TempData5,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);//convert the decimal to char
//						UserTXPacket.PacketLen+=TempTXParameterPointer;			//point to next char
//
//						if(TempTXParameterPointer==0)							//check that there is a error in the value
//						{
//							UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//						}
//
//						return 1;												//indicate no ther operation is not required for responce the user
//					}
//
//					TempData++;													//point to next eeprom location
//				}
//
//				if(TempModelnum.ByteArray[TempDatapointer%4]!=0)				//check that string is over
//				{
//					UserTXPacket.Parameter[UserTXPacket.PacketLen++]=TempModelnum.ByteArray[TempDatapointer%4];//load in the tx array
//				}
//
//				else															//
//				{
//					break;														//terminate from the loop
//				}
//			}
//
//			return 1;															//Indicate no other operation is not required for response the user
//
//		case A1:															//Enable or disable error
//			UserTXPacket.PacketLen = 1;											//point the first char
//
//			if(UserRXPacket.ParaCount==1)
//			{
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXPreEndChar,&TempData2,8))//Convert char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1], UserRXEndChar, &TempData2,8)//Convert to char to deccimal
//#endif
//				{
//					return 0;													//Indicate there is error
//				}
//
//				TempDatapointer=(uint8_t)TempData2;								//Get the error number
//			}
//
//			else if(UserRXPacket.ParaCount == 2)
//			{
//				if(CharToDecimal(&UserRXPacket.Parameter[1],USERSEPARATORCHAR,&TempData2,8))//Convert char to decimal
//				{
//					return 0;													//Indicate there is error
//				}
//
//				TempDatapointer=(uint8_t)TempData2;								//Get the error number
//				TempData3 = BufferLength(&UserRXPacket.Parameter[1],USERSEPARATORCHAR);//Get the length of the parameter
//
//				if(TempData3==0)
//				{
//					return 0;													//Indicate there is error
//				}
//				TempData3 += 2;													//point to next parameter
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3], UserRXPreEndChar,&TempData2,8))	//Convert char to  decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[TempData3], UserRXEndChar,&TempData2,8))		//Convert char to  decimal
//#endif
//				{
//					return 0;													//Indicate there is error
//				}
//
//				if(ErrorSwitch(TempDatapointer,(uint8_t)TempData2))				//enable the error
//				{
//					return 0;													//Indicate there is error
//				}
//
//			}
//
//			else
//			{
//				return 0;														//Indicate there is error
//			}
//
//			if(ErrorSwitchState(TempDatapointer, &TempData3))					//get the enable state
//			{
//				return 0;														//Indicate there is error
//			}
//
//
//			TempTXParameterPointer = DecimaltoChar((uint64_t)TempDatapointer,&UserTXPacket.Parameter[UserTXPacket.PacketLen],(UserParameterSize-UserTXPacket.PacketLen-2),0);	//Convert to the decimal to char
//			UserTXPacket.PacketLen += TempTXParameterPointer;					//Point to next char
//			if(TempTXParameterPointer == 0)										//Check that there is a error in the value
//			{
//				UserTXPacket.PacketLen = CharCopy(&UserTXPacket.Parameter[1], (uint8_t*)"E,300", (UserParameterSize - 3));	//Copy the data to the TX Buffer
//				return 1;
//			}
//
//			UserTXPacket.Parameter[UserTXPacket.PacketLen++] = USERSEPARATORCHAR;//Load the separator
//
//			if(TempData3==1)													//check that states is enable
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '1'			;//Load the Enable state
//			}
//
//			else if(TempData3==0)												//check that states is disable
//			{
//				UserTXPacket.Parameter[UserTXPacket.PacketLen++] = '0'			;//Load the Disable state
//			}
//
//			else
//			{
//				return 0;														//Indicate there is error
//			}
//
//			return 1;															//Indicate no other operation is not required for response the user
//
//		case A2:																//load the shutter period
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				ShutterSenPeriodChange((uint16_t)TempData2);					//load the period
//			}
//
//			TempData=ShutterSenPeriodRead();									//Read the period
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case A3:																//load the THG2 period
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				THG2ServicePeriodChange((uint16_t)TempData2);					//load the period
//			}
//
//			TempData=THG2ServicePeriodRead();									//Read the period
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case A4:																//load the SHG2 period
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				SHG2ServicePeriodChange((uint16_t)TempData2);					//load the period
//			}
//
//			TempData=SHG2ServicePeriodRead();									//Read the period
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case A5:																//load the THG1 period
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				THG1ServicePeriodChange((uint16_t)TempData2);					//load the period
//			}
//
//			TempData=THG1ServicePeriodRead();									//Read the period
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case A6:																//load the SHG1 period
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				SHG1ServicePeriodChange((uint16_t)TempData2);					//load the period
//			}
//
//			TempData=SHG1ServicePeriodRead();									//Read the period
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case A7:																//EEPROM Erase command
//			if(UserRXPacket.ParaCount==0)										//check that no parameter
//			{
//				EEPROMErsae();													//erase the eprom
//				UserTXPacket.PacketLen=0;								//indicate that number of parameter char
//				return 1;												//return the success status
//			}
//			return 0;
//
//		case B1:																//load the Head servive period
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				HeadServicePeriodChange((uint16_t)TempData2);					//load the period
//			}
//
//			TempData=HeadServicePeriodRead();									//Read the period
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case B2:																//load the max Head1 rate temperature
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//				Head1MaxRateTempChange(TempData2);								//maximum head1 temperature rate
//			}
//
//			TempData2=Head1MaxRateTempRead();									//Read the head1 temperature rate
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case B3:																//load the max Head2 rate temperature
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				Head2MaxRateTempChange(TempData2);								//maximum head1 temperature rate
//			}
//
//			TempData2=Head2MaxRateTempRead();									//Read the head2 temperature rate
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case B4:																//set the head1 maximum temperature
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				if(Head1MaxTempChange((uint16_t)TempData2)==0)					//load the maximum temperature head1
//				{
//					return 0;													//indicate there is error
//				}
//			}
//
//			TempData=Head1MaxTempRead();										//Read the maximum temperature head1
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;
//
//		case B5:																//set the head2 maximum temperature
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				if(Head2MaxTempChange((uint16_t)TempData2)==0)					//load the maximum temperature head2
//				{
//					return 0;													//indicate there is error
//				}
//			}
//
//			TempData=Head2MaxTempRead();										//Read the maximum temperature head2
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;
//
//		case B6:																//set the invert the shutter sensor status
//			if(UserRXPacket.ParaCount==1)										//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,8))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,8))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				if(SetShutterSenInvert((uint8_t)TempData2)==0)					//load the shutter sensor invert state
//				{
//					return 0;													//indicate there is error
//				}
//			}
//
//			TempData3=ReadShutterSenInvert();									//Read the shutter sensor invert state
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;
//
//		case B7:																//load the SHG1 pwm duty cycle
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate there is error
//				}
//
//				if(SHG1PWMChange((uint16_t)TempData2)==0)						//load the PWM duty clcle
//				{
//					return 0;													//indicate there is error
//				}
//			}
//
//			TempData=SHG1PWMRead();												//Read the PWM duty
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case A8:																//load the SHG1 mID pwm duty cycle
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate there is error
//				}
//
//				if(SHG1MidPWMChange((uint16_t)TempData2)==0)						//load the PWM duty clcle
//				{
//					return 0;													//indicate there is error
//				}
//			}
//
//			TempData=SHG1MidPWMRead();												//Read the PWM duty
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case A9:																//load the SHG1 Low pwm duty cycle
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate there is error
//				}
//
//				if(SHG1LowPWMChange((uint16_t)TempData2)==0)						//load the PWM duty clcle
//				{
//					return 0;													//indicate there is error
//				}
//			}
//
//			TempData=SHG1LowPWMRead();												//Read the PWM duty
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//
//
//		case B8:																//set the shutter holding duty cycle
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				if(ShutterHoldingPWMChange((uint16_t)TempData2)==0)				//load the period
//				{
//					return 0;													//indicate there is error
//				}
//
//			}
//			TempData=ShutterHoldingPWMRead();									//Read the Set temperature
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case B9:																//load the Monitering period
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				MonParmTimerServicePeriodChange(TempData2);						//load the period
//			}
//
//			TempData2=MonParmTimerServicePeriodRead();							//Read the period
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData2,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case D1:																//load the PYRO3 interface timeout period
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				PYRO3InterfacetTimeoutPeriodChange((uint16_t)TempData2);		//load the period
//			}
//
//			TempData=PYRO3InterfacetTimeoutPeriodRead();						//Read the period
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case D2:																//load the PYRO4 interface timeout period
//			if(UserRXPacket.ParaCount>1)										//check that no parameter is wrong
//			{
//				return 0;														//indicate that it is a wrong command
//			}
//
//			else if(UserRXPacket.ParaCount==1)									//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,16))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,16))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				PYRO4InterfacetTimeoutPeriodChange((uint16_t)TempData2);		//load the period
//			}
//
//			TempData=PYRO4InterfacetTimeoutPeriodRead();						//Read the period
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;															//indicate no ther operation is not required for responce the user
//
//		case D3:																//load the Error acceptable range
//			if(UserRXPacket.ParaCount==1)										//check that there is a parameter
//			{
//
//#ifdef  UserRXPreEndChar
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXPreEndChar,&TempData2,8))//convert to char to decimal
//#else
//				if(CharToDecimal(&UserRXPacket.Parameter[1],UserRXEndChar,&TempData2,8))//convert to char to decimal
//#endif
//				{
//					return 0;													//indicate that it is a wrong command
//				}
//
//				if(ShutterSenErrorLimitSet((uint8_t)TempData2)==0)				//load the Error acceptable range
//				{
//					return 0;													//indicate there is error
//				}
//			}
//
//			TempData3=ShutterSenErrorLimitRead();								//Read the Error acceptable range
//			UserTXPacket.PacketLen=DecimaltoChar((uint64_t)TempData3,&UserTXPacket.Parameter[1],(UserParameterSize-3),0);//convert the decimal to char
//
//			if(UserTXPacket.PacketLen==0)										//check that there is a error in the value
//			{
//				UserTXPacket.PacketLen=CharCopy(&UserTXPacket.Parameter[1],(uint8_t*)"E,300",(UserParameterSize-3));//copy the data to the TX buffer
//			}
//
//			UserTXPacket.PacketLen+=1;											//indicate that number of parameter char and add the seprator
//			return 1;

	}

	return 0;																	//indicate that it is a wrong command
}


