#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

#include "lcd.h"
#include "rti.h"

// other includes, as *required* for this implementation

/////////////////////////////////////////////////////////////////////////////
// local prototypes
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// library variables
/////////////////////////////////////////////////////////////////////////////
unsigned int indexNumber;
unsigned int clearIndex;
char const blank[] = " ";
/////////////////////////////////////////////////////////////////////////////
// constants
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// function implementations
/////////////////////////////////////////////////////////////////////////////
void lcd_Busy (void){

    unsigned char inVal = 0;

    lcd_RSDown
    lcd_RWUp

    do
    {
        lcd_EUp
        lcd_MicroDelay

        inVal = PTH;
        lcd_EDown
    }
    while (inVal & 0x80);
}

void lcd_Inst(unsigned char val){

    lcd_Busy();

    lcd_RWDown
    lcd_RWDown

    PTH = val;

    lcd_EUp
    lcd_EDown

}

void lcd_Init(void){

    DDRK |= 0b00000111; 
    lcd_EDown; 
    lcd_RSDown; 
    lcd_RWDown; 
    RTI_Delay(100); 
  
    PTH= 0x38;
    lcd_Latch;
    RTI_Delay(15); 
  
    lcd_Latch; 
    RTI_Delay(1); 
  
    lcd_Inst(0x38); 
    lcd_Inst(0x0C); 
    lcd_Inst(0x01); 
    lcd_Inst(0x06);  

}

void lcd_Init_New(void){

    DDRK |= 0b00000111; 
    lcd_EDown; 
    lcd_RSDown; 
    lcd_RWDown; 
    RTI_Delay_ms(100); 
  
    PTH= 0x38;
    lcd_Latch;
    RTI_Delay_ms(15); 
  
    lcd_Latch; 
    RTI_Delay_ms(1); 
  
    lcd_Inst(0x38); 
    lcd_Inst(0x0C); 
    lcd_Inst(0x01); 
    lcd_Inst(0x06);  

}

void lcd_Data(unsigned char val){

    lcd_Busy();

    lcd_RWDown;
    lcd_RSUp;

    PTH = val;

    lcd_EUp;
    lcd_EDown;

}

void lcd_Clear(void){
    lcd_Inst(0x01);
}

void lcd_Home(void){
    lcd_Inst(0x02);
}

void lcd_ShiftL(void){
    lcd_Inst(0b00011000);
}

void lcd_ShiftR(void){
    lcd_Inst(0b00011100);
}

void lcd_ShiftLAlternate(void){
    lcd_Inst(0x10);
}

void lcd_ShiftRAlternate(void){
    lcd_Inst(0x14);
}

void lcd_DispControl(unsigned char curon, unsigned char blinkon){
    
    //(0x0E) cursor on 
    //(0x0D) blinking on
    lcd_Inst(curon | blinkon);
     
}

void lcd_String(char const * message){
    
    indexNumber = 0;

    while(message[indexNumber] != 0){
    lcd_Data(message[indexNumber]);
    ++indexNumber;
    }
}

void lcd_Addr(unsigned char addr){

    lcd_Inst(0x80 | addr);
}

void lcd_AddrXY(unsigned char iy, unsigned char ix){
    if(iy == 1){
        lcd_Addr(0 + ix);
    }
    if(iy == 2){
        lcd_Addr(64 + ix);
    }
    if(iy == 3){
        lcd_Addr(20 + ix);
    }
    if(iy == 4){
        lcd_Addr(84 + ix);
    }
}

void lcd_StringXY(unsigned char iy, unsigned char ix, char const * straddr){
    
    lcd_AddrXY(iy, ix);
    lcd_String(straddr);

}

char lcd_GetAddr(void){
    unsigned char iVal = 0;

    lcd_RSDown;
    lcd_RSUp;

    lcd_EUp;
    lcd_MicroDelay;
    iVal = PTH;
    lcd_EDown;

    return iVal & 0x7F;

}

void lcd_CGAddr(unsigned char addr){
    addr |= 0b01000000;
    lcd_Inst(addr);
}

void lcd_CGChar (unsigned char cgAddr, unsigned const char* cgData, int size){
    unsigned char a = 0;
    lcd_CGAddr(cgAddr);
    for(a = 0; a < size; a++){
        lcd_Data(cgData[a]);
    }
    lcd_Inst(0b10000000);
}

void lcd_Clear_Line(unsigned char line){
    
    for(clearIndex = 0; clearIndex < 20; clearIndex++){
        
        lcd_StringXY(line, clearIndex, blank);

    }

}