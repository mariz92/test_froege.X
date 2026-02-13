/* 
 * File:   froege_main.c
 * Author: marie
 *
 * Created on 11 February 2026, 15:20
 */


#include <xc.h>
#include "user_froege.c"
#include "froege_header.h"
#include <libpic30.h> // For __delay_ms

#pragma config ICS = PGD3               // ICD Communication Channel Select bits (Communicate on PGEC3 and PGED3)
#pragma config FWDTEN = ON_SW             // Watchdog Timer Enable bit (Watchdog timer enabled/disabled by user software)
#pragma config FNOSC = FRCPLL  // Explicitly set oscillator to FRCPLL (default for dsPIC33CK)

// Define FCY based on FRCPLL (adjust if your clock is different; e.g., 90000000UL for 90 MIPS)
#define FCY 7370000UL  // Updated to match your original calc; change to actual value (e.g., 90000000UL)


// System clock frequency FCY used in libpic30 for __delay_ functions.
// Note: FCY = FOSC/2 for dsPIC & PIC24
// Note: Default FOSC is FRCDIVN, and FOSC = FRC/1 as FRCDIV is div-by-1 at reset. 
// FRC is ~7.37MHz



// Delay function (in ms)
void Delay_ms(unsigned int ms) {
    unsigned long loops = (FCY / 1000) * ms / 10;  // Rough approximation; adjust divisor for tuning
    while (loops--) {
        asm("nop");  // No-op for delay
    }
}

// LCD functions 
void command(u8 i) {
    D4 = i & 0x01;
    D5 = (i >> 1) & 0x01;
    D6 = (i >> 2) & 0x01;
    D7 = (i >> 3) & 0x01;
    LCD_RS = 0;
    Nybble();
    i = i << 4;
    D4 = i & 0x01;
    D5 = (i >> 1) & 0x01;
    D6 = (i >> 2) & 0x01;
    D7 = (i >> 3) & 0x01;
    Nybble();
}

void write(u8 i) {
    D4 = i & 0x01;
    D5 = (i >> 1) & 0x01;
    D6 = (i >> 2) & 0x01;
    D7 = (i >> 3) & 0x01;
    LCD_RS = 1;
    Nybble();
    i = i << 4;
    D4 = i & 0x01;
    D5 = (i >> 1) & 0x01;
    D6 = (i >> 2) & 0x01;
    D7 = (i >> 3) & 0x01;
    Nybble();
}

void Nybble() {
    LCD_EN = 1;
    Delay_ms(1);  // Using custom delay
    LCD_EN = 0;
}

void init() {
    D4 = 0; D5 = 0; D6 = 0; D7 = 0;
    Delay_ms(100);
    D4 = 0; D5 = 0; D6 = 0; D7 = 1;  // 0x30
    LCD_RS = 0;
    Nybble();
    Delay_ms(5);
    Nybble();
    Delay_ms(1);
    Nybble();
    Delay_ms(1);
    D4 = 0; D5 = 0; D6 = 1; D7 = 0;  // 0x20
    Nybble();
    command(0x28);
    command(0x0C);
    command(0x06);
    command(0x01);
    Delay_ms(2);
}
int main(void) 
{   
    TRISDbits.TRISD10=0; // Set LED GPIO to output
    // Set TRIS for LCD pins as outputs
    TRIS_RS = 0;
    TRIS_EN = 0;
    D4_TRIS = 0;
    D5_TRIS = 0;
    D6_TRIS = 0;
    D7_TRIS = 0;
    

    
    // Initialize LCD
    init();
    
    // Test: Write to LCD
    write('H'); write('e'); write('l'); write('l'); write('o');
    command(0xC0);  // Move to second line (address 0x40)
    write('W'); write('o'); write('r'); write('l'); write('d');
    
    while (1) {
        LED = 1;
        Delay_ms(500);
        LED = 0;
        Delay_ms(500);
    }
    return 0;
}
