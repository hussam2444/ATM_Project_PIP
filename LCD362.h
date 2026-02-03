/* Microchip Technology Inc. and its subsidiaries.  You may use this software 
 * and any derivatives exclusively with Microchip products. 
 * 
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS".  NO WARRANTIES, WHETHER 
 * EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED 
 * WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A 
 * PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION 
 * WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION. 
 *
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
 * INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND 
 * WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS 
 * BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE.  TO THE 
 * FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS 
 * IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF 
 * ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
 *
 * MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE 
 * TERMS. 
 */

/* 
 * File:   
 * Author: 
 * Comments:
 * Revision history: 
 */

// This is a guard condition so that contents of this file are not included
// more than once.  
#ifndef XC_HEADER_LCD362_H
#define	XC_HEADER_LCD362_H


#include <xc.h> // include processor files - each processor file is guarded.  
#ifndef _XTAL_FREQ
#define _XTAL_FREQ 10000000
#endif

// This is LATE0 on our QwikFlash board, but it is LATE2 on PICGenios using the
// default (i.e. on board) LCD display. Using the spare parts LCD we can make it
// the same as our QwikFlash board
#define PIN_RS LATEbits.LATE0 
#define PIN_E  LATEbits.LATE1

// PORTD RD4-RD7 used for LCD connection to Hitachi chip
#define LCD_PORT PORTD
#define LCD_LAT LATD

#ifdef	__cplusplus
extern "C" {
#endif /* __cplusplus */

    // TODO If C++ is being used, regular C code needs function names to have C 
    // linkage so the functions can be used by the c code. 

#ifdef	__cplusplus


}
#endif /* __cplusplus */
void sendNibble(unsigned char x); // Send nibble to LCD in 4-bit mode
void sendCommand(unsigned char x); // Send a command to the LCD
void sendData(unsigned char x); // Send displayable value to LCD
void clearLCD(void); // Clear the LCD screen
void initLCD(void); // Initialize LCD
void writeString(unsigned char *s); // Write a string to the LCD
void writeChar(unsigned char c); // Write a single ASCII character to LCD
void setCursor(unsigned char c); // Set the cursor the cell passed in as argument
void setCursor2(unsigned char row, unsigned char column); // Set cursor using row (1-2), column (1-8) style 
void writeAsBinary(unsigned char num, unsigned char cursor); // Write num as 8 bit binary starting at cursor
void decimalToHex(long decNum, int row); // Write the decimal value in hex format in row
void writeHexToLCD(unsigned char hex, int row); // Write hex value at row
void shiftLCDRight(void); // Scroll LCD to the right
void shiftLCDLeft(void); // Scroll LCD to the left
void writeInteger(int v); // Write integer value at the previously set cursor location
void writeFloat(float f); // Write floating point value at the previously set cursor location



// --- Keypad Pin Definitions ---
// ROWS (Inputs with Pull-ups)
#define ROW1   PORTBbits.RB2
#define ROW2   PORTBbits.RB3
#define ROW3   PORTBbits.RB4
#define ROW4   PORTBbits.RB5

// COLS (Outputs - Scan Lines)
#define COL1   LATCbits.LATC1   // P4
#define COL2   LATCbits.LATC2   // P5
#define COL3   LATDbits.LATD2   // P6
#define COL4   LATCbits.LATC4   // P7

// Function Prototypes
void Keypad_Init(void);
char Keypad_Scan(void);
char Keypad_GetKey(void);

#endif	/* XC_HEADER_TEMPLATE_H */

