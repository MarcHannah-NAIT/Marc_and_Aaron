/********************************************************************/
// HC12 Program:  Project01 2700 - RS-232 End to End
// Processor:     MC9S12XDP512
// Bus Speed:     20MHz
// Author:        Anthony Adsit
// Details:       A more detailed explanation of the program is entered here               
// Date:          Date Created
// Revision History :
//  each revision will have a date + desc. of changes



/********************************************************************/
// Library includes
/********************************************************************/
#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

#include "clock.h"
#include "sci.h"
#include "rti.h"
#include "sw_led.h"
#include "lcd.h"
#include "segs.h"
//Other system includes or your includes go here
#include <stdlib.h>
#include <stdio.h>


/********************************************************************/
//Defines
/********************************************************************/

/********************************************************************/
// Local Prototypes
/********************************************************************/
void RTI_Callback(void);
/********************************************************************/
// Global Variables
/********************************************************************/
unsigned char rxDataBufferOut[2048];
unsigned char dataOut;
int rxDataIndexOut = 0;
unsigned int msCounterOut = 0;
unsigned char pckCompleteOut = 0;
unsigned char sendingOut = 0;

unsigned char rxDataBufferIn[2048];
unsigned char dataIn;
int rxDataIndexIn = 0;
unsigned int msCounterIn = 0;
unsigned char pckCompleteIn = 0;
unsigned char receivingIn = 0;

unsigned char transmittingFlag = 0;
unsigned int transmittingDisplayCounter = 0;
unsigned char receivingFlag = 0;
unsigned int receivingDisplayCounter = 0;

unsigned long baudRateOut = 250000; 
char baudRateSegs[6]; 

SwState upState, downState;
/********************************************************************/
// Constants
/********************************************************************/

/********************************************************************/
// Main Entry
/********************************************************************/
void main(void)
{
  //Any main local variables must be declared here

  // main entry point
  _DISABLE_COP();
  EnableInterrupts;
  
/********************************************************************/
  // one-time initializations
/********************************************************************/
SWL_Init();
Clock_Set20MHZ();
RTI_InitCallback(&RTI_Callback);
sci0_Init_New(Clock_GetBusSpeed(), 115200, 1);
sci2_Init_New(Clock_GetBusSpeed(), baudRateOut, 1);
Segs_Init();
lcd_Init_New();

lcd_StringXY (1, 0, "2700 Project 01     ");
lcd_StringXY (2, 0, "RS-232 End to End   ");

(void)sprintf(baudRateSegs, "%lu", baudRateOut);
Segs_Decimal(baudRateSegs, sizeof(baudRateSegs), Segs_LineTop);
/********************************************************************/
  // main program loop
/********************************************************************/

  for (;;)
  {
    //  if(sci0_readNoTransmit(&data)){/////////////////////////////////////////////////////////
    //     sci2_txByte(data);
    //   }
    if(baudRateOut == 115200){
      if(Sw_ProcessD_New(&downState, SWL_DOWN) == Pressed){
        baudRateOut = 9600;
        sci2_Init_New(Clock_GetBusSpeed(), baudRateOut, 1);

        Segs_Decimal("9600", 4, Segs_LineTop);
        Segs_ClearLine(Segs_LineBottom);
      }
    }
    else{
      if(Sw_ProcessD_New(&upState, SWL_UP) == Pressed){
        baudRateOut = 115200;
        sci2_Init_New(Clock_GetBusSpeed(), baudRateOut, 1);

        Segs_Decimal("115200", 6, Segs_LineTop);
      }
    }

    if(pckCompleteOut){

      pckCompleteOut = 0;

      sci2_txStr(rxDataBufferOut);
      //sci0_txStr(rxDataBuffer);

      // if(sci2_read(&data)){/////////////////////////////////////////////////////////
      //   sci0_txByte(data);
      // }

      //Clear buffer
      (void)memset(rxDataBufferOut, 0, rxDataIndexOut);
      rxDataIndexOut = 0;
      
      if(!transmittingFlag){
        SWL_ON(SWL_RED);
        transmittingFlag = 1;
        lcd_StringXY (3, 0, "Transmitting        ");
      }
    }

    if(pckCompleteIn){

      pckCompleteIn = 0;

      sci0_txStr(rxDataBufferIn);

      // if(sci2_read(&data)){/////////////////////////////////////////////////////////
      //   sci0_txByte(data);
      // }
      
      //Clear buffer
      (void)memset(rxDataBufferIn, 0, rxDataIndexIn);
      rxDataIndexIn = 0;     tttr
      
      if(!receivingFlag){
        SWL_ON(SWL_GREEN);
        receivingFlag = 1;
        lcd_StringXY (4, 0, "Receiving           ");
      }
    }
  }
}
/********************************************************************/
// Functions
/********************************************************************/

/********************************************************************/
// Interrupt Service Routines
/********************************************************************/
interrupt VectorNumber_Vsci0 void Vsci0_ISR(void)
{
  if(SCI0SR1 & SCI0SR1_RDRF_MASK)
  {//Masking the flag and reading data, clears the actual flag
    sendingOut = 1;
    msCounterOut = 0;
    
    if(sci0_read(&dataOut)){
      
      rxDataBufferOut[rxDataIndexOut++] = dataOut; //read character and add character to the buffer
    }
  }
}

interrupt VectorNumber_Vsci2 void Vsci2_ISR(void)
{
  if(SCI2SR1 & SCI2SR1_RDRF_MASK)
  {//Masking the flag and reading data, clears the actual flag
    receivingIn = 1;
    msCounterIn = 0;
    
    if(sci2_read(&dataIn)){
      
      rxDataBufferIn[rxDataIndexIn++] = dataIn; //read character and add character to the buffer
    }
  }
}

void RTI_Callback(void)
{
  if(++transmittingDisplayCounter > 999){
    transmittingDisplayCounter = 0;
    transmittingFlag = 0;
    //Clear lcd line two
    lcd_Clear_Line(3);
    SWL_OFF(SWL_RED);
  }

  if(++receivingDisplayCounter > 999){
    receivingDisplayCounter = 0;
    receivingFlag = 0;
    //Clear lcd line two
    lcd_Clear_Line(4);
    SWL_OFF(SWL_GREEN);
  }

  if(sendingOut)
  {
    if(++msCounterOut > 9)
    {//This is a 10ms timeout
      sendingOut = 0;
      pckCompleteOut = 1;
      transmittingDisplayCounter = 0;
    }
  }

  if(receivingIn)
  {
    if(++msCounterIn > 9)
    {//This is a 10ms timeout
      receivingIn = 0;
      pckCompleteIn = 1;
      receivingDisplayCounter = 0;
    }
  }
}