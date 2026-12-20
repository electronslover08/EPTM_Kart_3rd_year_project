# 002 – Contrôleur MOTEUR : idées et décisions

Mis à jour le 03.12.2026 (bus 12 V, terminaison, F1). Ancienne version : `Projet KICAD 10.0\_sauvegarde_2026-12-03_avant_dru_idees_002\idees.md`.

## Rôle dans la chaîne RS485
- 001 = maître : une seule sortie RS485 (J9). Tous les autres modules (002, …) ont une entrée ET une sortie RJ12 pour la guirlande.
- Brochage RJ12 : 1 et 6 = +12 V (BUS_12V), 2 et 5 = GND, 3 = A, 4 = B. (corrigé le 03.12 : le bus portait +5 V dans une version antérieure)
- Polarisation (390 Ω / 390 Ω) uniquement sur le maître. Terminaison 120 Ω (R5) uniquement sur le dernier module de la chaîne : pont à souder JP2 (TERM_RS485) en série avec R5, ouvert sur le 002 et le 003. Le dernier module (arrêt d'urgence) portera une résistance de 0 Ω (03.12).

## Alimentation
- BUS_12V traverse le module de J9 à J11 ; BUS_12V → F2 (T 500 mA) → C8, D2 SMBJ15A → TRACO TSR 2-2450 → BUS_5V (03.12).
- BUS_5V (sortie du TSR) et +5V (rail local) sont deux nets séparés.
- F1 = T 250 mA (Littelfuse 0215.250MXP, Farnell 1354599) depuis le 03.12.
- Cavalier JP1 : 1-2 = alim locale (J10 + fusible F1) ; 2-3 = alim par le bus RS485 ; ouvert = module non alimenté.
- Une seule source à la fois (pas de diode OR : la chute d'une Schottky dépasse la marge de 0,25 V du MAX485, Vcc 4,75–5,25 V).
- Classes de pistes et 002_Contrôleur_MOTEUR.kicad_dru (03.12) : BUS_12V 1 mm, 5 V 0,5 mm.

## À mesurer / décider
- Longueur et section des câbles RJ12.
- Courant que peut fournir le 12 V du bus (convertisseur 48 → 12 V du 001).
- Consommation réelle du PIC à 20 MHz.



pour la marche arrière faudrait gérer le bouton physique directement via un 4e relais.