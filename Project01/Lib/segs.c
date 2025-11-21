#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

#include "segs.h"

// other includes, as *required* for this implementation

/////////////////////////////////////////////////////////////////////////////
// local helpers
/////////////////////////////////////////////////////////////////////////////
#define Segs_WLATCH PORTA &= (~0x01); PORTA |= 0x01;
#define Segs_ML PORTA &= (~0x02);
#define Segs_MH PORTA |= 0x02;
/////////////////////////////////////////////////////////////////////////////
// local prototypes
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// library variables
/////////////////////////////////////////////////////////////////////////////
unsigned int index;
unsigned char bottomValue;
unsigned char upperValue;
unsigned char address2;
unsigned char firstValue;
unsigned char secondValue;
unsigned char thirdValue;
unsigned char fourthValue;
unsigned int decimalIndex;
unsigned int topPosition = 3;
/////////////////////////////////////////////////////////////////////////////
// constants
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// function implementations
/////////////////////////////////////////////////////////////////////////////
void Segs_Init(){
    PORTA |= 0x03;

    DDRA |= 0x03;

    DDRB |= 0xff;

    Segs_Clear();
}

void Segs_Normal(unsigned char Addr, unsigned char Value, Segs_DPOption dp){
    Addr &= 0x07;

    Addr |= 0b01011000;

    if(dp){
        Value &= (~0x80);
    }
    else{
        Value |= 0x80;
    }

    PORTB = Addr;
    Segs_MH

    Segs_WLATCH

    PORTB = Value;
    Segs_ML

    Segs_WLATCH
}

void Segs_Custom(unsigned char Addr, unsigned char Value, Segs_DPOption dp){
    Addr &= 0x07;

    Addr |= 0b01111000;

    if(dp){
        Value &= (~0x80);
    }
    else{
        Value |= 0x80;
    }

    PORTB = Addr;
    Segs_MH

    Segs_WLATCH

    PORTB = Value;
    Segs_ML

    Segs_WLATCH
}

void Segs_Clear(){
   
   for(index = 0; index < 8; index++){
        
    Segs_Custom(index, 0b10000000, Segs_DP_OFF);

   }

}

void Segs_ClearLine(Segs_LineOption line){

    if(line == Segs_LineTop){
        Segs_ClearDigit(0);
        Segs_ClearDigit(1);
        Segs_ClearDigit(2);
        Segs_ClearDigit(3);
    }
    else if(line == Segs_LineBottom){
        Segs_ClearDigit(4);
        Segs_ClearDigit(5);
        Segs_ClearDigit(6);
        Segs_ClearDigit(7);
    }
}

void Segs_8H(unsigned char address, unsigned char value){
    
    address &= 0x07;

    address |= 0b01111000;

    bottomValue = 0x0FFFFF & value;

    upperValue = (0xF0FFFF & value) >> 4;

    if(address == 7){
        address2 = 0;
    }
    else{
        address2 = address + 1;
    }

    Segs_Normal(address, upperValue, Segs_DP_OFF);
    Segs_Normal(address2, bottomValue, Segs_DP_OFF);

}

void Segs_16H(unsigned int iValue, Segs_LineOption Line){

    firstValue = 0x0FFFFF & iValue;

    secondValue = (0xF0FFFF & iValue) >> 4;

    thirdValue = (0xFF0FFF & iValue) >> 8;

    fourthValue = (0xFFF0FF & iValue) >> 12;

    if(Line == Segs_LineTop){
        Segs_Normal(3, firstValue, Segs_DP_OFF);
        Segs_Normal(2, secondValue, Segs_DP_OFF);
        Segs_Normal(1, thirdValue, Segs_DP_OFF);
        Segs_Normal(0, fourthValue, Segs_DP_OFF);
    }
    else{
        Segs_Normal(7, firstValue, Segs_DP_OFF);
        Segs_Normal(6, secondValue, Segs_DP_OFF);
        Segs_Normal(5, thirdValue, Segs_DP_OFF);
        Segs_Normal(4, fourthValue, Segs_DP_OFF);
    }
}

void Segs_16D(unsigned int iValue, Segs_LineOption Line){
    
    if(Line == Segs_LineTop){
        
        Send_Decode(3, iValue % 10);
        iValue /= 10;
        Send_Decode(2, iValue % 10);
        iValue /= 10;
        Send_Decode(1, iValue % 10);
        iValue /= 10;
        Send_Decode(0, iValue % 10);
        iValue /= 10;
        
    }

    if(Line == Segs_LineBottom){
        
        Send_Decode(7, iValue % 10);
        iValue /= 10;
        Send_Decode(6, iValue % 10);
        iValue /= 10;
        Send_Decode(5, iValue % 10);
        iValue /= 10;
        Send_Decode(4, iValue % 10);
        iValue /= 10;
    }
}

void Send_Decode(unsigned char addr, unsigned char data)
{
  //SEND A IN HEX TO SEG IN ADDRESS 5 
    //Need to present data on PORTB - DATASHEET FOR THE CONTROLLER (NOTES)
    //PORTB= 0b01011101; //only 3 least significat bo9t change (address)
    PORTB = 0b01011000; //create mask for address
    PORTB |=addr;  

    //COMMAND BYTE - PA1 =1 - SET
    PORTA |= PORTA_PA1_MASK; 

    //STROBE - DRIVE PA0 LOW FOR CERTAIN PERIOD OF TIME THEN HIGH
    //PA0 = 0 
    PORTA &=~PORTA_PA0_MASK; 
    //PA1 = 1; 
    PORTA |=PORTA_PA0_MASK; 

    //SEND DATA BYTE 
    //PRESENT DATA ON PORT B 
    //PORTB = 0b01111000; //send 8 hex with decimal point
    //PORTB = 0b11111000; //send 8 hex without decimal point
    PORTB = 0b10000000; //no decimal point 
    //PORTB = 0b00000000; //with decimal point 
    PORTB |= data; //send a hex without decimal point

    //DATA BYTE - PA1 = 0 - CLEARED
    PORTA &= ~PORTA_PA1_MASK;

    //STROBE - DRIVE PA0 LOW FOR CERTAIN PERIOD OF TIME THEN HIGH
    //STROBE IS THE SAME FOR DATA BYTE AND COMMAND BYTE 
    //PA0 = 0 
    PORTA &=~PORTA_PA0_MASK; 
    //PA1 = 1; 
    PORTA |=PORTA_PA0_MASK;
}

void Segs_ClearDigit(unsigned char pos){
  
    Segs_Custom(pos, 0b10000000, Segs_DP_OFF);

}

void Segs_AddDecimalPoint(unsigned char addr, unsigned int digit, unsigned int value, Segs_LineOption line){

    Segs_16D(value, line);

    Segs_Normal(addr, digit, Segs_DP_ON);
}

void Segs_Decimal(char* array, unsigned int sizeOfArray, Segs_LineOption line){

    int index;
    int offset = 4;
    int offsetTop = 0;

    for(index = 0; index < sizeOfArray; index++){
        
        if(line == Segs_LineTop){
            if(array[index] == '.'){
                offsetTop = 1;
                Segs_Normal((unsigned char)index - offsetTop, (unsigned char)array[index - 1], Segs_DP_ON);
            }
            else{
                Segs_Normal((unsigned char)index - offsetTop, (unsigned char)array[index], Segs_DP_OFF);
            }
        }
        else if(line == Segs_LineBottom){
            if(array[index] == '.'){
                offset = 3;
                Segs_Normal((unsigned char)index + offset, (unsigned char)array[index - 1], Segs_DP_ON);
            }
            else{
                Segs_Normal((unsigned char)index + offset, (unsigned char)array[index], Segs_DP_OFF);
            }
        }
        
    }
}
