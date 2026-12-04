; Firmware de TEST (pas le firmware final) - carte 001_Controlleur_PWM
; Mesure 5 voies PWM avec le brochage de la carte et les renvoie sur l'EUSART1 (RS-485).
;   STR  : RC2 / CCP1 (capture)        THR  : RC1 / CCP2 (capture, CCP2MX = RC1)
;   AUX1 : RB2 / INT2                  AUX2 : RB1 / INT1           AUX4 : RB0 / INT0
;   TX1 RC6, RX1 RC7, DIR = RD5 sur PIC18F45K22 (RA0 en simulation sur PIC18F26K22)
; Timer1 = Fosc/4 = 5 MHz -> 1 pas = 0,2 us. Trame : 0xA5 + 5 x 16 bits (pas de 0,2 us).
        LIST
#ifdef __18F45K22
        #include <p18f45k22.inc>
#define DIRPIN LATD,5
#define DIRTRS TRISD,5
#else
        #include <p18f26k22.inc>
#define DIRPIN LATA,0
#define DIRTRS TRISA,0
#endif
        CONFIG FOSC = HSHP, PLLCFG = OFF, PRICLKEN = ON, FCMEN = OFF, IESO = OFF
        CONFIG PWRTEN = ON, BOREN = SBORDIS, BORV = 285, WDTEN = OFF
        CONFIG CCP2MX = PORTC1, PBADEN = OFF, MCLRE = EXTMCLR
        CONFIG STVREN = ON, LVP = OFF, XINST = OFF

        CBLOCK 0x010
        st_s:2, st_t:2, st_a1:2, st_a2:2, st_a4:2
        ENDC
        CBLOCK 0x020
        w_s:2, w_t:2, w_a1:2, w_a2:2, w_a4:2
        flags, nframes, tmpL, tmpH, nerr
        ENDC
        CBLOCK 0x030
        rxbuf:11
        ENDC

        ORG 0x0000
        goto main
        ORG 0x0008
        goto isr

; ---------- interruption (haute priorité seule, retour rapide) ----------
isr:
        btfsc PIR1, CCP1IF
        rcall h_ccp1
        btfsc PIR2, CCP2IF
        rcall h_ccp2
        btfsc INTCON, INT0IF
        rcall h_int0
        btfsc INTCON3, INT1IF
        rcall h_int1
        btfsc INTCON3, INT2IF
        rcall h_int2
        retfie FAST

CCPH    MACRO CON, RL, RH, IFREG, IFBIT, ST, WW, FB
        LOCAL fall
        btfss CON, 0                 ; 0101 = front montant, 0100 = descendant
        bra fall
        movff RL, ST
        movff RH, ST+1
        movlw 0x04
        movwf CON
        bcf IFREG, IFBIT             ; un changement de mode peut lever un faux drapeau
        return
fall:   movf ST, W
        subwf RL, W
        movwf WW
        movf ST+1, W
        subwfb RH, W
        movwf WW+1
        movlw 0x05
        movwf CON
        bcf IFREG, IFBIT
        bsf flags, FB
        return
        ENDM

INTH    MACRO IFREG, IFBIT, EDGREG, EDGBIT, ST, WW, FB
        LOCAL fall
        movf TMR1L, W                ; lecture 16 bits (RD16 : TMR1H verrouillé)
        movwf tmpL
        movff TMR1H, tmpH
        btfss EDGREG, EDGBIT
        bra fall
        movff tmpL, ST
        movff tmpH, ST+1
        bcf EDGREG, EDGBIT
        bcf IFREG, IFBIT
        return
fall:   movf ST, W
        subwf tmpL, W
        movwf WW
        movf ST+1, W
        subwfb tmpH, W
        movwf WW+1
        bsf EDGREG, EDGBIT
        bcf IFREG, IFBIT
        bsf flags, FB
        return
        ENDM

h_ccp1: CCPH CCP1CON, CCPR1L, CCPR1H, PIR1, CCP1IF, st_s, w_s, 0
h_ccp2: CCPH CCP2CON, CCPR2L, CCPR2H, PIR2, CCP2IF, st_t, w_t, 1
h_int2: INTH INTCON3, INT2IF, INTCON2, INTEDG2, st_a1, w_a1, 2
h_int1: INTH INTCON3, INT1IF, INTCON2, INTEDG1, st_a2, w_a2, 3
h_int0: INTH INTCON, INT0IF, INTCON2, INTEDG0, st_a4, w_a4, 4

; ---------- programme principal ----------
main:
        movlb 0x0F
        clrf ANSELA, BANKED          ; IMPORTANT : broches en numérique (sinon lecture = 0)
        clrf ANSELB, BANKED
        clrf ANSELC, BANKED
#ifdef __18F45K22
        clrf ANSELD, BANKED
        clrf ANSELE, BANKED
#endif
        clrf CCPTMRS0, BANKED        ; CCP1/CCP2 sur Timer1
        movlb 0x00
        lfsr 0, 0x010                ; RAM 0x010..0x03F à zéro
        movlw 0x30
clr:    clrf POSTINC0
        decfsz WREG, W
        bra clr
        clrf LATA
        clrf LATC
        bcf DIRPIN                   ; MAX485 en réception
        bcf DIRTRS
        setf TRISB
        movlw b'10000110'            ; RC7 RX, RC2 CCP1, RC1 CCP2 en entrée
        movwf TRISC
        movlw 0x03                   ; Timer1 : Fosc/4, 1:1, RD16, ON
        movwf T1CON
        movlw 0x05
        movwf CCP1CON
        movwf CCP2CON
        movlw .42                    ; 20 MHz / (4 x 43) = 116 279 Bd (+0,94 %)
        movwf SPBRG1
        clrf SPBRGH1
        bsf BAUDCON1, BRG16
        movlw 0x24                   ; TXEN, BRGH
        movwf TXSTA1
        movlw 0x90                   ; SPEN, CREN
        movwf RCSTA1
        bsf INTCON2, INTEDG0
        bsf INTCON2, INTEDG1
        bsf INTCON2, INTEDG2
        clrf PIR1
        clrf PIR2
        bcf INTCON, INT0IF
        bcf INTCON3, INT1IF
        bcf INTCON3, INT2IF
        bsf PIE1, CCP1IE
        bsf PIE2, CCP2IE
        bsf INTCON, INT0IE
        bsf INTCON3, INT1IE
        bsf INTCON3, INT2IE
        bsf INTCON, PEIE
        bsf INTCON, GIE
loop:   movf flags, W
        xorlw 0x1F
        bnz loop
        clrf flags
        rcall send_frame
        incf nframes, F
        bra loop

send_frame:
        bsf DIRPIN                   ; MAX485 en émission
        lfsr 0, rxbuf
        lfsr 1, w_s
        movlw 0xA5
        rcall txrx
        movlw .10
        movwf tmpH
sf1:    movf POSTINC1, W
        rcall txrx
        decfsz tmpH, F
        bra sf1
sf2:    btfss TXSTA1, TRMT           ; attendre la fin du dernier bit
        bra sf2
        bcf DIRPIN                   ; retour en réception
        return

txrx:   btfss PIR1, TX1IF
        bra txrx
        movwf TXREG1
rx1:    btfss PIR1, RC1IF            ; bouclage TX->RX en simulation
        bra rx1
        movf RCREG1, W
        movwf POSTINC0
        return
        END
