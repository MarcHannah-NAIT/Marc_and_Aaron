#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

#include "rti.h"

// other includes, as *required* for this implementation

/////////////////////////////////////////////////////////////////////////////
// local prototypes
/////////////////////////////////////////////////////////////////////////////
//void function(void);
void (*RTI_Callback_Function)(void) = DummyFunction;

/////////////////////////////////////////////////////////////////////////////
// library variables
/////////////////////////////////////////////////////////////////////////////
unsigned int delay;
volatile unsigned int rti_delay_ms;
volatile unsigned int millisecondInput;
volatile unsigned int millisecondsCount;

/////////////////////////////////////////////////////////////////////////////
// constants
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// function implementations
/////////////////////////////////////////////////////////////////////////////
void RTI_Delay(unsigned long Intervalms){

    RTICTL = 0;

    if(CRGFLG_RTIF)
    {
      CRGFLG = CRGFLG_RTIF_MASK;
    }

    RTICTL = 0b10010111;

    for(delay = 0; delay < Intervalms; delay++)
    {      
      while(!CRGFLG_RTIF);
      
      CRGFLG = CRGFLG_RTIF_MASK;
      
    }

    RTICTL = 0;
}

void RTI_Init(void){
    RTICTL = 0b10010111;
}

void RTI_Init_New(void){
    RTICTL = 0b10010111;//RTI - Decimal, divider 2000, mod8 counter -> 1ms

    CRGINT |= CRGINT_RTIE_MASK; //0b10000000, Enable RTI interrupt
}

void RTI_Delay_ms(unsigned int timeout){
  
  //RTI_Init_New();

  rti_delay_ms = timeout;

  while(rti_delay_ms);

}

void RTI_InitCallback(void(*function)(void)){
  
  RTI_Init_New();

  RTI_Callback_Function = function;

  millisecondInput = 1;

}

void RTI_InitCallback_ms(void(*function)(void), unsigned int milliseconds){
  
  RTI_Init_New();
  
  RTI_Callback_Function = function;

  millisecondInput = milliseconds;

}

void DummyFunction(void){

}

interrupt VectorNumber_Vrti void Vrti_ISR(void)
{
  CRGFLG = CRGFLG_RTIF_MASK; //clear flag;
  
  if(rti_delay_ms)
  {
    --rti_delay_ms;
  }

  if(++millisecondsCount > millisecondInput - 1){
    
    RTI_Callback_Function();
    
    millisecondsCount = 0;
    
  }

}  



