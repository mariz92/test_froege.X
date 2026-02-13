/* 
 * File:   froege_header.h
 * Author: marie
 *
 * Created on 11 February 2026, 15:21
 */

#ifndef FROEGE_HEADER_H
#define	FROEGE_HEADER_H

#define u8 unsigned char
#define s8 signed char
#define u16 unsigned short
#define s16 signed short
#define u32 unsigned long
#define s32 signed long

#define _XTAL_FREQ 8000000
// Define pins

//builtin LED
#define LED LATDbits.LATD10 

  //LCD Control pins

    #define LCD_RS        LATAbits.LATA3
    #define LCD_EN        LATBbits.LATB11

    #define TRIS_RS     TRISAbits.TRISA3    /* TRIS for RS */
    #define TRIS_EN     TRISBbits.TRISB11   /* TRIS for E */

    #define D7           LATAbits.LATA1
    #define D6           LATDbits.LATD1
    #define D5           LATDbits.LATD8
    #define D4           LATBbits.LATB10

    #define D7_TRIS           TRISAbits.TRISA1
    #define D6_TRIS           TRISDbits.TRISD1
    #define D5_TRIS           TRISDbits.TRISD8
    #define D4_TRIS           TRISDbits.TRISD10

//lED
/*#define builtin_led LATFbits.LATF3 //potentiellement a supprimer
#define red_led LATFbits.LATF4
#define ora_led LATFbits.LATF5
#define gre_led LATFbits.LATF6

//HX711
#define HX711_dt_in PORTDbits.RD0 //HX711_DT_PORT
#define HX711_dt_tris TRISDbits.TRISD0 // HX711_DT_TRIS

#define HX711_sck_out LATDbits.LATD1 // HX711_SCK_LAT
#define HX711_sck_tris TRISDbits.TRISD1 // HX711_SCK_TRI

//ADC
#define RA0_adph 0   // ADPCH value for RA0 RA0_CHANNEL
#define RA2_adph 2   // ADPCH value for RA2 RA2_CHANNEL*/

void InitApp(void);


#endif	/* FROEGE_HEADER_H */

