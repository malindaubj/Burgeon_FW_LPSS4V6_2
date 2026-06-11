#include "LPSS4ERROR.h"

uint8_t SystemErrorStat=0;
uint8_t ErrorTOQDisable=0;
uint8_t ErrorTOShutterclose=0;
uint32_t ErrorStatusBit[ESTATREGSize];
uint32_t ServiceStatusBit[ESTATREGSize];

_ERRORDesStruct ERRORDesList[ER_END]=
	{
//	Error number	it used to indicate that error number
//	ErrorDefine 	It used to set the basic control definition for the error.
//	ErrorCtrlFlag	It used to indicate the enable the error and detect status.
//	msg				The text provided via the RS-232 interface

//	Error Number			ErrorDefine						ErrorCtrlFlag		Msg
{ER_ok,(EActive|EUnMask|0|0|EReSet|EType|0|0),EEnable,(uint8_t*)"OK"},
{ER_HD1Overtemp,(EActive|EUnMask|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 1 OVER TEMPERATURE"},
{ER_HD2Overtemp,(EActive|EUnMask|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 2 OVER TEMPERATURE"},
{ER_HD3Overtemp,(EActive|EUnMask|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 3 OVER TEMPERATURE"},
{ER_HD4Overtemp,(EActive|EUnMask|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 4 OVER TEMPERATURE"},
{ER_HD1TempOverRate,(EActive|0|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 1 RATE OF CHANGE OF TEMPERATURE EXCEED UPPER LIMIT"},
{ER_HD2TempOverRate,(EActive|0|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 2 RATE OF CHANGE OF TEMPERATURE EXCEED UPPER LIMIT"},
{ER_HD3TempOverRate,(EActive|EUnMask|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 3 RATE OF CHANGE OF TEMPERATURE EXCEED UPPER LIMIT"},
{ER_HD4TempOverRate,(EActive|EUnMask|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 4 RATE OF CHANGE OF TEMPERATURE EXCEED UPPER LIMIT"},
{ER_HD1Undertemp,(0|0|0|EImp|EReSet|EType|0|0),0,(uint8_t*)"HEAD 1 UNDER TEMPERATURE"},
{ER_HD2Undertemp,(0|0|0|EImp|EReSet|EType|0|0),0,(uint8_t*)"HEAD 2 UNDER TEMPERATURE"},
{ER_HD3Undertemp,(0|0|0|EImp|EReSet|0|0|0),0,(uint8_t*)"HEAD 3 UNDER TEMPERATURE"},
{ER_HD4Undertemp,(0|0|0|EImp|EReSet|0|0|0),0,(uint8_t*)"HEAD 4 UNDER TEMPERATURE"},
{ER_HD1Open,(EActive|EUnMask|EIntL|EImp|0|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 1 THERMISTOR OPEN"},
{ER_HD2Open,(EActive|EUnMask|EIntL|EImp|0|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 2 THERMISTOR OPEN"},
{ER_HD3Open,(EActive|EUnMask|EIntL|EImp|0|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 3 THERMISTOR OPEN"},
{ER_HD4Open,(EActive|EUnMask|EIntL|EImp|0|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 4 THERMISTOR OPEN"},
{ER_HD1Short,(EActive|EUnMask|EIntL|EImp|0|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 1 THERMISTOR SHORT CIRCUIT"},
{ER_HD2Short,(EActive|EUnMask|EIntL|EImp|0|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 2 THERMISTOR SHORT CIRCUIT"},
{ER_HD3Short,(EActive|EUnMask|EIntL|EImp|0|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 3 THERMISTOR SHORT CIRCUIT"},
{ER_HD4Short,(EActive|EUnMask|EIntL|EImp|0|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"HEAD 4 THERMISTOR SHORT CIRCUIT"},
{ER_Delivery,(EActive|0|0|EImp|EReSet|0|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"DELIVERY INTERLOCK"},
{ER_OPTICS_COVER,(0|0|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),0,(uint8_t*)"OPTICS COVER INTERLOCK"},
{ER_SHG1Overtemp,(EActive|EUnMask|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"SHG 1 OVER TEMPERATURE"},
{ER_THG1Overtemp,(0|EUnMask|0|EImp|EReSet|EType|0|0),0,(uint8_t*)"THG 1 OVER TEMPERATURE"},
{ER_SHG2Overtemp,(0|EUnMask|0|EImp|EReSet|EType|0|0),0,(uint8_t*)"SHG 2 OVER TEMPERATURE"},
{ER_THG2Overtemp,(0|EUnMask|0|EImp|EReSet|EType|0|0),0,(uint8_t*)"THG 2 OVER TEMPERATURE"},
{ER_SHG1Undertemp,(EActive|0|0|EImp|EReSet|0|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"SHG 1 UNDER TEMPERATURE"},
{ER_THG1Undertemp,(0|0|0|EImp|EReSet|0|0|0),0,(uint8_t*)"THG 1 UNDER TEMPERATURE"},
{ER_SHG2Undertemp,(0|0|0|EImp|EReSet|0|0|0),0,(uint8_t*)"SHG 2 UNDER TEMPERATURE"},
{ER_THG2Undertemp,(0|0|0|EImp|EReSet|0|0|0),0,(uint8_t*)"THG 2 UNDER TEMPERATURE"},
{ER_SHG1Open,(EActive|EUnMask|EIntL|EImp|0|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"SHG1 THERMISTOR OPEN"},
{ER_THG1Open,(0|EUnMask|0|EImp|0|EType|0|0),0,(uint8_t*)"THG1 THERMISTOR OPEN"},
{ER_SHG2Open,(0|EUnMask|0|EImp|0|EType|0|0),0,(uint8_t*)"SHG2 THERMISTOR OPEN"},
{ER_THG2Open,(0|EUnMask|0|EImp|0|EType|0|0),0,(uint8_t*)"THG2 THERMISTOR OPEN"},
{ER_E2READ,(EActive|EUnMask|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"EEPROM READ ERROR"},
{ER_E2WRITE,(EActive|EUnMask|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"EEPROM WRITE ERROR"},
{ER_HC_CABLE,(0|EUnMask|0|EImp|0|EType|0|0),0,(uint8_t*)"HIGH CURRENT CABLE NOT CONNECTED"},
{ER_SHG1Short,(EActive|EUnMask|EIntL|EImp|0|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"SHG1 THERMISTOR SHORT CIRCUIT"},
{ER_THG1Short,(0|EUnMask|0|EImp|0|EType|0|0),0,(uint8_t*)"THG1 THERMISTOR SHORT CIRCUIT"},
{ER_SHG2Short,(0|EUnMask|0|EImp|0|EType|0|0),0,(uint8_t*)"SHG2 THERMISTOR SHORT CIRCUIT"},
{ER_THG2Short,(0|EUnMask|0|EImp|0|EType|0|0),0,(uint8_t*)"THG2 THERMISTOR SHORT CIRCUIT"},
{ER_CavityOverTemp,(EActive|0|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"CAVITY OVER TEMPERATURE"},
{ER_CavityMinTemp,(EActive|0|0|EImp|EReSet|0|0|0),EEnable,(uint8_t*)"CAVITY UNDER TEMPERATURE"},
{ER_CavityOverHumi,(EActive|0|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"CAVITY OVER HUMIDITY"},
{ER_CavityUnderHumi,(EActive|EUnMask|0|EImp|EReSet|0|0|0),EEnable,(uint8_t*)"CAVITY UNDER HUMIDITY"},
{ER_CavitySenCommFault,(EActive|0|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"CAVITY SENSOR COMMUNICATION LOST."},
{ER_ShutterStat,(EActive|0|0|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"SHUTTER STATUS ERROR"},
{ER_EXTShutterStat,(EActive|0|0|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"SHUTTER STATUS ERROR"},
{ER_UserIntfWDTOut,(EActive|EUnMask|EIntL|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"USER INTERFACE WATCH DOG TIME OUT"},
{ER_INTCGOverTemp,(EActive|0|0|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"INTERNAL COOLING GROUP OVER TEMPERATURE"},
{ER_INTCGSenFault,(EActive|0|0|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"INTERNAL COOLING GROUP SENSOR FAULT"},
{ER_INTCGOutPowerFault,(EActive|0|0|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"INTERNAL COOLING GROUP POWER FAULT"},
{ER_INTCGFlowInterrupt,(EActive|0|0|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"INTERNAL COOLING GROUP FLOW INTERRUPT"},
{ER_INTCGLevInterlock,(EActive|0|0|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"INTERNAL COOLING GROUP WATER LEVEL WRONG"},
{ER_INTCGCOMFault,(EActive|0|0|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"INTERNAL COOLING GROUP COMMUNICATION FAULT"},
{ER_INTCGUnderTemp,(EActive|0|0|EImp|EReSet|0|0|0),EEnable,(uint8_t*)"INTERNAL COOLING GROUP UNDER TEMPERATURE"},
{ER_LDDOverTemp,(EActive|0|0|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"LASER DIODE DRIVER OVER TEMPERATURE"},
{ER_LDDLoadFault,(EActive|0|0|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"LASER DIODE DRIVER LOAD FAULT"},
{ER_EXTCGFlowInterrupt,(EActive|0|0|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"EXTERNAL COOLING GROUP FLOW INTERRUPT"},
{ER_EXTCGLevInterlock,(EActive|0|0|EImp|EReSet|EType|QDISABLE|SHUTCLOSE),EEnable,(uint8_t*)"EXTERNAL COOLING GROUP WATER LEVEL WRONG"},
};

/*********************************************************************//**
 * @brief       Check that Error is active
 * @param[in]   Error number
 * @return      Error priority number
 *              0!=error priority numberActive
 *              0=De-active command
 **********************************************************************/
uint8_t ErrorValidCheck(uint8_t ErrorNo)
{
	uint8_t cnt;

	for(cnt=ErrorStart;cnt<ER_END;cnt++)										//loop until the end
	{

		if(ERRORDesList[cnt].ErrorNumber==ErrorNo)								//check that error number is valid
		{

			if(ERRORDesList[cnt].ErrorDefine & EActive)						//check that error is activated
			{
				return cnt;														//return the priority location of the error
			}

		}

	}
	 return 0;																	//wrong error code
}

/*********************************************************************//**
 * @brief       Enable disable the error.
 * @param[in]   Error number
 *              Set Error State
 *              1=Enable
 *              0=Disable
 * @return      Process ststus
 *              0=Process success
 *              1=Can't disable
 *              2=wrong state
.*              3=invalid error number
 **********************************************************************/
uint8_t ErrorSwitch(uint8_t ErrorNo, uint8_t ErrorStat)
{
	uint8_t temp;
	temp	=	ErrorValidCheck(ErrorNo);										//get the error priority loctation
	if(temp)												//check that error is valid error
	{
		if(ErrorStat==1)														//on the error
		{
			ERRORDesList[temp].ErrorCtrlFlag	|=EEnable;					//enable the Error
		}

		else if(ErrorStat==0)													//oFF the error
		{
			if(ERRORDesList[temp].ErrorDefine & EUnMask)					//check that error can unmaskable
			{
				return 1;														//indicate that can't disable
			}

			else
			{
				ERRORDesList[temp].ErrorCtrlFlag	&=~EEnable;				//disable the Error
			}
		}

		else
		{
			return 2;															//indicate that it is a wrong error number
		}

	}

	else
	{
		return 3;																//invalid error command
	}

	return 0;																	//indicate that process sucess
}

/*********************************************************************//**
 * @brief       Enable disable state of the error.
 * @param[in]   Error number
 *              pointer for error state loading
 * @return      Process ststus
 *              0=Process success
.*              1=invalid error number
 **********************************************************************/
uint8_t ErrorSwitchState(uint8_t ErrorNo, uint8_t *ErrorStat)
{
	uint8_t temp;
	temp	=	ErrorValidCheck(ErrorNo);										//get the error priority loctation
	if(temp)																	//check that error is valid error
	{

		if(ERRORDesList[temp].ErrorCtrlFlag	&	EEnable)						//check the enable state
		{
			*ErrorStat=1;
		}

		else
		{
			*ErrorStat=0;
		}

		return 0;																//indicate that process sucess
	}

	return 1;																	//invalid error command
}

/*********************************************************************//**
 * @brief       Give the error number base on the perority.
 * @param[in]   NONE
 * @return      Error number
 *              0=No error success
.*              0!=error number
 **********************************************************************/
uint8_t ErrorDetectState()
{
	uint8_t cnt;

	for(cnt=ErrorStart;cnt<ER_END;cnt++)										//loop until the end
	{

		if(ERRORDesList[cnt].ErrorCtrlFlag & EDetect)						//check that error is occure
		{
			return ERRORDesList[cnt].ErrorNumber;								//return the high priorit error occured number
		}

	}

	 return 0;																	//no error
}

/*********************************************************************//**
 * @brief       Setup the new error number.
 * @param[in]   Error number
 * @return      Error number
 *              0=No error;
.*              0!=error there
 **********************************************************************/
uint8_t ErrorDetectSetup(uint8_t ErrorNo)
{
	uint8_t temp,TempData1,TempData2;
	temp	=	ErrorValidCheck(ErrorNo);										//get the error priority loctation

	if(temp)																	//check that error is valid error
	{

		if(ERRORDesList[temp].ErrorCtrlFlag & EEnable)							//check that error enabled
		{
			ERRORDesList[temp].ErrorCtrlFlag |= EService;						//required service

			TempData1=ERRORDesList[temp].ErrorNumber/32;						//get the sservice register location
			TempData2=(ERRORDesList[temp].ErrorNumber%32);						//get the bit loction
			ServiceStatusBit[TempData1]|=1<<TempData2;							//set the bit location

			if(ERRORDesList[temp].ErrorDefine & QDISABLE)						//check that Q-triggerwant to disable
			{
				ErrorTOQDisable=1;												//indicate disable the qutrigger

//				if(ReadQTrigEnState())											//check that q trigger is enabled
//				{
//					SetQTrigEn(0);												//disable the Q trigger
//				}

			}

			if(ERRORDesList[temp].ErrorDefine & SHUTCLOSE)						//check that shutter want to close
			{
				ErrorTOShutterclose=1;											//indicate thate shutterwant to close

//				if((ShutterSenStatus())||(ShutterStatus()))						//check that shutter is open
//				{
//					ShutterClose();													//shutter close
//				}
//                
//                if((EXTShutterSenStatus())||(EXTShutterStatus()))						//check that shutter is open
//				{
//					EXTShutterClose();													//shutter close
//				}

			}

			if(ERRORDesList[temp].ErrorDefine & EType)							//check that error type is error
			{
				ERRORDesList[temp].ErrorCtrlFlag |= EDetect;					//set the error detcet state
				TempData1=ERRORDesList[temp].ErrorNumber/32;					//get the Error register location
				TempData2=(ERRORDesList[temp].ErrorNumber%32);					//get the bit loction
				ErrorStatusBit[TempData1]|=1<<TempData2;						//set the bit location
//				SetSystemMode(ErrorMode);										//Set the System in error mode
			}

			if(ERRORDesList[temp].ErrorDefine & EIntL)							//check that error interlock is enabled
			{
				EXTINTLOCKOPEN;													//open the interlock
			}

			if(ERRORDesList[temp].ErrorDefine & EImp)							//check that error is important to service
			{
				SystemErrorStat=1;												//indicate that system error is occured
			}

		}

		return 0;																//process sucess
	}

	return 1;																	//wrong error code
}

/*********************************************************************//**
 * @brief       Clear the Error to close shutter flag if no error.
 * @param[in]   NONE
 * @return      NONE
 **********************************************************************/

void ClearShutterCloseState()
{
	uint8_t cnt;
	for(cnt=ErrorStart;cnt<ER_END;cnt++)										//loop until the end
	{

		if(ERRORDesList[cnt].ErrorDefine & SHUTCLOSE)							//check that shutter want to close
		{

			if((ERRORDesList[cnt].ErrorCtrlFlag & EService)||(ERRORDesList[cnt].ErrorCtrlFlag & EDetect))//check that still can't open the shutter
			{
				break;
			}

		}

	}

	if(cnt==ER_END)																//check that there is no nee to close the shutter
	{
		ErrorTOShutterclose=0;													//clear the flag
	}
}

/*********************************************************************//**
 * @brief       Clear the Error to Q trigger disable flag if no error.
 * @param[in]   NONE
 * @return      NONE
 **********************************************************************/

void ClearQDisableState()
{
	uint8_t cnt;
	for(cnt=ErrorStart;cnt<ER_END;cnt++)										//loop until the end
	{

		if(ERRORDesList[cnt].ErrorDefine & QDISABLE)							//check that Q-trigger want to disable
		{

			if((ERRORDesList[cnt].ErrorCtrlFlag & EService)||(ERRORDesList[cnt].ErrorCtrlFlag & EDetect))//check that still can't open the shutter
			{
				break;
			}

		}

	}

	if(cnt==ER_END)																//check that there is no nee to close the shutter
	{
		ErrorTOQDisable=0;														//clear the flag
	}
}

/*********************************************************************//**
 * @brief       Clear the Error detect flag.
 * @param[in]   Error number
 * @return      Error number
 *              0=success;
.*              0!=error there
 **********************************************************************/
uint8_t ErrorDetectClear(uint8_t ErrorNo)
{
	uint8_t temp,TempData1,TempData2;

	if(ErrorNo<ER_END)															//check that error number in valid range
	{
		TempData1=ErrorNo/32;													//get the sservice register location
		TempData2=ErrorNo%32;													//get the bit loction

		if(ServiceStatusBit[TempData1]&(1<<TempData2))							//check that the error is not serviced
		{
			temp	=	ErrorValidCheck(ErrorNo);								//get the error priority loctation

			if(temp)															//check that error is valid error
			{

				if(ERRORDesList[temp].ErrorDefine & EReSet)						//check that error can reset
				{
					ERRORDesList[temp].ErrorCtrlFlag &= ~EService;				//clear the error service state
					TempData1=ERRORDesList[temp].ErrorNumber/32;				//get the register location
					TempData2=(ERRORDesList[temp].ErrorNumber%32);				//get the bit loction
					ServiceStatusBit[TempData1]&=~(1<<TempData2);					//clear the bit location
					ClearShutterCloseState();									//clear shutter close for error
					ClearQDisableState();										//clear q tigger disable for error
				}

				return 0;														//process sucess
			}

			else
			{
				return 1;														//wrong error code
			}

		}

		return 0;																//process sucess
	}

	return 1;																	//wrong error code
}

/*********************************************************************//**
 * @brief       read the system Error state.
 * @param[in]   NONE
 * @return      Error State
 *              0=No error;
.*              1=error
 **********************************************************************/
uint8_t SystemErrorState()
{
	return SystemErrorStat;														//Indicate the error state
}

/*********************************************************************//**
 * @brief       read the Qtrigger can enable.
 * @param[in]   NONE
 * @return      Can enable State
 *              0=Can't enable;
.*              1=Can enable
 **********************************************************************/
uint8_t ErrQTigerCanEnable()
{
	if(ErrorTOQDisable)															//check that q trigger can enable
	{
		return 0;																//indicate that q trigger can't enabled
	}

	return 1;																	//indicate that q trigger can enabled
}

/*********************************************************************//**
 * @brief       read the shutter can open.
 * @param[in]   NONE
 * @return      Can enable State
 *              0=Can't open;
.*              1=Can open
 **********************************************************************/
uint8_t ErrShutterCanopen()
{
	if(ErrorTOShutterclose)														//check that shutter can open
	{
		return 0;																//indicate that shutter can't open
	}

	return 1;																	//indicate that shutter can open
}

/*********************************************************************//**
 * @brief       Error Reset.
 * @param[in]   NONE
 * @return      Error State
 *              0=No error;
.*              1=Not sucess
 **********************************************************************/
uint8_t ErrorReset()
{
	uint8_t cnt,ErrHold=0,ServiceState=0;
	uint8_t TempInterlock=0,TempData1,TempData2;

	for(cnt=ErrorStart;cnt<ER_END;cnt++)										//loop until the end
	{

		if(ERRORDesList[cnt].ErrorCtrlFlag & EService)							//check that error is serviced
		{

			if(ERRORDesList[cnt].ErrorDefine & EIntL)							//check that error interlock is enabled
			{
				TempInterlock=1;												//interlock can't close
			}

			if(ERRORDesList[cnt].ErrorDefine & EType)							//is it error
			{
//				SetSystemMode(ErrorMode);										//set to error mode
				ErrHold=1;														//error can't clear
			}

			if(ERRORDesList[cnt].ErrorDefine & EImp)							//is it important
			{
				ServiceState=1;													//System warning can't clear
			}

		}

		else
		{
			ERRORDesList[cnt].ErrorCtrlFlag &= ~EDetect;						//clear the deted error
			TempData1=ERRORDesList[cnt].ErrorNumber/32;							//get the register location
			TempData2=(ERRORDesList[cnt].ErrorNumber%32);						//get the bit loction
			ErrorStatusBit[TempData1]&=~(1<<TempData2);								//clear the bit location
		}

	}

	ClearShutterCloseState();													//clear shutter close for error
	ClearQDisableState();														//clear q tigger disable for error

	if(TempInterlock==0)														//check that interlock can close
	{
		EXTINTLOCKCLOSE;															//Close the interlock
	}

	if(ServiceState==0)															//check that warning also clear
	{
		SystemErrorStat=0;														//Clear system error is occured
	}

	if(ErrHold)																	//check there is no error
	{
		return 1;																//still there is a error
	}

	return 0;																	//no error
}

/*********************************************************************//**
 * @brief       Error Disply.
 * @param[in]   Error number
 *              buffer start pointer
 *              maximum length of the buffer
 * @return      String length
 **********************************************************************/
uint8_t ErrorDisplay(uint8_t *DataBuffer,uint8_t Errorno,uint16_t Maxlength)
{
	uint8_t cnt;

	for(cnt=0;cnt<ER_END;cnt++)										//loop until the end
	{

		if(ERRORDesList[cnt].ErrorNumber==Errorno)								//check that error is occure
		{
			return CharCopy(DataBuffer,(uint8_t*)ERRORDesList[cnt].msg,Maxlength);		//load the data in the buffer
		}

	}

	return 0;																	//indicate that it is wrong error number
}

/*********************************************************************//**
 * @brief       Give the error status bit.
 * @param[in]   buffer start pointer
 *              maximum length of the buffer
 * @return      size of the buffer
 *              0=Error
.*              Size of the buffer
 **********************************************************************/
uint8_t ErrorStateRegDisplay(uint8_t *DataBuffer,uint16_t Maxlength)
{
	uint8_t cnt,Temp,TempData=0;

	TempData=0;																	//reset the length
	for(cnt=0;cnt<ESTATREGSize;cnt++)											//loop until the register end
	{
		Temp=DecimaltoChar((uint64_t)ErrorStatusBit[cnt],(DataBuffer+TempData),(Maxlength-TempData),0);//convert the decimal to char

		if(Temp==0)																//check that convertion is correct
		{
			return 1;															//indicate that there is wrong
		}

		TempData+=Temp;															//load the next location
		*(DataBuffer + TempData)=',';											//put the number seprator
		TempData++;																//point to next
	}

	 return (--TempData);														//no error
}

/*********************************************************************//**
 * @brief       Give the error Service bit.
 * @param[in]   buffer start pointer
 *              maximum length of the buffer
 * @return      size of the buffer
 *              0=Error
.*              Size of the buffer
 **********************************************************************/
uint8_t ErrorServiceRegDisplay(uint8_t *DataBuffer,uint16_t Maxlength)
{
	uint8_t cnt,Temp,TempData=0;

	TempData=0;																	//reset the length
	for(cnt=0;cnt<ESTATREGSize;cnt++)											//loop until the register end
	{
		Temp=DecimaltoChar((uint64_t)ServiceStatusBit[cnt],(DataBuffer+TempData),(Maxlength-TempData),0);//convert the decimal to char

		if(Temp==0)																//check that convertion is correct
		{
			return 1;															//indicate that there is wrong
		}

		TempData+=Temp;															//load the next location
		*(DataBuffer + TempData)=',';											//put the number seprator
		TempData++;																//point to next
	}

	 return (--TempData);														//no error
}


