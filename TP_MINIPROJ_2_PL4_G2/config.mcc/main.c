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


/*NOTAS
    NOTAS PWM ECCP1:
        ECCP1_LoadDutyValue(0); //SO UMA NOTA DE COMO FAZER ISTO MAIS TARDE
        0% = 0
        100% = 752




*/ 

//INCLUDES
#include "mcc_generated_files/system/system.h"
#include <stdio.h>
#include "lib_ili9341.h" //Biblioteca do driver do display
#include "tft_images.h"
//--------------------------------

//DEFINES
#define MAX_SPEED 600 //velocidade maxima do motor a 100% de duty [RPM]
#define MAX_PWM 750 //valor de PWM para 100% de duty (na realidade 752, arredondado para baixo para manter as contas em numeros inteiros)
#define MIN_PWM 0 //valor de PWM para 0% de duty
/*Defines especificos do display*/
#define bg_color 0x3419
#define text_color 0xfe00 //valores obtidos em https://rgbcolorpicker.com/
#define header_color ILI9341_NAVY //barra do cabecalho, mais escura que bg_color
#define line_color WHITE //contornos dos cartoes, etiquetas e separadores

//VARIAVEIS GLOBAIS
//volatile = tambem alterada/lida dentro de uma ISR, por isso o compilador tem de a reler sempre da memoria

//TIMER 1 (ciclo de controlo + heartbeat)
volatile uint8_t heartbeat_counter = 0; //overflows do TMR1 (50 ms cada) desde a ultima mudanca de estado do LED de heartbeat

//ADC (potenciometro)
volatile uint16_t avg_adc_reading = 0; //media das ultimas 5 leituras do ADC [valor bruto, 0-1023]
volatile uint16_t current = 0; //soma acumulada das leituras do ADC ate haver 5 [valor bruto, max 5*1023]
volatile uint8_t adc_count = 0; //quantas leituras do ADC estao em 'current' ate agora [0-5]

//MOTOR / PWM
volatile uint16_t pwm = 0; //valor de duty atual carregado no ECCP1 [0-MAX_PWM]
volatile uint16_t max_pwm = MAX_PWM; //limite de duty definido na opcao 4 do menu [unidades de PWM, 50-100% de MAX_PWM] [POR OMISSAO 100%]
volatile bool motor_on = 1; //0 = motor desligado na opcao 1 do menu (pot e botoes ignorados), 1 = normal [POR OMISSAO 1]
volatile uint32_t velocidade = 0; //velocidade pedida a partir do pwm atual [RPM, 0-MAX_SPEED]

//BOTOES
volatile bool use_potentiometer = 1; //1 = o pot controla o motor, 0 = os botoes controlam [POR OMISSAO 1]
volatile uint8_t button_step = 10; //passo dos botoes escolhido na opcao 3 do menu [1/2/5/10 %] [POR OMISSAO 10]
volatile uint8_t increase_pwm_by_step = 75; //button_step convertido para unidades de PWM por map_step() [POR OMISSAO 75 = 10%]

//ENCODER
volatile uint32_t encoder_time = 0; //tempo entre os dois ultimos flancos ascendentes do encoder [ticks do TMR5, 1 tick = 8/3 us], 0 = motor parado
volatile uint16_t encoder_speed = 0; //velocidade real do motor calculada a partir de encoder_time [RPM]

//MENU UART
uint8_t rxData; //NAO USADA - pode ser apagada
char menu_select = '0'; //ultima tecla recebida do terminal
uint8_t menu_state = 0; //0 = menu principal, 2/3/4 = a espera da resposta a esse submenu
uint8_t limit_input = 0; //digitos escritos ate agora na opcao 4 do menu [0-100]

//DISPLAY: FLAG DE ATUALIZACAO
volatile bool update_display = 1; //1 significa redesenhar o ecra (ativada pelo ciclo de controlo, botoes e menu; comeca a 1 para os valores aparecerem no arranque)
//--------------------------------

//FUNCOES
//FUNCOES DO MENU
void map_step(uint8_t button_step){
    switch(button_step){
        case 1:
            increase_pwm_by_step = 7; //na realidade era 7.52 mas pronto
            break;
        case 2:
            increase_pwm_by_step = 15; //na realidade era 15.04
            break;
        case 5:
            increase_pwm_by_step = 37; //era suposto ser 37.6
            break;
        case 10:
            increase_pwm_by_step = 75; //era suposto ser 75.2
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

//volta ao menu principal: repoe o estado e redesenha o menu
void back_to_main(void){
    menu_state = 0;
    update_display = 1; //as opcoes 2/3/4 podem ter alterado o modo, o passo ou o limite
    EUSART1_Write(12); //limpa o terminal
    display_main_menu();
    cursor();
}

/*
* Menu UART, chamado em cada ciclo do main (nunca bloqueia)
* cada tecla premida e tratada na sua propria chamada a menu()
* menu_state guarda qual foi a ultima pergunta feita, por isso a mesma tecla
* significa coisas diferentes no menu principal e em cada submenu
*/
void menu (void){
    if (EUSART1_IsRxReady()){ //so corre quando chega um byte NOVO
        menu_select = EUSART1_Read(); //a leitura consome o byte
        EUSART1_Write(menu_select); //eco

        switch (menu_state){
            //MENU PRINCIPAL
            case 0:
                switch (menu_select){
                    case '0':
                        back_to_main();
                        break;
                    case '1':
                        EUSART1_Write(12);
                        printf("\r\nDESLIGAR O MOTOR:");
                        printf("\r\n");
                        INTERRUPT_GlobalInterruptDisable(); //pwm e de 16 bits e e lido por ISRs, escrever de forma atomica
                        motor_on = 0; //bloqueia o pot e os botoes ate se voltar a escolher um modo de controlo
                        pwm = 0;
                        ECCP1_LoadDutyValue(0);
                        update_requested_speed();
                        INTERRUPT_GlobalInterruptEnable();
                        update_display = 1; //mostra duty 0 e o ponto vermelho de OFF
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
                        menu_state = 2; //a proxima tecla e a resposta a este submenu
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
                        printf("\r\nDuty: %lu %%", ((uint32_t)pwm * 100 + MAX_PWM / 2) / MAX_PWM); //% inteira, arredondada (a versao antiga com float + %u imprimia lixo)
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

            //SUBMENU 2 - METODO DE CONTROLO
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
                        break; //volta atras sem alterar nada
                    default:
                        printf("\r\nOpcao Invalida! Escolha 1 ou 2 (0 para voltar):");
                        printf("\r\n> ");
                        return; //fica neste submenu para o aviso continuar visivel
                }
                back_to_main();
                break;

            //SUBMENU 3 - PASSO DOS BOTOES
            case 3:
                switch (menu_select){
                    case '1': button_step = 1;  break;
                    case '2': button_step = 2;  break;
                    case '3': button_step = 5;  break;
                    case '4': button_step = 10; break;
                    case '0': break; //volta atras sem alterar nada
                    default:
                        printf("\r\nOpcao Invalida! Escolha 1 a 4 (0 para voltar):");
                        printf("\r\n> ");
                        return; //fica neste submenu para o aviso continuar visivel
                }
                map_step(button_step); //converte o passo em % para unidades de PWM
                back_to_main();
                break;

            //SUBMENU 4 - LIMITE MAXIMO DE VELOCIDADE (varios digitos, confirmado com Enter)
            case 4:
                if (menu_select >= '0' && menu_select <= '9'){ //digito: acrescenta-o ao numero (fica neste submenu)
                    uint16_t next = limit_input * 10 + (menu_select - '0');
                    if (next <= 100) limit_input = (uint8_t)next; //ignora digitos que fariam passar de 100
                }
                else if (menu_select == '\r'){ //Enter: valida e aplica
                    if (limit_input >= 50 && limit_input <= 100){
                        INTERRUPT_GlobalInterruptDisable();
                        max_pwm = (uint32_t)limit_input * MAX_PWM / 100; //% -> unidades de PWM
                        if (pwm > max_pwm){ //aplica o novo limite logo, nao so na proxima alteracao
                            pwm = max_pwm;
                            ECCP1_LoadDutyValue(pwm);
                            update_requested_speed();
                        }
                        INTERRUPT_GlobalInterruptEnable();
                        back_to_main();
                    }else{
                        printf("\r\nValor invalido! Introduza um valor entre 50-100:");
                        printf("\r\n> ");
                        limit_input = 0; //fica no menu 4 e deixa o utilizador tentar outra vez
                    }
                }
                break;
        }
    }
}


//FIM DAS FUNCOES DO MENU

//FUNCAO DO ENCODER
void encoder_callback(uint16_t TimerValueUS){ //calcula o tempo que passou desde que foi recebido o ultimo impulso
    TMR5_CounterSet(0); //Reinicia o contador

    encoder_time = TimerValueUS;
}

void compute_encoder_speed(void){
    uint32_t time = encoder_time;
    if(time != 0){
        //calcula a velocidade em RPM
        /*
        *time esta em ticks, precisamos de o converter para us
        o timer5 conta a 375kHz, por isso 1 tick = 1/375000 segundos = 2.6667 us (8/3us)
        por isso 8/3 e o fator de conversao de ticks para us
        * 1 volta = 24 impulsos, por isso precisamos de dividir por 24 para obter o tempo de 1 volta
        * 1 minuto = 60000000 microssegundos, por isso precisamos de multiplicar por isso para obter a velocidade em RPM
        */
        encoder_speed = 60000000UL / (time*8/3) / 24; //o sufixo UL diz ao compilador para o definir como unsigned long (uint32_t)
    }else{
        //evita a divisao por zero se encoder_time for 0 (nenhum impulso recebido)
        encoder_speed = 0;
    }
}
//FIM DA FUNCAO DO ENCODER

//FUNCOES PARA INTERRUPCOES
void left_btn(void){
    if(!motor_on) return; // o motor foi desligado atraves do menu
    if(use_potentiometer) return; // se o potenciometro nao estiver a ser usado, nao atualizar o valor de PWM a partir daqui

    if(pwm <= max_pwm){ 
        uint16_t new_pwm = pwm;
        new_pwm += increase_pwm_by_step;
        if(new_pwm > max_pwm){new_pwm = max_pwm;}else if(new_pwm < MIN_PWM){new_pwm = MIN_PWM;}
        pwm = new_pwm;
    }

    ECCP1_LoadDutyValue(pwm); // carrega o novo valor de PWM no modulo ECCP1
    update_requested_speed();
    update_display = 1; //botao premido: redesenha o ecra imediatamente
}

void right_btn(void){
    if(!motor_on) return; // o motor foi desligado atraves do menu

    if(use_potentiometer) return; // se o potenciometro nao estiver a ser usado, nao atualizar o valor de PWM a partir daqui

    if(pwm >= increase_pwm_by_step){
        uint16_t new_pwm = pwm;
        new_pwm -= increase_pwm_by_step;
        if(new_pwm < MIN_PWM){new_pwm = MIN_PWM;}else if(new_pwm > max_pwm){new_pwm = max_pwm;}
        pwm = new_pwm;
    }else{
        pwm = 0;
    }
    ECCP1_LoadDutyValue(pwm); // carrega o novo valor de PWM no modulo ECCP1
    update_requested_speed();
    update_display = 1; //botao premido: redesenha o ecra imediatamente
}
//FIM DAS FUNCOES DE INTERRUPCAO

//TIMERS
//TIMER 1
void timer_1(void){
    heartbeat_counter++; // ativa a flag de heartbeat para o ciclo principal poder mudar o estado do LED
    ADC_StartConversion();
}

void heartbeat(void){
    if (heartbeat_counter >= 5) // se ja passaram 5 interrupcoes do timer (5 * 50ms = 250ms -> o LED pisca com um periodo de 500ms)
    {
        HB_LED_Toggle(); // muda o estado do LED de heartbeat
        heartbeat_counter = 0; // repoe o contador de heartbeat a zero
    }
}
//FIM DO TIMER 1
//TIMER 5 - TIMER DO RPM
void tmr5_overflow(void){
    encoder_time = 0; //quando compute_encoder_speed correr, poe tambem o RPM a zero
}
//FIM DO TIMER 5
//FIM DOS TIMERS

//FUNCOES DE BOTAO PREMIDO
void button_press_feedback(void){
    
    //BOTAO ESQUERDO
    if(RB0_BTN_GetValue())
        LED1_SetLow();
    else{
        LED1_SetHigh();
    }
    
    //BOTAO DIREITO
    if(RB1_BTN_GetValue())
        LED2_SetLow();
    else{
        LED2_SetHigh();
    }
}
//FIM DAS FUNCOES DE BOTAO PREMIDO


//FUNCOES DO ADC
void map_adc_pwm(void){
    if(!motor_on) return; // o motor foi desligado atraves do menu
    if(!use_potentiometer) return; // se o potenciometro nao estiver a ser usado, nao atualizar o valor de PWM a partir daqui
    /*
    * mapeia a leitura do ADC (0-1023) diretamente para um valor de PWM (0-750), pwm = adc*750/1023
    * cast para 32 bits porque 1023*750 nao cabe em 16 bits, e multiplicamos antes de dividir para a divisao inteira nao dar 0
    * o +1023/2 arredonda para o valor mais proximo em vez de arredondar sempre para baixo
    *   (somar metade do divisor empurra tudo o que seja .5 ou mais para o numero inteiro seguinte, depois a divisao corta o resto)
    * so uma divisao para nao perdermos casas decimais duas vezes (a versao antiga passava primeiro por uma % inteira, por isso 50% no pot mostrava 49%)
    */
    pwm = (uint16_t)(((uint32_t)avg_adc_reading * MAX_PWM + 1023 / 2) / 1023);
    /*
    * Limita o pwm caso haja algum erro aleatorio ou algo estranho
    * o ruido nao deve ser um problema no proteus mas se alguma vez tivermos de testar numa placa pode ser preciso
    */
    if (pwm > max_pwm) pwm = max_pwm;
    if (pwm < MIN_PWM) pwm = MIN_PWM;
    /*
    * Carrega o novo valor de PWM no modulo ECCP1
    */
    ECCP1_LoadDutyValue(pwm); // carrega o novo valor de PWM no modulo ECCP1
    update_requested_speed();
}

void get_adc_reading(void)
{
    adc_count++;
    current += ADC_GetConversionResult();
    if (adc_count >= 5) // obtem a leitura do ADC do potenciometro
    {
        update_display = 1; //ciclo de controlo (250 ms): redesenha o ecra em todos os modos (ativada antes de map_adc_pwm, que retorna mais cedo em modo botoes / motor desligado)
        avg_adc_reading = current / adc_count; // calcula a media das leituras do ADC nos ultimos 250ms
        current = 0;
        adc_count = 0;
        map_adc_pwm(); // mapeia a leitura do ADC para o duty cycle do PWM
        
    }
    //LED3_Toggle(); // muda o estado do LED de debug para mostrar que a leitura do ADC foi atualizada (para debugging lol)
}

//FIM DAS FUNCOES DO ADC

//FUNCOES DO DISPLAY
/*
* Ecra: 320x240 horizontal, origem (0,0) no canto INFERIOR ESQUERDO (y maior = mais acima)
* O texto tem 16px de altura, y e a base do texto. A fonte e proporcional (cada caracter tem a sua propria largura)
* lcd_fill_rect precisa de x0<=x1 e y0<=y1 (ambos inclusive)
*/

//desenha o contorno de um retangulo (a biblioteca so tem retangulos preenchidos)
void draw_box(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color){
    lcd_draw_line(x0, y0, x1, y0, color); //baixo
    lcd_draw_line(x0, y1, x1, y1, color); //cima
    lcd_draw_line(x0, y0, x0, y1, color); //esquerda
    lcd_draw_line(x1, y0, x1, y1, color); //direita
}

//ECRA DE ARRANQUE (codigo do exemplo do TFT)
char string[50] = ""; //vetor de caracteres para os textos do ecra de arranque

//ponteiros para as imagens declaradas em tft_images.h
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

    lcd_draw_image(0, 194, 80, 45, prtimg); //logotipo do IPL
    lcd_draw_image(0, 0, 40, 41, prtimg2); //Bruno
    lcd_draw_image(279, 0, 40, 66, prtimg3); //Diogo
}

//desenha tudo o que nunca muda, chamada uma vez no arranque (redesenhar o ecra todo demora ~0.5s (ou seja, demasiado tempo))
void draw_static_screen(void){
    //barra do cabecalho + titulo
    lcd_fill_rect(0, 212, 319, 239, header_color);
    lcd_draw_string(8, 218, "CONTROLO MOTOR DC", text_color, header_color);

    //cartao 1: velocidade real (valor desenhado depois em y~145)
    draw_box(6, 132, 156, 204, line_color);
    lcd_draw_string(14, 182, "VELOCIDADE", line_color, bg_color);

    //cartao 2: duty-cycle
    draw_box(164, 132, 313, 204, line_color);
    lcd_draw_string(172, 182, "DUTY-CYCLE", line_color, bg_color);

    //unidades ao lado dos digitos em tempo real (os digitos sao redesenhados por update_screen, as unidades nunca mudam)
    lcd_draw_string(63, 145, "RPM", text_color, bg_color); //depois dos digitos da velocidade (30 + 3*9 + 6)
    lcd_draw_string(243, 145, "%", text_color, bg_color); //depois dos digitos do duty (210 + 3*9 + 6)

    //moldura da barra de duty + escala
    draw_box(10, 76, 309, 104, line_color);
    lcd_draw_string(10, 56, "0%", line_color, bg_color);
    lcd_draw_string(272, 56, "100%", line_color, bg_color);

    //separador acima da linha de estado
    lcd_draw_line(0, 44, 319, 44, line_color);

    //etiquetas da linha de estado (os valores sao desenhados por update_screen)
    lcd_draw_string(8, 14, "Passo", line_color, bg_color); //42 px de largura
    lcd_draw_string(84, 14, "%", line_color, bg_color); //depois das 3 celulas do passo (56..82)
    lcd_draw_string(110, 14, "Lim", line_color, bg_color); //26 px de largura
    lcd_draw_string(170, 14, "%", line_color, bg_color); //depois das 3 celulas do limite (142..168)
}

//interior da moldura da barra de duty (a moldura e desenhada em 10..309 x 76..104 por draw_static_screen)
#define BAR_X0 11
#define BAR_X1 308
#define BAR_Y0 77
#define BAR_Y1 103
#define BAR_W (BAR_X1 - BAR_X0 + 1) //298 px = 100 %

#define DIGIT_W 9 //cada digito tem 9 px de largura nesta fonte (as letras variam), por isso cada digito tem uma celula fixa

//separa 0-999 em 3 caracteres, zeros a esquerda como espacos ("  7", " 42", "412")
void to_cells(char cells[3], uint16_t v){
    if (v > 999) v = 999; //so ha 3 celulas no ecra
    cells[0] = (v >= 100) ? (char)('0' + v / 100) : ' ';
    cells[1] = (v >= 10)  ? (char)('0' + (v / 10) % 10) : ' ';
    cells[2] = (char)('0' + v % 10);
}

//redesenha so as celulas cujo caracter mudou; 'shown' guarda o que esta no ecra
void draw_cells(uint16_t x, uint16_t y, const char cells[3], char shown[3]){
    for (uint8_t i = 0; i < 3; i++){
        if (cells[i] == shown[i]) continue; //o mesmo digito ja esta no ecra, salta
        uint16_t cx = x + i * DIGIT_W;
        if (cells[i] == ' '){
            lcd_fill_rect(cx, y, cx + DIGIT_W - 1, y + 15, bg_color); //celula vazia (zero a esquerda), 9x16 px
        } else {
            char s[2] = { cells[i], 0 }; //string de 1 caracter para lcd_draw_string
            lcd_draw_string(cx, y, s, text_color, bg_color); //desenha a celula 9x16 completa, fundo incluido
        }
        shown[i] = cells[i];
    }
}

/*
* redesenha so o que mudou desde a ultima chamada, chamada do main quando update_display == 1
* as variaveis static last_* guardam o que ja esta no ecra
* 0xFFFF / 0xFF nunca podem ser valores reais, por isso e tudo desenhado na primeira chamada
*/
void update_screen(void){
    static uint16_t last_bar = 0, last_lim = 0xFFFF;
    /*
    * *_shown[3] = os 3 caracteres ATUALMENTE NO ECRA para cada numero, um por celula de digito
    *   (ex.: ' ','4','2' = " 42"). draw_cells() compara com eles para redesenhar so as celulas que mudaram.
    *   static = mantidos entre chamadas; comecam a 0 (nem digito nem ' '), por isso todas as celulas sao desenhadas na primeira chamada
    * cells[3] = os 3 caracteres do valor NOVO, preenchidos por to_cells() mesmo antes de cada chamada a draw_cells()
    */
    static char rpm_shown[3], duty_shown[3], step_shown[3], lim_shown[3];
    char cells[3];
    static uint8_t last_mode = 0xFF, last_on = 0xFF; //0xFF = nunca desenhado

    //copia os valores partilhados de 16 bits com as interrupcoes desligadas (uma ISR podia altera-los entre as leituras dos 2 bytes)
    INTERRUPT_GlobalInterruptDisable();
    uint16_t rpm = encoder_speed;
    uint16_t pwm_now = pwm;
    uint16_t lim = max_pwm;
    INTERRUPT_GlobalInterruptEnable();

    /*
    * duty % = pwm * 100 / MAX_PWM
    * pwm_now e convertido para 32 bits primeiro: 750 * 100 = 75000 nao cabe em 16 bits (max 65535)
    * multiplicar por 100 ANTES de dividir, senao a divisao inteira da 0 para tudo o que esteja abaixo de MAX_PWM
    * + MAX_PWM/2 arredonda para a % mais proxima em vez de truncar:
    *   menu 65 % -> max_pwm = 65*750/100 = 487.5 -> 487 -> 487*100/750 = 64.9 -> mostraria 64
    *   com arredondamento: (48700 + 375) / 750 = 65.4 -> 65
    */
    uint16_t duty = (uint16_t)(((uint32_t)pwm_now * 100 + MAX_PWM / 2) / MAX_PWM); //0-100 %, arredondado
    uint16_t lim_pct = (uint16_t)(((uint32_t)lim * 100 + MAX_PWM / 2) / MAX_PWM); //0-100 %, arredondado
    //comprimento da barra em pixeis: a mesma ideia, a escala da largura da barra em vez de 100 (750 * 298 tambem precisa de 32 bits)
    uint16_t bar = (uint16_t)((uint32_t)pwm_now * BAR_W / MAX_PWM); //0-298 px

    //cartao da velocidade: so os digitos que mudaram sao redesenhados ("RPM" e estatico)
    to_cells(cells, rpm);
    draw_cells(30, 145, cells, rpm_shown); //3 celulas em x = 30..56

    //cartao do duty ("%" e estatico)
    to_cells(cells, duty);
    draw_cells(210, 145, cells, duty_shown); //3 celulas em x = 210..236

    //barra de duty: preenche so a faixa que mudou (crescer = text_color, encolher = bg_color)
    if (bar > last_bar){
        lcd_fill_rect(BAR_X0 + last_bar, BAR_Y0, BAR_X0 + bar - 1, BAR_Y1, text_color);
    } else if (bar < last_bar){
        lcd_fill_rect(BAR_X0 + bar, BAR_Y0, BAR_X0 + last_bar - 1, BAR_Y1, bg_color);
    }
    last_bar = bar;

    //linha de estado: cada campo e redesenhado individualmente (as etiquetas "Passo", "Lim", "%" sao estaticas)
    //passo e limite: so os digitos que mudaram
    to_cells(cells, button_step);
    draw_cells(56, 14, cells, step_shown); //3 celulas em x = 56..82
    to_cells(cells, lim_pct);
    draw_cells(142, 14, cells, lim_shown); //3 celulas em x = 142..168

    //modo de controlo: "POT" e "BOT" tem ambos 31 px de largura, por isso a palavra nova cobre totalmente a antiga
    if (use_potentiometer != last_mode){
        lcd_draw_string(200, 14, use_potentiometer ? "POT" : "BOT", line_color, bg_color);
        last_mode = use_potentiometer;
    }

    //ponto ON / OFF
    if (motor_on != last_on){
        lcd_draw_filled_circle(300, 22, 8, motor_on ? ILI9341_GREEN : RED);
        last_on = motor_on;
    }

    //marcador do limite maximo: pequeno traco vermelho acima da barra na posicao do limite (x = inicio da barra + limite a escala da largura da barra)
    if (lim != last_lim){
        if (last_lim != 0xFFFF){ //apaga o traco antigo (saltado na primeira chamada: ainda nao ha nada desenhado)
            uint16_t x_old = BAR_X0 + (uint16_t)((uint32_t)last_lim * BAR_W / MAX_PWM);
            lcd_fill_rect(x_old - 1, 106, x_old + 1, 112, bg_color);
        }
        uint16_t x_new = BAR_X0 + (uint16_t)((uint32_t)lim * BAR_W / MAX_PWM);
        lcd_fill_rect(x_new - 1, 106, x_new + 1, 112, ILI9341_RED);
        last_lim = lim;
    }
}
//FIM DAS FUNCOES DO DISPLAY
//--------------------------------

/*
    Main application
*/

int main(void)
{
    SYSTEM_Initialize();

    //Define os handlers das interrupcoes
    INT0_SetInterruptHandler(left_btn); //Handler da interrupcao do botao esquerdo (CIMA)
    INT1_SetInterruptHandler(right_btn); //Handler da interrupcao do botao direito (BAIXO)
    TMR1_OverflowCallbackRegister(timer_1); //Handler da interrupcao do Timer 1 (heartbeat)
    ADC_SetInterruptHandler(get_adc_reading); //Handler da interrupcao do ADC (leitura do potenciometro)
    ECCP2_SetCallBack(encoder_callback); //Sempre que chega um impulso executa essa funcao
    TMR5_OverflowCallbackRegister(tmr5_overflow);//POE O RPM A ZERO SE 1/24 DE VOLTA DEMORAR MAIS DO QUE CERCA DE 174ms
    //Configuracoes manuais individuais
    INTCON2bits.RBPU = 1; //define os pull-ups do PORTB como desativados, adicionado manualmente como mencionado na aula

    //INICIALIZACAO DO LCD
    SPI2_Open(HOST_CONFIG);
    global_bg_color = BLACK; //lcd_init() limpa o ecra todo com esta cor (declarada em lib_ili9341.h)
    lcd_init();
    draw_splash_screen();
    __delay_ms(3000); //tempo que o ecra de arranque fica visivel
    lcd_fill(bg_color); //limpa o ecra de arranque
    draw_static_screen(); //etiquetas, caixas e moldura da barra (desenhadas uma vez)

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

    //MENU UART
    display_main_menu();
    cursor();
    
    //CICLO PRINCIPAL
    while(1)
    {  
        menu(); //MENU UART
        heartbeat(); //HEARTBEAT PARA DEBUGGING
        button_press_feedback(); //FEEDBACK VISUAL PARA OS BOTOES PREMIDOS
        compute_encoder_speed(); //ATUALIZA O RPM REAL
        if (update_display){
            update_display = 0; //limpa ANTES de desenhar para nao se perder um pedido feito durante o redesenho
            update_screen(); //TFT: redesenha so os valores que mudaram
        }
    }    
}