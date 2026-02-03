/* keypad4x4.h 
 * Rows = INPUTS (with external pull-ups on P0?P3 ? RB2?RB5)
 * Cols = OUTPUTS (RC1, RC2, RD2, RC4)
 * Returns: '0'?'9', 'A'?'D', '*', '#', or 0 if none
 */

#ifndef KEYPAD4X4_H
#define KEYPAD4X4_H

#include <xc.h>

#ifndef _XTAL_FREQ
#define _XTAL_FREQ 10000000
#endif




// ROWS (inputs)
#define ROW1 PORTBbits.RB2
#define ROW2 PORTBbits.RB3
#define ROW3 PORTBbits.RB4
#define ROW4 PORTBbits.RB5

// COLS (outputs)
#define COL1 LATCbits.LATC1
#define COL2 LATCbits.LATC2
#define COL3 LATDbits.LATD2
#define COL4 LATCbits.LATC4


void Keypad_Init(void);
char keycheck(void);     // non-blocking: returns 0 if no key
char Keypad_GetKey(void);   // blocking: waits for press+release

#endif

