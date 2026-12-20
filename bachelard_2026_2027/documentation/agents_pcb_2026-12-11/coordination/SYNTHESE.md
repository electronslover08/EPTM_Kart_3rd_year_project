# Synthèse — correction des PCB 001 à 004 — état final au 17.12.2026, 14:00

Ancienne synthèse (phase audit du 16.12) : `SYNTHESE_audit_2026-12-16.md`. Arrêt à 14:00 sur demande de Nathanaël (« à 14h tout doit être fini, erreurs ou pas ; s'il y en a, tu me dis et je corrige »). Les erreurs restantes sont listées dans `A_FAIRE_A_LA_MAIN.md` § « ERREURS RESTANTES AU 17.12 14:00 ».

## 1. Contrôles finaux (FAITS, 17.12 13:40, fichiers des projets, `COORD\NNN\final_2026-12-17\`)

| Carte | Pistes hors 45° | Coudes aigus | netcompare | DRC (zones re-remplies, parité) | ERC | Verdict |
|---|---|---|---|---|---|---|
| 004 Direction | 0 (avant : 23) | 0 | 0 différence | 0 erreur, 0 non connecté, 29 avertissements de sérigraphie | 0 erreur, 5 avert. | fabricable ; 3 points à reprendre (quartz OSC1, libellés CL86T, étiquette TP5) |
| 003 Phares/Aileron/Urgence | 0 (avant : 15) | 0 | 0 | 0 erreur, 0 non connecté, 12 avert. | 0 erreur, 11 avert. | fabricable ; note F1 et instances à reprendre à la main |
| 002 Moteur | 0 (avant : 39) | 0 | 0 | 0 erreur, 0 non connecté, 9 avert. (sérigraphie de bibliothèque) | 0 erreur, 7 avert. | fabricable ; vérification n° 2 non conforme sur des points de lisibilité (détails ci-dessous) |
| 001 PWM | 0 (avant : 187) | 0 | 0 | 0 erreur, 0 non connecté, 17 avert. | 0 erreur, 1 avert. | fabricable ; vérification n° 3 interrompue à 13:32 ; étiquette TP6 à vérifier |

DRC avec les minimums JLC (`audit_JLC.kicad_dru`) : 0 violation de cuivre ou de perçage sur les 4 cartes (dernières mesures des vérifications).

## 2. Ce qui a été fait (16 et 17.12)
- Règles unifiées JLC (`.kicad_dru` commun, trou–cuivre 0,35) et Board Setup (`.kicad_pro`) sur les 4 cartes ; classe Default 0,508 / 0,30, vias 0,7/0,3.
- Corrections des listes A (vias R06, largeurs, points de test, JP2 du 004, textes BACNAT/nom, valeurs du PIC, sérigraphie, easter eggs) : détail dans `COORD\NNN\correction.md`.
- Coins arrondis R 5 mm centrés sur les trous M3 (exacts en bas ; écart 1,0 mm en haut sur 001, 002, 003 où les trous sont à 6 mm du bord ; exacts aux 4 coins du 004).
- Routage V2 (exigences du 16.12 22:55) : 0 piste hors 45° et 0 coude aigu sur les 4 cartes ; borniers étiquetés (fonction + bornes) ; 003 renommé `003_Contrôleur_Phares_Aileron_Urgence`.
- Photos 3D et 2D dessus/dessous : `<carte>\Documents\Images\2026-12-16\` (anciennes archivées).
- Gerbers / implantation (non demandés à partir du 16.12 21:55) : à jour pour 004 et 003 ; ceux du 002 étaient périmés et sont archivés dans `CE\_archives\2026-12-16\002_fabrication_perimee_avant_routage_v2\` ; aucun pour le 001.

## 3. Non fait
- Nouveaux rapports PDF par carte (étape 7) : **non produits** (arrêt à 14:00) ; les rapports d'audit du 16.12 restent en place.
- Vérification n° 3 du 001 et reprise n° 3 du 002 : interrompues à 13:32 (aucune écriture en cours ; PCB du 002 = état de la reprise 2, SHA 9013B824…).

## 4. Fichiers
- État et reprise : `COORD\ETAT_REPRISE.md`, `COORD\PROMPT_REPRISE_SUITE.md`.
- À faire à la main : `COORD\A_FAIRE_A_LA_MAIN.md`.
- Par carte : `COORD\NNN\correction.md`, `verification_*.md`, `verification_routage_v2_*.md`, `routage_v2\`, `final_2026-12-17\`.
