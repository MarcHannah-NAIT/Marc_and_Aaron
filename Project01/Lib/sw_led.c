#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

#include "sw_led.h"
#include "rti.h"

// other includes, as *required* for this implementation
// enum to describe LED indicator positions
// tag values represent actual bit positions

/////////////////////////////////////////////////////////////////////////////
// local prototypes
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// library variables
/////////////////////////////////////////////////////////////////////////////
unsigned int d;
unsigned int j;
/////////////////////////////////////////////////////////////////////////////
// constants
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// function implementations
/////////////////////////////////////////////////////////////////////////////

// init - must be called to init port PT1AD1
void SWL_Init (void)
{
    PT1AD1 &= 0b00011111; //turn off LED 
    DDR1AD1 = 0b11100000; //LEDs as output and switches as input 
    ATD1DIEN1 = 0b00011111; //enable input
}

///////////////////////////////////////////////////////////////
// LED functions
void SWL_ON (SWL_LEDColour led)
{
    PT1AD1 |= led;
}
void SWL_OFF (SWL_LEDColour led)
{
    PT1AD1 &= ~led;
}
void SWL_TOG (SWL_LEDColour led)
{
    PT1AD1 ^= led;
}
///////////////////////////////////////////////////////////////
// special LED function
//void SWL_AUX_ON (void);
//void SWL_AUX_OFF(void);

///////////////////////////////////////////////////////////////
// switch functions

// is a specific switch being pushed (T/F)
int SWL_Pushed (SWL_SwitchPos pos)
{ 
    return PT1AD1 & pos;
}

int SWL_PushedAlternate (SWL_SwitchPos pos)
{ 
    if(PT1AD1 & pos){
        return 1;
    }
    else{
        return 0;
    }
}

// is any switch being pushed (T/F)
int SWL_Any (void)
{
    return (PT1AD1 & (SWL_LEFT | SWL_CTR | SWL_RIGHT | SWL_UP | SWL_DOWN));
}

SwState Sw_Process(SwState *state, SWL_SwitchPos pos)
{

    if(SWL_Pushed(pos))
    {
        if(*state == Idle)
        {
            *state = Pressed;
        }
        else
        {
            *state = Held;
        }
    }
    
    else
    {
        if(*state == Held || *state == Pressed)
        {
            *state = Released;
        }
        else
        {
            *state = Idle;
        }
    }

    return *state;
}

//Delays 1ms at 8Mhz
void Delay_1ms(unsigned int delay)
{
  //This for loop allows to set the number of milliseconds to delay by
  for(d = 0; d < delay ; d++)
  {
    //This for loop delays for 1ms
    for(j = 0; j < 1330; j++)
    {

    }
  }

}

int SWL_PushedDeb (SWL_SwitchPos pos) 
{
  unsigned char sample1 = 0; 
  unsigned char sample2 = 1; 
  
  while (sample1 != sample2)
  {
    sample1 = PT1AD1 & 0b00011111; //sampling all switches
    RTI_Delay(10);
    sample2 = PT1AD1 & 0b00011111;
  }

  if(sample1 & pos)
    return 1;
  else
    return 0;
  
}

SwState Sw_ProcessD(SwState *state, SWL_SwitchPos pos)
{

    if(SWL_PushedDeb(pos))
    {
        if(*state == Idle)
        {
            *state = Pressed;
        }
        else
        {
            *state = Held;
        }
    }
    
    else
    {
        if(*state == Held || *state == Pressed)
        {
            *state = Released;
        }
        else
        {
            *state = Idle;
        }
    }

    return *state;
}

int SWL_PushedDeb_New (SWL_SwitchPos pos) 
{
  unsigned char sample1 = 0; 
  unsigned char sample2 = 1; 
  
  while (sample1 != sample2)
  {
    sample1 = PT1AD1 & 0b00011111; //sampling all switches
    RTI_Delay_ms(10);
    sample2 = PT1AD1 & 0b00011111;
  }

  if(sample1 & pos)
    return 1;
  else
    return 0;
  
}

SwState Sw_ProcessD_New(SwState *state, SWL_SwitchPos pos)
{

    if(SWL_PushedDeb_New(pos))
    {
        if(*state == Idle)
        {
            *state = Pressed;
        }
        else
        {
            *state = Held;
        }
    }
    
    else
    {
        if(*state == Held || *state == Pressed)
        {
            *state = Released;
        }
        else
        {
            *state = Idle;
        }
    }

    return *state;
}