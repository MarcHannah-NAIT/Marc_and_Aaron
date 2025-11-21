#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

#include "pit.h"

// other includes, as *required* for this implementation

/////////////////////////////////////////////////////////////////////////////
// local prototypes
/////////////////////////////////////////////////////////////////////////////
unsigned long Clock_GetBusSpeed(void);
/////////////////////////////////////////////////////////////////////////////
// library variables
/////////////////////////////////////////////////////////////////////////////
unsigned long clockSpeed;
/////////////////////////////////////////////////////////////////////////////
// constants
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// function implementations
/////////////////////////////////////////////////////////////////////////////
void PIT_InitChannel(PIT_Channel ch, PIT_MicroTimer mt, PIT_Interrupt ie){
    
    // if(ch == PIT_CH0){
    //     if(mt == PIT_MT1){
    //         PITMUX |= PIT_CH0;
    //     }
    //     else if(mt == PIT_MT0){
    //         PITMUX &= ~PIT_CH0;
    //     }

    //     if(ie == PIT_IEN){
    //         PITINTE |= PITINTE_PINTE0_MASK;
    //     }
    //     else if(ie == PIT_IDIS){
    //         /*  2.1.3 Interrupt required  */
    //         PITINTE &= ~PITINTE_PINTE0_MASK;//Enable INterrupt for PIT0
    //     }

    //     /*  2.1.4 Enable channel  */
    //     PITCE |= PIT_CH0;  //Enable channel 0 (PIT0)
    // }
    // else  if(ch == PIT_CH1){
    //     if(mt == PIT_MT1){
    //         PITMUX |= PIT_CH1;
    //     }
    //     else if(mt == PIT_MT0){
    //         PITMUX &= ~PIT_CH1;
    //     }
        
    //     if(ie == PIT_IEN){
    //         PITINTE |= PITINTE_PINTE1_MASK;
    //     }
    //     else if(ie == PIT_IDIS){
    //         /*  2.1.3 Interrupt required  */
    //         PITINTE &= ~PITINTE_PINTE1_MASK;//Enable INterrupt for PIT1
    //     }

    //     /*  2.1.4 Enable channel  */
    //     PITCE |= PIT_CH1;  //Enable channel 1 (PIT1)
    // }
    // else  if(ch == PIT_CH2){
    //     if(mt == PIT_MT1){
    //         PITMUX |= PIT_CH2;
    //     }
    //     else if(mt == PIT_MT0){
    //         PITMUX &= ~PIT_CH2;
    //     }
        
    //     if(ie == PIT_IEN){
    //         PITINTE |= PITINTE_PINTE2_MASK;
    //     }
    //     else if(ie == PIT_IDIS){
    //         /*  2.1.3 Interrupt required  */
    //         PITINTE &= ~PITINTE_PINTE2_MASK;//Enable INterrupt for PIT2
    //     }

    //     /*  2.1.4 Enable channel  */
    //     PITCE |= PITCE_PCE2_MASK;  //Enable channel 2 (PIT2)
    // }
    // else  if(ch == PIT_CH3){
    //     if(mt == PIT_MT1){
    //         PITMUX |= PIT_CH3;
    //     }
    //     else if(mt == PIT_MT0){
    //         PITMUX &= ~PIT_CH3;
    //     }
         
    //     if(ie == PIT_IEN){
    //         PITINTE |= PITINTE_PINTE3_MASK;
    //     }
    //     else if(ie == PIT_IDIS){
    //         /*  2.1.3 Interrupt required  */
    //         PITINTE &= ~PITINTE_PINTE3_MASK;//Enable INterrupt for PIT3
    //     }

    //     /*  2.1.4 Enable channel  */
    //     PITCE |= PITCE_PCE3_MASK;  //Enable channel 3 (PIT3)
    // }

    if(mt == PIT_MT1){
        PITMUX |= ch;
    }
    else if(mt == PIT_MT0){
        PITMUX &= ~ch;
    }

    if(ie == PIT_IEN){
        PITINTE |= ch;
    }
    else if(ie == PIT_IDIS){
        /*  2.1.3 Interrupt required  */
        PITINTE &= ~ch;//Enable INterrupt
    }

    /*  2.1.4 Enable channel  */
    PITCE |= ch;  //Enable channel
}

void PIT_Start(void){
    
    PITCFLMT |= PITCFLMT_PITE_MASK;

}

void PIT_Delay_us(PIT_Channel ch, PIT_MicroTimer mt, unsigned int us){

    if(mt == PIT_MT1){
        PITMUX |= ch;
    }
    else if(mt == PIT_MT0){
        PITMUX &= ~ch;
    }

    PITINTE &= ~ch;

    PITCE |= ch;  //Enable channel

    clockSpeed = Clock_GetBusSpeed();

    clockSpeed /= 1000000;

    switch(ch){

        case PIT_CH0:
        PITLD0 = clockSpeed * us - 1;
        break;
        case PIT_CH1:
        PITLD1 = clockSpeed * us - 1;
        break;
        case PIT_CH2:
        PITLD2 = clockSpeed * us - 1;
        break;
        case PIT_CH3:
        PITLD3 = clockSpeed * us - 1;
        break;
        default:
        break;

    }

    if(!(PITCFLMT & PITCFLMT_PITE_MASK)){
        
        PITCFLMT |= PITCFLMT_PITE_MASK;

    }

    PITFLT |= ch; //Force load counter

    PITTF = ch;

    while(!(PITTF & ch));

    PITTF = ch;
}


