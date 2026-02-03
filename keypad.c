
/* keypad4x4.c */

#include "keypad.h"




void Keypad_Init(void) {
    // Columns = outputs
    TRISCbits.TRISC1 = 0;
    TRISCbits.TRISC2 = 0;
    TRISDbits.TRISD2 = 0;
    TRISCbits.TRISC4 = 0;


    // Rows = inputs
    TRISBbits.TRISB2 = 1;
    TRISBbits.TRISB3 = 1;
    TRISBbits.TRISB4 = 1;
    TRISBbits.TRISB5 = 1;
    
    INTCON2bits.RBPU = 0;

    COL1 = 1; 
    COL2 = 1; 
    COL3 = 1; 
    COL4 = 1;

}

char keycheck(void) {

    COL1 = 1; 
    COL2 = 1; 
    COL3 = 1; 
    COL4 = 1;

    // ---- COL1 ----
    COL1 = 0; 
    __delay_us(10);
    if (ROW1 == 0) { COL1 = 1; return '1'; }
    if (ROW2 == 0) { COL1 = 1; return '2'; }
    if (ROW3 == 0) { COL1 = 1; return '3'; }
    if (ROW4 == 0) { COL1 = 1; return 'A'; }
    COL1 = 1;


    // ---- COL2 ----
    COL2 = 0; 
    __delay_us(10);
    if (ROW1 == 0) { COL2 = 1; return '4'; }
    if (ROW2 == 0) { COL2 = 1; return '5'; }
    if (ROW3 == 0) { COL2 = 1; return '6'; }
    if (ROW4 == 0) { COL2 = 1; return 'B'; }
    COL2 = 1;


    // ---- COL3 ----
    COL3 = 0; 
    __delay_us(10);
    if (ROW1 == 0) { COL3 = 1; return '7'; }
    if (ROW2 == 0) { COL3 = 1; return '8'; }
    if (ROW3 == 0) { COL3 = 1; return '9'; }
    if (ROW4 == 0) { COL3 = 1; return 'C'; }
    COL3 = 1;


    // ---- COL4 ----
    COL4 = 0; 
    __delay_us(10);
    if (ROW1 == 0) { COL4 = 1; return '*'; }
    if (ROW2 == 0) { COL4 = 1; return '0'; }
    if (ROW3 == 0) { COL4 = 1; return '#'; }
    if (ROW4 == 0) { COL4 = 1; return 'D'; }
    COL4 = 1;

    return 0;

}



char Keypad_GetKey(void) {
    char k = 0;
    
    // wait for a press
    do { k = keycheck(); } while (k == 0);
    __delay_ms(25);
    
    // wait for release (prevents repeats while held)
    while (keycheck() != 0) { 
    __delay_us(5);
    }
    
    __delay_ms(25);
    return k;

}