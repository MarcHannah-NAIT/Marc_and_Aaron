#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

#include "clock.h"

// other includes, as *required* for this implementation

/////////////////////////////////////////////////////////////////////////////
// local prototypes
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// library variables
/////////////////////////////////////////////////////////////////////////////
//THE CLOCK BUS SPEED VARIABLE IS SET TO THE DEFAULT CLOCK BUS SPEED
unsigned long clock_BusSpeed = DEF_BUS_CLOCK;

/////////////////////////////////////////////////////////////////////////////
// constants
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// function implementations
/////////////////////////////////////////////////////////////////////////////
void Clock_EnableOutput(ClockOutDiv div){
//void Clock_EnableOutput(void){
    //TO ENABLE THE EXTERNAL CLOCK WE NEED TO CLEAR THE NECLK BIT 
    ECLKCTL &=~ ECLKCTL_NECLK_MASK;

    // //DIVIDE ECLK BY 4 - LOOK AT THE TABLE 
    // //SET EDIV1 AND EDIV0 
    // ECLKCTL |= ECLKCTL_EDIV1_MASK | ECLKCTL_EDIV0_MASK; 

    //DIVIDE ECLK BY 4 - LOOK AT THE TABLE 
    //SET EDIV1 AND EDIV0 
    ECLKCTL |= div; 
}

void Clock_Set8MHZ(void){
    // //TO ENABLE THE EXTERNAL CLOCK WE NEED TO CLEAR THE NECLK BIT 
    // ECLKCTL &=~ECLKCTL_NECLK_MASK;

    // //DIVIDE ECLK BY 4 - LOOK AT THE TABLE 
    // //SET EDIV1 AND EDIV0 
    // ECLKCTL |= ECLKCTL_EDIV1_MASK | ECLKCTL_EDIV0_MASK; 
    //Clock_EnableOutput(ClockOutDiv4);

    //DISABLE PLL - CLKSEL - clear PLLSEL
    CLKSEL &=~ CLKSEL_PLLSEL_MASK;

    //SETS THE CLOCK BUS SPEED VARIABLE TO THE CURRENT BUS SPEED
    clock_BusSpeed = DEF_BUS_CLOCK;
}

void Clock_Set20MHZ(void){
    // //TO ENABLE THE EXTERNAL CLOCK WE NEED TO CLEAR THE NECLK BIT 
    // ECLKCTL &=~ECLKCTL_NECLK_MASK; 

    // //DIVIDE ECLK BY 4 - LOOK AT THE TABLE 
    // //SET EDIV1 AND EDIV0 
    // ECLKCTL |= ECLKCTL_EDIV1_MASK | ECLKCTL_EDIV0_MASK; 
    //Clock_EnableOutput(ClockOutDiv4);

    //INITIALIZE - BUS SPEED TO 20MHZ 

    //STEP 1 - INITIALIZE SYNR
    SYNR = 4;  

    //STEP 2 - INITIALIZE REFDV 
    REFDV = 3; 

    //STEP 3 - INITIALIZE PLLCTL
    //PLLCTL = 0b11111111 
    PLLCTL |= PLLCTL_PLLON_MASK | PLLCTL_AUTO_MASK; 

    //STEP 4 - WAIT FOR MY FLAG - CRGFLG_LOCK
    //NEED TO CHECK THE STATE OF THE BIT - NOT SET/CLEAR/TOGGLE -> DO NOT USE THE MASK 
    while(!CRGFLG_LOCK);  

    //STEP 5 - ENABLE PLL - CLKSEL - set PLLSEL
    CLKSEL |= CLKSEL_PLLSEL_MASK;
    
    //SETS THE CLOCK BUS SPEED VARIABLE TO THE CURRENT BUS SPEED
    clock_BusSpeed = 20000000;
}

void Clock_Set24MHZ(void){
    // //TO ENABLE THE EXTERNAL CLOCK WE NEED TO CLEAR THE NECLK BIT 
    // ECLKCTL &=~ECLKCTL_NECLK_MASK; 

    // //DIVIDE ECLK BY 4 - LOOK AT THE TABLE 
    // //SET EDIV1 AND EDIV0 
    // ECLKCTL |= ECLKCTL_EDIV1_MASK | ECLKCTL_EDIV0_MASK; 
    //Clock_EnableOutput(ClockOutDiv4);

    //INITIALIZE - BUS SPEED TO 24MHZ 

    //STEP 1 - INITIALIZE SYNR
    SYNR = 5;  

    //STEP 2 - INITIALIZE REFDV 
    REFDV = 3; 

    //STEP 3 - INITIALIZE PLLCTL
    //PLLCTL = 0b11111111 
    PLLCTL |= PLLCTL_PLLON_MASK | PLLCTL_AUTO_MASK; 

    //STEP 4 - WAIT FOR MY FLAG - CRGFLG_LOCK
    //NEED TO CHECK THE STATE OF THE BIT - NOT SET/CLEAR/TOGGLE -> DO NOT USE THE MASK 
    while(!CRGFLG_LOCK);  

    //STEP 5 - ENABLE PLL - CLKSEL - set PLLSEL
    CLKSEL |= CLKSEL_PLLSEL_MASK;

    //SETS THE CLOCK BUS SPEED VARIABLE TO THE CURRENT BUS SPEED
    clock_BusSpeed = 24000000;
}

void Clock_Set40MHZ(void){
    // //TO ENABLE THE EXTERNAL CLOCK WE NEED TO CLEAR THE NECLK BIT 
    // ECLKCTL &=~ECLKCTL_NECLK_MASK; 

    // //DIVIDE ECLK BY 4 - LOOK AT THE TABLE 
    // //SET EDIV1 AND EDIV0 
    // ECLKCTL |= ECLKCTL_EDIV1_MASK | ECLKCTL_EDIV0_MASK; 
    //Clock_EnableOutput(ClockOutDiv4);


    //INITIALIZE - BUS SPEED TO 40MHZ 

    //STEP 1 - INITIALIZE SYNR
    SYNR = 4;  

    //STEP 2 - INITIALIZE REFDV 
    REFDV = 1; 

    //STEP 3 - INITIALIZE PLLCTL
    //PLLCTL = 0b11111111 
    PLLCTL |= PLLCTL_PLLON_MASK | PLLCTL_AUTO_MASK; 

    //STEP 4 - WAIT FOR MY FLAG - CRGFLG_LOCK
    //NEED TO CHECK THE STATE OF THE BIT - NOT SET/CLEAR/TOGGLE -> DO NOT USE THE MASK 
    while(!CRGFLG_LOCK);  

    //STEP 5 - ENABLE PLL - CLKSEL - set PLLSEL
    CLKSEL |= CLKSEL_PLLSEL_MASK;

    //SETS THE CLOCK BUS SPEED VARIABLE TO THE CURRENT BUS SPEED
    clock_BusSpeed = 40000000;
}

unsigned long Clock_GetBusSpeed(void){
    //GETS THE CURRENT BUS SPEED
    return clock_BusSpeed;
}