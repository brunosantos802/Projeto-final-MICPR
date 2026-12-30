 /*
 * MINIPROJ: P2
 * TURMA: PL4
 * GRUPO: 2
 *
 * NOME: Bruno Fernandes dos Santos
 * NUMERO: 2024114032
 *
 * NOME: Diogo Oliveira
 * NUMERO: 2242423
 */
 
 /*
 * MAIN Generated Driver File
 * 
 * @file main.c
 * 
 * @defgroup main MAIN
 * 
 * @brief This is the generated driver implementation file for the MAIN driver.
 *
 * @version MAIN Driver Version 1.0.2
 *
 * @version Package Version: 3.1.2
*/

/*
� [2026] Microchip Technology Inc. and its subsidiaries.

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


/*NOTES
    PWM ECCP1 NOTES:
        ECCP1_LoadDutyValue(0); //JUST A NOTE ON HOW TO DO THIS LATER
        0% = 0
        100% = 752




*/ 

//INCLUDES
#include "mcc_generated_files/system/system.h"
#include <stdio.h>
#include "lib_ili9341.h" //Display Driver Library
#include "tft_images.h"
//--------------------------------

//DEFINES
#define MAX_SPEED 600 //max motor speed at 100% duty [RPM]
#define MAX_PWM 750 //PWM value for 100% duty (really 752, rounded down to keep the math in whole numbers)
#define MIN_PWM 0 //PWM value for 0% duty
/*Defines specific to the display*/
#define bg_color 0x3419
#define text_color 0xfe00 //values obtained from https://rgbcolorpicker.com/
#define header_color ILI9341_NAVY //header bar, darker than bg_color
#define line_color WHITE //card outlines, labels and separators

//GLOBAL VARIABLES
//volatile = also changed/read inside an ISR, so the compiler must always re-read it from memory

//TIMER 1 (control cycle + heartbeat)
volatile uint8_t heartbeat_counter = 0; //TMR1 overflows (50 ms each) since the last heartbeat LED toggle

//ADC (potentiometer)
volatile uint16_t avg_adc_reading = 0; //average of the last 5 ADC readings [raw, 0-1023]
volatile uint16_t current = 0; //running sum of ADC readings until 5 are collected [raw, max 5*1023]
volatile uint8_t adc_count = 0; //how many ADC readings are in 'current' so far [0-5]

//MOTOR / PWM
volatile uint16_t pwm = 0; //current duty value loaded into ECCP1 [0-MAX_PWM]
volatile uint16_t max_pwm = MAX_PWM; //duty limit set in menu option 4 [PWM units, 50-100% of MAX_PWM] [DEFAULT 100%]
volatile bool motor_on = 1; //0 = motor turned off in menu option 1 (pot and buttons ignored), 1 = normal [DEFAULT 1]
volatile uint32_t velocidade = 0; //requested speed from the current pwm [RPM, 0-MAX_SPEED]

//BUTTONS
volatile bool use_potentiometer = 1; //1 = pot controls the motor, 0 = buttons do [DEFAULT 1]
volatile uint8_t button_step = 10; //button step chosen in menu option 3 [1/2/5/10 %] [DEFAULT 10]
volatile uint8_t increase_pwm_by_step = 75; //button_step converted to PWM units by map_step() [DEFAULT 75 = 10%]

//ENCODER
volatile uint32_t encoder_time = 0; //time between the last two encoder rising edges [TMR5 ticks, 1 tick = 8/3 us], 0 = motor stopped
volatile uint16_t encoder_speed = 0; //real motor speed calculated from encoder_time [RPM]

//UART MENU
uint8_t rxData; //UNUSED - can be deleted
char menu_select = '0'; //last key received from the terminal
uint8_t menu_state = 0; //0 = main menu, 2/3/4 = waiting for the answer to that submenu
uint8_t limit_input = 0; //digits typed so far in menu option 4 [0-100]

//DISPLAY: UPDATE FLAG
volatile bool update_display = 1; //1 means redraw screen (set by control cycle, buttons and menu; starts at 1 so values show at boot)
//--------------------------------

//FUNTIONS
//MENU FUNCTIONS
void map_step(uint8_t button_step){
    switch(button_step){
        case 1:
            increase_pwm_by_step = 7; //was really 7.52 but oh well
            break;
        case 2:
            increase_pwm_by_step = 15; //was really 15.04
            break;
        case 5:
            increase_pwm_by_step = 37; //was meant to be 37.6 
            break;
        case 10:
            increase_pwm_by_step = 75; //was meant to be 75.2
            break;
    }
}

void update_requested_speed(void){
    velocidade = ((uint32_t)MAX_SPEED*pwm)/MAX_PWM;
}

void display_main_menu(void){
    printf("\r\nMenu Inicial:");
    printf("\r\n");
    printf("\r\n1 - Desligar o motor");
    printf("\r\n2 - Selecionar controlo (potenciometro/botoes)");
    printf("\r\n3 - Definir passo dos botoes (1/2/5/10 %%)");
    printf("\r\n4 - Definir limite maximo de velocidade (50-100 %%)");
    printf("\r\n5 - Mostrar velocidade atual");
    printf("\r\n6 - Mostrar duty-cycle atual");
    printf("\r\n7 - Mostrar Log de velocidade");
}

void cursor(void){
    printf("\r\n");
    printf("\r\n0 - Voltar ao Menu Inicial");
    printf("\r\n> ");
}

//returns to the main menu: resets the state and redraws the menu
void back_to_main(void){
    menu_state = 0;
    update_display = 1; //options 2/3/4 may have changed mode, step or limit
    EUSART1_Write(12); //clear the terminal
    display_main_menu();
    cursor();
}

/*
* UART menu, called every loop from main (never blocks)
* each key press is handled in its own call to menu()
* menu_state remembers which question was asked last, so the same key
* means different things in the main menu and in each submenu
*/
void menu (void){
    if (EUSART1_IsRxReady()){ //only runs when a NEW byte arrived
        menu_select = EUSART1_Read(); //reading consumes the byte
        EUSART1_Write(menu_select); //echo

        switch (menu_state){
            //MAIN MENU
            case 0:
                switch (menu_select){
                    case '0':
                        back_to_main();
                        break;
                    case '1':
                        EUSART1_Write(12);
                        printf("\r\nDESLIGAR O MOTOR:");
                        printf("\r\n");
                        INTERRUPT_GlobalInterruptDisable(); //pwm is 16-bit and read by ISRs, write it atomically
                        motor_on = 0; //blocks pot and buttons until a control mode is chosen again
                        pwm = 0;
                        ECCP1_LoadDutyValue(0);
                        update_requested_speed();
                        INTERRUPT_GlobalInterruptEnable();
                        update_display = 1; //show duty 0 and the red OFF dot
                        printf("\r\nMotor desligado. Selecione um metodo de controlo (opcao 2) para voltar a ligar.");
                        cursor();
                        break;
                    case '2':
                        EUSART1_Write(12);
                        printf("\r\nMETODO DE CONTROLO:");
                        printf("\r\n");
                        printf("\r\nSelecione o metodo de controlo pretendido:");
                        printf("\r\n1 - potenciometro");
                        printf("\r\n2 - botoes");
                        printf("\r\n> ");
                        menu_state = 2; //next key is the answer to this submenu
                        break;
                    case '3':
                        EUSART1_Write(12);
                        printf("\r\nPASSO DOS BOTOES:");
                        printf("\r\n");
                        printf("\r\nSelecione o passo:");
                        printf("\r\n1 - 1 %%");
                        printf("\r\n2 - 2 %%");
                        printf("\r\n3 - 5 %%");
                        printf("\r\n4 - 10 %%");
                        printf("\r\n> ");
                        menu_state = 3;
                        break;
                    case '4':
                        EUSART1_Write(12);
                        printf("\r\nLIMITE VELOCIDADE:");
                        printf("\r\n");
                        printf("\r\nIntroduza um valor entre 50-100%% e prima Enter:");
                        printf("\r\n> ");
                        limit_input = 0;
                        menu_state = 4;
                        break;
                    case '5':
                        EUSART1_Write(12);
                        printf("\r\nVELOCIDADE ATUAL:");
                        printf("\r\n");
                        printf("\r\nVelocidade: %u RPM", encoder_speed);
                        cursor();
                        break;
                    case '6':
                        EUSART1_Write(12);
                        printf("\r\nDUTY CYCLE ATUAL:");
                        printf("\r\n");
                        printf("\r\nDuty: %lu %%", ((uint32_t)pwm * 100 + MAX_PWM / 2) / MAX_PWM); //integer %, rounded (old float + %u printed garbage)
                        cursor();
                        break;
                    case '7':
                        EUSART1_Write(12);
                        printf("\r\nEEPROM LOGS:");
                        printf("\r\n");
                        printf("\r\nNOT IMPLEMENTED YET");
                        cursor();
                        break;
                    default:
                        EUSART1_Write(12);
                        printf("\r\nOpcao Invalida!");
                        cursor();
                        break;
                }
                break;

            //SUBMENU 2 - CONTROL METHOD
            case 2:
                switch (menu_select){
                    case '1':
                        use_potentiometer = 1;
                        motor_on = 1;
                        break;
                    case '2':
                        use_potentiometer = 0;
                        motor_on = 1;
                        break;
                    case '0':
                        break; //go back without changing anything
                    default:
                        printf("\r\nOpcao Invalida! Escolha 1 ou 2 (0 para voltar):");
                        printf("\r\n> ");
                        return; //stay in this submenu so the warning stays visible
                }
                back_to_main();
                break;

            //SUBMENU 3 - BUTTON STEP
            case 3:
                switch (menu_select){
                    case '1': button_step = 1;  break;
                    case '2': button_step = 2;  break;
                    case '3': button_step = 5;  break;
                    case '4': button_step = 10; break;
                    case '0': break; //go back without changing anything
                    default:
                        printf("\r\nOpcao Invalida! Escolha 1 a 4 (0 para voltar):");
                        printf("\r\n> ");
                        return; //stay in this submenu so the warning stays visible
                }
                map_step(button_step); //convert % step into PWM units
                back_to_main();
                break;

            //SUBMENU 4 - MAX SPEED LIMIT (multi-digit, confirmed with Enter)
            case 4:
                if (menu_select >= '0' && menu_select <= '9'){ //digit: add it to the number (stays in this submenu)
                    uint16_t next = limit_input * 10 + (menu_select - '0');
                    if (next <= 100) limit_input = (uint8_t)next; //ignore digits that would go past 100
                }
                else if (menu_select == '\r'){ //Enter: validate and apply
                    if (limit_input >= 50 && limit_input <= 100){
                        INTERRUPT_GlobalInterruptDisable();
                        max_pwm = (uint32_t)limit_input * MAX_PWM / 100; //% -> PWM units
                        if (pwm > max_pwm){ //apply the new limit right away, not only on the next change
                            pwm = max_pwm;
                            ECCP1_LoadDutyValue(pwm);
                            update_requested_speed();
                        }
                        INTERRUPT_GlobalInterruptEnable();
                        back_to_main();
                    }else{
                        printf("\r\nValor invalido! Introduza um valor entre 50-100:");
                        printf("\r\n> ");
                        limit_input = 0; //stay in menu 4 and let the user try again
                    }
                }
                break;
        }
    }
}


//END MENU FUNCTIONS

//ENCODER FUNCTION
void encoder_callback(uint16_t TimerValueUS){ //calculates the time it took since the last pulse was recieved
    TMR5_CounterSet(0); //Restarts counter

    encoder_time = TimerValueUS;
}

void compute_encoder_speed(void){
    uint32_t time = encoder_time;
    if(time != 0){
        //calculate the speed in RPM
        /*
        *time is in ticks, we need to convert it to us
        timer5 counts at 375kHz, so 1 tick = 1/375000 seconds = 2.6667 us (8/3us)
        so 8/3 is the conversion factor from ticks to us
        * 1 turn = 24 pulses, so we need to divide by 24 to get the time for 1 turn
        * 1 minute = 60000000 microseconds, so we need to multiply by that to get the speed in RPM
        */
        encoder_speed = 60000000UL / (time*8/3) / 24; //UL suffix tells the compiler to set it as a unsigned long (uint32_t) 
    }else{
        //stops division by zero if the encoder_time is 0 (no pulses received)
        encoder_speed = 0;
    }
}
//END ENCODER FUNCTION

//FUNCTIONS FOR INTERRUPTS
void left_btn(void){
    if(!motor_on) return; // motor was turned off through the menu
    if(use_potentiometer) return; // if the potentiometer is not being used, do not update the PWM value from here

    if(pwm <= max_pwm){ 
        uint16_t new_pwm = pwm;
        new_pwm += increase_pwm_by_step;
        if(new_pwm > max_pwm){new_pwm = max_pwm;}else if(new_pwm < MIN_PWM){new_pwm = MIN_PWM;}
        pwm = new_pwm;
    }

    ECCP1_LoadDutyValue(pwm); // load the new PWM value to the ECCP1 module
    update_requested_speed();
    update_display = 1; //button press: redraw screen immediately
}

void right_btn(void){
    if(!motor_on) return; // motor was turned off through the menu

    if(use_potentiometer) return; // if the potentiometer is not being used, do not update the PWM value from here

    if(pwm >= increase_pwm_by_step){
        uint16_t new_pwm = pwm;
        new_pwm -= increase_pwm_by_step;
        if(new_pwm < MIN_PWM){new_pwm = MIN_PWM;}else if(new_pwm > max_pwm){new_pwm = max_pwm;}
        pwm = new_pwm;
    }else{
        pwm = 0;
    }
    ECCP1_LoadDutyValue(pwm); // load the new PWM value to the ECCP1 module
    update_requested_speed();
    update_display = 1; //button press: redraw screen immediately
}
//END INTERRUPT FUNCTIONS

//TIMERS
//TIMER 1
void timer_1(void){
    heartbeat_counter++; // set heartbeat flag high so that the main loop can toggle the LED
    ADC_StartConversion();
}

void heartbeat(void){
    if (heartbeat_counter >= 5) // if its been 5 timer interrupts (5 * 50ms = 250ms -> LED blinks with a 500ms period)
    {
        HB_LED_Toggle(); // toggle the heartbeat LED
        heartbeat_counter = 0; // reset the heartbeat counter
    }
}
//END TIMER 1
//TIMER 5 - RPM TIMER
void tmr5_overflow(void){
    encoder_time = 0; //once compute_encoder_speed comes in it sets RPM to zero as well
}
//END TIMER 5
//END TIMERS

//BUTTON PRESS FUNCTIONS
void button_press_feedback(void){
    
    //LEFT BUTTON
    if(RB0_BTN_GetValue())
        LED1_SetLow();
    else{
        LED1_SetHigh();
    }
    
    //RIGHT BUTTON
    if(RB1_BTN_GetValue())
        LED2_SetLow();
    else{
        LED2_SetHigh();
    }
}
//END OF BUTTON PRESS FUNCTIONS


//ADC FUNCTIONS
void map_adc_pwm(void){
    if(!motor_on) return; // motor was turned off through the menu
    if(!use_potentiometer) return; // if the potentiometer is not being used, do not update the PWM value from here
    /*
    * maps the ADC reading (0-1023) straight to a PWM value (0-750), pwm = adc*750/1023
    * cast to 32 bit cause 1023*750 doesnt fit in 16 bits, and we multiply before dividing so integer division doesnt give 0
    * the +1023/2 rounds to the nearest value instead of always rounding down
    *   (adding half the divisor pushes anything .5 or above over to the next whole number, then the division chops the rest)
    * only one division so we dont lose decimals twice (old version went through a whole % first so 50% pot showed 49%)
    */
    pwm = (uint16_t)(((uint32_t)avg_adc_reading * MAX_PWM + 1023 / 2) / 1023);
    /*
    * Clamp pwm in case there in some random error or something weird
    * noise shouldnt be an issue in proteus but if we ever have to test it on a board it might be needed
    */
    if (pwm > max_pwm) pwm = max_pwm;
    if (pwm < MIN_PWM) pwm = MIN_PWM;
    /*
    * Load the new PWM value to the ECCP1 module
    */
    ECCP1_LoadDutyValue(pwm); // load the new PWM value to the ECCP1 module
    update_requested_speed();
}

void get_adc_reading(void)
{
    adc_count++;
    current += ADC_GetConversionResult();
    if (adc_count >= 5) // get the ADC reading from the potentiometer
    {
        update_display = 1; //control cycle (250 ms): redraw screen in every mode (set before map_adc_pwm, which returns early in button mode / motor off)
        avg_adc_reading = current / adc_count; // calculate the average ADC reading over the last 250ms
        current = 0;
        adc_count = 0;
        map_adc_pwm(); // map the ADC reading to the PWM duty cycle
        
    }
    //LED3_Toggle(); // toggle the debug LED to show that the ADC reading has been updated (Debugging purposes lol)
}

//END ADC FUNCTIONS

//DISPLAY FUNCTIONS
/*
* Screen: 320x240 landscape, origin (0,0) at the BOTTOM-LEFT corner (bigger y = higher)
* Text is 16px tall, y is the bottom of the text. Font is proportional (each char has its own width)
* lcd_fill_rect needs x0<=x1 and y0<=y1 (both inclusive)
*/

//draws a rectangle outline (the library only has filled rectangles)
void draw_box(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color){
    lcd_draw_line(x0, y0, x1, y0, color); //bottom
    lcd_draw_line(x0, y1, x1, y1, color); //top
    lcd_draw_line(x0, y0, x0, y1, color); //left
    lcd_draw_line(x1, y0, x1, y1, color); //right
}

//SPLASH SCREEN (code from the TFT example)
char string[50] = ""; //text buffer for the splash screen strings

//pointers to the images declared in tft_images.h
uint16_t *prtimg = &IPL80x80[0];
uint16_t *prtimg2 = &autor1_56x75[0];
uint16_t *prtimg3 = &autor2_75x92[0];

void draw_splash_screen(void){
    lcd_draw_string(82, 220, "ENGENHARIA ELETROTECNICA", FUCHSIA, BLACK);
    snprintf(string, sizeof(string), "MICROPROCESSADORES");
    lcd_draw_string(85, 190, string, LIME, BLACK);
    snprintf(string, sizeof(string), "2026 / 27");
    lcd_draw_string(120, 165, string, ILI9341_PINK, BLACK);
    snprintf(string, sizeof(string), "MINI PROJETO");
    lcd_draw_string(60, 140, string, RED, BLACK);
    snprintf(string, sizeof(string), "CONTROLO MOTOR DC");
    lcd_draw_string(40, 120, string, RED, BLACK);
    snprintf(string, sizeof(string), "Autores: Bruno Santos");
    lcd_draw_string(20, 95, string, YELLOW, BLACK);
    snprintf(string, sizeof(string), "Diogo Oliveira");
    lcd_draw_string(90, 75, string, YELLOW, BLACK);

    lcd_draw_image(0, 194, 80, 45, prtimg); //IPL logo
    lcd_draw_image(0, 0, 40, 41, prtimg2); //Bruno
    lcd_draw_image(279, 0, 40, 66, prtimg3); //Diogo
}

//draws everything that never changes, called once at boot (redrawing the whole screen takes ~0.5s(aka way too long))
void draw_static_screen(void){
    //header bar + title
    lcd_fill_rect(0, 212, 319, 239, header_color);
    lcd_draw_string(8, 218, "CONTROLO MOTOR DC", text_color, header_color);

    //card 1: real speed (value drawn later at y~145)
    draw_box(6, 132, 156, 204, line_color);
    lcd_draw_string(14, 182, "VELOCIDADE", line_color, bg_color);

    //card 2: duty-cycle
    draw_box(164, 132, 313, 204, line_color);
    lcd_draw_string(172, 182, "DUTY-CYCLE", line_color, bg_color);

    //units next to the live digits (digits are redrawn by update_screen, units never change)
    lcd_draw_string(63, 145, "RPM", text_color, bg_color); //after the speed digits (30 + 3*9 + 6)
    lcd_draw_string(243, 145, "%", text_color, bg_color); //after the duty digits (210 + 3*9 + 6)

    //duty bar frame + scale
    draw_box(10, 76, 309, 104, line_color);
    lcd_draw_string(10, 56, "0%", line_color, bg_color);
    lcd_draw_string(272, 56, "100%", line_color, bg_color);

    //separator above the status line
    lcd_draw_line(0, 44, 319, 44, line_color);

    //status line labels (values are drawn by update_screen)
    lcd_draw_string(8, 14, "Passo", line_color, bg_color); //42 px wide
    lcd_draw_string(84, 14, "%", line_color, bg_color); //after the 3 step cells (56..82)
    lcd_draw_string(110, 14, "Lim", line_color, bg_color); //26 px wide
    lcd_draw_string(170, 14, "%", line_color, bg_color); //after the 3 limit cells (142..168)
}

//inside of the duty bar frame (frame is drawn at 10..309 x 76..104 by draw_static_screen)
#define BAR_X0 11
#define BAR_X1 308
#define BAR_Y0 77
#define BAR_Y1 103
#define BAR_W (BAR_X1 - BAR_X0 + 1) //298 px = 100 %

#define DIGIT_W 9 //every digit is 9 px wide in this font (letters vary), so each digit gets a fixed cell

//splits 0-999 into 3 characters, leading zeros as spaces ("  7", " 42", "412")
void to_cells(char cells[3], uint16_t v){
    if (v > 999) v = 999; //only 3 cells on screen
    cells[0] = (v >= 100) ? (char)('0' + v / 100) : ' ';
    cells[1] = (v >= 10)  ? (char)('0' + (v / 10) % 10) : ' ';
    cells[2] = (char)('0' + v % 10);
}

//redraws only the cells whose character changed; 'shown' remembers what is on screen
void draw_cells(uint16_t x, uint16_t y, const char cells[3], char shown[3]){
    for (uint8_t i = 0; i < 3; i++){
        if (cells[i] == shown[i]) continue; //same digit already on screen, skip
        uint16_t cx = x + i * DIGIT_W;
        if (cells[i] == ' '){
            lcd_fill_rect(cx, y, cx + DIGIT_W - 1, y + 15, bg_color); //blank cell (leading zero), 9x16 px
        } else {
            char s[2] = { cells[i], 0 }; //1-char string for lcd_draw_string
            lcd_draw_string(cx, y, s, text_color, bg_color); //draws the full 9x16 cell, background included
        }
        shown[i] = cells[i];
    }
}

/*
* redraws only what changed since the last call, called from main when update_display == 1
* the static last_* variables remember what is already on screen
* 0xFFFF / 0xFF can never be real values, so everything is drawn on the first call
*/
void update_screen(void){
    static uint16_t last_bar = 0, last_lim = 0xFFFF;
    /*
    * *_shown[3] = the 3 characters CURRENTLY ON SCREEN for each number, one per digit cell
    *   (e.g. ' ','4','2' = " 42"). draw_cells() compares against them to redraw only the cells that changed.
    *   static = kept between calls; they start as 0 (not a digit or ' '), so every cell is drawn on the first call
    * cells[3] = the 3 characters of the NEW value, filled by to_cells() right before each draw_cells() call
    */
    static char rpm_shown[3], duty_shown[3], step_shown[3], lim_shown[3];
    char cells[3];
    static uint8_t last_mode = 0xFF, last_on = 0xFF; //0xFF = never drawn

    //copy the shared 16-bit values with interrupts off (an ISR could change them between the 2 byte reads)
    INTERRUPT_GlobalInterruptDisable();
    uint16_t rpm = encoder_speed;
    uint16_t pwm_now = pwm;
    uint16_t lim = max_pwm;
    INTERRUPT_GlobalInterruptEnable();

    /*
    * duty % = pwm * 100 / MAX_PWM
    * pwm_now is cast to 32 bit first: 750 * 100 = 75000 doesn't fit in 16 bits (max 65535)
    * multiply by 100 BEFORE dividing, otherwise integer division gives 0 for anything below MAX_PWM
    * + MAX_PWM/2 rounds to the nearest % instead of truncating:
    *   menu 65 % -> max_pwm = 65*750/100 = 487.5 -> 487 -> 487*100/750 = 64.9 -> would show 64
    *   with rounding: (48700 + 375) / 750 = 65.4 -> 65
    */
    uint16_t duty = (uint16_t)(((uint32_t)pwm_now * 100 + MAX_PWM / 2) / MAX_PWM); //0-100 %, rounded
    uint16_t lim_pct = (uint16_t)(((uint32_t)lim * 100 + MAX_PWM / 2) / MAX_PWM); //0-100 %, rounded
    //bar length in pixels: same idea, scaled to the bar width instead of 100 (750 * 298 needs 32 bit too)
    uint16_t bar = (uint16_t)((uint32_t)pwm_now * BAR_W / MAX_PWM); //0-298 px

    //speed card: only the digits that changed are redrawn ("RPM" is static)
    to_cells(cells, rpm);
    draw_cells(30, 145, cells, rpm_shown); //3 cells at x = 30..56

    //duty card ("%" is static)
    to_cells(cells, duty);
    draw_cells(210, 145, cells, duty_shown); //3 cells at x = 210..236

    //duty bar: only fill the strip that changed (grow = text_color, shrink = bg_color)
    if (bar > last_bar){
        lcd_fill_rect(BAR_X0 + last_bar, BAR_Y0, BAR_X0 + bar - 1, BAR_Y1, text_color);
    } else if (bar < last_bar){
        lcd_fill_rect(BAR_X0 + bar, BAR_Y0, BAR_X0 + last_bar - 1, BAR_Y1, bg_color);
    }
    last_bar = bar;

    //status line: each field redraws on its own (labels "Passo", "Lim", "%" are static)
    //step and limit: only the digits that changed
    to_cells(cells, button_step);
    draw_cells(56, 14, cells, step_shown); //3 cells at x = 56..82
    to_cells(cells, lim_pct);
    draw_cells(142, 14, cells, lim_shown); //3 cells at x = 142..168

    //control mode: "POT" and "BOT" are both 31 px wide, so the new word fully covers the old one
    if (use_potentiometer != last_mode){
        lcd_draw_string(200, 14, use_potentiometer ? "POT" : "BOT", line_color, bg_color);
        last_mode = use_potentiometer;
    }

    //ON / OFF dot
    if (motor_on != last_on){
        lcd_draw_filled_circle(300, 22, 8, motor_on ? ILI9341_GREEN : RED);
        last_on = motor_on;
    }

    //max-limit marker: small red tick above the bar at the limit position (x = bar start + limit scaled to the bar width)
    if (lim != last_lim){
        if (last_lim != 0xFFFF){ //erase the old tick (skipped on the first call: nothing drawn yet)
            uint16_t x_old = BAR_X0 + (uint16_t)((uint32_t)last_lim * BAR_W / MAX_PWM);
            lcd_fill_rect(x_old - 1, 106, x_old + 1, 112, bg_color);
        }
        uint16_t x_new = BAR_X0 + (uint16_t)((uint32_t)lim * BAR_W / MAX_PWM);
        lcd_fill_rect(x_new - 1, 106, x_new + 1, 112, ILI9341_RED);
        last_lim = lim;
    }
}
//END DISPLAY FUNCTIONS
//--------------------------------

/*
    Main application
*/

int main(void)
{
    SYSTEM_Initialize();

    //Set the interrupt handlers
    INT0_SetInterruptHandler(left_btn); //Left button interrupt handler (UP)
    INT1_SetInterruptHandler(right_btn); //Right button interrupt handler (DOWN)
    TMR1_OverflowCallbackRegister(timer_1); //Timer 1 interrupt handler (heartbeat)
    ADC_SetInterruptHandler(get_adc_reading); //ADC interrupt handler (potentiometer reading)
    ECCP2_SetCallBack(encoder_callback); //Every time a pulse arrives execute that function
    TMR5_OverflowCallbackRegister(tmr5_overflow);//SETS RPM TO ZERO IF 1/24th of a turn takes longer than roughly 174ms
    //Individual manual configurations
    INTCON2bits.RBPU = 1; //set PORTB pull-ups to be disabled added manually as mentioned in class

    //LCD INIT
    SPI2_Open(HOST_CONFIG);
    global_bg_color = BLACK; //lcd_init() clears the whole screen with this colour (declared in lib_ili9341.h)
    lcd_init();
    draw_splash_screen();
    __delay_ms(3000); //time the splash screen stays visible
    lcd_fill(bg_color); //clears the splash screen
    draw_static_screen(); //labels, boxes and bar frame (drawn once)

    // If using interrupts in PIC18 High/Low Priority Mode you need to enable the Global High and Low Interrupts 
    // If using interrupts in PIC Mid-Range Compatibility Mode you need to enable the Global and Peripheral Interrupts 
    // Use the following macros to: 

    // Enable the Global Interrupts 
    INTERRUPT_GlobalInterruptEnable(); 

    // Disable the Global Interrupts 
    //INTERRUPT_GlobalInterruptDisable(); 

    // Enable the Peripheral Interrupts 
    INTERRUPT_PeripheralInterruptEnable(); 

    // Disable the Peripheral Interrupts 
    //INTERRUPT_PeripheralInterruptDisable(); 

    //UART MENU
    display_main_menu();
    cursor();
    
    //MAIN LOOP
    while(1)
    {  
        menu(); //UART MENU
        heartbeat(); //HEARTBEAT FOR DEBUGGING
        button_press_feedback(); //VISUAL FEEDBACK FOR BUTTON PRESSES
        compute_encoder_speed(); //UPDATES REAL RPM
        if (update_display){
            update_display = 0; //clear BEFORE drawing so a request made during the redraw isn't lost
            update_screen(); //TFT: redraws only the values that changed
        }
    }    
}