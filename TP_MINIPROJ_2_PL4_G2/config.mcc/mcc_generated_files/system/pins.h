/**
 * Generated Pins header File
 * 
 * @file pins.h
 * 
 * @defgroup  pinsdriver Pins Driver
 * 
 * @brief This is generated driver header for pins. 
 *        This header file provides APIs for all pins selected in the GUI.
 *
 * @version Driver Version  3.1.1
*/

/*
© [2026] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/

#ifndef PINS_H
#define PINS_H

#include <xc.h>

#define INPUT   1
#define OUTPUT  0

#define HIGH    1
#define LOW     0

#define ANALOG      1
#define DIGITAL     0

#define PULL_UP_ENABLED      1
#define PULL_UP_DISABLED     0

// get/set RA0 aliases
#define POT_TRIS                 TRISAbits.TRISA0
#define POT_LAT                  LATAbits.LATA0
#define POT_PORT                 PORTAbits.RA0
#define POT_WPU                  WPUAbits.
#define POT_OD                   ODCONAbits.
#define POT_ANS                  ANSELAbits.ANSA0
#define POT_SetHigh()            do { LATAbits.LATA0 = 1; } while(0)
#define POT_SetLow()             do { LATAbits.LATA0 = 0; } while(0)
#define POT_Toggle()             do { LATAbits.LATA0 = ~LATAbits.LATA0; } while(0)
#define POT_GetValue()           PORTAbits.RA0
#define POT_SetDigitalInput()    do { TRISAbits.TRISA0 = 1; } while(0)
#define POT_SetDigitalOutput()   do { TRISAbits.TRISA0 = 0; } while(0)
#define POT_SetPullup()          do { WPUAbits. = 1; } while(0)
#define POT_ResetPullup()        do { WPUAbits. = 0; } while(0)
#define POT_SetPushPull()        do { ODCONAbits. = 0; } while(0)
#define POT_SetOpenDrain()       do { ODCONAbits. = 1; } while(0)
#define POT_SetAnalogMode()      do { ANSELAbits.ANSA0 = 1; } while(0)
#define POT_SetDigitalMode()     do { ANSELAbits.ANSA0 = 0; } while(0)

// get/set RA1 aliases
#define LED1_TRIS                 TRISAbits.TRISA1
#define LED1_LAT                  LATAbits.LATA1
#define LED1_PORT                 PORTAbits.RA1
#define LED1_WPU                  WPUAbits.
#define LED1_OD                   ODCONAbits.
#define LED1_ANS                  ANSELAbits.ANSA1
#define LED1_SetHigh()            do { LATAbits.LATA1 = 1; } while(0)
#define LED1_SetLow()             do { LATAbits.LATA1 = 0; } while(0)
#define LED1_Toggle()             do { LATAbits.LATA1 = ~LATAbits.LATA1; } while(0)
#define LED1_GetValue()           PORTAbits.RA1
#define LED1_SetDigitalInput()    do { TRISAbits.TRISA1 = 1; } while(0)
#define LED1_SetDigitalOutput()   do { TRISAbits.TRISA1 = 0; } while(0)
#define LED1_SetPullup()          do { WPUAbits. = 1; } while(0)
#define LED1_ResetPullup()        do { WPUAbits. = 0; } while(0)
#define LED1_SetPushPull()        do { ODCONAbits. = 0; } while(0)
#define LED1_SetOpenDrain()       do { ODCONAbits. = 1; } while(0)
#define LED1_SetAnalogMode()      do { ANSELAbits.ANSA1 = 1; } while(0)
#define LED1_SetDigitalMode()     do { ANSELAbits.ANSA1 = 0; } while(0)

// get/set RA2 aliases
#define VREFN_TRIS                 TRISAbits.TRISA2
#define VREFN_LAT                  LATAbits.LATA2
#define VREFN_PORT                 PORTAbits.RA2
#define VREFN_WPU                  WPUAbits.
#define VREFN_OD                   ODCONAbits.
#define VREFN_ANS                  ANSELAbits.ANSA2
#define VREFN_SetHigh()            do { LATAbits.LATA2 = 1; } while(0)
#define VREFN_SetLow()             do { LATAbits.LATA2 = 0; } while(0)
#define VREFN_Toggle()             do { LATAbits.LATA2 = ~LATAbits.LATA2; } while(0)
#define VREFN_GetValue()           PORTAbits.RA2
#define VREFN_SetDigitalInput()    do { TRISAbits.TRISA2 = 1; } while(0)
#define VREFN_SetDigitalOutput()   do { TRISAbits.TRISA2 = 0; } while(0)
#define VREFN_SetPullup()          do { WPUAbits. = 1; } while(0)
#define VREFN_ResetPullup()        do { WPUAbits. = 0; } while(0)
#define VREFN_SetPushPull()        do { ODCONAbits. = 0; } while(0)
#define VREFN_SetOpenDrain()       do { ODCONAbits. = 1; } while(0)
#define VREFN_SetAnalogMode()      do { ANSELAbits.ANSA2 = 1; } while(0)
#define VREFN_SetDigitalMode()     do { ANSELAbits.ANSA2 = 0; } while(0)

// get/set RA3 aliases
#define VREFP_TRIS                 TRISAbits.TRISA3
#define VREFP_LAT                  LATAbits.LATA3
#define VREFP_PORT                 PORTAbits.RA3
#define VREFP_WPU                  WPUAbits.
#define VREFP_OD                   ODCONAbits.
#define VREFP_ANS                  ANSELAbits.ANSA3
#define VREFP_SetHigh()            do { LATAbits.LATA3 = 1; } while(0)
#define VREFP_SetLow()             do { LATAbits.LATA3 = 0; } while(0)
#define VREFP_Toggle()             do { LATAbits.LATA3 = ~LATAbits.LATA3; } while(0)
#define VREFP_GetValue()           PORTAbits.RA3
#define VREFP_SetDigitalInput()    do { TRISAbits.TRISA3 = 1; } while(0)
#define VREFP_SetDigitalOutput()   do { TRISAbits.TRISA3 = 0; } while(0)
#define VREFP_SetPullup()          do { WPUAbits. = 1; } while(0)
#define VREFP_ResetPullup()        do { WPUAbits. = 0; } while(0)
#define VREFP_SetPushPull()        do { ODCONAbits. = 0; } while(0)
#define VREFP_SetOpenDrain()       do { ODCONAbits. = 1; } while(0)
#define VREFP_SetAnalogMode()      do { ANSELAbits.ANSA3 = 1; } while(0)
#define VREFP_SetDigitalMode()     do { ANSELAbits.ANSA3 = 0; } while(0)

// get/set RA4 aliases
#define TMR_ENC_TRIS                 TRISAbits.TRISA4
#define TMR_ENC_LAT                  LATAbits.LATA4
#define TMR_ENC_PORT                 PORTAbits.RA4
#define TMR_ENC_WPU                  WPUAbits.
#define TMR_ENC_OD                   ODCONAbits.
#define TMR_ENC_ANS                  ANSELAbits.
#define TMR_ENC_SetHigh()            do { LATAbits.LATA4 = 1; } while(0)
#define TMR_ENC_SetLow()             do { LATAbits.LATA4 = 0; } while(0)
#define TMR_ENC_Toggle()             do { LATAbits.LATA4 = ~LATAbits.LATA4; } while(0)
#define TMR_ENC_GetValue()           PORTAbits.RA4
#define TMR_ENC_SetDigitalInput()    do { TRISAbits.TRISA4 = 1; } while(0)
#define TMR_ENC_SetDigitalOutput()   do { TRISAbits.TRISA4 = 0; } while(0)
#define TMR_ENC_SetPullup()          do { WPUAbits. = 1; } while(0)
#define TMR_ENC_ResetPullup()        do { WPUAbits. = 0; } while(0)
#define TMR_ENC_SetPushPull()        do { ODCONAbits. = 0; } while(0)
#define TMR_ENC_SetOpenDrain()       do { ODCONAbits. = 1; } while(0)
#define TMR_ENC_SetAnalogMode()      do { ANSELAbits. = 1; } while(0)
#define TMR_ENC_SetDigitalMode()     do { ANSELAbits. = 0; } while(0)

// get/set RA5 aliases
#define HB_LED_TRIS                 TRISAbits.TRISA5
#define HB_LED_LAT                  LATAbits.LATA5
#define HB_LED_PORT                 PORTAbits.RA5
#define HB_LED_WPU                  WPUAbits.
#define HB_LED_OD                   ODCONAbits.
#define HB_LED_ANS                  ANSELAbits.ANSA5
#define HB_LED_SetHigh()            do { LATAbits.LATA5 = 1; } while(0)
#define HB_LED_SetLow()             do { LATAbits.LATA5 = 0; } while(0)
#define HB_LED_Toggle()             do { LATAbits.LATA5 = ~LATAbits.LATA5; } while(0)
#define HB_LED_GetValue()           PORTAbits.RA5
#define HB_LED_SetDigitalInput()    do { TRISAbits.TRISA5 = 1; } while(0)
#define HB_LED_SetDigitalOutput()   do { TRISAbits.TRISA5 = 0; } while(0)
#define HB_LED_SetPullup()          do { WPUAbits. = 1; } while(0)
#define HB_LED_ResetPullup()        do { WPUAbits. = 0; } while(0)
#define HB_LED_SetPushPull()        do { ODCONAbits. = 0; } while(0)
#define HB_LED_SetOpenDrain()       do { ODCONAbits. = 1; } while(0)
#define HB_LED_SetAnalogMode()      do { ANSELAbits.ANSA5 = 1; } while(0)
#define HB_LED_SetDigitalMode()     do { ANSELAbits.ANSA5 = 0; } while(0)

// get/set RB0 aliases
#define RB0_BTN_TRIS                 TRISBbits.TRISB0
#define RB0_BTN_LAT                  LATBbits.LATB0
#define RB0_BTN_PORT                 PORTBbits.RB0
#define RB0_BTN_WPU                  WPUBbits.WPUB0
#define RB0_BTN_OD                   ODCONBbits.
#define RB0_BTN_ANS                  ANSELBbits.ANSB0
#define RB0_BTN_SetHigh()            do { LATBbits.LATB0 = 1; } while(0)
#define RB0_BTN_SetLow()             do { LATBbits.LATB0 = 0; } while(0)
#define RB0_BTN_Toggle()             do { LATBbits.LATB0 = ~LATBbits.LATB0; } while(0)
#define RB0_BTN_GetValue()           PORTBbits.RB0
#define RB0_BTN_SetDigitalInput()    do { TRISBbits.TRISB0 = 1; } while(0)
#define RB0_BTN_SetDigitalOutput()   do { TRISBbits.TRISB0 = 0; } while(0)
#define RB0_BTN_SetPullup()          do { WPUBbits.WPUB0 = 1; } while(0)
#define RB0_BTN_ResetPullup()        do { WPUBbits.WPUB0 = 0; } while(0)
#define RB0_BTN_SetPushPull()        do { ODCONBbits. = 0; } while(0)
#define RB0_BTN_SetOpenDrain()       do { ODCONBbits. = 1; } while(0)
#define RB0_BTN_SetAnalogMode()      do { ANSELBbits.ANSB0 = 1; } while(0)
#define RB0_BTN_SetDigitalMode()     do { ANSELBbits.ANSB0 = 0; } while(0)

// get/set RB1 aliases
#define RB1_BTN_TRIS                 TRISBbits.TRISB1
#define RB1_BTN_LAT                  LATBbits.LATB1
#define RB1_BTN_PORT                 PORTBbits.RB1
#define RB1_BTN_WPU                  WPUBbits.WPUB1
#define RB1_BTN_OD                   ODCONBbits.
#define RB1_BTN_ANS                  ANSELBbits.ANSB1
#define RB1_BTN_SetHigh()            do { LATBbits.LATB1 = 1; } while(0)
#define RB1_BTN_SetLow()             do { LATBbits.LATB1 = 0; } while(0)
#define RB1_BTN_Toggle()             do { LATBbits.LATB1 = ~LATBbits.LATB1; } while(0)
#define RB1_BTN_GetValue()           PORTBbits.RB1
#define RB1_BTN_SetDigitalInput()    do { TRISBbits.TRISB1 = 1; } while(0)
#define RB1_BTN_SetDigitalOutput()   do { TRISBbits.TRISB1 = 0; } while(0)
#define RB1_BTN_SetPullup()          do { WPUBbits.WPUB1 = 1; } while(0)
#define RB1_BTN_ResetPullup()        do { WPUBbits.WPUB1 = 0; } while(0)
#define RB1_BTN_SetPushPull()        do { ODCONBbits. = 0; } while(0)
#define RB1_BTN_SetOpenDrain()       do { ODCONBbits. = 1; } while(0)
#define RB1_BTN_SetAnalogMode()      do { ANSELBbits.ANSB1 = 1; } while(0)
#define RB1_BTN_SetDigitalMode()     do { ANSELBbits.ANSB1 = 0; } while(0)

// get/set RB2 aliases
#define LED2_TRIS                 TRISBbits.TRISB2
#define LED2_LAT                  LATBbits.LATB2
#define LED2_PORT                 PORTBbits.RB2
#define LED2_WPU                  WPUBbits.WPUB2
#define LED2_OD                   ODCONBbits.
#define LED2_ANS                  ANSELBbits.ANSB2
#define LED2_SetHigh()            do { LATBbits.LATB2 = 1; } while(0)
#define LED2_SetLow()             do { LATBbits.LATB2 = 0; } while(0)
#define LED2_Toggle()             do { LATBbits.LATB2 = ~LATBbits.LATB2; } while(0)
#define LED2_GetValue()           PORTBbits.RB2
#define LED2_SetDigitalInput()    do { TRISBbits.TRISB2 = 1; } while(0)
#define LED2_SetDigitalOutput()   do { TRISBbits.TRISB2 = 0; } while(0)
#define LED2_SetPullup()          do { WPUBbits.WPUB2 = 1; } while(0)
#define LED2_ResetPullup()        do { WPUBbits.WPUB2 = 0; } while(0)
#define LED2_SetPushPull()        do { ODCONBbits. = 0; } while(0)
#define LED2_SetOpenDrain()       do { ODCONBbits. = 1; } while(0)
#define LED2_SetAnalogMode()      do { ANSELBbits.ANSB2 = 1; } while(0)
#define LED2_SetDigitalMode()     do { ANSELBbits.ANSB2 = 0; } while(0)

// get/set RB3 aliases
#define LED3_TRIS                 TRISBbits.TRISB3
#define LED3_LAT                  LATBbits.LATB3
#define LED3_PORT                 PORTBbits.RB3
#define LED3_WPU                  WPUBbits.WPUB3
#define LED3_OD                   ODCONBbits.
#define LED3_ANS                  ANSELBbits.ANSB3
#define LED3_SetHigh()            do { LATBbits.LATB3 = 1; } while(0)
#define LED3_SetLow()             do { LATBbits.LATB3 = 0; } while(0)
#define LED3_Toggle()             do { LATBbits.LATB3 = ~LATBbits.LATB3; } while(0)
#define LED3_GetValue()           PORTBbits.RB3
#define LED3_SetDigitalInput()    do { TRISBbits.TRISB3 = 1; } while(0)
#define LED3_SetDigitalOutput()   do { TRISBbits.TRISB3 = 0; } while(0)
#define LED3_SetPullup()          do { WPUBbits.WPUB3 = 1; } while(0)
#define LED3_ResetPullup()        do { WPUBbits.WPUB3 = 0; } while(0)
#define LED3_SetPushPull()        do { ODCONBbits. = 0; } while(0)
#define LED3_SetOpenDrain()       do { ODCONBbits. = 1; } while(0)
#define LED3_SetAnalogMode()      do { ANSELBbits.ANSB3 = 1; } while(0)
#define LED3_SetDigitalMode()     do { ANSELBbits.ANSB3 = 0; } while(0)

// get/set RC1 aliases
#define IO_RC1_TRIS                 TRISCbits.TRISC1
#define IO_RC1_LAT                  LATCbits.LATC1
#define IO_RC1_PORT                 PORTCbits.RC1
#define IO_RC1_WPU                  WPUCbits.
#define IO_RC1_OD                   ODCONCbits.
#define IO_RC1_ANS                  ANSELCbits.
#define IO_RC1_SetHigh()            do { LATCbits.LATC1 = 1; } while(0)
#define IO_RC1_SetLow()             do { LATCbits.LATC1 = 0; } while(0)
#define IO_RC1_Toggle()             do { LATCbits.LATC1 = ~LATCbits.LATC1; } while(0)
#define IO_RC1_GetValue()           PORTCbits.RC1
#define IO_RC1_SetDigitalInput()    do { TRISCbits.TRISC1 = 1; } while(0)
#define IO_RC1_SetDigitalOutput()   do { TRISCbits.TRISC1 = 0; } while(0)
#define IO_RC1_SetPullup()          do { WPUCbits. = 1; } while(0)
#define IO_RC1_ResetPullup()        do { WPUCbits. = 0; } while(0)
#define IO_RC1_SetPushPull()        do { ODCONCbits. = 0; } while(0)
#define IO_RC1_SetOpenDrain()       do { ODCONCbits. = 1; } while(0)
#define IO_RC1_SetAnalogMode()      do { ANSELCbits. = 1; } while(0)
#define IO_RC1_SetDigitalMode()     do { ANSELCbits. = 0; } while(0)

// get/set RC2 aliases
#define IO_RC2_TRIS                 TRISCbits.TRISC2
#define IO_RC2_LAT                  LATCbits.LATC2
#define IO_RC2_PORT                 PORTCbits.RC2
#define IO_RC2_WPU                  WPUCbits.
#define IO_RC2_OD                   ODCONCbits.
#define IO_RC2_ANS                  ANSELCbits.ANSC2
#define IO_RC2_SetHigh()            do { LATCbits.LATC2 = 1; } while(0)
#define IO_RC2_SetLow()             do { LATCbits.LATC2 = 0; } while(0)
#define IO_RC2_Toggle()             do { LATCbits.LATC2 = ~LATCbits.LATC2; } while(0)
#define IO_RC2_GetValue()           PORTCbits.RC2
#define IO_RC2_SetDigitalInput()    do { TRISCbits.TRISC2 = 1; } while(0)
#define IO_RC2_SetDigitalOutput()   do { TRISCbits.TRISC2 = 0; } while(0)
#define IO_RC2_SetPullup()          do { WPUCbits. = 1; } while(0)
#define IO_RC2_ResetPullup()        do { WPUCbits. = 0; } while(0)
#define IO_RC2_SetPushPull()        do { ODCONCbits. = 0; } while(0)
#define IO_RC2_SetOpenDrain()       do { ODCONCbits. = 1; } while(0)
#define IO_RC2_SetAnalogMode()      do { ANSELCbits.ANSC2 = 1; } while(0)
#define IO_RC2_SetDigitalMode()     do { ANSELCbits.ANSC2 = 0; } while(0)

// get/set RC6 aliases
#define IO_RC6_TRIS                 TRISCbits.TRISC6
#define IO_RC6_LAT                  LATCbits.LATC6
#define IO_RC6_PORT                 PORTCbits.RC6
#define IO_RC6_WPU                  WPUCbits.
#define IO_RC6_OD                   ODCONCbits.
#define IO_RC6_ANS                  ANSELCbits.ANSC6
#define IO_RC6_SetHigh()            do { LATCbits.LATC6 = 1; } while(0)
#define IO_RC6_SetLow()             do { LATCbits.LATC6 = 0; } while(0)
#define IO_RC6_Toggle()             do { LATCbits.LATC6 = ~LATCbits.LATC6; } while(0)
#define IO_RC6_GetValue()           PORTCbits.RC6
#define IO_RC6_SetDigitalInput()    do { TRISCbits.TRISC6 = 1; } while(0)
#define IO_RC6_SetDigitalOutput()   do { TRISCbits.TRISC6 = 0; } while(0)
#define IO_RC6_SetPullup()          do { WPUCbits. = 1; } while(0)
#define IO_RC6_ResetPullup()        do { WPUCbits. = 0; } while(0)
#define IO_RC6_SetPushPull()        do { ODCONCbits. = 0; } while(0)
#define IO_RC6_SetOpenDrain()       do { ODCONCbits. = 1; } while(0)
#define IO_RC6_SetAnalogMode()      do { ANSELCbits.ANSC6 = 1; } while(0)
#define IO_RC6_SetDigitalMode()     do { ANSELCbits.ANSC6 = 0; } while(0)

// get/set RC7 aliases
#define IO_RC7_TRIS                 TRISCbits.TRISC7
#define IO_RC7_LAT                  LATCbits.LATC7
#define IO_RC7_PORT                 PORTCbits.RC7
#define IO_RC7_WPU                  WPUCbits.
#define IO_RC7_OD                   ODCONCbits.
#define IO_RC7_ANS                  ANSELCbits.ANSC7
#define IO_RC7_SetHigh()            do { LATCbits.LATC7 = 1; } while(0)
#define IO_RC7_SetLow()             do { LATCbits.LATC7 = 0; } while(0)
#define IO_RC7_Toggle()             do { LATCbits.LATC7 = ~LATCbits.LATC7; } while(0)
#define IO_RC7_GetValue()           PORTCbits.RC7
#define IO_RC7_SetDigitalInput()    do { TRISCbits.TRISC7 = 1; } while(0)
#define IO_RC7_SetDigitalOutput()   do { TRISCbits.TRISC7 = 0; } while(0)
#define IO_RC7_SetPullup()          do { WPUCbits. = 1; } while(0)
#define IO_RC7_ResetPullup()        do { WPUCbits. = 0; } while(0)
#define IO_RC7_SetPushPull()        do { ODCONCbits. = 0; } while(0)
#define IO_RC7_SetOpenDrain()       do { ODCONCbits. = 1; } while(0)
#define IO_RC7_SetAnalogMode()      do { ANSELCbits.ANSC7 = 1; } while(0)
#define IO_RC7_SetDigitalMode()     do { ANSELCbits.ANSC7 = 0; } while(0)

// get/set RD0 aliases
#define IO_RD0_TRIS                 TRISDbits.TRISD0
#define IO_RD0_LAT                  LATDbits.LATD0
#define IO_RD0_PORT                 PORTDbits.RD0
#define IO_RD0_WPU                  WPUDbits.
#define IO_RD0_OD                   ODCONDbits.
#define IO_RD0_ANS                  ANSELDbits.ANSD0
#define IO_RD0_SetHigh()            do { LATDbits.LATD0 = 1; } while(0)
#define IO_RD0_SetLow()             do { LATDbits.LATD0 = 0; } while(0)
#define IO_RD0_Toggle()             do { LATDbits.LATD0 = ~LATDbits.LATD0; } while(0)
#define IO_RD0_GetValue()           PORTDbits.RD0
#define IO_RD0_SetDigitalInput()    do { TRISDbits.TRISD0 = 1; } while(0)
#define IO_RD0_SetDigitalOutput()   do { TRISDbits.TRISD0 = 0; } while(0)
#define IO_RD0_SetPullup()          do { WPUDbits. = 1; } while(0)
#define IO_RD0_ResetPullup()        do { WPUDbits. = 0; } while(0)
#define IO_RD0_SetPushPull()        do { ODCONDbits. = 0; } while(0)
#define IO_RD0_SetOpenDrain()       do { ODCONDbits. = 1; } while(0)
#define IO_RD0_SetAnalogMode()      do { ANSELDbits.ANSD0 = 1; } while(0)
#define IO_RD0_SetDigitalMode()     do { ANSELDbits.ANSD0 = 0; } while(0)

// get/set RD1 aliases
#define IO_RD1_TRIS                 TRISDbits.TRISD1
#define IO_RD1_LAT                  LATDbits.LATD1
#define IO_RD1_PORT                 PORTDbits.RD1
#define IO_RD1_WPU                  WPUDbits.
#define IO_RD1_OD                   ODCONDbits.
#define IO_RD1_ANS                  ANSELDbits.ANSD1
#define IO_RD1_SetHigh()            do { LATDbits.LATD1 = 1; } while(0)
#define IO_RD1_SetLow()             do { LATDbits.LATD1 = 0; } while(0)
#define IO_RD1_Toggle()             do { LATDbits.LATD1 = ~LATDbits.LATD1; } while(0)
#define IO_RD1_GetValue()           PORTDbits.RD1
#define IO_RD1_SetDigitalInput()    do { TRISDbits.TRISD1 = 1; } while(0)
#define IO_RD1_SetDigitalOutput()   do { TRISDbits.TRISD1 = 0; } while(0)
#define IO_RD1_SetPullup()          do { WPUDbits. = 1; } while(0)
#define IO_RD1_ResetPullup()        do { WPUDbits. = 0; } while(0)
#define IO_RD1_SetPushPull()        do { ODCONDbits. = 0; } while(0)
#define IO_RD1_SetOpenDrain()       do { ODCONDbits. = 1; } while(0)
#define IO_RD1_SetAnalogMode()      do { ANSELDbits.ANSD1 = 1; } while(0)
#define IO_RD1_SetDigitalMode()     do { ANSELDbits.ANSD1 = 0; } while(0)

// get/set RD4 aliases
#define MOSI_TRIS                 TRISDbits.TRISD4
#define MOSI_LAT                  LATDbits.LATD4
#define MOSI_PORT                 PORTDbits.RD4
#define MOSI_WPU                  WPUDbits.
#define MOSI_OD                   ODCONDbits.
#define MOSI_ANS                  ANSELDbits.ANSD4
#define MOSI_SetHigh()            do { LATDbits.LATD4 = 1; } while(0)
#define MOSI_SetLow()             do { LATDbits.LATD4 = 0; } while(0)
#define MOSI_Toggle()             do { LATDbits.LATD4 = ~LATDbits.LATD4; } while(0)
#define MOSI_GetValue()           PORTDbits.RD4
#define MOSI_SetDigitalInput()    do { TRISDbits.TRISD4 = 1; } while(0)
#define MOSI_SetDigitalOutput()   do { TRISDbits.TRISD4 = 0; } while(0)
#define MOSI_SetPullup()          do { WPUDbits. = 1; } while(0)
#define MOSI_ResetPullup()        do { WPUDbits. = 0; } while(0)
#define MOSI_SetPushPull()        do { ODCONDbits. = 0; } while(0)
#define MOSI_SetOpenDrain()       do { ODCONDbits. = 1; } while(0)
#define MOSI_SetAnalogMode()      do { ANSELDbits.ANSD4 = 1; } while(0)
#define MOSI_SetDigitalMode()     do { ANSELDbits.ANSD4 = 0; } while(0)

// get/set RE0 aliases
#define DC_TRIS                 TRISEbits.TRISE0
#define DC_LAT                  LATEbits.LATE0
#define DC_PORT                 PORTEbits.RE0
#define DC_WPU                  WPUEbits.
#define DC_OD                   ODCONEbits.
#define DC_ANS                  ANSELEbits.ANSE0
#define DC_SetHigh()            do { LATEbits.LATE0 = 1; } while(0)
#define DC_SetLow()             do { LATEbits.LATE0 = 0; } while(0)
#define DC_Toggle()             do { LATEbits.LATE0 = ~LATEbits.LATE0; } while(0)
#define DC_GetValue()           PORTEbits.RE0
#define DC_SetDigitalInput()    do { TRISEbits.TRISE0 = 1; } while(0)
#define DC_SetDigitalOutput()   do { TRISEbits.TRISE0 = 0; } while(0)
#define DC_SetPullup()          do { WPUEbits. = 1; } while(0)
#define DC_ResetPullup()        do { WPUEbits. = 0; } while(0)
#define DC_SetPushPull()        do { ODCONEbits. = 0; } while(0)
#define DC_SetOpenDrain()       do { ODCONEbits. = 1; } while(0)
#define DC_SetAnalogMode()      do { ANSELEbits.ANSE0 = 1; } while(0)
#define DC_SetDigitalMode()     do { ANSELEbits.ANSE0 = 0; } while(0)

// get/set RE1 aliases
#define CS_TRIS                 TRISEbits.TRISE1
#define CS_LAT                  LATEbits.LATE1
#define CS_PORT                 PORTEbits.RE1
#define CS_WPU                  WPUEbits.
#define CS_OD                   ODCONEbits.
#define CS_ANS                  ANSELEbits.ANSE1
#define CS_SetHigh()            do { LATEbits.LATE1 = 1; } while(0)
#define CS_SetLow()             do { LATEbits.LATE1 = 0; } while(0)
#define CS_Toggle()             do { LATEbits.LATE1 = ~LATEbits.LATE1; } while(0)
#define CS_GetValue()           PORTEbits.RE1
#define CS_SetDigitalInput()    do { TRISEbits.TRISE1 = 1; } while(0)
#define CS_SetDigitalOutput()   do { TRISEbits.TRISE1 = 0; } while(0)
#define CS_SetPullup()          do { WPUEbits. = 1; } while(0)
#define CS_ResetPullup()        do { WPUEbits. = 0; } while(0)
#define CS_SetPushPull()        do { ODCONEbits. = 0; } while(0)
#define CS_SetOpenDrain()       do { ODCONEbits. = 1; } while(0)
#define CS_SetAnalogMode()      do { ANSELEbits.ANSE1 = 1; } while(0)
#define CS_SetDigitalMode()     do { ANSELEbits.ANSE1 = 0; } while(0)

/**
 * @ingroup  pinsdriver
 * @brief GPIO and peripheral I/O initialization
 * @param none
 * @return none
 */
void PIN_MANAGER_Initialize (void);

/**
 * @ingroup  pinsdriver
 * @brief Interrupt on Change Handling routine
 * @param none
 * @return none
 */
void PIN_MANAGER_IOC(void);


#endif // PINS_H
/**
 End of File
*/