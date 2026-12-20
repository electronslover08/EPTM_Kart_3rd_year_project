# 003 – Contrôleur Phares Aileron : idées et décisions

Réécrit le 03.12.2026 (E-16), complété à 11:30 (E-05, masse commune). L'ancienne version (copie des notes du 002) est dans `_sauvegarde_2026-12-03_avant_E01_E07_E11_E14_E16\idees.md`.

## Rôle
- Le 002 et le 003 ont le même schéma, à un composant désactivé près.
- Le 003 ne lit pas le récepteur : le 001 lit les voies (aileron sur CCP4, phares sur INT0) et envoie les ordres par le bus RS485.
- Étiquettes AUX1–AUX4, STR, THR retirées le 03.12 (E-11) : broches du PIC marquées NC.

## Bus RS485 et alimentation
- RJ12 J9 (entrée) → J11 (sortie) : 1 et 6 = +12 V (BUS_12V), 2 et 5 = GND, 3 = A, 4 = B.
- Polarisation 390 Ω / 390 Ω uniquement sur le 001 (maître).
- Terminaison R5 120 Ω (E-05, 03.12) : pont à souder JP2 (TERM_RS485) en série avec R5 (net TERM_B), ouvert sur le 002 et le 003. Seul le dernier module, l'arrêt d'urgence, termine le bus (résistance de 0 Ω).
- BUS_12V → F2 (T 500 mA, Littelfuse 0215.500MXP, Farnell 3515970) → BUS_12V_F (C8 22 µF/50 V, D2 SMBJ15A) → U5 TRACO TSR 2-2450 → BUS_5V.
- Cavalier JP1 : 1-2 = 5 V local (J10 + F1), 2-3 = 5 V du bus, ouvert = module non alimenté.
- F1 = T 250 mA (Littelfuse 0215.250MXP, Farnell 1354599), changé le 03.12 (E-07) : pire cas 160 mA = 64 % du calibre.

## Phares (LED)
- K4 (CMD_REL_SWITCH_MAN_RC, U3.27) : repos = manuel, V_OUT relié directement à V_IN ; travail = mode RC.
- K5 (CMD_REL_ON_OFF, U3.26) : marche / arrêt des LED en mode RC. Étiquette de U3.26 corrigée le 03.12 (E-01).
- K4 et K5 commutent l'alimentation ET la masse de la charge (J4 → J5).
- État sûr = manuel : PIC en reset → Q4 bloqué par R12 → K4 au repos (décision du 03.12).

## Aileron
- Même système que l'accélérateur du 002 : une carte existante sur le kart lit un potentiomètre.
- J2 = potentiomètre manuel, J3 = vers la carte de l'aileron, K2 (CMD_REL_MES_MAN_RC, U3.25) choisit le pot (manuel) ou le DAC (RC).
- Masse commune : J2.3 / J3.3 reliés à la masse de la carte (03.12, identique au 002).
- DAC MCP4921 : plage 0–5 V voulue (VREF = 5 V). Sortie réelle de 0,01 V à VDD − 0,04 V (fiche Microchip).

## Firmware (E-18)
- RE0–RE2 (U3.25 à 27) sont analogiques au reset : ANSELE = 0 avant de piloter Q2, Q4, Q5.
- Broches libres en sortie à 0.
- Quartz 20 MHz : oscillateur en mode HS.

## PCB
- 03.12 : schéma seulement, pas encore de PCB.
- Classes d'équipotentielles et `003_Contrôleur_Phares_Aileron.kicad_dru` prêts (E-14), reprenant la logique du 001 (valeurs Eurocircuits tant que le fabricant n'est pas choisi).

## À mesurer / décider
- Pot de l'aileron : tension minimale et maximale du curseur.
- 5 V fourni par la carte de l'aileron sur J3.1, comparé au 5 V du module.
- Avant le premier essai : vérifier que la carte de l'aileron a bien la même masse que le kart (J3.3 est maintenant relié à la masse du module).
- Tension et courant des LED des phares.
- Fabricant du PCB et face des composants.
