//*************************************************************************
//*  EPTM
//*  Utilise la cible EPTM avec le 18F45K22
//*  Auteur: NATBAC
//*  Date: 15.04.2026
//*************************************************************************
//* code qui permet de tester toutes les fonctionnalités de la carte.
//*
//*
//*************************************************************************

#include <18F45K22.h>
#include "18F45K22_register.h"

#DEVICE HIGH_INTS=TRUE
#device ICD=TRUE
#use delay(clock=20000000)
// Configuration RS232
#use rs232(baud=9600, xmit=PIN_C6, rcv=PIN_C7, bits=8, parity=N, stream=UART1)

#fuses NOWDT, NOPUT, NOPROTECT, DEBUG, NOBROWNOUT, NOLVP, NOCPD
#fuses NOWRT, NOXINST, NOPBADEN, NOPLLEN, HSH

#BIT ALARM     =  PORTB.0  // IN ALARM
#BIT PEND      =  PORTB.1  // IN PEND
#BIT BTN_DIR   =  PORTB.2  // IN BOUTON DIRECTION
#BIT BTN_PULSE =  PORTB.4  // IN BOUTON PULSE

#BIT PULSE     =  PORTC.2  // COMMANDE PULSE

#BIT DIRECTION =  PORTD.0  // COMMANDE DIRECTION
#BIT LED_PULSE =  PORTD.2  // LED PULSE
#BIT LED_CW    =  PORTD.3  // LED CW
#BIT LED_CCW   =  PORTD.4  // LED CCW



//*************************************************************************
// Routine d'initialisation des ports du microcontrôleur

void Init_uC(void) {
    // Analogique / digital
    ANSELB = 0b00000000; // pour les entrées et les boutons
    ANSELC = 0b00000000; // pour le pulse -
    ANSELD = 0b00000000; // pour les leds et la direction


    // Init PORTS	
    TRISB = 0b11101011; // pour les entrées et les boutons
    TRISC = 0b00000000; // pour le pulse -
    TRISD = 0b00000000; // pour les leds et la direction

    LATD = 0b00000000; // Les 3 LEDS à 0
    LATC = 0b00000000; // Commande de pulse
}

//*************************************************************************

void main()
{
    Init_uC();
    
    PULSE = 1;
    DIRECTION = 1;
    LED_PULSE = 1;
    LED_CW = 1;
    LED_CCW = 1;
    
    delay_ms(1000);
    
    PULSE = 0;
    DIRECTION = 0;
    LED_PULSE = 0;
    LED_CW = 0;
    LED_CCW = 0;

    while (1)
    {
        if(BTN_DIR){LED_CW=1;LED_CCW=0;DIRECTION=1;}else{LED_CW=0;LED_CCW=1;DIRECTION=0;}
        if(BTN_PULSE){LED_PULSE=1;}else{LED_PULSE=0;}
    }
}