//*************************************************************************
//*  EPTM
//*  Utilise la cible EPTM avec le 18F45K22
//*  Auteur: NATBAC
//*  Date: 15.04.2026
//*************************************************************************
//* Test de la carte : boutons DIR / PULSE, alarme et PEND du driver CL86T.
//*
//*  - ALARM (RB0 = INT0, pull-up) a l'etat actif : les 3 LEDs clignotent
//*    toutes les 250 ms tant que l'entree est a l'etat actif.
//*  - PEND  (RB1 = INT1, pull-up) a l'etat actif : les 3 LEDs clignotent
//*    toutes les 1 s tant que l'entree est a l'etat actif.
//*  - Alarme prioritaire sur PEND. Sans alarme ni PEND : fonctionnement
//*    d'origine (LED_CW / LED_CCW / DIRECTION suivent BTN_DIR,
//*    LED_PULSE suit le bouton PULSE).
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

// Entrees : lecture sur PORTx
#BIT ALARM     =  PORTB.0  // IN ALARM (INT0)
#BIT PEND      =  PORTB.1  // IN PEND  (INT1)
#BIT BTN_DIR   =  PORTB.2  // IN BOUTON DIRECTION
#BIT BTN_PULSE =  PORTB.3  // IN BOUTON PULSE

// Sorties : ecriture sur LATx (evite le lecture-modification-ecriture)
#BIT PULSE     =  LATC.2   // COMMANDE PULSE

#BIT DIRECTION =  LATD.0   // COMMANDE DIRECTION
#BIT LED_PULSE =  LATD.2   // LED PULSE
#BIT LED_CW    =  LATD.3   // LED CW
#BIT LED_CCW   =  LATD.4   // LED CCW

// Raccordement du driver CL86T V4.1 (manuel, sections 3.1 et 6.2) :
//  - ALM+ -> RB0 et PEND+ (BRK+) -> RB1, ALM- et PEND- (BRK-) -> GND.
//    Sorties isolees, max 30 VDC / 100 mA : le driver ferme ou ouvre un
//    contact, c'est le pull-up du PIC qui donne le niveau (VDD ou ~0 V).
//  - PEND n'existe que si SW8 = ON (par defaut SW8 = OFF : sortie frein).
//  - Le manuel NE DONNE PAS la polarite (contact ferme ou ouvert en
//    alarme, contact ferme ou ouvert quand la position est atteinte) :
//    "de bas a haut ou de haut a bas selon la configuration". A mesurer
//    sur RB0 / RB1, puis regler les deux niveaux ci-dessous.
//
// Niveau de la broche qui signifie "actif" (1 = contact ouvert)
#define ALARME_NIVEAU_ACTIF   1
#define PEND_NIVEAU_ACTIF     1

// Cadence du clignotement : le niveau des LEDs s'inverse toutes les
// ALARME_DEMI_PERIODE_MS / PEND_DEMI_PERIODE_MS
#define TICK_MS                  10
#define ALARME_DEMI_PERIODE_MS   150
#define PEND_DEMI_PERIODE_MS     750
#define ALARME_TICKS   (ALARME_DEMI_PERIODE_MS / TICK_MS)
#define PEND_TICKS     (PEND_DEMI_PERIODE_MS / TICK_MS)

#define MODE_NORMAL   0
#define MODE_ALARME   1
#define MODE_PEND     2

// Niveaux des entrees, mis a jour par les interruptions
int1 etat_alarme;
int1 etat_pend;

//*************************************************************************
// Interruption INT0 (RB0) : alarme. Declenchee sur les deux fronts, en
// inversant le front surveille a chaque interruption.
// INT0 est toujours en haute priorite dans le PIC18.

#INT_EXT HIGH
void isr_alarme(void)
{
    int1 niveau;

    do
    {
        niveau = ALARM;
        if (niveau) { ext_int_edge(0, H_TO_L); }
        else        { ext_int_edge(0, L_TO_H); }
        clear_interrupt(INT_EXT);
    } while (niveau != ALARM);   // relecture : un front pendant le reglage

    etat_alarme = niveau;
}

//*************************************************************************
// Interruption INT1 (RB1) : PEND. Meme principe que l'alarme.

#INT_EXT1
void isr_pend(void)
{
    int1 niveau;

    do
    {
        niveau = PEND;
        if (niveau) { ext_int_edge(1, H_TO_L); }
        else        { ext_int_edge(1, L_TO_H); }
        clear_interrupt(INT_EXT1);
    } while (niveau != PEND);

    etat_pend = niveau;
}

//*************************************************************************
// Routine d'initialisation des ports du microcontroleur

void Init_uC(void) {
    // Analogique / digital
    ANSELB = 0b00000000; // pour les entrees et les boutons
    ANSELC = 0b00000000; // pour le pulse -
    ANSELD = 0b00000000; // pour les leds et la direction

    // Init PORTS
    TRISB = 0b11111111; // pour les entrees et les boutons
    TRISC = 0b00000000; // pour le pulse -
    TRISD = 0b00000010; // pour les leds et la direction

    LATD = 0b00000000; // Les 3 LEDS a 0
    LATC = 0b00000000; // Commande de pulse
}

//*************************************************************************
// Pull-ups sur RB0 et RB1, lecture de l'etat initial, front surveille,
// puis validation des interruptions INT0 et INT1.
// A appeler UNE fois, apres Init_uC().

void Init_interruptions(void)
{
    int1 niveau;

    port_b_pullups(0x03);              // pull-ups sur RB0 et RB1 seulement

    do
    {
        niveau = ALARM;
        if (niveau) { ext_int_edge(0, H_TO_L); }
        else        { ext_int_edge(0, L_TO_H); }
    } while (niveau != ALARM);
    etat_alarme = niveau;

    do
    {
        niveau = PEND;
        if (niveau) { ext_int_edge(1, H_TO_L); }
        else        { ext_int_edge(1, L_TO_H); }
    } while (niveau != PEND);
    etat_pend = niveau;

    clear_interrupt(INT_EXT);
    clear_interrupt(INT_EXT1);
    enable_interrupts(INT_EXT);
    enable_interrupts(INT_EXT1);
    enable_interrupts(GLOBAL);
}

//*************************************************************************

void main()
{
    int8  mode = MODE_NORMAL;
    int8  mode_prec = MODE_NORMAL;
    int16 ticks = 0;
    int1  phase = 0;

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

    Init_interruptions();

    while (1)
    {
        // Choix du mode : alarme prioritaire sur PEND
        if (etat_alarme == ALARME_NIVEAU_ACTIF)    { mode = MODE_ALARME; }
        else if (etat_pend == PEND_NIVEAU_ACTIF)   { mode = MODE_PEND; }
        else                                       { mode = MODE_NORMAL; }

        // Changement de mode : le clignotement repart LEDs allumees
        if (mode != mode_prec)
        {
            mode_prec = mode;
            ticks = 0;
            phase = 1;
        }

        if (mode == MODE_NORMAL)
        {
            if (BTN_DIR) { LED_CW = 1; LED_CCW = 0; DIRECTION = 1; }
            else         { LED_CW = 0; LED_CCW = 1; DIRECTION = 0; }

            // Lecture directe du pin RB3, independante du #BIT
            if (input(PIN_B3)) { LED_PULSE = 1; }
            else               { LED_PULSE = 0; }
        }
        else
        {
            ticks++;
            if (mode == MODE_ALARME)
            {
                if (ticks >= ALARME_TICKS) { ticks = 0; phase = !phase; }
            }
            else
            {
                if (ticks >= PEND_TICKS)   { ticks = 0; phase = !phase; }
            }

            LED_PULSE = phase;
            LED_CW = phase;
            LED_CCW = phase;
        }

        delay_ms(TICK_MS);
    }
}