/////////////////////////////////////////////////////////////////////////////
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        Anthony Adsit
// Details:       Serial Communication Interface (SCI) Library header file
// Revision History
//      Created:  MArch 22, 2024
//      Created on March 22, 2024
//      Updated for LAB1 March 29, 2024   
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Library Prototypes
/////////////////////////////////////////////////////////////////////////////
// Initialize SCI0 at 9600 BAUD
void sci0_Init(void);

// Set desired Baud Rate using programmatic route
void sci0_InitMath(unsigned long ulBusClock, unsigned long ulBaudRate);

void sci0_Init_New(unsigned long ulBusClock, unsigned long ulBaudRate, unsigned int interruptState);

void sci2_Init_New(unsigned long ulBusClock, unsigned long ulBaudRate, unsigned int interruptState);

// Non-blocking read of a byte, returns 1 if data present, otherwise 0
int sci0_read(unsigned char * pData);

int sci2_read(unsigned char * pData);

int sci0_read_other(unsigned char * pData);

// Send a byte to SCI0 (blocking)
void sci0_txByte(unsigned char data);

//void sci0_txStr(char const * straddr);
void sci0_txStr(unsigned char * straddr);

void sci2_txByte(unsigned char data);

void sci2_txStr(unsigned char * straddr);

int sci0_Peek(void);

void sci0_GotoXY(int iCol, int iRow);

void sci0_txStrXY(int iCol, int iRow, unsigned char * straddr);

void sci0_txArray(unsigned char* array, unsigned int size);

void sci0_ClearScreen(void);

void sci0_ShowBin16(unsigned int iVal);

void BitwiseAnd(unsigned int iValue1, unsigned int iValue2);

void BitwiseOr(unsigned int iInput1, unsigned int iInput2);
/////////////////////////////////////////////////////////////////////////////
// Hidden Helpers (local to implementation only)
/////////////////////////////////////////////////////////////////////////////
