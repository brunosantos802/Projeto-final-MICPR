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


#include "mcc_generated_files/system/system.h"
#include <stdio.h>

//DEFINES
#define MAX_SPEED 600 //max motor speed at 100% duty [RPM]
#define MAX_PWM 750 //PWM value for 100% duty (really 752, rounded down to keep the math in whole numbers)
#define MIN_PWM 0 //PWM value for 0% duty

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
                        printf("\r\nDuty: %lu %%", (uint32_t)pwm * 100 / MAX_PWM); //integer % (old float + %u printed garbage)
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
}
//END INTERRUPT FUNCTIONS

//TIMERS
//TIMER 1
void timer_1(void){
    heartbeat_counter++; // set heartbeat flag high so that the main loop can toggle the LED
    ADC_StartConversion();
}

void heartbeat(void){
    if (heartbeat_counter >= 5) // if its been 5 timer interrupts (500ms)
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
    * map the ADC reading to the PWM duty cycle
    * dividing by 675 gives a percentage
    * multiplying by 752 maps it to a PWM value the ECCP1 can use
    */
    uint32_t pwm_pct = (((uint32_t)avg_adc_reading*100)/1023) * MAX_PWM;
    /*
    * needed the *100 to be able to make integer divison
    * without it avg_adc_reading/1023 would range between 0 and 1.
    * as an integer, i would not get the correct result, so we make it vary as a percentage from 0-100
    * and then later divide by 100 to get the correct value for the PWM duty cycle calculation.
    * granted, within reason it always drops decimals so 300.9 will be 300 not 301 but it good enough
    * the PWM duty cycle can vary between 0 and 752, we discard the last 2 to keep round numbers (avoud floats as much as possible),
    * so we multiply by 750 to get the correct value for the PWM duty cycle
    */
    //global pwm value
    pwm = pwm_pct/100;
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
        avg_adc_reading = current / adc_count; // calculate the average ADC reading over the last 250ms
        current = 0;
        adc_count = 0;
        map_adc_pwm(); // map the ADC reading to the PWM duty cycle
        
    }
    //LED3_Toggle(); // toggle the debug LED to show that the ADC reading has been updated (Debugging purposes lol)
}

//END ADC FUNCTIONS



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
    while(1)
    {  
        menu(); //UART MENU
        heartbeat(); //HEARTBEAT FOR DEBUGGING
        button_press_feedback(); //VISUAL FEEDBACK FOR BUTTON PRESSES
        compute_encoder_speed(); //UPDATES REAL RPM
    }    
}