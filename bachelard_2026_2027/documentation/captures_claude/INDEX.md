# Captures Claude — projet kart 3e année

Toutes les captures d'écran faites par Claude pendant ses recherches pour le projet kart sont rangées ici, classées par sujet.

## Règles de rangement

- **Nom de fichier** : `AAAA-MM-JJ_HHMM_<objet>_<source>.png`
  Exemple : `2026-12-02_1530_MAX485-brochage_datasheet-ADI.png`
- **Recapture d'une ancienne recherche** : ajouter `_recapture` à la fin du nom.
- **Un sous-dossier par sujet**, créé seulement quand la première capture y entre :

| Sous-dossier | Contenu |
|---|---|
| `01_direction` | moteur pas à pas, driver, réducteur, roues crantées, colonne |
| `02_accelerateur_BAC-0501` | contrôleur moteur Miromax, pédale, DAC MCP4921 |
| `03_recepteur_spektrum` | SR6100AT, DX Pro+, signaux PWM |
| `04_bus_RS485` | MAX485, RJ12, câblage du bus |
| `05_alimentation` | 48 V → 12 V, 12 V → 5 V (TRACO), fusibles |
| `06_freins` | freins et leur commande |
| `07_roues_pneus` | pneus, jantes, moyeux |
| `08_PIC18F45K22` | datasheet, brochage, ICD3 |
| `09_PCB_KiCad` | schémas, routage, règles Eurocircuits |
| `10_fournisseurs_devis` | pages produits, prix, conditions (Farnell, OMC, Transmotec…) |
| `99_divers` | tout ce qui ne rentre nulle part ailleurs |

Si aucun sous-dossier ne convient, Claude en crée un nouveau (numéro suivant) et l'ajoute à ce tableau.

## Journal des captures

| Date | Fichier | Sous-dossier | Source (URL / appli) | Ce que montre la capture |
|---|---|---|---|---|
| 2026-12-02 | 2026-12-02_1545_accelerateur_BAC-0501_miromax_recapture.png | 02_accelerateur_BAC-0501 | miromax.lt, fiche BAC-0501, onglet SPECIFIKACIJA (URL exacte non notée) · recapture du 02.12.2026 · conversation d'origine non identifiée | Tension 24 / 36 / 48 V, courant continu 50 A, courant crête 100 A, type BAC |
| 2026-12-02 | 2026-12-02_1546_moteur_QSH8618_farnell_recapture.png | 01_direction | https://ch.farnell.com/fr-CH/trinamic-analog-devices/qsh8618-96-55-700/moteur-pas-a-pas-3-ph-5-5a-7n/dp/2902337 · recapture du 02.12.2026 · conversation d'origine non identifiée | Moteur pas à pas QSH8618-96-55-700, affiché 86 mm, 1,8°, 7 Nm, 5,5 A ; délai fabricant 6 semaines, CHF 267,54 HT |
| 2026-12-02 | 2026-12-02_1547_accelerateur_BAC-0501_goldenmotor-titre_recapture.png | 02_accelerateur_BAC-0501 | https://goldenmotor.bike/products/48v-2000w-pc-programmable-bldc-motor-controller · recapture du 02.12.2026 · conversation d'origine non identifiée | Titre de la fiche : contrôleur BAC-0501 multi-tension 24–60 V, 100 A crête |
| 2026-12-02 | 2026-12-02_1548_accelerateur_BAC-0501_goldenmotor-specs_recapture.png | 02_accelerateur_BAC-0501 | https://goldenmotor.bike/products/48v-2000w-pc-programmable-bldc-motor-controller · recapture du 02.12.2026 · conversation d'origine non identifiée | Section Specifications : batterie 24 / 36 / 48 / 60 V (max), 50 A continu, 100 A crête, 2000 W |
| 2026-12-02 | 2026-12-02_1548_moteur_SM2862-5225_farnell_recapture.png | 01_direction | https://ch.farnell.com/fr-CH/sanyo-denki/sm2862-5225/moteur-pas-a-pas-2-ph-bipol-6a/dp/3515155 · recapture du 02.12.2026 · conversation d'origine non identifiée | Moteur pas à pas SM2862-5225, double arbre, 86 mm, 1,8°, 7 Nm, 6 A ; délai fabricant 42 semaines, CHF 455,59 HT |
| 2026-12-02 | 2026-12-02_1548_reducteur_EG34-G5_omc_recapture.png | 01_direction | https://www.omc-stepperonline.com/eg-series-planetary-gearbox-gear-ratio-5-1-backlash-15-arc-min-for-nema-34-stepper-motor-eg34-g5 · recapture du 02.12.2026 · conversation liée : « Commande OMC EG34-G5 et 34E1K-85 » (date de consultation non retrouvée) | Réducteur planétaire EG34-G5 : rapport 5:1, jeu ≤ 10 arcmin, pour moteur NEMA 34, à partir de 54,28 € |
| 2026-12-02 | 2026-12-02_1549_accelerateur_MCP4921_farnell_recapture.png | 02_accelerateur_BAC-0501 | https://ch.farnell.com/microchip/mcp4921-e-sn/12bit-dac-singl-spi-i-f-soic8/dp/1332113 (recherche st=1332113 redirigée) · recapture du 02.12.2026 · conversation d'origine non identifiée | DAC MCP4921-E/SN, 12 bits, SPI, 2,7–5,5 V, 1 canal ; 940 en stock, CHF 2,14 HT (1+) |
| 2026-12-02 | 2026-12-02_1549_fournisseur_ECOPARTS_accueil_recapture.png | 10_fournisseurs_devis | https://ecoparts.ch/ (saisie http://www.ecoparts.ch/) · recapture du 02.12.2026 · conversation d'origine non identifiée | Accueil ECOPARTS : impression 3D métal, pièces jusqu'à 450 × 300 × 400 mm |
| 2026-12-02 | 2026-12-02_1550_fournisseur_PROTOLABS_metal-3d_recapture.png | 10_fournisseurs_devis | https://www.protolabs.com/parts/metal-3d-printing-sem/ · recapture du 02.12.2026 · conversation d'origine non identifiée ; cookies non essentiels refusés | Service impression 3D métal (DMLS) : pièces en 7 jours ou moins ; certifications ISO 9001:2015, AS9100D, ITAR |
| 2026-12-03 | 2026-12-03_1406_003-schema-feuille1_rendu-kicad.png | 09_PCB_KiCad | Rendu par script (sch2svg.py) de 003_Contrôleur_Phares_Aileron.kicad_sch (fichier du PC de 13:54) | Feuille 1/2 du schéma du module 003 (alimentation, PIC, RS-485), après correction de la masse J2/J3 |
| 2026-12-03 | 2026-12-03_1406_003-schema-feuille2-relais_rendu-kicad.png | 09_PCB_KiCad | Rendu par script (sch2svg.py) de Relais.kicad_sch (fichier du PC de 13:54) | Feuille 2/2 « Relais » du module 003 : J2/J3 (GND broche 1), K2, DAC MCP4921, K4, K5 |
| 2026-12-03 | 2026-12-03_1406_003-PCB-vue-dessus_rendu-kicad.png | 09_PCB_KiCad | Rendu par script (pcb2svg.py) de 003_Contrôleur_Phares_Aileron.kicad_pcb (13:59) | PCB 003 vue de dessus : 50 empreintes posées, chevelu, 0 piste, pas de contour |
| 2026-12-03 | 2026-12-03_1406_003-PCB-vue-dessous_rendu-kicad.png | 09_PCB_KiCad | Rendu par script (pcb2svg.py) de 003_Contrôleur_Phares_Aileron.kicad_pcb (13:59) | PCB 003 vue de dessous (miroir) : pastilles traversantes seulement |
