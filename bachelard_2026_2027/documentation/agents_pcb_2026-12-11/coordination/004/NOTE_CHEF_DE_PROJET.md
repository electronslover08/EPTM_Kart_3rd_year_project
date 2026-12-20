# Note du chef de projet pour la carte 004 — 2026-12-17 12:50

**RÉPONSE DE NATHANAËL (17.12, 12:48) À LA QUESTION DU LOT L11 (libellés des borniers du driver CL86T) — prime sur l'hypothèse « anode commune » du plan** :
- « PUL et DIR, ce sont des sorties : on doit mettre 5 V dessus pour activer. »
- « ALM et PEND sont des interrupteurs normalement fermés : ce sont des contacts. »

À appliquer (agent de reprise / vérification du routage V2, par le MCP, face avant, texte ≥ 1,0 / 0,15, sans recouvrement) :
1. **Ne pas poser le lot L11 tel qu'il est écrit** (« +5V → PUL+ DIR+ », « GND → ALM− PEND− » : hypothèse non confirmée).
2. Lire le schéma (étage de sortie de PULSE− et DIRECTION : sortie directe du PIC, transistor qui tire au GND ou qui fournit le 5 V ; entrées ALARM+ et PEND+ : résistance de rappel au VDD ou au GND) et écrire des libellés **conformes au circuit réel ET à la réponse ci-dessus** :
   - J3 : chaque borne = une **sortie** de la carte, « 5 V = actif », avec la borne du CL86T à brancher en face si le schéma permet de la déduire sans ambiguïté ;
   - J4 : chaque borne = l'entrée d'un **contact normalement fermé** du CL86T (ALM, PEND), avec ce qu'il faut brancher de l'autre côté du contact (GND ou +5V de J2) d'après la résistance de rappel du schéma ;
   - J2 : rôle exact du +5V et du GND pour le driver (commun des entrées PUL/DIR, alimentation des contacts ALM/PEND), d'après le schéma.
3. Si les libellés actuels « PUL− », « DIR− », « ALM+ », « PEND+ » (ou les nets « PULSE − », « ALARM + ») contredisent le circuit ou la réponse de Nathanaël, **ne rien inventer** : garder un libellé neutre exact et l'ajouter aux questions du rapport avec la contradiction chiffrée (net, composant, niveau).
4. Question 2 du plan (terminaison R5 en bout de bus J9 → U2 → J11 → TP4 → R5) : **acceptée** par le chef de projet (terminaison en bout de ligne, sans dérivation, conforme à la pratique RS-485).
