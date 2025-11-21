#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

#include "sci.h"
#include "math.h"

// other includes, as *required* for this implementation
#include <stdlib.h>
#include <stdio.h>

/////////////////////////////////////////////////////////////////////////////
// local prototypes
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// library variables
/////////////////////////////////////////////////////////////////////////////
float BaudRate = 0;
unsigned int iRemainder = 0;
unsigned int iBinary = 0;
unsigned int iPosition = 1;
unsigned char cBinaryNumber[16];
char cMessage[10];
unsigned char screenClearCode[8] = "\x1b[2J";
signed int iIndex = 0;
unsigned int i = 0;
unsigned char cBinaryChar[16]; 
unsigned int iBinaryArray[16];
unsigned int iResult = 0;
unsigned int x = 0;
unsigned int iResult2 = 0;

/////////////////////////////////////////////////////////////////////////////
// constants
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// function implementations
/////////////////////////////////////////////////////////////////////////////
void sci0_Init(void)
{
    SCI0CR1 = 0;

    SCI0CR2 |= SCI0CR2_TE_MASK | SCI0CR2_RE_MASK;

    SCI0BD = 130;
}

void sci0_InitMath(unsigned long ulBusClock, unsigned long ulBaudRate)
{
    SCI0CR1 = 0;

    SCI0CR2 |= SCI0CR2_TE_MASK | SCI0CR2_RE_MASK;

    BaudRate = (float)ulBusClock / (16 * ulBaudRate);

    if(BaudRate - (long)BaudRate < 0.5)
    {
        BaudRate = floorf(BaudRate);
    }
    else
    {
        BaudRate = ceilf(BaudRate);
    }

    SCI0BD = (int)BaudRate;
}

void sci0_Init_New(unsigned long ulBusClock, unsigned long ulBaudRate, unsigned int interruptState)
{
    SCI0CR1 = 0;

    SCI0CR2 |= SCI0CR2_TE_MASK | SCI0CR2_RE_MASK;

    if(interruptState == 1){
        
        SCI0CR2 |= 0b00100000; 

    }

    BaudRate = (float)ulBusClock / (16 * ulBaudRate);

    if(BaudRate - (long)BaudRate < 0.5)
    {
        BaudRate = floorf(BaudRate);
    }
    else
    {
        BaudRate = ceilf(BaudRate);
    }

    SCI0BD = (int)BaudRate;
}

void sci2_Init_New(unsigned long ulBusClock, unsigned long ulBaudRate, unsigned int interruptState)
{
    SCI2CR1 = 0;

    SCI2CR2 |= SCI2CR2_TE_MASK | SCI2CR2_RE_MASK;

    if(interruptState == 1){
        
        SCI2CR2 |= 0b00100000; 

    }

    BaudRate = (float)ulBusClock / (16 * ulBaudRate);

    if(BaudRate - (long)BaudRate < 0.5)
    {
        BaudRate = floorf(BaudRate);
    }
    else
    {
        BaudRate = ceilf(BaudRate);
    }

    SCI2BD = (int)BaudRate;
}

int sci0_read_other(unsigned char * pData)
{
    if(SCI0SR1_RDRF)
    {
        *pData = SCI0DRL; 
        
        while(!SCI0SR1_TDRE);  
        
        SCI0DRL = *pData; 

        return 1;
    }
    else
    {
        return 0;
    }
    
}

int sci2_read(unsigned char * pData)
{
    if(SCI2SR1_RDRF)
    {
        *pData = SCI2DRL; 

        return 1;
    }
    else
    {
        return 0;
    }
    
}


int sci0_read(unsigned char * pData){
    
    if(SCI0SR1_RDRF)
    {
        *pData = SCI0DRL; 

        return 1;
    }
    else
    {
        return 0;
    }
}

void sci0_txByte(unsigned char data)
{
    while(!SCI0SR1_TDRE);
    SCI0DRL = data;
}

void sci0_txStr(unsigned char * straddr)
{
    while(*straddr != 0)
    {   
        sci0_txByte(*straddr);
        ++straddr;
    }
}

void sci2_txByte(unsigned char data)
{
    while(!SCI2SR1_TDRE);
    SCI2DRL = data;
}

void sci2_txStr(unsigned char * straddr)
{
    while(*straddr != 0)
    {   
        sci2_txByte(*straddr);
        ++straddr;
    }
}

int sci0_Peek(void){
    
    if(SCI0SR1_RDRF)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

void sci0_GotoXY(int iCol, int iRow){
    
    (void)sprintf(cMessage, "\x1b[%u;%uH", iRow, iCol);

    sci0_txStr((unsigned char *)cMessage);

}

void sci0_txStrXY(int iCol, int iRow, unsigned char * straddr){
    
    sci0_GotoXY(iCol, iRow);
    
    sci0_txStr(straddr);

}

void sci0_txArray(unsigned char* array, unsigned int size){
    
    int index;

    for(index = 0; index < size; index++){
        
        sci0_txByte(array[index]);

    }
}

void sci0_ClearScreen(void){
    
    sci0_txStr(screenClearCode);

}

void sci0_ShowBin16(unsigned int iVal){
    
    iIndex = 0;

    for(x = 0; x < 16; x++){

        iBinaryArray[x] = 0;
    }

    while(iVal > 0){

        iBinaryArray[16 - iIndex - 1] = iVal % 2;
        iVal = iVal / 2;

        iIndex++;
        
    }
    
    for (i = 0 ; i < 16 ; i++)
    {

        cBinaryChar[i] = iBinaryArray[i] + '0';
    
    }
    
    sci0_txStr(cBinaryChar);

}

void BitwiseAnd(unsigned int iValue1, unsigned int iValue2){
    
    iResult = 0;
    
    iResult = iValue1 & iValue2;

    sci0_GotoXY(11, 12);

    sci0_ShowBin16(iResult);
    
}

void BitwiseOr(unsigned int iInput1, unsigned int iInput2){
    
    iResult2 = 0;
    
    iResult2 = iInput1 | iInput2;

    sci0_GotoXY(11, 12);

    sci0_ShowBin16(iResult2);
}