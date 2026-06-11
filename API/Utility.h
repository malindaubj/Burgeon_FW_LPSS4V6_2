#ifndef __UTILITY_H_
#define __UTILITY_H_

//#include "lpc_types.h"
#include    <xc.h>
#include    <sys/attribs.h>
#include    "../Core/Device/MICROCHIP/PIC32MK/Include/toolchain_specifics.h"

#define charbuffersize	21 //the decimalvalue is 64 bit integer then array size is 21
#if (charbuffersize<2)
#error "Minimum size is 2"
#endif

uint8_t BufferLength(uint8_t *BufferStart, uint8_t BufEndChar);
uint8_t CharToDecimal(uint8_t *BufferStart, uint8_t BufEndChar,uint32_t *decimalVal,uint8_t Bitsize);
uint8_t DecimaltoChar(uint64_t decimalVal, uint8_t *DataBuffer, uint16_t Maxlength,uint8_t DigitCnt);
uint8_t DecimalDigitCount(uint64_t decimalVal);
uint8_t CharCopy(uint8_t *DesDataBuffer, uint8_t *SourceDataBuffer,uint16_t Maxlength);
uint8_t HexCharToDecimal(uint8_t *BufferStart, uint8_t BufEndChar,uint32_t *decimalVal,uint8_t Bitsize);
uint8_t HexaCntCharToDecimal(uint8_t *hexVal, uint32_t *DecData, uint8_t Numdata);
uint8_t DecimaltoHexChar(uint32_t decimalVal, uint8_t *DataBuffer, uint8_t CharNum);
uint8_t CompareCharArray(uint8_t *CharArray1, uint8_t *CharArray2, uint8_t CharCnt);
uint8_t LowerToUppercase(uint8_t CharData);
uint8_t UppercaseToLower(uint8_t CharData);

#endif /* __UTILITY_H_ */