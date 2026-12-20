/*
 * BancTestRS485.ino  -  v1.10 (18.12.2026)
 * Banc de test RS-485 pour les modules du kart (projet de 3e annee, EPTM)
 *
 * Materiel : Arduino MEGA 2560 uniquement (16 MHz)
 *            + ecran Grove 16x2 LCD (I2C natif, adresse 0x3E, ex. "White on Blue")
 *            + Grove Base Shield (interrupteur VCC sur 5 V)
 *            + module MAX485 dont DE et /RE sont relies (net DIR)
 *            + 4 modules Grove Button (niveau haut = appuye)
 *
 * Bibliotheque a installer (Croquis > Inclure une bibliotheque > Gerer) :
 *   - "hd44780" de Bill Perry (chercher "Extensible hd44780"), classe hd44780_I2Clcd.
 *
 * Cablage : bus sur Serial2, console USB sur Serial
 *   D17 (RX2) <- RO    D16 (TX2) -> DI    A10 -> DIR (DE + /RE du MAX485 relies)
 *   GND commun avec le module. LCD Grove sur un port I2C du Base Shield. LED : D13.
 *   Boutons Grove : ports D4 (CHIFFRE), D5 (HAUT), D6 (BAS), D7 (ENVOI) du Base Shield
 *   (signal sur la 1re broche du port).
 *   Sortie vers la carte testee : A, B et GND (RJ12 broches 3, 4 et 2/5), JAMAIS 1 et 6 (12 V).
 *   Polarisation du bus : 390 ohms de A vers 5 V et 390 ohms de B vers GND sur le banc
 *   (le banc remplace le 001, qui porte cette polarisation sur le kart).
 *
 * Trame vers les modules : mot de 16 bits envoye octet de poids fort en premier (ORDRE MSB).
 *   bits 15..12 = adresse du module (ex. F), bits 11..0 = donnees. Ex. F7FF = module F, 0x7FF.
 *   Accuse de reception du module : meme adresse + bit 11 a 1, donnees nulles (F800 pour le
 *   module F). ACK AUTO (defaut) : le banc verifie que la reponse est exactement cet accuse.
 *   Avant chaque trame le banc laisse le bus au repos au moins 3,5 caracteres : c'est ce
 *   silence qui permet au recepteur de retrouver le debut de la trame suivante.
 *   Octets recus alors que le banc n'a rien demande (banc a l'arret) : ligne "RX hors echange"
 *   dans le journal et "HT:..." sur la 2e ligne de l'LCD pendant 5 s.
 *   v1.7 : un flot continu (module qui emet sans aucune pause) est signale toutes les 250 ms ;
 *   en v1.6 il n'etait affiche qu'a la fin du flot (seul le compteur de STAT montait).
 *   v1.8 : vitesse maximale du banc. Debits jusqu'a 2 000 000 bauds (1 octet = 5 us, trame de 2 octets
 *   = 10 us). Periodes en microsecondes : R F7FF 250U (250 us), R F7FF 0 ou MAX F7FF (au plus vite),
 *   SWEEP 0000 FFFF 1 0. Sous 10 ms de periode (mode rapide) : journal des echanges coupe, LCD rafraichi
 *   toutes les 500 ms, ligne "Vitesse :" chaque seconde et bilan a l'arret (periode reelle, echanges/s).
 *   Limites physiques : UART de l'ATmega2560 <= 2 Mbit/s (16 MHz / 8), MAX485 <= 2,5 Mbit/s, micros() = 4 us.
 *   Le recepteur doit suivre le meme debit (le PIC V3.6 est cale sur 115200 bauds).
 *   v1.9 : debit par defaut 115200 bauds. INFO donne le debit reel de l'UART de la MEGA et son ecart
 *        (115200 -> 117647 bauds, +2,12 %).
 *   v1.10 : TEMPS DE REPONSE MINIMAL FIXE : un module ne doit pas repondre en moins de 5 ms (REPONSE_MIN_US = 5000 us,
 *        mesure de la fin de la trame du banc au debut de l'accuse ; le recepteur V3.6 attend 5,05 ms). Il peut etre
 *        plus lent. Une reponse plus rapide est signalee "TROP RAPIDE" (journal, STAT). L'attente de reponse du banc
 *        doit donc depasser 5 ms : minimum 10 ms, defaut 20 ms (0 = ne pas attendre).
 *
 * Console USB (115200 bauds, fin de ligne "NL" ou "NL & CR") : taper AIDE.
 *
 * Licence : MIT (code du depot EPTM_Kart_3rd_year_project).
 */

#include <Arduino.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <Wire.h>
#include <EEPROM.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Clcd.h>

// =====================================================================
//  BROCHES ET BUS
// =====================================================================
#define BUS Serial2                          // D17 = RX2 <- RO, D16 = TX2 -> DI
#define TEXTE_BUS "Serial2 (D17 RX2 <- RO, D16 TX2 -> DI)"
#define TEXTE_DIR "DIR A10 (DE + /RE)"

static const uint8_t LCD_COLONNES = 16;
static const uint8_t LCD_LIGNES   = 2;

static const uint8_t PIN_DE          = A10; // DIR du MAX485 (1 = emission, 0 = reception)
static const uint8_t PIN_BTN_CHIFFRE = 4;
static const uint8_t PIN_BTN_HAUT    = 5;
static const uint8_t PIN_BTN_BAS     = 6;
static const uint8_t PIN_BTN_ENVOI   = 7;
static const uint8_t PIN_LED         = 13;  // LED de la carte : allumee pendant l'emission

static const uint32_t CONSOLE_BAUDS  = 115200;
static const uint32_t LISTE_BAUDS[]  = {9600, 19200, 38400, 115200, 250000, 500000, 1000000, 2000000};
static const uint8_t  IDX_BAUD_DEFAUT = 3;   // v1.9 : 115200 bauds
static const uint8_t  NB_BAUDS = sizeof(LISTE_BAUDS) / sizeof(LISTE_BAUDS[0]);

// =====================================================================
//  CONSTANTES
// =====================================================================
static const uint16_t ATTENTE_MAX_MS  = 2000;
static const uint16_t ATTENTE_MIN_MS  = 10;     // v1.10 : 5 ms de reponse minimale + 1,3 ms de gigue du module + marge (0 = ne pas attendre)
static const uint16_t ATTENTE_DEFAUT_MS = 20;
static const uint32_t REPONSE_MIN_US  = 5000UL; // v1.10 : temps de reponse minimal d'un module (fin de trame du banc -> debut de l'accuse)
static const uint16_t PERIODE_MIN_MS  = 1;
static const uint16_t PERIODE_MAX_MS  = 60000;
static const uint8_t  TAILLE_TRAME    = 32;     // octets max envoyes ou recus par echange
static const uint16_t LCD_PERIODE_MS  = 150;    // rafraichissement complet au plus toutes les 150 ms
static const uint32_t HT_LCD_MS       = 5000;   // les octets recus au repos restent 5 s sur la 2e ligne de l'LCD
static const uint16_t HT_FLOT_MS      = 250;    // v1.7 : flot continu recu au repos, signale toutes les 250 ms
static const uint32_t PERIODE_US_MAX    = 60000000UL;  // v1.8 : periode maximale en microsecondes (= 60000 ms)
static const uint32_t PERIODE_RAPIDE_US = 10000UL;     // v1.8 : sous 10 ms : mode rapide (une ligne de journal de ~80 car. dure 7 ms a 115200)
static const uint32_t PERIODE_RAFALE_US = 1000UL;      // v1.8 : sous 1 ms : envois enchaines sans repasser par loop()
static const uint32_t RAFALE_US         = 2000UL;      // v1.8 : duree maximale d'une rafale avant de rendre la main a loop()
static const uint16_t LCD_PERIODE_RAPIDE_MS = 500;     // v1.8 : rafraichissement LCD en mode rapide (une ecriture de ligne ~ 6 ms)
static const uint16_t VITESSE_PERIODE_MS    = 1000;    // v1.8 : ligne "Vitesse :" en mode rapide
static const uint8_t  MARGE_MICROS_US   = 4;           // micros() a une resolution de 4 us a 16 MHz
static const uint8_t  PRECISION_MIN_US  = 8;           // 2 horodatages de 4 us + boucle d'interrogation (~3 us)
static const uint16_t ANTIREBOND_MS   = 25;
static const uint16_t APPUI_LONG_MS   = 600;
static const uint16_t DELAI_REPET_MS  = 400;
static const uint16_t PAS_REPET_MS    = 120;
static const uint8_t  REG_MAGIQUE     = 0xB7;
static const uint8_t  REG_VERSION     = 5;      // v1.10 : defauts 115200 bauds, attente 20 ms, minimum 10 ms
static const int      ADRESSE_EEPROM  = 0;

static const uint16_t LISTE_ATTENTE[] = {0, 10, 20, 50, 100, 200, 500, 1000, 2000};
static const uint16_t LISTE_PERIODE[] = {10, 20, 50, 100, 200, 500, 1000, 2000, 5000};
static const uint8_t  NB_ATTENTE = sizeof(LISTE_ATTENTE) / sizeof(LISTE_ATTENTE[0]);
static const uint8_t  NB_PERIODE = sizeof(LISTE_PERIODE) / sizeof(LISTE_PERIODE[0]);

// =====================================================================
//  TYPES (tous avant la premiere fonction : l'IDE Arduino insere ses
//  prototypes automatiques juste avant la premiere definition de fonction)
// =====================================================================
struct Reglages {
  uint8_t  magique;
  uint8_t  version;
  uint8_t  idxBaud;
  uint8_t  msbDabord;   // 1 : octet de poids fort envoye en premier
  uint8_t  journal;     // 0 = rien, 1 = erreurs seulement, 2 = tout
  uint8_t  ackAuto;     // 1 : la reponse a un mot doit etre l'accuse (adresse << 12) | 0x800
  uint16_t attenteMs;   // attente d'une reponse apres l'emission (0 = pas d'attente)
  uint16_t periodeMs;   // periode de repetition
  uint8_t  crc;
};

enum Resultat : uint8_t {
  RES_AUCUN,
  RES_OK,             // reponse recue
  RES_SANS_REPONSE,   // rien recu dans le delai
  RES_SANS_ATTENTE,   // emis, attente = 0
  RES_ACK_OK,         // reponse = accuse attendu
  RES_REPONSE_INATTENDUE // reponse recue, mais ce n'est pas l'accuse attendu
};

enum Mode : uint8_t { MODE_ARRET, MODE_REPETITION, MODE_BALAYAGE };
enum Page : uint8_t { PAGE_EDITION, PAGE_STATS, PAGE_CONFIG, NB_PAGES };
enum ChampCfg : uint8_t { CHAMP_BAUD, CHAMP_ORDRE, CHAMP_ATTENTE, CHAMP_PERIODE, NB_CHAMPS };
enum EvBouton : uint8_t { EV_AUCUN, EV_COURT, EV_LONG, EV_REPET };

struct Stats {
  uint32_t emissions;
  uint32_t reponses;
  uint32_t sansReponse;
  uint32_t acquittements;       // reponses egales a l'accuse attendu (ACK AUTO)
  uint32_t reponsesInattendues; // reponses differentes de l'accuse attendu (ACK AUTO)
  uint32_t reponsesTropRapides; // v1.10 : reponses arrivees moins de REPONSE_MIN_US apres la trame
  uint32_t horsTrame;     // octets recus en dehors d'un echange (bruit, polarisation ?)
  uint32_t latMinUs;
  uint32_t latMaxUs;
  uint64_t latSommeUs;
};

struct Bouton {
  uint8_t  pin;
  uint8_t  repetitif;   // 1 : evenement a l'appui puis repetition automatique
  uint8_t  brut;
  uint8_t  stable;      // 1 = appuye
  uint8_t  longFait;
  uint32_t tBrut;
  uint32_t tAppui;
  uint32_t tRepet;
};

// =====================================================================
//  VARIABLES
// =====================================================================
Reglages cfg;
Stats    stats;
uint32_t bitUs = 105;           // duree d'un bit, arrondie a la microseconde superieure (attentes)
uint32_t octetUsArr = 1042;     // duree d'un octet 8N1 (10 bits), arrondie au plus pres
uint32_t silenceCarUs = 3650;   // 3,5 caracteres (35 bits) arrondis au-dessus + marge micros()
uint32_t tDerniereActiviteUs = 0; // fin de la derniere trame emise ou recue sur le bus

uint16_t valeurTx    = 0x0000;  // mot de 16 bits courant
uint8_t  chiffreSel  = 0;       // 0 = chiffre de poids fort
Mode     mode        = MODE_ARRET;
uint32_t prochainUs  = 0;
uint32_t periodeActiveUs = 100000UL;   // v1.8 : periode en microsecondes (0 = au plus vite)
bool     rapideBilan = false;          // v1.8 : mode rapide actif depuis le dernier demarrage
Stats    statsRapide;                  // instantane au demarrage du mode rapide (bilan final)
uint32_t rapideMs0 = 0, rapideUs0 = 0;
Stats    statsSeconde;                 // instantane pour la ligne "Vitesse :" de chaque seconde
uint32_t secondeMs0 = 0, secondeUs0 = 0;
volatile uint8_t* regDir = 0;          // v1.8 : DIR et LED en acces direct au port (digitalWrite ~ 4 us)
uint8_t  masqueDir = 0;
volatile uint8_t* regLed = 0;
uint8_t  masqueLed = 0;
uint32_t balCourant = 0, balFin = 0, balNbFaits = 0, balNbTotal = 0;
uint16_t balPas = 1;
Stats    statsDebutBalayage;

uint8_t  repOctets[TAILLE_TRAME];
uint8_t  repNb       = 0;
bool     repTronquee = false;
uint32_t repLatUs    = 0;
Resultat dernierResultat = RES_AUCUN;
uint16_t ackAttendu = 0;        // accuse attendu pour le dernier mot envoye
bool     repTropRapide = false; // v1.10 : la derniere reponse est arrivee avant REPONSE_MIN_US

hd44780_I2Clcd lcd(0x3E);       // adresse fixe de l'ecran Grove 16x2 (fiche Seeed)
bool     lcdOk = false;
int      lcdCodeErreur = 0;
char     lcdVoulu[LCD_LIGNES][LCD_COLONNES + 1];
char     lcdAffiche[LCD_LIGNES][LCD_COLONNES + 1];
bool     lcdCurseurVoulu = false;
uint8_t  lcdCurseurCol = 0, lcdCurseurLig = 0;
bool     lcdCurseurAffiche = false;
bool     lcdCurseurPosValide = false;
uint32_t lcdProchainMs = 0;     // prochain rafraichissement complet autorise
uint32_t lcdDureeMaxUs = 0;     // temps maximal mesure pour ecrire une ligne

// Octets recus au repos (le bus n'a rien demande) : regroupes tant que le silence reste < 3,5 caracteres,
// puis une ligne de journal et l'affichage sur l'LCD.
uint8_t  htBuf[8];              // premiers octets du groupe en cours
uint16_t htNb = 0;              // nombre d'octets du groupe en cours
uint32_t htDernierUs = 0;       // instant du dernier octet recu
uint32_t htDebutMs = 0;         // v1.7 : instant du 1er octet du groupe en cours
uint8_t  htLcd[4];              // derniers octets montres sur l'LCD
uint8_t  htLcdNb = 0;
uint32_t htLcdMs = 0;
bool     htLcdActif = false;

uint8_t  page = PAGE_EDITION;
uint8_t  champCfg = CHAMP_BAUD;
bool     cfgModifiee = false;

Bouton boutons[4] = {
  {PIN_BTN_CHIFFRE, 0, 0, 0, 0, 0, 0, 0},
  {PIN_BTN_HAUT,    1, 0, 0, 0, 0, 0, 0},
  {PIN_BTN_BAS,     1, 0, 0, 0, 0, 0, 0},
  {PIN_BTN_ENVOI,   0, 0, 0, 0, 0, 0, 0},
};

static const uint8_t TAILLE_LIGNE = 80;
char    ligne[TAILLE_LIGNE];
uint8_t ligneNb = 0;
bool    ligneTrop = false;

// =====================================================================
//  UTILITAIRES
// =====================================================================
uint8_t crc8(const uint8_t* d, uint8_t n) {           // CRC-8 Dallas/Maxim (0x31 reflechi)
  uint8_t c = 0;
  while (n--) {
    uint8_t b = *d++;
    for (uint8_t i = 0; i < 8; i++) {
      const uint8_t m = (c ^ b) & 0x01;
      c >>= 1;
      if (m) c ^= 0x8C;
      b >>= 1;
    }
  }
  return c;
}

int8_t valeurHex(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  return -1;
}

// Lit 1 a maxChiffres chiffres hexadecimaux, prefixe "0x" ou "$" accepte.
bool lireHex(const char* s, uint8_t maxChiffres, uint16_t* sortie) {
  if (s[0] == '0' && (s[1] == 'X' || s[1] == 'x')) s += 2;
  else if (s[0] == '$') s += 1;
  uint8_t n = 0;
  uint16_t v = 0;
  while (*s) {
    const int8_t h = valeurHex(*s++);
    if (h < 0) return false;
    if (++n > maxChiffres) return false;
    v = (uint16_t)((v << 4) | (uint8_t)h);
  }
  if (n == 0) return false;
  *sortie = v;
  return true;
}

bool lireDecimal(const char* s, uint32_t maxi, uint32_t* sortie) {
  if (*s == 0) return false;
  uint32_t v = 0;
  while (*s) {
    if (*s < '0' || *s > '9') return false;
    v = v * 10 + (uint32_t)(*s++ - '0');
    if (v > maxi) return false;
  }
  *sortie = v;
  return true;
}

uint16_t pasListe(uint16_t v, const uint16_t* liste, uint8_t n, int8_t sens) {
  if (sens > 0) {
    for (uint8_t i = 0; i < n; i++) if (liste[i] > v) return liste[i];
    return liste[n - 1];
  }
  for (uint8_t i = n; i > 0; i--) if (liste[i - 1] < v) return liste[i - 1];
  return liste[0];
}

uint32_t baudActuel() { return LISTE_BAUDS[cfg.idxBaud]; }

// Debit reel de l'UART de la MEGA (coeur Arduino AVR, mode U2X) : UBRR = (F_CPU / 4 / debit - 1) / 2,
// debit reel = F_CPU / (8 x (UBRR + 1)). Exact a 250000, 500000, 1000000 et 2000000 ; 115200 -> 117647 (+2,12 %).
uint32_t diviseurMega() { return 8UL * (((F_CPU / 4UL / baudActuel() - 1UL) / 2UL) + 1UL); }
uint32_t debitReelMega() { return F_CPU / diviseurMega(); }
// Ecart du debit reel en centiemes de pour cent (calcule sans l'arrondi du debit reel entier).
int32_t ecartMegaCentiemes() {
  const int64_t b = (int64_t)baudActuel();
  return (int32_t)(((int64_t)F_CPU * 10000LL / (int64_t)diviseurMega() - b * 10000LL) / b);
}

// Duree minimale d'un cycle d'envoi d'un mot, en us :
// 35 bits de silence + 1 bit de garde + 2 octets de 10 bits + attente.
uint32_t dureeCycleMinUs() {
  const uint32_t b = baudActuel();
  return (56000000UL + b - 1) / b + (uint32_t)cfg.attenteMs * 1000UL;
}

// Mode rapide : periode < 10 ms. Journal des echanges coupe, LCD ralenti.
bool enModeRapide() { return mode != MODE_ARRET && rapideBilan; }

// Incertitude d'une latence : au moins 1 bit, jamais moins que la resolution de micros().
uint32_t precisionUs() { return bitUs > PRECISION_MIN_US ? bitUs : PRECISION_MIN_US; }

// Periode : "N" = N millisecondes (0 a 60000), "NU" = N microsecondes (0 a 60000000). 0 = au plus vite.
bool lirePeriodeUs(const char* s, uint32_t* us) {
  char nombre[10];
  uint8_t n = (uint8_t)strlen(s);
  bool micro = false;
  if (n > 0 && s[n - 1] == 'U') { micro = true; n--; }
  if (n == 0 || n >= sizeof(nombre)) return false;
  memcpy(nombre, s, n);
  nombre[n] = 0;
  uint32_t v;
  if (!lireDecimal(nombre, micro ? PERIODE_US_MAX : (uint32_t)PERIODE_MAX_MS, &v)) return false;
  *us = micro ? v : v * 1000UL;
  return true;
}

// Debit pour l'LCD (6 caracteres max) : "  9600", "500000", "    1M", "    2M".
void formaterBaud(char* sortie, uint32_t b) {
  if (b >= 1000000UL && (b % 1000000UL) == 0) snprintf_P(sortie, 12, PSTR("%luM"), (unsigned long)(b / 1000000UL));
  else snprintf_P(sortie, 12, PSTR("%lu"), (unsigned long)b);
}

void razStats() {
  memset(&stats, 0, sizeof(stats));
  htLcdActif = false;
  stats.latMinUs = 0xFFFFFFFFUL;
}

// =====================================================================
//  REGLAGES EN EEPROM (EEPROM.put n'ecrit que les octets modifies)
// =====================================================================
void reglagesParDefaut() {
  cfg.magique   = REG_MAGIQUE;
  cfg.version   = REG_VERSION;
  cfg.idxBaud   = IDX_BAUD_DEFAUT;
  cfg.msbDabord = 1;
  cfg.journal   = 2;
  cfg.ackAuto   = 1;
  cfg.attenteMs = ATTENTE_DEFAUT_MS;
  cfg.periodeMs = 100;
}

bool chargerReglages() {
  EEPROM.get(ADRESSE_EEPROM, cfg);
  const bool valide =
      cfg.magique == REG_MAGIQUE && cfg.version == REG_VERSION &&
      cfg.crc == crc8((const uint8_t*)&cfg, offsetof(Reglages, crc)) &&
      cfg.idxBaud < NB_BAUDS && cfg.msbDabord <= 1 && cfg.journal <= 2 && cfg.ackAuto <= 1 &&
      cfg.attenteMs <= ATTENTE_MAX_MS && (cfg.attenteMs == 0 || cfg.attenteMs >= ATTENTE_MIN_MS) &&
      cfg.periodeMs >= PERIODE_MIN_MS && cfg.periodeMs <= PERIODE_MAX_MS;
  if (!valide) reglagesParDefaut();
  return valide;
}

void sauverReglages() {
  cfg.crc = crc8((const uint8_t*)&cfg, offsetof(Reglages, crc));
  EEPROM.put(ADRESSE_EEPROM, cfg);
}

// =====================================================================
//  BUS RS-485
// =====================================================================
void demarrerBus() {
  const uint32_t b = baudActuel();
  bitUs = (1000000UL + b - 1) / b;
  octetUsArr = (10000000UL + b / 2) / b;
  silenceCarUs = (35000000UL + b - 1) / b + MARGE_MICROS_US;
  BUS.begin(b);
}

void changerBaud(uint8_t idx) {
  BUS.end();
  cfg.idxBaud = idx;
  demarrerBus();
}

void impHex2(uint8_t v) {
  if (v < 0x10) Serial.print('0');
  Serial.print(v, HEX);
}
void impHex4(uint16_t v) {
  impHex2((uint8_t)(v >> 8));
  impHex2((uint8_t)(v & 0xFF));
}
void impHorodatage() {
  Serial.print('[');
  Serial.print(millis());
  Serial.print(F(" ms] "));
}
void impOctets(const uint8_t* d, uint8_t n) {
  for (uint8_t i = 0; i < n; i++) {
    if (i) Serial.print(' ');
    impHex2(d[i]);
  }
}
void impLatence(uint32_t us) {
  Serial.print(us);
  Serial.print(F(" us"));
}
// Duree : "20 ms" si c'est un nombre entier de ms (ou >= 10 ms), sinon "850 us".
void impDuree(uint32_t us) {
  if (us >= 1000UL && (us % 1000UL) == 0) { Serial.print(us / 1000UL); Serial.print(F(" ms")); }
  else if (us >= 10000UL) { Serial.print((us + 500UL) / 1000UL); Serial.print(F(" ms")); }
  else { Serial.print(us); Serial.print(F(" us")); }
}
// Duree en dixiemes de us : "56.3 us", ou "21 ms" au-dela de 10 ms.
void impDixiemesUs(uint32_t d) {
  if (d < 100000UL) {
    Serial.print(d / 10UL); Serial.print('.'); Serial.print(d % 10UL); Serial.print(F(" us"));
  } else {
    Serial.print((d + 5000UL) / 10000UL); Serial.print(F(" ms"));
  }
}
// Duree d'un bit : "104 us" jusqu'a 500000 bauds, "1000 ns" / "500 ns" au-dela.
void impBit() {
  if (bitUs >= 2) { Serial.print(bitUs); Serial.print(F(" us")); }
  else { Serial.print((1000000000UL + baudActuel() / 2) / baudActuel()); Serial.print(F(" ns")); }
}

// Lit et compte les octets arrives hors echange (le bus n'a rien demande). Les octets d'un meme groupe
// (silence < 3,5 caracteres) donnent une seule ligne de journal et un seul affichage LCD ;
// forcer = true : on termine le groupe tout de suite (avant d'emettre).
void viderOctetsHorsTrame(bool forcer) {
  while (BUS.available()) {
    const int b = BUS.read();
    if (b < 0) break;
    if (htNb == 0) htDebutMs = millis();
    if (htNb < sizeof(htBuf)) htBuf[htNb] = (uint8_t)b;
    if (htNb < 65535) htNb++;
    stats.horsTrame++;
    htDernierUs = micros();
  }
  if (htNb == 0) return;
  // v1.7 : sans silence de 3,5 caracteres (flot continu), le groupe est quand meme affiche toutes les HT_FLOT_MS.
  const bool flotContinu = (uint32_t)(millis() - htDebutMs) >= HT_FLOT_MS;
  if (!forcer && !flotContinu && (uint32_t)(micros() - htDernierUs) < silenceCarUs) return;   // le groupe n'est pas fini

  const uint16_t n = htNb;
  const uint8_t  nVus = n < sizeof(htBuf) ? (uint8_t)n : (uint8_t)sizeof(htBuf);
  htNb = 0;
  htLcdNb = nVus < sizeof(htLcd) ? nVus : (uint8_t)sizeof(htLcd);
  memcpy(htLcd, htBuf, htLcdNb);
  htLcdMs = millis();
  htLcdActif = true;
  if (cfg.journal >= 1 && !enModeRapide()) {   // v1.8 : coupe en mode rapide (le compteur et l'LCD restent)
    impHorodatage();
    Serial.print(F("RX hors echange : "));
    Serial.print(n);
    Serial.print(F(" octet(s) : "));
    impOctets(htBuf, nVus);
    if (n > nVus) Serial.print(F(" ..."));
    if (flotContinu) Serial.println(F("  (flot continu : un module emet sans pause)"));
    else Serial.println(F("  (bruit, polarisation absente ou module qui parle seul ?)"));
  }
}

// Emission d'une trame puis attente eventuelle de la reponse.
// Bloquant au plus : trame + attenteMs + 32 octets de reponse + 3,5 caracteres.
Resultat echanger(const uint8_t* tx, uint8_t n) {
  // Silence d'au moins 3,5 caracteres depuis la derniere activite du bus :
  // le recepteur se resynchronise sur ce silence (debut de trame).
  // Si un module parle pendant ce temps, on compte ses octets et on recommence a attendre
  // (ecoute avant d'emettre), au plus 50 ms pour ne pas bloquer sur un bus bruite.
  const uint32_t silenceTrameUs = silenceCarUs;
  const uint32_t tDebutAttente = micros();
  while ((micros() - tDerniereActiviteUs) < silenceTrameUs && (micros() - tDebutAttente) < 50000UL) {
    if (BUS.available()) {
      viderOctetsHorsTrame(false);
      tDerniereActiviteUs = micros();
    }
  }
  viderOctetsHorsTrame(true);

  // DE et /RE sont relies : DIR = 1 coupe le recepteur du banc pendant l'emission.
  // v1.8 : acces direct aux ports (digitalWrite ~ 4 us, soit 8 us d'ecart sur un cycle de 28 us a 2 Mbauds).
  // Aucune interruption ne touche ces ports : la lecture-modification-ecriture est sans risque.
  *regLed |= masqueLed;
  *regDir |= masqueDir;
  delayMicroseconds((unsigned int)bitUs);  // 1 bit de repos pilote avant le 1er bit de start
  for (uint8_t i = 0; i < n; i++) BUS.write(tx[i]);
  BUS.flush();                             // rend la main quand le bit de stop est sorti
  const uint32_t tFinTx = micros();
  *regDir &= (uint8_t)~masqueDir;          // retour en reception
  *regLed &= (uint8_t)~masqueLed;
  tDerniereActiviteUs = tFinTx;
  stats.emissions++;

  repNb = 0;
  repTronquee = false;
  repTropRapide = false;

  if (cfg.attenteMs == 0) return RES_SANS_ATTENTE;

  const uint32_t limiteUs   = (uint32_t)cfg.attenteMs * 1000UL;
  const uint32_t silenceUs  = silenceCarUs;          // 3,5 caracteres de 10 bits = fin de trame
  const uint32_t plafondUs  = limiteUs + (uint32_t)TAILLE_TRAME * octetUsArr + silenceUs;
  uint32_t tPremier = 0, tDernier = 0;
  bool premier = false;
  while (true) {
    const int b = BUS.read();
    const uint32_t t = micros();
    if (b >= 0) {
      if (!premier) { premier = true; tPremier = t; }
      tDernier = t;
      if (repNb < TAILLE_TRAME) repOctets[repNb++] = (uint8_t)b;
      else repTronquee = true;
      continue;
    }
    if (premier) {
      if ((t - tDernier) > silenceUs) break;
    } else if ((t - tFinTx) > limiteUs) {
      break;
    }
    if ((t - tFinTx) > plafondUs) break;   // flot continu : on coupe
  }
  if (!premier) {
    stats.sansReponse++;
    return RES_SANS_REPONSE;
  }
  tDerniereActiviteUs = tDernier;
  // Un octet n'est disponible qu'apres son bit de stop : on retire 10 bits.
  const int32_t lat = (int32_t)(tPremier - tFinTx) - (int32_t)octetUsArr;
  repLatUs = lat > 0 ? (uint32_t)lat : 0;
  stats.reponses++;
  if (repLatUs < stats.latMinUs) stats.latMinUs = repLatUs;
  if (repLatUs > stats.latMaxUs) stats.latMaxUs = repLatUs;
  stats.latSommeUs += repLatUs;
  repTropRapide = (repLatUs + precisionUs()) < REPONSE_MIN_US;   // l'incertitude de mesure ne declenche pas de fausse alerte
  if (repTropRapide) stats.reponsesTropRapides++;
  return RES_OK;
}

// v1.10 : reponse plus rapide que le minimum fixe (5 ms) : le module ne respecte pas le delai.
void impTropRapide() {
  if (!repTropRapide) return;
  Serial.print(F("  TROP RAPIDE (minimum "));
  Serial.print(REPONSE_MIN_US);
  Serial.print(F(" us)"));
}

void journaliser(const uint8_t* tx, uint8_t n, Resultat r) {
  if (cfg.journal == 0) return;
  if (enModeRapide()) return;   // v1.8 : une ligne dure ~ 7 ms a 115200 bauds, plus qu'une periode rapide
  if (cfg.journal == 1 && (r == RES_OK || r == RES_SANS_ATTENTE || r == RES_ACK_OK) && !repTropRapide) return;
  impHorodatage();
  Serial.print(F("TX "));
  impOctets(tx, n);
  Serial.print(F(" -> "));
  switch (r) {
    case RES_OK:
      Serial.print(F("RX "));
      impOctets(repOctets, repNb);
      if (repTronquee) Serial.print(F(" ...(tronque)"));
      Serial.print(F("  ("));
      Serial.print(repNb);
      Serial.print(F(" o, latence "));
      impLatence(repLatUs);
      Serial.print(F(" +/- "));
      Serial.print(precisionUs());
      Serial.print(F(" us)"));
      impTropRapide();
      Serial.println();
      break;
    case RES_SANS_REPONSE:
      Serial.print(F("pas de reponse en "));
      Serial.print(cfg.attenteMs);
      Serial.println(F(" ms"));
      break;
    case RES_SANS_ATTENTE:
      Serial.println(F("emis (attente = 0)"));
      break;
    case RES_ACK_OK:
      Serial.print(F("ACK "));
      impOctets(repOctets, repNb);
      Serial.print(F("  (reception prouvee, latence "));
      impLatence(repLatUs);
      Serial.print(F(" +/- "));
      Serial.print(precisionUs());
      Serial.print(F(" us)"));
      impTropRapide();
      Serial.println();
      break;
    case RES_REPONSE_INATTENDUE:
      Serial.print(F("REPONSE INATTENDUE : RX "));
      impOctets(repOctets, repNb);
      if (repTronquee) Serial.print(F(" ...(tronque)"));
      Serial.print(F(" au lieu de l'accuse "));
      impHex2((uint8_t)(ackAttendu >> 8));
      Serial.print(' ');
      impHex2((uint8_t)(ackAttendu & 0xFF));
      Serial.println();
      break;
    default:
      Serial.println();
      break;
  }
}

void envoyerMot(uint16_t v) {
  uint8_t t[2];
  if (cfg.msbDabord) { t[0] = (uint8_t)(v >> 8);   t[1] = (uint8_t)(v & 0xFF); }
  else               { t[0] = (uint8_t)(v & 0xFF); t[1] = (uint8_t)(v >> 8);   }
  dernierResultat = echanger(t, 2);
  // Accuse attendu : meme adresse, bit 11 a 1, donnees nulles ; toujours poids fort en premier.
  ackAttendu = (uint16_t)((v & 0xF000) | 0x0800);
  if (dernierResultat == RES_OK && cfg.ackAuto) {
    if (repNb == 2 && !repTronquee && repOctets[0] == (uint8_t)(ackAttendu >> 8) && repOctets[1] == (uint8_t)(ackAttendu & 0xFF)) {
      dernierResultat = RES_ACK_OK;
      stats.acquittements++;
    } else {
      dernierResultat = RES_REPONSE_INATTENDUE;
      stats.reponsesInattendues++;
    }
  }
  journaliser(t, 2, dernierResultat);
}

void envoyerBrut(const uint8_t* t, uint8_t n) {
  dernierResultat = echanger(t, n);
  journaliser(t, n, dernierResultat);
}

// =====================================================================
//  REPETITION ET BALAYAGE
// =====================================================================
// Bilan de vitesse depuis un instantane : echanges, duree, periode reelle, echanges/s, compteurs.
void impVitesse(const Stats& s0, uint32_t ms0, uint32_t us0, bool final) {
  const uint32_t msEcoule = millis() - ms0;
  // micros() deborde apres 71 minutes : au-dela d'une minute on prend millis().
  const uint64_t dureeUs = (msEcoule >= 60000UL) ? (uint64_t)msEcoule * 1000ULL : (uint64_t)(uint32_t)(micros() - us0);
  const uint32_t n = stats.emissions - s0.emissions;
  impHorodatage();
  Serial.print(final ? F("Bilan vitesse : ") : F("Vitesse : "));
  Serial.print(n);
  Serial.print(F(" echanges en "));
  if (dureeUs >= 10000000ULL) { Serial.print((uint32_t)(dureeUs / 1000ULL)); Serial.print(F(" ms")); }
  else impDuree((uint32_t)dureeUs);
  if (n > 0 && dureeUs > 0) {
    uint64_t dix = (dureeUs * 10ULL + n / 2) / n;
    if (dix > 0xFFFFFFFFULL) dix = 0xFFFFFFFFULL;
    Serial.print(F(" ("));
    Serial.print((uint32_t)((uint64_t)n * 1000000ULL / dureeUs));
    Serial.print(F("/s), periode reelle "));
    impDixiemesUs((uint32_t)dix);
    Serial.print(F(" (demandee "));
    impDuree(periodeActiveUs);
    Serial.print(')');
  }
  Serial.print(F(" ; reponses "));
  Serial.print(stats.reponses - s0.reponses);
  Serial.print(F(" (accuses "));
  Serial.print(stats.acquittements - s0.acquittements);
  Serial.print(F(", inattendues "));
  Serial.print(stats.reponsesInattendues - s0.reponsesInattendues);
  Serial.print(F("), sans reponse "));
  Serial.print(stats.sansReponse - s0.sansReponse);
  Serial.print(F(", octets hors echange "));
  Serial.println(stats.horsTrame - s0.horsTrame);
}

void arreter() {
  if (mode != MODE_ARRET) {
    impHorodatage();
    Serial.println(F("Arret."));
    if (rapideBilan) impVitesse(statsRapide, rapideMs0, rapideUs0, true);
  }
  if (rapideBilan) lcdProchainMs = millis();   // l'LCD reprend son rythme normal tout de suite
  rapideBilan = false;
  mode = MODE_ARRET;
}

void avertirPeriode(uint32_t periodeUs) {
  const uint32_t mini = dureeCycleMinUs();
  if (periodeUs == 0) {
    Serial.print(F("Periode 0 : envois enchaines au plus vite, cycle minimal "));
    impDuree(mini);
    Serial.println(F(" (ATTENTE 0 = sans reponse, le plus rapide)."));
  } else if (periodeUs < mini) {
    Serial.print(F("Attention : periode "));
    impDuree(periodeUs);
    Serial.print(F(" < cycle minimal "));
    impDuree(mini);
    Serial.println(F(" (trame + attente) : envoi au plus vite."));
  }
}

// Mode rapide : decide au demarrage d'une repetition ou d'un balayage.
void demarrerModeRapide() {
  rapideBilan = periodeActiveUs < PERIODE_RAPIDE_US;
  if (!rapideBilan) return;
  statsRapide = stats;
  statsSeconde = stats;
  rapideMs0 = secondeMs0 = millis();
  rapideUs0 = secondeUs0 = micros();
  Serial.println(F("Mode rapide (periode < 10 ms) : journal des echanges coupe, LCD toutes les 500 ms, bilan chaque seconde et a l'arret."));
}

void demarrerRepetition(uint32_t periodeUs) {
  periodeActiveUs = periodeUs;
  mode = MODE_REPETITION;
  prochainUs = micros();
  avertirPeriode(periodeUs);
  impHorodatage();
  Serial.print(F("Repetition de "));
  impHex4(valeurTx);
  Serial.print(F(" toutes les "));
  impDuree(periodeUs);
  Serial.println(F(" (STOP pour arreter)."));
  demarrerModeRapide();
}

void demarrerBalayage(uint16_t debut, uint16_t fin, uint16_t pas, uint32_t periodeUs) {
  balCourant = debut;
  balFin = fin;
  balPas = pas;
  balNbFaits = 0;
  balNbTotal = ((uint32_t)fin - debut) / pas + 1;
  statsDebutBalayage = stats;
  periodeActiveUs = periodeUs;
  mode = MODE_BALAYAGE;
  prochainUs = micros();
  avertirPeriode(periodeUs);
  impHorodatage();
  Serial.print(F("Balayage "));
  impHex4(debut);
  Serial.print(F(" -> "));
  impHex4(fin);
  Serial.print(F(", pas "));
  Serial.print(pas);
  Serial.print(F(" : "));
  Serial.print(balNbTotal);
  if (periodeUs == 0) {
    Serial.println(F(" codes, au plus vite (STOP pour arreter)."));
  } else {
    Serial.print(F(" codes, duree >= "));
    Serial.print((uint32_t)(((uint64_t)balNbTotal * periodeUs + 999999ULL) / 1000000ULL));
    Serial.println(F(" s (STOP pour arreter)."));
  }
  demarrerModeRapide();
}

void finBalayage() {
  impHorodatage();
  Serial.print(F("Balayage termine : "));
  Serial.print(balNbFaits);
  Serial.print(F(" codes, "));
  Serial.print(stats.reponses - statsDebutBalayage.reponses);
  Serial.print(F(" reponses (dont "));
  Serial.print(stats.acquittements - statsDebutBalayage.acquittements);
  Serial.print(F(" accuses corrects, "));
  Serial.print(stats.reponsesInattendues - statsDebutBalayage.reponsesInattendues);
  Serial.print(F(" inattendues), "));
  Serial.print(stats.sansReponse - statsDebutBalayage.sansReponse);
  Serial.println(F(" sans reponse."));
  if (rapideBilan) {
    impVitesse(statsRapide, rapideMs0, rapideUs0, true);
    lcdProchainMs = millis();
  }
  rapideBilan = false;
  mode = MODE_ARRET;
}

// Un envoi de la repetition ou du balayage.
void envoyerPeriodique() {
  if (mode == MODE_REPETITION) {
    envoyerMot(valeurTx);
    return;
  }
  // MODE_BALAYAGE
  valeurTx = (uint16_t)balCourant;
  envoyerMot(valeurTx);
  balNbFaits++;
  if (cfg.journal < 2 && (balNbFaits % 4096UL) == 0) {
    impHorodatage();
    Serial.print(F("Balayage : "));
    Serial.print(balNbFaits);
    Serial.print('/');
    Serial.println(balNbTotal);
  }
  balCourant += balPas;
  if (balCourant > balFin) finBalayage();
}

// Periode < 1 ms : on enchaine les envois (rafale d'au plus 2 ms) sans repasser par loop(), dont un tour
// coute ~ 25 us (4 digitalRead de boutons). Les rafales sont cadencees sur micros(), sans rattrapage.
void tacheEnvoiPeriodique() {
  if (mode == MODE_ARRET) return;
  const uint32_t debut = micros();
  if ((int32_t)(debut - prochainUs) < 0) return;
  const bool rafale = periodeActiveUs < PERIODE_RAFALE_US;
  while (true) {
    const uint32_t maintenant = micros();
    prochainUs += periodeActiveUs;
    if ((int32_t)(maintenant - prochainUs) >= 0) prochainUs = maintenant + periodeActiveUs;   // pas de rattrapage
    envoyerPeriodique();
    if (!rafale || mode == MODE_ARRET) return;
    while ((int32_t)(micros() - prochainUs) < 0) { }          // attente < 1 ms
    if ((uint32_t)(micros() - debut) >= RAFALE_US) return;
  }
}

// Mode rapide : une ligne "Vitesse :" par seconde (si le journal n'est pas coupe).
void tacheVitesse() {
  if (!enModeRapide()) return;
  if ((uint32_t)(millis() - secondeMs0) < VITESSE_PERIODE_MS) return;
  if (cfg.journal >= 1) impVitesse(statsSeconde, secondeMs0, secondeUs0, false);
  statsSeconde = stats;
  secondeMs0 = millis();
  secondeUs0 = micros();
}

// =====================================================================
//  ECRAN LCD
// =====================================================================
void lcdFormater(uint8_t r, const char* fmt, ...) {
  if (r >= LCD_LIGNES) return;
  char* l = lcdVoulu[r];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf_P(l, LCD_COLONNES + 1, fmt, ap);
  va_end(ap);
  uint8_t n = (uint8_t)strlen(l);
  while (n < LCD_COLONNES) l[n++] = ' ';
  l[LCD_COLONNES] = 0;
}

// Latence sur 7 caracteres : "  850us" ou "   12ms".
void formaterLatence(char* sortie, uint32_t us) {
  if (us < 10000UL) snprintf_P(sortie, 8, PSTR("%5luus"), (unsigned long)us);
  else {
    uint32_t ms = us / 1000UL;
    if (ms > 99999UL) ms = 99999UL;
    snprintf_P(sortie, 8, PSTR("%5lums"), (unsigned long)ms);
  }
}

void composerLigneResultat(uint8_t r) {
  switch (dernierResultat) {
    case RES_AUCUN:
      lcdFormater(r, PSTR("PRET %s ACK:%s"), cfg.msbDabord ? "MSB" : "LSB", cfg.ackAuto ? "ON" : "OFF");
      break;
    case RES_OK: {
      char octets[LCD_COLONNES + 1];
      const uint8_t maxOctets = (LCD_COLONNES - 2 - 1 - 7) / 2;   // "R:" + octets + "+" + latence
      uint8_t k = 0;
      for (uint8_t i = 0; i < repNb && i < maxOctets; i++) {
        snprintf_P(octets + k, 3, PSTR("%02X"), repOctets[i]);
        k += 2;
      }
      while (k < maxOctets * 2) octets[k++] = ' ';   // avr-libc ne gere pas la largeur "*"
      octets[k] = 0;
      char lat[8];
      formaterLatence(lat, repLatUs);
      const bool plus = repNb > maxOctets || repTronquee;
      lcdFormater(r, PSTR("R:%s%c%s"), octets, plus ? '+' : ' ', lat);
      break;
    }
    case RES_SANS_REPONSE: lcdFormater(r, PSTR("R:-- PAS DE REP.")); break;
    case RES_SANS_ATTENTE: lcdFormater(r, PSTR("ENVOYE (ATT.=0)")); break;
    case RES_ACK_OK: {
      char lat[8];
      formaterLatence(lat, repLatUs);
      lcdFormater(r, PSTR("ACK %04X %s"), ackAttendu, lat);
      break;
    }
    case RES_REPONSE_INATTENDUE: lcdFormater(r, PSTR("REP. INATTENDUE")); break;
  }
}

// "HT:FFFF" + nombre total d'octets recus hors echange (HT = hors trame).
void composerLigneHorsTrame(uint8_t r) {
  char octets[9];
  uint8_t k = 0;
  for (uint8_t i = 0; i < htLcdNb; i++) {
    snprintf_P(octets + k, 3, PSTR("%02X"), htLcd[i]);
    k += 2;
  }
  while (k < 8) octets[k++] = ' ';   // avr-libc ne gere pas la largeur "*"
  octets[k] = 0;
  lcdFormater(r, PSTR("HT:%s%5lu"), octets, (unsigned long)(stats.horsTrame % 100000UL));
}

void composerLignesStats(uint8_t r0) {
  lcdFormater(r0,     PSTR("TX%-5lu  RX%-5lu"), (unsigned long)stats.emissions, (unsigned long)stats.reponses);
  lcdFormater(r0 + 1, PSTR("TO%-5lu  HT%-5lu"), (unsigned long)stats.sansReponse, (unsigned long)stats.horsTrame);
}

void composerEcran() {
  for (uint8_t r = 0; r < LCD_LIGNES; r++) lcdFormater(r, PSTR(""));
  lcdCurseurVoulu = false;
  const char modeCar = (mode == MODE_REPETITION) ? 'R' : (mode == MODE_BALAYAGE) ? 'B' : ' ';

  if (page == PAGE_EDITION) {
    char baudTxt[12];
    formaterBaud(baudTxt, baudActuel());
    lcdFormater(0, PSTR("TX:%04X %c %6s"), valeurTx, modeCar, baudTxt);
    if (htLcdActif && (uint32_t)(millis() - htLcdMs) < HT_LCD_MS) composerLigneHorsTrame(1);
    else composerLigneResultat(1);
    if (mode != MODE_BALAYAGE) {
      lcdCurseurVoulu = true;
      lcdCurseurCol = (uint8_t)(3 + chiffreSel);
      lcdCurseurLig = 0;
    }
  } else if (page == PAGE_STATS) {
    composerLignesStats(0);
  } else {   // PAGE_CONFIG
    const char* nomP;
    switch (champCfg) {
      case CHAMP_BAUD:    nomP = PSTR("BAUD"); break;
      case CHAMP_ORDRE:   nomP = PSTR("ORDRE OCTETS"); break;
      case CHAMP_ATTENTE: nomP = PSTR("ATTENTE REP."); break;
      default:            nomP = PSTR("PERIODE REPET."); break;
    }
    char nom[16];
    strncpy_P(nom, nomP, sizeof(nom) - 1);
    nom[sizeof(nom) - 1] = 0;
    lcdFormater(0, PSTR("CFG%u:%s"), champCfg + 1, nom);
    switch (champCfg) {
      case CHAMP_BAUD:    lcdFormater(1, PSTR("< %lu bauds"), (unsigned long)baudActuel()); break;
      case CHAMP_ORDRE:   lcdFormater(1, PSTR("< %s EN 1ER"), cfg.msbDabord ? "MSB" : "LSB"); break;
      case CHAMP_ATTENTE:
        if (cfg.attenteMs) lcdFormater(1, PSTR("< %u ms"), cfg.attenteMs);
        else               lcdFormater(1, PSTR("< 0 = SANS"));
        break;
      case CHAMP_PERIODE: lcdFormater(1, PSTR("< %u ms"), cfg.periodeMs); break;
    }
  }
}

void tacheLcd() {
  if (!lcdOk) return;
  const uint32_t maintenant = millis();
  if ((int32_t)(maintenant - lcdProchainMs) < 0) return;
  composerEcran();
  for (uint8_t r = 0; r < LCD_LIGNES; r++) {
    if (memcmp(lcdVoulu[r], lcdAffiche[r], LCD_COLONNES) != 0) {
      const uint32_t t0 = micros();
      lcd.setCursor(0, r);
      lcd.write((const uint8_t*)lcdVoulu[r], LCD_COLONNES);
      const uint32_t dt = micros() - t0;
      if (dt > lcdDureeMaxUs) lcdDureeMaxUs = dt;
      memcpy(lcdAffiche[r], lcdVoulu[r], LCD_COLONNES + 1);
      lcdCurseurPosValide = false;
      return;   // une seule ligne par appel : borne le temps bloquant de loop()
    }
  }
  if (lcdCurseurVoulu) {
    if (!lcdCurseurPosValide) {
      lcd.setCursor(lcdCurseurCol, lcdCurseurLig);
      lcdCurseurPosValide = true;
    }
    if (!lcdCurseurAffiche) { lcd.cursor(); lcdCurseurAffiche = true; }
  } else if (lcdCurseurAffiche) {
    lcd.noCursor();
    lcdCurseurAffiche = false;
  }
  lcdProchainMs = maintenant + (enModeRapide() ? LCD_PERIODE_RAPIDE_MS : LCD_PERIODE_MS);
}

// =====================================================================
//  BOUTONS
// =====================================================================
EvBouton lireBouton(Bouton& b, uint32_t maintenant) {
  const uint8_t lu = (digitalRead(b.pin) == HIGH) ? 1 : 0;
  if (lu != b.brut) { b.brut = lu; b.tBrut = maintenant; }
  if ((maintenant - b.tBrut) < ANTIREBOND_MS || b.brut == b.stable) {
    if (b.stable) {
      if (b.repetitif) {
        if ((maintenant - b.tAppui) >= DELAI_REPET_MS && (maintenant - b.tRepet) >= PAS_REPET_MS) {
          b.tRepet = maintenant;
          return EV_REPET;
        }
      } else if (!b.longFait && (maintenant - b.tAppui) >= APPUI_LONG_MS) {
        b.longFait = 1;
        return EV_LONG;
      }
    }
    return EV_AUCUN;
  }
  b.stable = b.brut;
  if (b.stable) {
    b.tAppui = maintenant;
    b.tRepet = maintenant;
    b.longFait = 0;
    return b.repetitif ? EV_REPET : EV_AUCUN;
  }
  return (!b.repetitif && !b.longFait) ? EV_COURT : EV_AUCUN;
}

void modifierChamp(int8_t sens) {
  switch (champCfg) {
    case CHAMP_BAUD: {
      int8_t i = (int8_t)cfg.idxBaud + sens;
      if (i < 0) i = 0;
      if (i >= (int8_t)NB_BAUDS) i = NB_BAUDS - 1;
      if ((uint8_t)i != cfg.idxBaud) changerBaud((uint8_t)i);
      break;
    }
    case CHAMP_ORDRE:   cfg.msbDabord ^= 1; break;
    case CHAMP_ATTENTE: cfg.attenteMs = pasListe(cfg.attenteMs, LISTE_ATTENTE, NB_ATTENTE, sens); break;
    case CHAMP_PERIODE:
      cfg.periodeMs = pasListe(cfg.periodeMs, LISTE_PERIODE, NB_PERIODE, sens);
      if (mode == MODE_REPETITION) periodeActiveUs = (uint32_t)cfg.periodeMs * 1000UL;
      break;
  }
  cfgModifiee = true;
}

void pageSuivante() {
  if (page == PAGE_CONFIG && cfgModifiee) {
    sauverReglages();
    cfgModifiee = false;
    impHorodatage();
    Serial.println(F("Reglages enregistres en EEPROM."));
  }
  page = (uint8_t)((page + 1) % NB_PAGES);
}

void envoiOuArret() {
  if (mode != MODE_ARRET) arreter();
  else envoyerMot(valeurTx);
}

void gererBoutons(uint32_t maintenant) {
  const EvBouton evChiffre = lireBouton(boutons[0], maintenant);
  const EvBouton evHaut    = lireBouton(boutons[1], maintenant);
  const EvBouton evBas     = lireBouton(boutons[2], maintenant);
  const EvBouton evEnvoi   = lireBouton(boutons[3], maintenant);

  if (evChiffre == EV_LONG) pageSuivante();

  if (page == PAGE_EDITION) {
    if (evChiffre == EV_COURT) chiffreSel = (uint8_t)((chiffreSel + 1) & 0x03);
    const int8_t sens = (evHaut == EV_REPET) ? 1 : (evBas == EV_REPET) ? -1 : 0;
    if (sens && mode != MODE_BALAYAGE) {
      const uint8_t decal = (uint8_t)(4 * (3 - chiffreSel));
      const uint8_t quartet = (uint8_t)(((valeurTx >> decal) + sens) & 0x0F);
      valeurTx = (uint16_t)((valeurTx & ~(0x0Fu << decal)) | ((uint16_t)quartet << decal));
    }
    if (evEnvoi == EV_COURT) envoiOuArret();
    if (evEnvoi == EV_LONG && mode == MODE_ARRET) demarrerRepetition((uint32_t)cfg.periodeMs * 1000UL);
  } else if (page == PAGE_STATS) {
    if (evEnvoi == EV_COURT) envoiOuArret();
    if (evEnvoi == EV_LONG) razStats();
  } else {   // PAGE_CONFIG
    if (evChiffre == EV_COURT) champCfg = (uint8_t)((champCfg + 1) % NB_CHAMPS);
    if (evHaut == EV_REPET) modifierChamp(1);
    if (evBas == EV_REPET) modifierChamp(-1);
    if (evEnvoi == EV_COURT) envoiOuArret();
  }
}

// =====================================================================
//  CONSOLE USB
// =====================================================================
void afficherAide() {
  Serial.println(F("--- Banc de test RS-485 v1.10 : commandes (majuscules ou minuscules) ---"));
  Serial.println(F("1A2F | S 1A2F       envoie le mot 0x1A2F (0000 a FFFF, prefixe 0x ou $ accepte)"));
  Serial.println(F("X 01 A0 FF | X 01A0FF  envoie des octets bruts (1 a 32)"));
  Serial.println(F("R [mot] [periode]  repete le mot (sinon le mot courant). Periode : N = N ms, NU = N us, 0 = au plus vite"));
  Serial.println(F("MAX [mot]           repetition au plus vite (= R mot 0)"));
  Serial.println(F("SWEEP deb fin [pas] [periode]  balaye deb..fin (hex), pas decimal (defaut 1), periode comme R"));
  Serial.println(F("STOP | .            arrete repetition ou balayage"));
  Serial.println(F("  Trame module : 1er chiffre = adresse, 3 suivants = donnees (ex. F7FF, SWEEP F000 F7FF 1 20)"));
  Serial.println(F("BAUD n              debit du bus, jusqu'a 2000000 (liste dans INFO) ; le recepteur doit suivre"));
  Serial.println(F("  Periode < 10 ms = mode rapide : journal coupe, ligne \"Vitesse :\" chaque seconde, bilan a l'arret"));
  Serial.println(F("  2 Mbauds : prevu pour une reponse de 3 octets au plus (estime : interruption RX ~ 5 us par octet)"));
  Serial.println(F("ORDRE MSB|LSB       octet envoye en premier"));
  Serial.println(F("ATTENTE ms          attente de reponse : 10 a 2000 ms (defaut 20), 0 = ne pas attendre ; module : reponse en 5 ms au moins"));
  Serial.println(F("PERIODE ms          periode de repetition par defaut (1 a 60000)"));
  Serial.println(F("JOURNAL TOUT|ERR|RIEN  detail du journal"));
  Serial.println(F("ACK AUTO|OFF        AUTO : la reponse doit etre l'accuse adresse+800 (F800 pour F)"));
  Serial.println(F("STAT | RAZ | INFO   statistiques, remise a zero, configuration"));
}

void afficherInfo() {
  Serial.println(F("--- INFO ---"));
  Serial.print(F("Bus : " TEXTE_BUS ", " TEXTE_DIR ". Debit "));
  Serial.print(baudActuel());
  Serial.print(F(" bauds, 8N1, bit = "));
  impBit();
  Serial.println();
  {
    const uint32_t reel = debitReelMega();
    const int32_t centiemes = ecartMegaCentiemes();
    Serial.print(F("Debit reel MEGA : "));
    Serial.print(reel);
    Serial.print(F(" bauds ("));
    Serial.print(centiemes < 0 ? '-' : '+');
    const uint32_t absC = (uint32_t)(centiemes < 0 ? -centiemes : centiemes);
    Serial.print(absC / 100UL);
    Serial.print('.');
    if (absC % 100UL < 10UL) Serial.print('0');
    Serial.print(absC % 100UL);
    Serial.println(F(" %)"));
  }
  Serial.print(F("Debits possibles :"));
  for (uint8_t i = 0; i < NB_BAUDS; i++) { Serial.print(' '); Serial.print(LISTE_BAUDS[i]); }
  Serial.println();
  Serial.print(F("Ordre : "));       Serial.println(cfg.msbDabord ? F("MSB en premier") : F("LSB en premier"));
  Serial.print(F("Attente : "));     Serial.print(cfg.attenteMs);  Serial.println(F(" ms"));
  Serial.print(F("Reponse minimale du module : ")); Serial.print(REPONSE_MIN_US); Serial.println(F(" us (plus rapide = TROP RAPIDE)"));
  Serial.print(F("Attente minimale : ")); Serial.print(ATTENTE_MIN_MS); Serial.println(F(" ms (0 = ne pas attendre de reponse)"));
  Serial.print(F("Periode : "));     Serial.print(cfg.periodeMs);  Serial.println(F(" ms"));
  Serial.print(F("Cycle minimal : ")); impDuree(dureeCycleMinUs()); Serial.println(F(" (silence 3,5 car. + garde + 2 octets + attente)"));
  Serial.println(F("Mode rapide : periode < 10 ms (journal des echanges coupe, bilan \"Vitesse :\")"));
  Serial.print(F("Journal : "));     Serial.println(cfg.journal);
  Serial.print(F("Accuse : "));      Serial.println(cfg.ackAuto ? F("AUTO (adresse + 800)") : F("OFF"));
  Serial.print(F("LCD : "));
  if (lcdOk) {
    Serial.print(F("OK, ecriture d'une ligne <= "));
    Serial.print(lcdDureeMaxUs);
    Serial.println(F(" us (mesure)"));
  } else {
    Serial.print(F("absent, code d'erreur hd44780 "));
    Serial.println(lcdCodeErreur);
  }
}

void afficherStats() {
  Serial.println(F("--- STAT ---"));
  Serial.print(F("Emissions : "));           Serial.println(stats.emissions);
  Serial.print(F("Reponses : "));            Serial.println(stats.reponses);
  Serial.print(F("Sans reponse : "));        Serial.println(stats.sansReponse);
  Serial.print(F("Octets hors echange : ")); Serial.println(stats.horsTrame);
  Serial.print(F("Accuses corrects : "));    Serial.println(stats.acquittements);
  Serial.print(F("Reponses inattendues : ")); Serial.println(stats.reponsesInattendues);
  Serial.print(F("Reponses trop rapides (< ")); Serial.print(REPONSE_MIN_US); Serial.print(F(" us) : ")); Serial.println(stats.reponsesTropRapides);
  if (stats.reponses) {
    Serial.print(F("Latence min / moy / max : "));
    Serial.print(stats.latMinUs);
    Serial.print(F(" / "));
    Serial.print((uint32_t)(stats.latSommeUs / stats.reponses));
    Serial.print(F(" / "));
    Serial.print(stats.latMaxUs);
    Serial.print(F(" us (+/- "));
    Serial.print(precisionUs());
    Serial.println(F(" us)"));
  }
}

void erreurConsole(const __FlashStringHelper* msg) {
  Serial.print(F("Erreur : "));
  Serial.println(msg);
}

uint8_t decouper(char* s, char* mots[], uint8_t maxMots) {
  uint8_t n = 0;
  for (char* p = s; *p; p++) if (*p >= 'a' && *p <= 'z') *p = (char)(*p - 'a' + 'A');
  char* p = s;
  while (*p && n < maxMots) {
    while (*p == ' ' || *p == '\t' || *p == ',' || *p == ';') p++;
    if (!*p) break;
    mots[n++] = p;
    while (*p && *p != ' ' && *p != '\t' && *p != ',' && *p != ';') p++;
    if (*p) *p++ = 0;
  }
  return n;
}

bool estMot(const char* m, const char* motP) { return strcmp_P(m, motP) == 0; }

void cmdEnvoiBrut(char* mots[], uint8_t n) {
  uint8_t t[TAILLE_TRAME];
  uint8_t k = 0;
  for (uint8_t i = 1; i < n; i++) {
    const char* m = mots[i];
    if (m[0] == '0' && m[1] == 'X') m += 2;
    const uint8_t len = (uint8_t)strlen(m);
    if (len == 0 || (len > 2 && (len & 1))) { erreurConsole(F("octet invalide (1-2 chiffres, ou groupe pair)")); return; }
    if (len <= 2) {
      uint16_t v;
      if (!lireHex(m, 2, &v)) { erreurConsole(F("hexadecimal invalide")); return; }
      if (k >= TAILLE_TRAME) { erreurConsole(F("32 octets maximum")); return; }
      t[k++] = (uint8_t)v;
    } else {
      for (uint8_t j = 0; j < len; j += 2) {
        const int8_t h = valeurHex(m[j]), l = valeurHex(m[j + 1]);
        if (h < 0 || l < 0) { erreurConsole(F("hexadecimal invalide")); return; }
        if (k >= TAILLE_TRAME) { erreurConsole(F("32 octets maximum")); return; }
        t[k++] = (uint8_t)((h << 4) | l);
      }
    }
  }
  if (k == 0) { erreurConsole(F("X sans octet")); return; }
  envoyerBrut(t, k);
}

void cmdBalayage(char* mots[], uint8_t n) {
  uint16_t deb, fin;
  uint32_t pas = 1, per = (uint32_t)cfg.periodeMs * 1000UL;
  if (n < 3 || !lireHex(mots[1], 4, &deb) || !lireHex(mots[2], 4, &fin)) {
    erreurConsole(F("SWEEP debut fin [pas] [periode], ex. SWEEP 0000 00FF 1 20"));
    return;
  }
  if (n >= 4 && (!lireDecimal(mots[3], 65535, &pas) || pas == 0)) { erreurConsole(F("pas : 1 a 65535 (decimal)")); return; }
  if (n >= 5 && !lirePeriodeUs(mots[4], &per)) { erreurConsole(F("periode : 0 a 60000 (ms) ou 0U a 60000000U (us)")); return; }
  if (fin < deb) { erreurConsole(F("fin < debut")); return; }
  demarrerBalayage(deb, fin, (uint16_t)pas, per);
}

void traiterLigne(char* s) {
  char* mots[TAILLE_TRAME + 1];
  const uint8_t n = decouper(s, mots, TAILLE_TRAME + 1);
  if (n == 0) return;
  const char* c = mots[0];
  uint16_t v = 0;
  uint32_t d = 0;

  if (estMot(c, PSTR("AIDE")) || estMot(c, PSTR("HELP")) || estMot(c, PSTR("?"))) { afficherAide(); return; }
  if (estMot(c, PSTR("STOP")) || estMot(c, PSTR("."))) { arreter(); return; }
  if (estMot(c, PSTR("INFO"))) { afficherInfo(); return; }
  if (estMot(c, PSTR("STAT"))) { afficherStats(); return; }
  if (estMot(c, PSTR("RAZ")))  { razStats(); Serial.println(F("Statistiques remises a zero.")); return; }
  if (estMot(c, PSTR("X")))    { if (mode == MODE_BALAYAGE) arreter(); cmdEnvoiBrut(mots, n); return; }
  if (estMot(c, PSTR("SWEEP"))) { arreter(); cmdBalayage(mots, n); return; }

  if (estMot(c, PSTR("S"))) {
    if (n != 2 || !lireHex(mots[1], 4, &v)) { erreurConsole(F("S suivi d'un mot de 1 a 4 chiffres hex")); return; }
    if (mode == MODE_BALAYAGE) arreter();
    valeurTx = v;
    if (mode == MODE_ARRET) envoyerMot(v);   // en repetition : nouvelle valeur au prochain envoi
    return;
  }
  if (estMot(c, PSTR("R"))) {
    uint32_t per = (uint32_t)cfg.periodeMs * 1000UL;
    if (n >= 2 && !lireHex(mots[1], 4, &v)) { erreurConsole(F("R [mot hex] [periode]")); return; }
    if (n >= 3 && !lirePeriodeUs(mots[2], &per)) { erreurConsole(F("periode : 0 a 60000 (ms) ou 0U a 60000000U (us)")); return; }
    arreter();
    if (n >= 2) valeurTx = v;
    demarrerRepetition(per);
    return;
  }
  if (estMot(c, PSTR("MAX"))) {
    if (n > 2 || (n == 2 && !lireHex(mots[1], 4, &v))) { erreurConsole(F("MAX [mot hex]")); return; }
    arreter();
    if (n == 2) valeurTx = v;
    demarrerRepetition(0);
    return;
  }
  if (estMot(c, PSTR("BAUD"))) {
    if (n == 2 && lireDecimal(mots[1], 2000000UL, &d)) {
      for (uint8_t i = 0; i < NB_BAUDS; i++) {
        if (LISTE_BAUDS[i] == d) {
          changerBaud(i);
          sauverReglages();
          Serial.print(F("Debit : ")); Serial.print(d); Serial.println(F(" bauds."));
          return;
        }
      }
    }
    erreurConsole(F("debit non disponible, voir INFO"));
    return;
  }
  if (estMot(c, PSTR("ORDRE"))) {
    if (n == 2 && estMot(mots[1], PSTR("MSB")))      cfg.msbDabord = 1;
    else if (n == 2 && estMot(mots[1], PSTR("LSB"))) cfg.msbDabord = 0;
    else { erreurConsole(F("ORDRE MSB ou ORDRE LSB")); return; }
    sauverReglages();
    Serial.println(cfg.msbDabord ? F("Ordre : MSB en premier.") : F("Ordre : LSB en premier."));
    return;
  }
  if (estMot(c, PSTR("ATTENTE"))) {
    if (n != 2 || !lireDecimal(mots[1], ATTENTE_MAX_MS, &d) || (d != 0 && d < ATTENTE_MIN_MS)) { erreurConsole(F("ATTENTE 0 (sans attente) ou 10 a 2000 (ms) : un module repond en 5 ms au minimum")); return; }
    cfg.attenteMs = (uint16_t)d;
    sauverReglages();
    Serial.print(F("Attente : ")); Serial.print(d); Serial.println(F(" ms."));
    return;
  }
  if (estMot(c, PSTR("PERIODE"))) {
    if (n != 2 || !lireDecimal(mots[1], PERIODE_MAX_MS, &d) || d < PERIODE_MIN_MS) { erreurConsole(F("PERIODE 1 a 60000 (ms)")); return; }
    cfg.periodeMs = (uint16_t)d;
    if (mode == MODE_REPETITION) periodeActiveUs = (uint32_t)cfg.periodeMs * 1000UL;
    sauverReglages();
    Serial.print(F("Periode : ")); Serial.print(d); Serial.println(F(" ms."));
    return;
  }
  if (estMot(c, PSTR("ACK"))) {
    if (n == 2 && estMot(mots[1], PSTR("AUTO")))     cfg.ackAuto = 1;
    else if (n == 2 && estMot(mots[1], PSTR("OFF"))) cfg.ackAuto = 0;
    else { erreurConsole(F("ACK AUTO ou ACK OFF")); return; }
    sauverReglages();
    Serial.println(cfg.ackAuto ? F("Accuse : AUTO.") : F("Accuse : OFF."));
    return;
  }
  if (estMot(c, PSTR("JOURNAL"))) {
    if (n == 2 && estMot(mots[1], PSTR("TOUT")))      cfg.journal = 2;
    else if (n == 2 && estMot(mots[1], PSTR("ERR")))  cfg.journal = 1;
    else if (n == 2 && estMot(mots[1], PSTR("RIEN"))) cfg.journal = 0;
    else { erreurConsole(F("JOURNAL TOUT, ERR ou RIEN")); return; }
    sauverReglages();
    Serial.println(F("Journal modifie."));
    return;
  }
  if (n == 1 && lireHex(c, 4, &v)) {      // mot seul : envoi direct
    if (mode == MODE_BALAYAGE) arreter();
    valeurTx = v;
    if (mode == MODE_ARRET) envoyerMot(v);
    return;
  }
  Serial.print(F("Commande inconnue : "));
  Serial.print(c);
  Serial.println(F("  (taper AIDE)"));
}

void lireConsole() {
  while (Serial.available()) {
    const char ch = (char)Serial.read();
    if (ch == '\r' || ch == '\n') {
      if (ligneTrop) {
        erreurConsole(F("ligne trop longue (79 caracteres max)"));
      } else if (ligneNb) {
        ligne[ligneNb] = 0;
        traiterLigne(ligne);
      }
      ligneNb = 0;
      ligneTrop = false;
    } else if (ligneNb < TAILLE_LIGNE - 1) {
      ligne[ligneNb++] = ch;
    } else {
      ligneTrop = true;
    }
  }
}

// =====================================================================
//  SETUP / LOOP
// =====================================================================
void setup() {
  // Le bus d'abord : emetteur coupe, recepteur actif. Aucune trame n'est envoyee
  // au demarrage (un module pourrait commander un relais).
  pinMode(PIN_DE, OUTPUT);
  digitalWrite(PIN_DE, LOW);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);
  regDir = portOutputRegister(digitalPinToPort(PIN_DE));
  masqueDir = digitalPinToBitMask(PIN_DE);
  regLed = portOutputRegister(digitalPinToPort(PIN_LED));
  masqueLed = digitalPinToBitMask(PIN_LED);
  for (uint8_t i = 0; i < 4; i++) pinMode(boutons[i].pin, INPUT);

  const bool reglagesLus = chargerReglages();
  razStats();

  Serial.begin(CONSOLE_BAUDS);
  demarrerBus();

  Wire.begin();
  lcdCodeErreur = lcd.begin(LCD_COLONNES, LCD_LIGNES);   // hd44780_I2Clcd rappelle Wire.begin()
#if defined(WIRE_HAS_TIMEOUT)
  Wire.setWireTimeout(3000, true);   // apres lcd.begin : pas de blocage si le bus I2C est en defaut
#endif
  lcdOk = (lcdCodeErreur == 0);
  if (lcdOk) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("BANC RS485 V1.10"));
    memset(lcdAffiche, 0, sizeof(lcdAffiche));   // force la premiere ecriture
    lcdProchainMs = millis() + 800;              // laisse le titre affiche 0,8 s
  } else {
    // Sans LCD le banc reste utilisable par la console : on le signale clairement.
    for (uint8_t i = 0; i < 6; i++) { digitalWrite(PIN_LED, !digitalRead(PIN_LED)); delay(100); }
  }

  Serial.println();
  Serial.println(F("Banc de test RS-485 v1.10 pret. Taper AIDE."));
  if (!reglagesLus) Serial.println(F("Reglages EEPROM absents ou invalides : valeurs par defaut."));
  if (!lcdOk) {
    Serial.print(F("LCD introuvable (code hd44780 "));
    Serial.print(lcdCodeErreur);
    Serial.println(F(") : le banc continue sans ecran."));
  }
  afficherInfo();
}

void loop() {
  const uint32_t maintenant = millis();
  lireConsole();
  gererBoutons(maintenant);
  tacheEnvoiPeriodique();
  tacheVitesse();
  if (mode == MODE_ARRET) viderOctetsHorsTrame(false);
  tacheLcd();
}