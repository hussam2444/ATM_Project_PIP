
// PIC18F452 Configuration Bit Settings

// 'C' source line config statements

// CONFIG1H
#pragma config OSC = HS         // Oscillator Selection bits (HS oscillator)
#pragma config OSCS = OFF       // Oscillator System Clock Switch Enable bit (Oscillator system clock switch option is disabled (main oscillator is source))

// CONFIG2L
#pragma config PWRT = ON        // Power-up Timer Enable bit (PWRT enabled)
#pragma config BOR = ON         // Brown-out Reset Enable bit (Brown-out Reset enabled)
#pragma config BORV = 42        // Brown-out Reset Voltage bits (VBOR set to 4.2V)

// CONFIG2H
#pragma config WDT = OFF         // Watchdog Timer Enable bit (WDT enabled)
#pragma config WDTPS = 128      // Watchdog Timer Postscale Select bits (1:128)

// CONFIG3H
#pragma config CCP2MUX = ON     // CCP2 Mux bit (CCP2 input/output is multiplexed with RC1)

// CONFIG4L
#pragma config STVR = ON        // Stack Full/Underflow Reset Enable bit (Stack Full/Underflow will cause RESET)
#pragma config LVP = OFF         // Low Voltage ICSP Enable bit (Low Voltage ICSP enabled)

// CONFIG5L
#pragma config CP0 = OFF        // Code Protection bit (Block 0 (000200-001FFFh) not code protected)
#pragma config CP1 = OFF        // Code Protection bit (Block 1 (002000-003FFFh) not code protected)
#pragma config CP2 = OFF        // Code Protection bit (Block 2 (004000-005FFFh) not code protected)
#pragma config CP3 = OFF        // Code Protection bit (Block 3 (006000-007FFFh) not code protected)

// CONFIG5H
#pragma config CPB = OFF        // Boot Block Code Protection bit (Boot Block (000000-0001FFh) not code protected)
#pragma config CPD = OFF        // Data EEPROM Code Protection bit (Data EEPROM not code protected)

// CONFIG6L
#pragma config WRT0 = OFF       // Write Protection bit (Block 0 (000200-001FFFh) not write protected)
#pragma config WRT1 = OFF       // Write Protection bit (Block 1 (002000-003FFFh) not write protected)
#pragma config WRT2 = OFF       // Write Protection bit (Block 2 (004000-005FFFh) not write protected)
#pragma config WRT3 = OFF       // Write Protection bit (Block 3 (006000-007FFFh) not write protected)

// CONFIG6H
#pragma config WRTC = OFF       // Configuration Register Write Protection bit (Configuration registers (300000-3000FFh) not write protected)
#pragma config WRTB = OFF       // Boot Block Write Protection bit (Boot Block (000000-0001FFh) not write protected)
#pragma config WRTD = OFF       // Data EEPROM Write Protection bit (Data EEPROM not write protected)

// CONFIG7L
#pragma config EBTR0 = OFF      // Table Read Protection bit (Block 0 (000200-001FFFh) not protected from Table Reads executed in other blocks)
#pragma config EBTR1 = OFF      // Table Read Protection bit (Block 1 (002000-003FFFh) not protected from Table Reads executed in other blocks)
#pragma config EBTR2 = OFF      // Table Read Protection bit (Block 2 (004000-005FFFh) not protected from Table Reads executed in other blocks)
#pragma config EBTR3 = OFF      // Table Read Protection bit (Block 3 (006000-007FFFh) not protected from Table Reads executed in other blocks)

// CONFIG7H
#pragma config EBTRB = OFF      // Boot Block Table Read Protection bit (Boot Block (000000-0001FFh) not protected from Table Reads executed in other blocks)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.
#include <xc.h>
#include <stdlib.h>
#include <math.h>
#include "LCD362.h"
#include <string.h>
#define _XTAL_FREQ 10000000

#define Switch PORTBbits.RB1
#define Pressed 0

void initialize();

void INTR_Initialize(){
    INT0IE=1;
    INT1IE=1;
    INT0F=0;
    INT1F=0;
    IPEN=1;
    INTEDG0=1;
    INTEDG1=1;
    GIE=1;
    INT1IP=1;
}
void __interrupt(high_priority) ISR(void){
    
    // --- INT0: CANCEL BUTTON (RB0) ---
    if(INT0IF == 1){
        INT0IF = 0;
        Reset(); // Soft Reset to restart the program
    }

    // --- INT1: TAMPER / SECURITY ALARM (RB1) ---
    if(INT1IF == 1){
        INT1IF = 0; 
        clearLCD();
        setCursor2(1,1);
        writeString("!ALARM!");
        setCursor2(2,1);
        writeString("!Tamper!");

        while(1) {
        }
    }
}


void main(void) {
    unsigned char j;
    int counter;
    char a;
    char pin1[4];
    char pin2[4];
    char pin3[4];
    char attemptpin[4];
    char amt[3];
    int balance1;
    int balance2;
    int balance3;
    int *workingbalance;
    int attemptcounter;
    char deporwdraw;
    char digit_char;
    int i;
    int workingamt;
    initialize();
    INTR_Initialize();
    initLCD();    
    __delay_ms(100);
    clearLCD();    
    balance1=50;
    balance2=50;
    balance3=50;
    for (;;) {
        clearLCD(); 
        setCursor2(1,1);
        writeString("Welcome");
        setCursor2(2,1);
        writeString("to ATM");
        __delay_ms(3000);
        passwordsetting:
        clearLCD(); 
        setCursor2(1,1);
        writeString("PlzInput");
        setCursor2(2,1);
        writeString("Pin1:Neo");
        counter=0;
        while (counter!=4){
            a='?';
            a=Keypad_GetKey();
            if (a!='?'){
                pin1[counter]=a;
                counter+=1;
                __delay_ms(350);
            }
        }     
        clearLCD();
        setCursor2(1,1);
        writeChar(pin1[0]);
                setCursor2(1,2);
        writeChar(pin1[1]);
                setCursor2(1,3);
        writeChar(pin1[2]);
                setCursor2(1,4);
        writeChar(pin1[3]);
        __delay_ms(3000);
        clearLCD(); 
        setCursor2(1,1);
        writeString("PlzInput");
        setCursor2(2,1);
        writeString("Pin2:Sam");
        counter=0;
        while (counter!=4){
            a='?';
            a=Keypad_GetKey();
            if (a!='?'){
                pin2[counter]=a;
                counter+=1;
                __delay_ms(350);
            }
        }     
        clearLCD();
        setCursor2(1,1);
        writeChar(pin2[0]);
                setCursor2(1,2);
        writeChar(pin2[1]);
                setCursor2(1,3);
        writeChar(pin2[2]);
                setCursor2(1,4);
        writeChar(pin2[3]);
        __delay_ms(3000);
        clearLCD(); 
        setCursor2(1,1);
        writeString("PlzInput");
        setCursor2(2,1);
        writeString("Pin3:Ali");
        counter=0;
        while (counter!=4){
            a='?';
            a=Keypad_GetKey();
            if (a!='?'){
                pin3[counter]=a;
                counter+=1;
                __delay_ms(350);
            }
        }     
        clearLCD();
        setCursor2(1,1);
        writeChar(pin3[0]);
                setCursor2(1,2);
        writeChar(pin3[1]);
                setCursor2(1,3);
        writeChar(pin3[2]);
                setCursor2(1,4);
        writeChar(pin3[3]);
        __delay_ms(3000); //end loading phase
        
        
        loginpage:
        attemptcounter=0;
        clearLCD();
        setCursor2(1,1);
        writeString("EnterPin");
        setCursor2(2,1);
        writeString("To Login");
        trysequence:
        counter=0;
        while (counter!=4){
            a='?';
            a=Keypad_GetKey();
            if (a!='?'){
                attemptpin[counter]=a;
                counter+=1;
                __delay_ms(350);
            }
        }   
         // strncmp returns 0 if the two arrays are identical for 4 characters
        
        if (strncmp(attemptpin, pin1, 4) == 0) {
            clearLCD();
            workingbalance=&balance1;
            setCursor2(1,1);
            writeString("Welcome");
            setCursor2(2,1);
            writeString(" Neo!");
            __delay_ms(3000);
            // Add break or logic to exit the loop/proceed to transaction here
        }
        else if (strncmp(attemptpin, pin2, 4) == 0) {
            clearLCD();
            workingbalance=&balance2;
            setCursor2(1,1);
            writeString("Welcome");
            setCursor2(2,1);
            writeString(" Sam!");
            __delay_ms(3000);
        }
        else if (strncmp(attemptpin, pin3, 4) == 0) {
            clearLCD();
            workingbalance=&balance3;
            setCursor2(1,1);
            writeString("Welcome");
            setCursor2(2,1);
            writeString(" Ali!");
            __delay_ms(3000);
        }
        else {
            // This 'else' catches any case where the PINs did not match
            clearLCD();
            attemptcounter+=1;
            setCursor2(1,1);
            writeString("WrongPin");
            setCursor2(2,1);
            writeString("trynum:");
            setCursor2(2,8);
            writeInteger(attemptcounter);
            
            // Optional: Add logic to lock out after 3 tries
            if(attemptcounter >= 3) {
                 clearLCD();
                 writeString("LOCKED");
                 while(1); // Infinite loop to stop execution
            }

            goto trysequence; 
        }//end of login phase 
        
        moneychangelabel:
         clearLCD();
        setCursor2(1,1);
        writeString("Balance:");
        setCursor2(2,1);
        writeInteger(*workingbalance); 
        __delay_ms(3000);
       
        clearLCD();
        setCursor2(1,1);
        writeString("CashIn:1");
        setCursor2(2,1);
        writeString("wdraw:2");
        
        counter=0;
        
        a = '?'; 
        
        while (1) {
            a = Keypad_GetKey();
            
            // --- DEPOSIT LOGIC ---
            if (a == '1'){              
                __delay_ms(350); // Debounce
                clearLCD();
                setCursor2(1,1);
                writeString("DepAmt?");
                setCursor2(2,1);
                writeString("# to Enter");
                
                counter = 0;
                a = '?'; 
                
                while (counter < 3) {
                     char key = Keypad_GetKey();
                     
                     if (key == '#') break; 
                     
                     if (key != '?' && key != '#') {
                         amt[counter] = key;
                         // Display the digit as we type it
                         setCursor2(2, 10+counter);
                         writeChar(key);
                         counter++;
                         __delay_ms(350);
                     }
                }
                
                int transactionAmount = 0;
                for(i=0; i<counter; i++) {
                    digit_char = amt[i];
                    transactionAmount = (transactionAmount * 10) + (digit_char - '0');
                }

                *workingbalance = *workingbalance + transactionAmount;

                clearLCD();
                setCursor2(1,1);
                writeString("AmtAdded");
                setCursor2(2,1);
                writeInteger(*workingbalance);
                __delay_ms(3000);
                break;
            }
            
            // --- WITHDRAW LOGIC ---
            if (a == '2'){              
                __delay_ms(350);
                clearLCD();
                setCursor2(1,1);
                writeString("WdrawAmt?");
                setCursor2(2,1);
                writeString("# to Enter");
                
                counter = 0;
                a = '?';
                
                while (counter < 3) {
                     char key = Keypad_GetKey();
                     
                     if (key == '#') break;
                     
                     if (key != '?' && key != '#') {
                         amt[counter] = key;
                         setCursor2(2, 10+counter);
                         writeChar(key);
                         counter++;
                         __delay_ms(350);
                     }
                }
                
                // Convert Array to Integer
                int transactionAmount = 0;
                for(i=0; i<counter; i++) {
                    digit_char = amt[i];
                    transactionAmount = (transactionAmount * 10) + (digit_char - '0');
                }

                // Check if they have enough money
                if (transactionAmount > *workingbalance) {
                    clearLCD();
                    writeString("Insuff. Funds");
                    __delay_ms(2000);
                } else {
                    *workingbalance = *workingbalance - transactionAmount;
                    clearLCD();
                    setCursor2(1,1);
                    writeString("Remaining:");
                    setCursor2(2,1);
                    writeInteger(*workingbalance);
                    __delay_ms(3000);
                }
                break; // Exit transaction loop
            }}
            clearLCD();
            setCursor2(1,1);
            writeString("Logout:1");
            setCursor2(2,1);
            writeString("$Chng:2");
            while (1) {
            a = Keypad_GetKey();
            if(a=='1'){
                goto loginpage;
        }
            if(a=='2'){
                goto moneychangelabel;
        }
            }
        } // End of infinite for(;;) loop
}
/** Add or remove the necessary initializations here.
 */
void initialize() {
    ADCON1 = 0x0F;        // All Digital
    
    TRISD = 0x00;
    TRISE = 0x00;
    TRISBbits. TRISB0 = 1;
    TRISBbits. TRISB1 = 1;
    
    LATB = 0x00;
    LATC = 0x00;
    LATE = 0x00;
    LATE = 0x00;
    Keypad_Init();
}
