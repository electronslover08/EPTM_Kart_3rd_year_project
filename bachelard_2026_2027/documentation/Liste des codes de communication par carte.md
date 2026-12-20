codes hexadécimaux 32bits

001 :
- 1000 0000             => vérifie la présence de tout le monde (doit recevoir les X800 0000 de chaque cartes. le nombre de carte qui doivent répondre sont dans le code de 001)
- 1001 0000             => défini le fonctionnement en mode manuel
- 1002 0000             => défini le fonctionnement en mode RC

- 1020 0000             => vérifie la présence de 002 (doit recevoir 2801 0000)
- 1021 0000 à 1021 FFFF => gère la vitesse du moteur de 002
- 1022 0000             => indique la marche avant du moteur de 002
- 1023 0000             => indique la marche arrière du moteur de 002
- 102F 0000 à 102F FFFF => codes erreur de 002 : à définir plus tard

- 1030 0000             => vérifie la présence de 003 (doit recevoir 3801 0000)
- 1031 0000             => éteins les phares
- 1032 0000             => allume les phares
- 1033 0000 à 1033 FFFF => gère la position de l'aileron
- 1034 0000             => enclanche l'arrêt d'urgence du moteur
- 103F 0000 à 103F FFFF => codes erreur de 003 : à définir plus tard

- 1040 0000             => vérifie la présence de 004 (doit recevoir 4801 0000)
- 1041 0000 à 1041 FFFF => contrôle le moteur de butée gauche à milieu
- 1042 0000 à 1042 FFFF => contrôle le moteur de milieu à butée droite
- 104F 0000 à 104F FFFF => codes erreur de 004 : à définir plus tard