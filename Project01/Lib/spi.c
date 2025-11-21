#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

#include "spi.h"

// other includes, as *required* for this implementation

/////////////////////////////////////////////////////////////////////////////
// local prototypes
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// library variables
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// constants
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// function implementations
/////////////////////////////////////////////////////////////////////////////
void SPI0_Init(void)
{
    /*
    SPI -> Datasheet CHAPTER 12

    BR prescaler = (SPPR + 1) x 2 ^ (SPR + 1)

    Example:
    To get 5[MHz] clock @ 20[MHz] BUS speed we do:

    BR prescaler = (3 + 1) x 2 ^ 0 = 4    

    SPI0BR_SPPR2 = 0   
    SPI0BR_SPPR1 = 0
    SPI0BR_SPPR0 = 1

    SPI0BR_SPR2 = 0
    SPI0BR_SPR1 = 0
    SPI0BR_SPR0 = 0
    */
   
    SPI0BR = /*SPI0BR_SPPR1_MASK | */SPI0BR_SPPR0_MASK; //5[MHz] baud rate, clock divisor / 4
    
    //Stop SPI clock in wait mode - not strictly necessary
    SPI0CR2 = SPI0CR2_SPISWAI_MASK | SPI0CR2_BIDIROE_MASK;

    //SPI System Enable BIT,     Master Mode,Active low cllocks,  Sampling at even edges, LSB first Enable
    SPI0CR1 = SPI0CR1_SPE_MASK | SPI0CR1_MSTR_MASK | SPI0CR1_CPOL_MASK | SPI0CR1_CPHA_MASK /*| SPI0CR1_LSBFE_MASK*/;  
    
}

void SPI0_Write(char data)
{
  char temp;
  while(!SPI0SR_SPTEF);   //wait for transmit data register empty
  SPI0DR = data;
  while(!SPI0SR_SPIF);  //wait until data can be read
  temp = SPI0DR;
}

void SPI0_WriteDAC(unsigned char dac, unsigned int value)
{
  static char byte1, byte2;

  value &= 0x3FF;  //mask to 10-bit
  value <<= 2;    //bitshift

  byte1 =  dac;

  byte2 = (unsigned char)value;
  byte1 |= ((unsigned char)(value>>8) & 0x0F);


  PTS_PTS7 = 0;
  SPI0_Write(byte1);
  SPI0_Write(byte2);
  PTS_PTS7 = 1;   

}
