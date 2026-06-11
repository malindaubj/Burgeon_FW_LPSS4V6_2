#include "Utility.h"

/*********************************************************************//**
 * @brief       Calculate the parameter length of the parameter.
 * @param[in]   pointer fof the buffer start point
 *              End Charactor of the parameter
 * @return      Parameter Length
 **********************************************************************/
uint8_t BufferLength(uint8_t *BufferStart, uint8_t BufEndChar)
{
	uint8_t TempLength = 0;
	while(*BufferStart != BufEndChar)											//check the length until the end char of the parameter
	{
		TempLength++;															//count the charachter
		BufferStart++;															//point to next charachter
	}

	return TempLength;															//return the length
}

/*********************************************************************//**
 * @brief       Calculate the charachter to decimal.
 * @param[in]   pointer fof the buffer start point
 *              End Charactor of the parameter
 *				32 bit unsigned integer
 * @return      Error status
 *				0= no error.
 *				1= parameter error.
 *                              2= overflow error.
 *                              3= wrong bit size error.
 *                              4= Blank paramter
 **********************************************************************/
uint8_t CharToDecimal(uint8_t *BufferStart, uint8_t BufEndChar,uint32_t *decimalVal,uint8_t Bitsize)
{
	uint64_t Temp = 0;
//        uint32_t Temp2 = 0;
	uint8_t TempData;

	if(BufferLength(BufferStart,BufEndChar)==0)									//check that buffer is blank
	{
		return 4;																//indicate that aparameter is blank
	}

	while(*BufferStart != BufEndChar)											//check the length until the end char of the parameter
	{
		Temp*=10;																//shift left
		TempData=*BufferStart-'0';												//get the decimal

		if(TempData>9)															//check value is decimal
		{
			return 1;															//indicate that there is a error.
		}

		Temp+=(uint64_t)(TempData);

		switch(Bitsize)
		{
			case 32:															//bit size is 32 bit
				if(Temp>0xFFFFFFFF)												//check that it over the maximum
				{
					return 2;													//indicate that there is overflow
				}
				break;

			case 16:															//bit size is 16 bit
				if(Temp>0xFFFF)													//check that it over the maximum
				{
					return 2;													//indicate that there is overflow
				}
				break;

			case 8:																//bit size is 8 bit
				if(Temp>0xFF)													//check that it over the maximum
				{
					return 2;													//indicate that there is overflow
				}
				break;

			default:
				return 3;														//wrong buffer size
		}

		BufferStart++;															//point to next charachter
	}
//        Temp2=(uint32_t)Temp;
	*decimalVal=(uint32_t)Temp;													//Load the data to the decimal value
	return 0;																	//return no error
}

/*********************************************************************//**
 * @brief       Calculate the Hex charachter to decimal.
 * @param[in]   pointer of the buffer start point
 *              End Charactor of the parameter
 *				32 bit unsigned integer
 *				bit size
 * @return      Error status
 *				0= no error.
 *				1= parameter error.
 *                              2= overflow error.
 *                              3= wrong bit size error.
 *                              4= Blank paramter
 **********************************************************************/
uint8_t HexCharToDecimal(uint8_t *BufferStart, uint8_t BufEndChar,uint32_t *decimalVal,uint8_t Bitsize)
{
	uint64_t Temp = 0;
	uint8_t TempData;

	if(BufferLength(BufferStart,BufEndChar)==0)									//check that buffer is blank
	{
		return 4;																//indicate that aparameter is blank
	}

	while(*BufferStart != BufEndChar)											//check the length until the end char of the parameter
	{
		Temp<<=4;																//shift the 4 bit

		if((*BufferStart<='9')&&(*BufferStart>='0'))							//check that value in decimal range
		{
			TempData=*BufferStart-'0';											//get the decimal
		}

		else if((*BufferStart<='F')&&(*BufferStart>='A'))						//check that value in Letter
		{
			TempData=*BufferStart-55;											//get the decimal
		}

		else
		{
			return 1;															//indicate that there is a error.
		}

		Temp|=(uint32_t)(TempData);

		switch(Bitsize)
		{
			case 32:															//bit size is 32 bit
				if(Temp>0xFFFFFFFF)												//check that it over the maximum
				{
					return 2;													//indicate that there is overflow
				}
				break;

			case 16:															//bit size is 16 bit
				if(Temp>0xFFFF)													//check that it over the maximum
				{
					return 2;													//indicate that there is overflow
				}
				break;

			case 8:																//bit size is 8 bit
				if(Temp>0xFF)													//check that it over the maximum
				{
					return 2;													//indicate that there is overflow
				}
				break;

			default:
				return 3;														//wrong buffer size
		}

		BufferStart++;															//point to next charachter
	}

	*decimalVal=(uint32_t)Temp;													//Load the data to the decimal value
	return 0;																	//return no error
}

/*********************************************************************//**
 * @brief       Convert the Decimal to Charactor.
 * @param[in]   Decimal (32 bit unsigned integer)
 *				Pointer of the charachter array
 *				Maximum buffer size (8 bit unsigned integer).
 * @return      length of the buffer
 *				0=Error
 **********************************************************************/
uint8_t DecimaltoChar(uint64_t decimalVal, uint8_t *DataBuffer, uint16_t Maxlength,uint8_t DigitCnt)
{
	uint8_t TempCharbuffer[charbuffersize];
	uint8_t Cnt=charbuffersize;													//point to last char location
	uint8_t Temp;

	if(DigitCnt>charbuffersize)													//check that digit count is more than buffer
	{
		return 0;
	}

	TempCharbuffer[--Cnt]='\0';
	do
	{
		Temp=(uint8_t)(decimalVal%10);											//get the decimal value in base 10
		decimalVal/=10;															//remove the value from the decimalVal
		TempCharbuffer[--Cnt]=Temp+'0';											//convert to char

		if(DigitCnt)															//avoid the rolloff
		{
			DigitCnt--;															//reduce the count
		}

	}while((decimalVal>0)||(DigitCnt));														//check until the value reached to 0

	return CharCopy(DataBuffer, &TempCharbuffer[Cnt],Maxlength);				//load the data in the buffer
}

/*********************************************************************//**
 * @brief       Decimal digit count.
 * @param[in]   Decimal (32 bit unsigned integer)
 * @return      length of the digit
 **********************************************************************/
uint8_t DecimalDigitCount(uint64_t decimalVal)
{
	uint8_t Cnt=0;
	do
	{
		decimalVal/=10;															//remove the value from the decimalVal
		Cnt++;																	//count the digit
	}while(decimalVal>0);														//check until the value reached to 0

	return Cnt;																	//load the data in the buffer
}

/*********************************************************************//**
 * @brief       copy the Char array.
 * @param[in]   Destination pointer of the charachter array
 *				Source pointer of the charachter array
 *				Maximum buffer size (8 bit unsigned integer).
 * @return      Length of the copy array
 *				0=Buffer overflow
 **********************************************************************/
uint8_t CharCopy(uint8_t *DesDataBuffer, uint8_t *SourceDataBuffer,uint16_t Maxlength)
{
	uint8_t Cnt=BufferLength(SourceDataBuffer, '\0');							//get the buffer length

	if(Cnt>Maxlength)															//check that buffer size is less than maximum size
	{
		return 0;																//indicate that buffer overflow
	}

	Cnt=0;																		//reset the buffer pointer

	while(*SourceDataBuffer!='\0')												//
	{
		*DesDataBuffer=*SourceDataBuffer;										//copy the source array to destination array
		DesDataBuffer++;
		SourceDataBuffer++;
		Cnt++;
	}

	return Cnt;																	//return the number of char
 }

 /*********************************************************************//**
 * @brief		Convert the Hex Charactor Decimal.
 * @param[in]	pointer of the array
 *				Decimal pointer(32 bit unsigned integer)
 *				Number of Character
 * @return		Status of the operation
 *				0=No Error
 *				1=conversion over flow error
 *				2=wrong character
 **********************************************************************/
#define MaxCharDatalength	(32/4)												//the decimalvalue is 32

uint8_t HexaCntCharToDecimal(uint8_t *hexVal, uint32_t *DecData, uint8_t Numdata)
{
	uint8_t i = 0;
	uint32_t temp = 0;

	if(Numdata>MaxCharDatalength)
	{
		return 1;
	}

	for(i = 0; i < Numdata; i++)
	{
		temp*=16;																//shift to upper 4 bit

		if(hexVal[i] >= '0' && hexVal[i]<= '9')									//check that it is digit range
		{
			temp += hexVal[i] - '0';											//convert to decimal
		}

		else if (hexVal[i] >= 'A' && hexVal[i] <= 'F')							//Letter range
		{
			temp += (hexVal[i] - 55);											//convert to decimal
		}
        
        else if (hexVal[i] >= 'a' && hexVal[i] <= 'f')							//Letter range
		{
			temp += (hexVal[i] - 87);											//convert to decimal
		}


		else
		{
			return 2;															//Error return
		}
	}

	*DecData	=	temp;
	return 0;																	//indicate that it was success
}

/*********************************************************************//**
 * @brief       Convert the Decimal to Hex Charactor.
 * @param[in]   Decimal (32 bit unsigned integer)
 *				Pointer of the charachter array
 *				charachter number.
 * @return      0=Error
 *				1=Success
 **********************************************************************/
#define charsize	9 //the decimalvalue is 64 bit integer then size is 17
#if charsize<2
#error "Minimum size is 2"
#endif
uint8_t DecimaltoHexChar(uint32_t decimalVal, uint8_t *DataBuffer, uint8_t CharNum)
{
	uint8_t TempCharbuffer[charsize];
	uint8_t Cnt=charsize;													//point to last char location
	uint8_t Temp,i;

	if(CharNum>charsize)														//check the size under limit
	{
		return 0;																//indicate thet wrong length
	}

	TempCharbuffer[--Cnt]='\0';

	for(i=0;i<CharNum;i++)
	{
		Temp=(uint8_t)(decimalVal&0xF);											//get the decimal value in base hex

		if(Temp < 10)															//check that value is less than digit value
		{
			Temp += '0';														//convert to char
		}

		else
		{
			Temp += 55;															//Covert to char
		}

		TempCharbuffer[--Cnt]=Temp;														//load in the buffer
		decimalVal>>=4;
																					//point to next
	}

	if(CharCopy(DataBuffer, &TempCharbuffer[Cnt],CharNum))				//load the data in the buffer
	{
		return 1;																	//indicate that there is no error
	}

	return 0;
}

/*********************************************************************//**
 * @brief       Compare the string.
 * @param[in]   Sting1
 *				string2
 *				compare char count.
 * @return      0=not equal
 *				1=equal
 **********************************************************************/
uint8_t CompareCharArray(uint8_t *CharArray1, uint8_t *CharArray2, uint8_t CharCnt)
{
	uint8_t Temp;

	for(Temp=0;Temp<CharCnt;Temp++)
	{
		if(*CharArray1!=*CharArray2)											//check that char is not equal{
		{
			return 0;															//indicate that array not equal
		}
	}

	return 1;																	//indicate that array equal
}

/*********************************************************************//**
 * @brief       Convert the lower case letter to upper case letter.
 * @param[in]   Lower case Char
 * @return      Uppercase char
 **********************************************************************/
uint8_t LowerToUppercase(uint8_t CharData)
{
    //check that char is lower case letter
	if((CharData>='a')&&(CharData<='z'))										
	{
        //convert to  uppercase
		CharData-=32;															
	}
    
    //return the converted value
	return CharData;															
}

/*********************************************************************//**
 * @brief       Convert the upper case letter to lower case letter.
 * @param[in]   upper case Char
 * @return      lower case char
 **********************************************************************/
uint8_t UppercaseToLower(uint8_t CharData)
{
    //check that char is lower case letter
	if((CharData>='A')&&(CharData<='Z'))										
	{
        //convert to  lower
		CharData+=32;															
	}
    
    //return the converted value
	return CharData;															
}