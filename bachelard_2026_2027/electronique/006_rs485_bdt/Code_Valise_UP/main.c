/*==============================================================================================
====		       Ecole professionnelle technique et des métiers - EPTM					====
====================================================================================================
==== Nom du programme:	Communication RS-485 (MAX485, DIR sur RC0) - trames 16 bits adressées	====
==== Version:		V4.0																	====
====----------------------------------------------------------------------------------------====
==== Description :                                                                          ====
====   - Réception de trames de 16 bits (2 octets, poids fort en premier) :                 ====
====       bits 15..12 = adresse du module (ce module : ADRESSE_MODULE = 0xF)               ====
====       bits 11..0  = données ; 11 bits utilisés, bit 11 ignoré                          ====
====       bit 0..7  -> RD0..RD7 (LATD) ; bit 8..10 -> RE0..RE2 (LATE)                       ====
====     Trame d'une autre adresse : ignorée (l'affichage ne change pas)                    ====
====   - Accusé de réception : après chaque trame à son adresse, le module renvoie            ====
====     (adresse << 12) | 0x800 = 0xF800 (2 octets F8 00)                                  ====
====   V4.0 : 100 % INTERRUPTIONS. Plus aucun delay_us()/delay_ms(), plus aucune boucle        ====
====     d'attente : main() ne fait rien après Init_uC(). Tout est fait par :               ====
====       INT_RDA    réception, LEDs, déclenchement du délai de l'accusé                     ====
====       INT_TIMER3 fin du délai de l'accusé, puis fin d'émission (libération de DIR)       ====
====       INT_TBE    octets suivants de l'émission (accusé = 2 octets d'un seul tenant)      ====
====       INT_TIMER0 tick 1 ms : anti-rebond des boutons, écoute du bus, envoi des boutons   ====
====       INT_TIMER1 silence > 2 caractères : prochain octet = octet de poids fort           ====
====     Temps de réponse minimal : REPONSE_DELAI_US (5000 us), précis à quelques us         ====
====       (avant : granularité 10 us de la boucle principale). 0 = réponse la plus rapide    ====
====     Plus d'écoute bloquante du bus : un octet de bouton part quand aucun octet n'a été   ====
====       reçu depuis 1 à 2 ms et que RX est au repos                                       ====
====   - Début de trame : retrouvé sur un silence du bus > 2 caractères (174 us à 115200)  ====
====     mesuré par le Timer1 ; le banc laisse au moins 3,5 caractères entre deux trames    ====
====   - RB0 -> envoie l'octet 0x10 ; RB1 -> envoie l'octet 0x20 (inchangé depuis V2.1)     ====
====   - Anti-rebond : 10 ticks de 1 ms consécutifs identiques                              ====
====   - File d'attente de 15 commandes : un appui n'est pas perdu tant que la file n'est pas pleine ====
====   - RS-485 : DE + /RE du MAX485 reliés au net DIR = RC0                                ====
====       DIR = 1 -> émission ; DIR = 0 -> réception                                       ====
==============================================================================================*/

#include <18F45K22.h>
#include "18F45K22_register.h"

#DEVICE HIGH_INTS = TRUE
#device ICD = TRUE              // à retirer (et DEBUG -> NODEBUG) pour un essai sans débogueur
#use delay(clock = 20000000)    // Fosc = 20 MHz

#fuses NOWDT, NOPUT, NOPROTECT, DEBUG, NOBROWNOUT, NOLVP, NOCPD, NOWRT, NOXINST, NOPBADEN, NOPLLEN, HSH

// UART : 115200 bauds 8N1, TX = RC6, RX = RC7 (le banc, la carte 001 et les modules doivent être au même débit)
// ERRORS : CCS remet à zéro les erreurs de réception (OERR/FERR) au lieu de bloquer l'UART
// ATTENTION : CCS choisit seul BRG16/BRGH. Lire SPBRG1/BAUDCON1 dans le .lst : BRG16 = 1, BRGH = 1, n = 42
// donne 116279 bauds (+0,94 %) ; BRG16 = 0, n = 10 donnerait 113636 bauds (-1,35 %), moins bon.
#use rs232(baud=115200, xmit=PIN_C6, rcv=PIN_C7, bits=8, parity=N, ERRORS, stream=UART1)

// Direction du MAX485
#define RS485_DIR   PIN_C0      // DE + /RE du MAX485

// Bit TRMT (registre à décalage d'émission vide) = TXSTA1 bit 1
#byte TXSTA1_REG = getenv("SFR:TXSTA1")
#bit  TRMT1_BIT  = TXSTA1_REG.1

#BIT RB0 = PORTB.0
#BIT RB1 = PORTB.1

//------------------------------------------------------------------------------
// Paramètres
//------------------------------------------------------------------------------
#define NB_BOUTONS        2
#define DEBOUNCE_TICKS    10    // 10 ticks de 1 ms = ~10 ms
#define FIFO_TAILLE       16    // puissance de 2 obligatoire (masque)
#define SILENCE_MIN_MS    2     // un bouton part après 2 ticks sans octet reçu : silence réel de 1 à 2 ms (> 1 trame)

#define ADRESSE_MODULE    0x0F  // adresse de ce module (4 bits de poids fort de la trame)

// TEMPS DE RÉPONSE : mesuré de la fin de la trame du maître jusqu'au début de l'accusé (bit de start).
// Un module peut répondre plus lentement, jamais plus vite (le banc v1.10 signale TROP RAPIDE sous 5000 us).
// Le Timer3 (Fosc/4 = 5 MHz, prédiviseur 1 : 1 tick = 0,2 us) est armé par l'ISR de réception, 4,3 us
// avant la fin de la trame (milieu du bit de stop), pour REPONSE_DELAI_US + ACQUIT_MARGE_US.
// ACQUIT_MARGE_US : le banc libère son driver 5 à 10 us après son bit de stop ; 50 us évitent tout
// recouvrement des deux drivers, et couvrent l'incertitude de mesure du banc (micros() = 4 us).
// REPONSE_DELAI_US = 0 : réponse la plus rapide (début de l'accusé ~55 us après la trame, calcul).
#define REPONSE_DELAI_US  5000
#define ACQUIT_MARGE_US   50
#define ACQUIT_TICKS      ((REPONSE_DELAI_US + ACQUIT_MARGE_US) * 5)

#if (ACQUIT_TICKS > 65000)
#error REPONSE_DELAI_US trop grand : Timer3 16 bits = 13,1 ms au maximum
#endif

// Fin d'émission : après le dernier octet confié à l'UART, il reste ~87 us de décalage. Timer3 contrôle
// TRMT après 60 us, puis toutes les 5 us, et seulement alors rend le bus (DIR = 0).
#define FIN_TX_TICKS      300   // 60 us
#define FIN_TX_REPRISE    25    // 5 us

// Tick 1 ms : Timer0 16 bits, Fosc/4 = 5 MHz, prédiviseur 2 -> 1 tick = 0,4 us, 2500 ticks = 1 ms
// (la durée de l'ISR n'est pas compensée : le tick dure un peu plus de 1 ms, sans importance ici)
#define TICK_RELOAD       (65536 - 2500)

// Accusé de réception : même adresse, bit 11 à 1, données nulles -> 0xF800 pour le module F
#define ACQUIT_HAUT       ((ADRESSE_MODULE << 4) | 0x08)   // 0xF8
#define ACQUIT_BAS        0x00

// Fin de trame : Timer1 sur Fosc/4 = 5 MHz, prédiviseur 8 -> 1 tick = 1,6 us.
// 2 caractères à 115200 bauds = 2 x 10 / 115200 = 173,6 us = 108,5 ticks -> 109 ticks (174,4 us).
// (9600 bauds : 1302 ticks ; 250000 bauds : 50 ticks.) Entre les 2 octets d'une trame du banc l'écart est
// de quelques us : il reste ~170 us de marge. Le banc laisse 3,5 caractères (304 us) entre deux trames.
// Le Timer1 est rechargé à chaque octet reçu : s'il déborde, le bus est resté
// silencieux plus de 2 caractères et le prochain octet est un octet de poids fort.
#define RX_TIMEOUT_TICKS  109
#define RX_TIMER1_RECHARGE (65536 - RX_TIMEOUT_TICKS)   // 65427

// États de l'émetteur (un seul à la fois, géré dans les ISR, qui ne se préemptent pas : même priorité)
#define ETAT_REPOS        0     // rien en cours
#define ETAT_ATTENTE      1     // accusé demandé, Timer3 compte le temps de réponse
#define ETAT_TX           2     // octets en cours d'émission, DIR = 1

// Réception UART
char data_in;
int1 nouveau_message = 0;       // passe à 1 à chaque trame complète reçue (toutes adresses)
int8 rx_index = 0;              // 0 : on attend l'octet de poids fort ; 1 : l'octet de poids faible
char rx_octet_haut;

// Émission
int8 etat = ETAT_REPOS;
char tx_buf[2];
int8 tx_n = 0;                  // nombre d'octets à émettre
int8 tx_i = 0;                  // nombre d'octets déjà confiés à l'UART
int8 silence_ms = 0;            // ticks de 1 ms depuis le dernier octet reçu ou émis (saturé à 255)

// File d'attente des commandes à émettre (utilisée uniquement par l'ISR Timer0)
char fifo[FIFO_TAILLE];
int8 fifo_ecr = 0;
int8 fifo_lec = 0;

// Anti-rebond
int8 etat_stable[NB_BOUTONS];
int8 cnt_deb[NB_BOUTONS];

//==============================================================================
// File d'attente (anneau)
//==============================================================================
int1 fifo_push(char c)
{
    int8 suivant;

    suivant = (fifo_ecr + 1) & (FIFO_TAILLE - 1);
    if (suivant == fifo_lec)
    {
        return 0;               // file pleine : commande abandonnée (15 en attente au maximum)
    }
    fifo[fifo_ecr] = c;
    fifo_ecr = suivant;
    return 1;
}

int1 fifo_vide(void)
{
    return (fifo_ecr == fifo_lec);
}

char fifo_pop(void)
{
    char c;

    c = fifo[fifo_lec];
    fifo_lec = (fifo_lec + 1) & (FIFO_TAILLE - 1);
    return c;
}

//==============================================================================
// Boutons : lecture, commande associée, anti-rebond (appelé à chaque tick de 1 ms)
//==============================================================================
int1 lit_bouton(int8 i)
{
    if (i == 0)
    {
        return RB0;
    }
    return RB1;
}

char commande_bouton(int8 i)
{
    if (i == 0)
    {
        return 0x10;
    }
    return 0x20;
}

// Un front montant n'est validé que si l'entrée est restée à son nouvel état
// pendant DEBOUNCE_TICKS ticks consécutifs.
void scrute_boutons(void)
{
    int8 i;
    int1 lu;

    for (i = 0; i < NB_BOUTONS; i++)
    {
        lu = lit_bouton(i);

        if (lu == etat_stable[i])
        {
            cnt_deb[i] = 0;
        }
        else
        {
            cnt_deb[i]++;
            if (cnt_deb[i] >= DEBOUNCE_TICKS)
            {
                etat_stable[i] = lu;
                cnt_deb[i] = 0;
                if (lu == 1)
                {
                    fifo_push(commande_bouton(i));
                }
            }
        }
    }
}

//==============================================================================
// Émission RS-485 pilotée par interruptions
//==============================================================================
// Arme le Timer3 pour 'ticks' ticks de 0,2 us (1 à 65000) ; l'ISR Timer3 se déclenche au débordement.
void minuterie_armer(int16 ticks)
{
    set_timer3(65536 - ticks);
    clear_interrupt(INT_TIMER3);
    enable_interrupts(INT_TIMER3);
}

// Lance l'émission de tx_buf[0..n-1] : DIR = 1, premier octet dans l'UART, puis l'ISR TBE fournit la suite.
// Pas d'attente d'activation du driver : le MAX485 s'active en < 100 ns, le bit de start sort au plus tôt
// au prochain tick de l'horloge de bauds (0,2 à 8,7 us après l'écriture de TXREG).
void emission_demarrer(int8 n)
{
    tx_n = n;
    tx_i = 1;
    etat = ETAT_TX;
    output_high(RS485_DIR);     // MAX485 en émission (RO en haute impédance, R7 tient RX1 à 1)
    putc(tx_buf[0]);            // TXIF = 1 ici (UART au repos) : putc ne bloque pas
    enable_interrupts(INT_TBE); // dès que TXREG est vide : octet suivant, ou fin
}

//==============================================================================
// Interruption de réception UART : assemblage de la trame de 16 bits
//==============================================================================
#INT_RDA
void serial_isr()
{
    data_in = getc();
    silence_ms = 0;

    // Un octet vient d'arriver : on relance la mesure du silence
    set_timer1(RX_TIMER1_RECHARGE);
    clear_interrupt(INT_TIMER1);

    if (rx_index == 0)
    {
        rx_octet_haut = data_in;            // adresse (4 bits) + données bits 11..8
        rx_index = 1;
    }
    else
    {
        rx_index = 0;
        nouveau_message = 1;

        if ((rx_octet_haut >> 4) == ADRESSE_MODULE)
        {
            // Le temps de réponse part d'ici (4,3 us avant la fin de la trame). Une trame reçue pendant
            // l'attente n'en redemande pas : l'accusé déjà programmé la couvre (le banc attend >= 10 ms).
            if (etat == ETAT_REPOS)
            {
                etat = ETAT_ATTENTE;
                minuterie_armer(ACQUIT_TICKS);
            }
            LATD = data_in;                 // données bits 7..0  -> RD7..RD0
            LATE = rx_octet_haut & 0x07;    // données bits 10..8 -> RE2..RE0 (bit 11 ignoré)
        }
    }
}

//==============================================================================
// Interruption Timer1 : silence > 2 caractères -> la prochaine trame commence
//==============================================================================
#INT_TIMER1
void timeout_rx_isr()
{
    rx_index = 0;
}

//==============================================================================
// Interruption UART TX vide : octet suivant, ou dernier octet parti dans le registre à décalage
//==============================================================================
#INT_TBE
void tx_vide_isr()
{
    if (tx_i < tx_n)
    {
        putc(tx_buf[tx_i]);     // TXIF = 1 (c'est la raison de l'interruption) : putc ne bloque pas
        tx_i++;
    }
    else
    {
        // Dernier octet dans le registre à décalage : sans cette coupure TBE se redéclencherait sans fin
        disable_interrupts(INT_TBE);
        minuterie_armer(FIN_TX_TICKS);
    }
}

//==============================================================================
// Interruption Timer3 : fin du temps de réponse (-> émission de l'accusé) ou fin d'émission (-> DIR = 0)
//==============================================================================
#INT_TIMER3
void minuterie_isr()
{
    disable_interrupts(INT_TIMER3);

    if (etat == ETAT_ATTENTE)
    {
        tx_buf[0] = ACQUIT_HAUT;
        tx_buf[1] = ACQUIT_BAS;
        emission_demarrer(2);   // 2 octets d'un seul tenant : DIR reste à 1 entre les deux
    }
    else if (etat == ETAT_TX)
    {
        if (TRMT1_BIT)          // bit de stop du dernier octet vraiment sorti
        {
            output_low(RS485_DIR);      // retour en réception
            etat = ETAT_REPOS;
            silence_ms = 0;             // au moins 1 ms de silence avant un envoi de bouton
        }
        else
        {
            minuterie_armer(FIN_TX_REPRISE);
        }
    }
}

//==============================================================================
// Interruption Timer0 : tick de 1 ms (anti-rebond, écoute du bus, envoi d'un bouton)
//==============================================================================
#INT_TIMER0
void tick_isr()
{
    set_timer0(TICK_RELOAD);

    if (silence_ms < 255)
    {
        silence_ms++;
    }

    scrute_boutons();

    // Une commande à la fois, seulement si rien n'est en cours, si aucun octet n'a été reçu depuis
    // 1 à 2 ms et si RX (RO du MAX485, DIR = 0) est au repos (pas de start bit en cours)
    if (etat == ETAT_REPOS && !fifo_vide() && silence_ms >= SILENCE_MIN_MS && input(PIN_C7))
    {
        tx_buf[0] = fifo_pop();
        emission_demarrer(1);
    }
}

//==============================================================================
// Init_uC : configuration de tous les périphériques au démarrage
//==============================================================================
void Init_uC(void)
{
    int8 i;

    // Tout en numérique
    ANSELA = 0b000000;
    ANSELB = 0b00000000;
    ANSELC = 0b00000000;
    ANSELD = 0b00000000;
    ANSELE = 0b00000000;

    // Sens des ports
    TRISA = 0b111111;           // PORTA en entrée
    TRISB = 0b11111111;         // PORTB en entrée (boutons RB0, RB1)
    TRISC = 0b10111110;         // RC7 = RX entrée, RC6 = TX sortie, RC0 = DIR sortie, reste en entrée
    TRISD = 0b00000000;         // PORTD en sortie (LEDs, données bits 7..0)
    TRISE = 0b000;              // PORTE en sortie (LEDs, données bits 10..8)

    // Repos
    LATD = 0b00000000;
    LATE = 0b000;
    output_low(RS485_DIR);      // démarrage en réception

    for (i = 0; i < NB_BOUTONS; i++)
    {
        etat_stable[i] = 0;
        cnt_deb[i] = 0;
    }

    etat = ETAT_REPOS;
    silence_ms = 0;

    // Timer1 : mesure du silence entre trames (1 tick = 1,6 us, débordement après 104,9 ms sans recharge)
    setup_timer_1(T1_INTERNAL | T1_DIV_BY_8);
    set_timer1(RX_TIMER1_RECHARGE);
    clear_interrupt(INT_TIMER1);
    rx_index = 0;

    // Timer3 : temps de réponse et fin d'émission (1 tick = 0,2 us), interruption armée à la demande
    setup_timer_3(T3_INTERNAL | T3_DIV_BY_1);

    // Timer0 : tick de 1 ms
    setup_timer_0(T0_INTERNAL | T0_DIV_2);
    set_timer0(TICK_RELOAD);
    clear_interrupt(INT_TIMER0);

    enable_interrupts(INT_TIMER0);
    enable_interrupts(INT_TIMER1);
    enable_interrupts(INT_RDA);
    enable_interrupts(GLOBAL);
}

//==============================================================================
// MAIN : tout est fait par les interruptions
//==============================================================================
void main(void)
{
    Init_uC();

    while (1)
    {
    }
}