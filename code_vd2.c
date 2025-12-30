#include <xc.h>

#define _XTAL_FREQ 20000000UL   

// C?u hình bits
#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config MCLRE = ON
#pragma config CP = OFF
#pragma config CPD = OFF
#pragma config BOREN = ON
#pragma config IESO = OFF
#pragma config FCMEN = OFF
#pragma config LVP = OFF

void PWM_Duty(unsigned int duty){
    if(duty > 1023) duty = 1023;
    unsigned int pwm_value = ((unsigned long)duty* (PR2 + 1))/1024;
    CCPR2L = pwm_value >>2;
    CCP2CON = (CCP2CON & 0xCF)|((pwm_value & 0x03)<<4);
}
void PWM_Init(void){
    TRISC1 = 0;
    PR2 = 249;
    CCP2CON = 0x0C;
    T2CON = 0x05;
}
unsigned int ADC_Read(unsigned char kenh){
    if(kenh >7) return 0;
    ADCON0 &= 0xC5;
    ADCON0 |= kenh <<3;
    __delay_ms(2);
    GO_nDONE =1;
    while(GO_nDONE);
    return ((unsigned int)ADRESH <<8) + ADRESL;
}
void ADC_Init(void){
    ANSEL = 0x01;
    ANSELH = 0x00;
    ADCON0 = 0x01;
    ADCON1 = 0x80;
}
void IO_Init(void){
    TRISB0 = 1;
    TRISB1 = 1;
    ANSELH = 0x00;
}
void main(void){
    unsigned char on_off = 0;
    IO_Init();
    ADC_Init();
    PWM_Init();
    while(1){
        if(RB1 ==1){
            __delay_ms(20);
            if(RB1 == 1) on_off = 1;
        }
        if(RB0 == 1){
            __delay_ms(20);
            if(RB0 == 1) on_off = 0;
            RC1=0;
        }
        if(on_off){
            unsigned int value = ADC_Read(0);
            PWM_Duty(value);
        } else{
            PWM_Duty(0);
        }
        __delay_ms(10);
    }
}