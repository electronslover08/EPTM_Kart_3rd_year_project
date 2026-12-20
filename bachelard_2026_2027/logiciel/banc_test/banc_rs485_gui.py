#!/usr/bin/env python3
"""Interface graphique du banc de test RS-485 (Arduino MEGA, croquis BancTestRS485.ino v1.10).

Pilote la console USB du banc (115200 bauds) avec les commandes texte du croquis :
S, R, SWEEP, STOP, X, BAUD, ATTENTE, ORDRE, JOURNAL, ACK, INFO, STAT, RAZ, AIDE.

Debit par defaut du bus : 115200 bauds. Temps de reponse minimal d'un module : 5 ms ; l'attente de reponse du banc
est donc de 10 ms au minimum (defaut 20 ms ; 0 = ne pas attendre). Une reponse plus rapide est marquee TROP RAPIDE.

Periodes (champs Repetition et Balayage) : "20" = 20 ms, "250U" = 250 us, "0" = au plus vite.
Sous 10 ms le banc passe en mode rapide : plus de journal par echange, une ligne "Vitesse :" par
seconde et un "Bilan vitesse" a l'arret.

Trame vers les modules : mot de 16 bits = adresse (bits 15..12) + donnees (bits 11..0).
Sur le recepteur V3.1 ou V3.2 : bits 0..7 -> RD0..RD7, bits 8..10 -> RE0..RE2, bit 11 ignore ;
il repond par l'accuse (adresse << 12) | 0x800, soit F800 pour le module F.

Installation : python -m pip install pyserial
Lancement    : python banc_rs485_gui.py
"""

import queue
import re
import threading
import time
import tkinter as tk
from tkinter import ttk
from tkinter import scrolledtext

import serial
from serial.tools import list_ports

VITESSE_CONSOLE = 115200
DEBITS_BUS = (9600, 19200, 38400, 115200, 250000, 500000, 1000000, 2000000)   # liste du croquis v1.8 sur MEGA
ATTENTE_MIN_MS = 10               # un module repond en 5 ms au minimum (0 = ne pas attendre de reponse)
ATTENTE_DEFAUT_MS = 20
ATTENTE_MAX_MS = 2000
PERIODE_MAX_MS = 60000
PERIODE_MAX_US = 60000000          # 60 s, comme le croquis ("NU")
PERIODE_RAPIDE_US = 10000          # sous 10 ms : mode rapide du banc
PAS_MAX = 65535
DELAI_REDEMARRAGE_S = 4.0        # l'ouverture du port redemarre le MEGA (bootloader puis setup)
LIGNES_JOURNAL_MAX = 5000
NOMS_BITS = ("RD0", "RD1", "RD2", "RD3", "RD4", "RD5", "RD6", "RD7", "RE0", "RE1", "RE2", "b11")
MOTS_ERREUR = ("Erreur", "ERREUR", "ECHEC", "inconnue", "pas de reponse", "impossible",
               "indisponible", "hors echange", "Attention", "INATTENDUE", "TROP RAPIDE")


# ======================================================================
#  Fonctions de calcul (testables sans fenetre)
# ======================================================================
def lire_hex(texte, chiffres_max):
    """Lit un nombre hexadecimal de 1 a chiffres_max chiffres ("0x" ou "$" acceptes)."""
    t = texte.strip()
    if t[:2].lower() == "0x":
        t = t[2:]
    elif t[:1] == "$":
        t = t[1:]
    if not 1 <= len(t) <= chiffres_max or any(c not in "0123456789abcdefABCDEF" for c in t):
        raise ValueError(f"'{texte}' : il faut 1 a {chiffres_max} chiffres hexadecimaux")
    return int(t, 16)


def lire_entier(texte, mini, maxi, nom):
    t = texte.strip()
    if not t.isdigit():
        raise ValueError(f"{nom} : '{texte}' n'est pas un entier positif")
    v = int(t)
    if not mini <= v <= maxi:
        raise ValueError(f"{nom} : {v} hors de la plage {mini} a {maxi}")
    return v


def lire_attente_ms(texte):
    """Attente de reponse en ms : 0 (ne pas attendre) ou 10 a 2000 (un module repond en 5 ms au minimum)."""
    v = lire_entier(texte, 0, ATTENTE_MAX_MS, "attente")
    if 0 < v < ATTENTE_MIN_MS:
        raise ValueError(f"attente : {v} ms trop court, minimum {ATTENTE_MIN_MS} ms (ou 0 = ne pas attendre)")
    return v


def composer_mot(adresse, donnees):
    if not 0 <= adresse <= 0xF:
        raise ValueError(f"adresse {adresse} hors de 0 a F")
    if not 0 <= donnees <= 0xFFF:
        raise ValueError(f"donnees {donnees:#x} hors de 000 a FFF")
    return (adresse << 12) | donnees


def decomposer_mot(mot):
    if not 0 <= mot <= 0xFFFF:
        raise ValueError(f"mot {mot:#x} hors de 0000 a FFFF")
    return mot >> 12, mot & 0xFFF


def cmd_envoi(mot):
    return f"S {mot:04X}"


def lire_periode_us(texte, nom="periode"):
    """Lit une periode et la rend en microsecondes : "20" ou "20ms" = 20 ms, "250U" ou "250us" = 250 us,
    "0" = au plus vite. Plage : 0 a 60000 ms (60000000 us)."""
    t = texte.strip().upper().replace(" ", "")
    micro = False
    for suffixe, est_micro in (("US", True), ("U", True), ("MS", False)):
        if t.endswith(suffixe):
            t = t[:-len(suffixe)]
            micro = est_micro
            break
    v = lire_entier(t, 0, PERIODE_MAX_US if micro else PERIODE_MAX_MS, nom)
    return v if micro else v * 1000


def texte_periode(periode_us):
    """Periode telle que l'attend le croquis : "0", "20" (ms) ou "250U" (us)."""
    if periode_us % 1000 == 0:
        return str(periode_us // 1000)
    return f"{periode_us}U"


def cmd_repetition(mot, periode_us):
    return f"R {mot:04X} {texte_periode(periode_us)}"


def cmd_balayage(debut, fin, pas, periode_us):
    if fin < debut:
        raise ValueError(f"fin {fin:04X} < debut {debut:04X}")
    return f"SWEEP {debut:04X} {fin:04X} {pas} {texte_periode(periode_us)}"


def duree_balayage_s(debut, fin, pas, periode_us):
    """Duree minimale du balayage en secondes ; None si la periode est 0 (au plus vite : duree inconnue)."""
    if periode_us == 0:
        return None
    return ((fin - debut) // pas + 1) * periode_us / 1000000.0


def texte_duree_balayage(debut, fin, pas, periode_us):
    d = duree_balayage_s(debut, fin, pas, periode_us)
    return "au plus vite (voir le bilan)" if d is None else f"duree >= {d:.1f} s"


def est_ligne_vitesse(ligne):
    """Lignes du mode rapide ("Vitesse :", "Bilan vitesse :") : elles citent "octets hors echange"
    et "sans reponse" comme compteurs, ce ne sont pas des erreurs."""
    return "Vitesse : " in ligne or "Bilan vitesse : " in ligne


def est_ligne_erreur(ligne):
    if est_ligne_vitesse(ligne):
        return False
    return any(m in ligne for m in MOTS_ERREUR)


def accuse_attendu(mot):
    """Accuse renvoye par le module : meme adresse, bit 11 a 1, donnees nulles."""
    return (mot & 0xF000) | 0x0800


NOMS_JOURNAL = {0: "RIEN", 1: "ERR", 2: "TOUT"}


def analyser_reglage(ligne):
    """Lit une ligne de la commande INFO du banc ; renvoie {nom: valeur} ou {} si ce n'en est pas une.

    Noms : debit (int), ordre ("MSB"/"LSB"), attente (int, ms), journal ("TOUT"/"ERR"/"RIEN"), ack (0/1).
    Sert a afficher les vrais reglages du banc (EEPROM) et non des valeurs supposees.
    """
    m = re.match(r"Bus : .* Debit (\d+) bauds", ligne)
    if m:
        return {"debit": int(m.group(1))}
    m = re.match(r"Ordre : (MSB|LSB) en premier$", ligne)
    if m:
        return {"ordre": m.group(1)}
    m = re.match(r"Attente : (\d+) ms$", ligne)
    if m:
        return {"attente": int(m.group(1))}
    m = re.match(r"Journal : ([012])$", ligne)
    if m:
        return {"journal": NOMS_JOURNAL[int(m.group(1))]}
    m = re.match(r"Accuse : (AUTO|OFF)\b", ligne)
    if m:
        return {"ack": 1 if m.group(1) == "AUTO" else 0}
    return {}


# ======================================================================
#  Liaison serie (fil de lecture separe, lignes transmises par une file)
# ======================================================================
class LienSerie:
    def __init__(self, file_evenements, fabrique=serial.Serial):
        self._file = file_evenements
        self._fabrique = fabrique
        self._port = None
        self._fil = None
        self._arret = threading.Event()

    @property
    def ouvert(self):
        return self._port is not None

    def ouvrir(self, nom_port):
        self._port = self._fabrique(nom_port, VITESSE_CONSOLE, timeout=0.1)
        self._arret.clear()
        self._fil = threading.Thread(target=self._lire, name="lecture-banc", daemon=True)
        self._fil.start()

    def fermer(self):
        self._arret.set()
        if self._fil is not None:
            self._fil.join(timeout=1.0)
            self._fil = None
        if self._port is not None:
            self._port.close()
            self._port = None

    def envoyer(self, ligne):
        if self._port is None:
            raise serial.SerialException("port non ouvert")
        self._port.write((ligne + "\n").encode("ascii"))

    def _lire(self):
        tampon = b""
        while not self._arret.is_set():
            try:
                bloc = self._port.read(256)
            except serial.SerialException as e:          # cable debranche, port disparu
                self._file.put(("erreur", f"lecture impossible : {e}"))
                return
            if not bloc:
                continue
            tampon += bloc
            while b"\n" in tampon:
                brut, tampon = tampon.split(b"\n", 1)
                self._file.put(("ligne", brut.decode("ascii", errors="replace").rstrip("\r")))


# ======================================================================
#  Fenetre
# ======================================================================
class Application(ttk.Frame):
    def __init__(self, racine, fabrique_port=serial.Serial):
        super().__init__(racine, padding=8)
        self.racine = racine
        self.file = queue.Queue()
        self.lien = LienSerie(self.file, fabrique_port)
        self.pret = False
        self.t_ouverture = 0.0
        self._maj_en_cours = False
        self.historique = []
        self.index_historique = 0
        self.widgets_commande = []

        racine.title("Banc de test RS-485 - kart EPTM")
        racine.protocol("WM_DELETE_WINDOW", self.quitter)
        self.grid(sticky="nsew")
        racine.columnconfigure(0, weight=1)
        racine.rowconfigure(0, weight=1)
        self.columnconfigure(0, weight=1)
        self.rowconfigure(5, weight=1)

        self._construire_connexion()
        self._construire_trame()
        self._construire_repetition()
        self._construire_libre()
        self._construire_reglages()
        self._construire_journal()
        self.rafraichir_ports()
        self._activer_commandes(False)
        self._maj_depuis_hex()
        self.after(30, self._depiler)

    # ---------------- construction ----------------
    def _commande(self, w):
        self.widgets_commande.append(w)
        return w

    def _construire_connexion(self):
        f = ttk.Frame(self)
        f.grid(row=0, column=0, sticky="ew", pady=(0, 6))
        ttk.Label(f, text="Port :").pack(side="left")
        self.var_port = tk.StringVar()
        self.liste_ports = ttk.Combobox(f, textvariable=self.var_port, width=40, state="readonly")
        self.liste_ports.pack(side="left", padx=4)
        ttk.Button(f, text="Actualiser", command=self.rafraichir_ports).pack(side="left")
        self.bouton_connexion = ttk.Button(f, text="Connecter", command=self.basculer_connexion)
        self.bouton_connexion.pack(side="left", padx=4)
        self.var_etat = tk.StringVar(value="Deconnecte")
        ttk.Label(f, textvariable=self.var_etat).pack(side="left", padx=8)

    def _construire_trame(self):
        f = ttk.LabelFrame(self, text="Trame module (adresse + donnees)", padding=6)
        f.grid(row=1, column=0, sticky="ew", pady=3)

        ligne1 = ttk.Frame(f)
        ligne1.pack(fill="x")
        ttk.Label(ligne1, text="Adresse :").pack(side="left")
        self.var_adresse = tk.StringVar(value="F")
        sp = ttk.Spinbox(ligne1, values=[f"{i:X}" for i in range(16)], textvariable=self.var_adresse,
                         width=3, wrap=True, command=lambda: self._maj_depuis_hex(envoi_auto=True))
        sp.pack(side="left", padx=(2, 12))
        sp.bind("<KeyRelease>", lambda e: self._maj_depuis_hex())
        ttk.Label(ligne1, text="Donnees (hex) :").pack(side="left")
        self.var_donnees = tk.StringVar(value="000")
        e = ttk.Entry(ligne1, textvariable=self.var_donnees, width=6)
        e.pack(side="left", padx=(2, 12))
        e.bind("<KeyRelease>", lambda ev: self._maj_depuis_hex())
        e.bind("<Return>", lambda ev: self.envoyer_trame())
        self.var_mot = tk.StringVar()
        ttk.Label(ligne1, textvariable=self.var_mot, font=("Consolas", 12, "bold")).pack(side="left", padx=8)

        ligne2 = ttk.Frame(f)
        ligne2.pack(fill="x", pady=4)
        self.vars_bits = [tk.IntVar(value=0) for _ in range(12)]
        for i in reversed(range(12)):                     # poids fort a gauche
            col = ttk.Frame(ligne2)
            col.pack(side="left", padx=1)
            ttk.Label(col, text=NOMS_BITS[i], foreground="grey" if i == 11 else "").pack()
            ttk.Checkbutton(col, variable=self.vars_bits[i], command=self._maj_depuis_bits).pack()
            if i == 8:
                ttk.Separator(ligne2, orient="vertical").pack(side="left", fill="y", padx=4)

        ligne3 = ttk.Frame(f)
        ligne3.pack(fill="x")
        self._commande(ttk.Button(ligne3, text="Envoyer", command=self.envoyer_trame)).pack(side="left")
        ttk.Button(ligne3, text="Tout (7FF)", command=lambda: self._poser_donnees(0x7FF)).pack(side="left", padx=4)
        ttk.Button(ligne3, text="Rien (000)", command=lambda: self._poser_donnees(0x000)).pack(side="left")
        self.var_auto = tk.IntVar(value=0)
        ttk.Checkbutton(ligne3, text="Envoyer a chaque modification", variable=self.var_auto).pack(side="left", padx=12)

    def _construire_repetition(self):
        f = ttk.LabelFrame(self, text="Repetition et balayage", padding=6)
        f.grid(row=2, column=0, sticky="ew", pady=3)
        ttk.Label(f, text="Periode :").grid(row=0, column=0, sticky="w")
        self.var_periode = tk.StringVar(value="100")
        ttk.Entry(f, textvariable=self.var_periode, width=7).grid(row=0, column=1, sticky="w")
        self._commande(ttk.Button(f, text="Repeter le mot", command=self.repeter)).grid(row=0, column=2, padx=6)
        self._commande(ttk.Button(f, text="STOP", command=lambda: self.envoyer_commande("STOP"))).grid(row=0, column=3)
        ttk.Label(f, text="20 = 20 ms ; 250U = 250 us ; 0 = au plus vite. Sous 10 ms : mode rapide "
                          "(journal coupe, bilan de vitesse).", foreground="grey").grid(row=2, column=0, columnspan=10, sticky="w", pady=(4, 0))

        ttk.Label(f, text="Balayage de").grid(row=1, column=0, sticky="w", pady=(6, 0))
        self.var_bal_debut = tk.StringVar(value="F000")
        self.var_bal_fin = tk.StringVar(value="F7FF")
        self.var_bal_pas = tk.StringVar(value="1")
        self.var_bal_periode = tk.StringVar(value="20")
        ttk.Entry(f, textvariable=self.var_bal_debut, width=7).grid(row=1, column=1, sticky="w", pady=(6, 0))
        ttk.Label(f, text="a").grid(row=1, column=2, pady=(6, 0))
        ttk.Entry(f, textvariable=self.var_bal_fin, width=7).grid(row=1, column=3, sticky="w", pady=(6, 0))
        ttk.Label(f, text="pas").grid(row=1, column=4, padx=(8, 2), pady=(6, 0))
        ttk.Entry(f, textvariable=self.var_bal_pas, width=6).grid(row=1, column=5, pady=(6, 0))
        ttk.Label(f, text="periode").grid(row=1, column=6, padx=(8, 2), pady=(6, 0))
        ttk.Entry(f, textvariable=self.var_bal_periode, width=6).grid(row=1, column=7, pady=(6, 0))
        self._commande(ttk.Button(f, text="Lancer", command=self.balayer)).grid(row=1, column=8, padx=6, pady=(6, 0))
        self.var_duree = tk.StringVar()
        ttk.Label(f, textvariable=self.var_duree).grid(row=1, column=9, sticky="w", pady=(6, 0))

    def _construire_libre(self):
        f = ttk.LabelFrame(self, text="Commande libre (ex. X 01 A0 FF, AIDE)", padding=6)
        f.grid(row=3, column=0, sticky="ew", pady=3)
        self.var_libre = tk.StringVar()
        e = ttk.Entry(f, textvariable=self.var_libre)
        e.pack(side="left", fill="x", expand=True)
        e.bind("<Return>", lambda ev: self.envoyer_libre())
        e.bind("<Up>", lambda ev: self._historique(-1))
        e.bind("<Down>", lambda ev: self._historique(1))
        self._commande(ttk.Button(f, text="Envoyer", command=self.envoyer_libre)).pack(side="left", padx=4)

    def _construire_reglages(self):
        f = ttk.LabelFrame(self, text="Reglages du banc (gardes en EEPROM)", padding=6)
        f.grid(row=4, column=0, sticky="ew", pady=3)
        ttk.Label(f, text="Debit bus :").pack(side="left")
        self.var_debit = tk.StringVar(value="115200")
        ttk.Combobox(f, textvariable=self.var_debit, values=[str(d) for d in DEBITS_BUS],
                     width=8, state="readonly").pack(side="left", padx=2)
        self._commande(ttk.Button(f, text="OK", width=3,
                                  command=lambda: self.envoyer_commande(f"BAUD {self.var_debit.get()}"))).pack(side="left")
        ttk.Label(f, text="  Attente reponse (ms) :").pack(side="left")
        self.var_attente = tk.StringVar(value=str(ATTENTE_DEFAUT_MS))   # l'accuse (recepteur V3.6) arrive 5,05 ms apres la trame
        ttk.Entry(f, textvariable=self.var_attente, width=5).pack(side="left", padx=2)
        self._commande(ttk.Button(f, text="OK", width=3, command=self.regler_attente)).pack(side="left")
        ttk.Label(f, text="  Ordre :").pack(side="left")
        self.var_ordre = tk.StringVar(value="MSB")
        for o in ("MSB", "LSB"):
            self._commande(ttk.Radiobutton(f, text=o, value=o, variable=self.var_ordre,
                                           command=lambda: self.envoyer_commande(f"ORDRE {self.var_ordre.get()}"))).pack(side="left")
        self.var_ack = tk.IntVar(value=1)
        self._commande(ttk.Checkbutton(f, text="Verifier l'accuse", variable=self.var_ack,
                                       command=lambda: self.envoyer_commande("ACK AUTO" if self.var_ack.get() else "ACK OFF"))).pack(side="left", padx=(8, 0))
        ttk.Label(f, text="  Journal :").pack(side="left")
        self.var_journal = tk.StringVar(value="TOUT")
        cb = ttk.Combobox(f, textvariable=self.var_journal, values=("TOUT", "ERR", "RIEN"), width=5, state="readonly")
        cb.pack(side="left", padx=2)
        cb.bind("<<ComboboxSelected>>", lambda ev: self.envoyer_commande(f"JOURNAL {self.var_journal.get()}"))
        for nom in ("INFO", "STAT", "RAZ", "AIDE"):
            self._commande(ttk.Button(f, text=nom, width=5,
                                      command=lambda n=nom: self.envoyer_commande(n))).pack(side="left", padx=1)

    def _construire_journal(self):
        f = ttk.LabelFrame(self, text="Journal du banc", padding=6)
        f.grid(row=5, column=0, sticky="nsew", pady=3)
        f.columnconfigure(0, weight=1)
        f.rowconfigure(0, weight=1)
        self.journal = scrolledtext.ScrolledText(f, height=16, font=("Consolas", 9), state="disabled")
        self.journal.grid(row=0, column=0, columnspan=3, sticky="nsew")
        self.journal.tag_configure("tx", foreground="#1f5fbf")
        self.journal.tag_configure("erreur", foreground="#c62828")
        self.journal.tag_configure("rx", foreground="#2e7d32")
        self.journal.tag_configure("interface", foreground="#7b5ea7")
        self.journal.tag_configure("vitesse", foreground="#8a5a00")
        self.var_defilement = tk.IntVar(value=1)
        ttk.Checkbutton(f, text="Defilement automatique", variable=self.var_defilement).grid(row=1, column=0, sticky="w")
        ttk.Button(f, text="Effacer", command=self.effacer_journal).grid(row=1, column=2, sticky="e")

    # ---------------- connexion ----------------
    def rafraichir_ports(self):
        ports = sorted(list_ports.comports(), key=lambda p: p.device)
        valeurs = [f"{p.device} - {p.description}" for p in ports]
        self.liste_ports["values"] = valeurs
        prefere = [v for v, p in zip(valeurs, ports) if p.vid == 0x2341 or "Arduino" in (p.description or "")]
        if prefere:
            self.var_port.set(prefere[0])
        elif valeurs and self.var_port.get() not in valeurs:
            self.var_port.set(valeurs[0])

    def basculer_connexion(self):
        if self.lien.ouvert:
            self.lien.fermer()
            self.pret = False
            self._activer_commandes(False)
            self.bouton_connexion.config(text="Connecter")
            self.var_etat.set("Deconnecte")
            self.ecrire("[interface] port ferme", "interface")
            return
        choix = self.var_port.get()
        if not choix:
            self.ecrire("[interface] Erreur : aucun port choisi", "erreur")
            return
        nom = choix.split(" - ")[0]
        try:
            self.lien.ouvrir(nom)
        except (serial.SerialException, OSError) as e:      # port occupe (moniteur serie ouvert ?)
            self.ecrire(f"[interface] Erreur : ouverture de {nom} impossible : {e}", "erreur")
            return
        self.t_ouverture = time.monotonic()
        self.pret = False
        self.bouton_connexion.config(text="Deconnecter")
        self.var_etat.set(f"{nom} : redemarrage du MEGA...")
        self.ecrire(f"[interface] {nom} ouvert a {VITESSE_CONSOLE} bauds", "interface")

    def _activer_commandes(self, actif):
        for w in self.widgets_commande:
            w.state(["!disabled"] if actif else ["disabled"])

    def _devenir_pret(self, raison):
        self.pret = True
        self._activer_commandes(True)
        self.var_etat.set(f"Connecte - pret ({raison})")
        self.envoyer_commande("INFO")      # lit les reglages reels du banc (EEPROM) pour les afficher

    def _appliquer_reglages(self, r):
        """Met les commandes de la fenetre en accord avec le banc, sans rien lui envoyer."""
        if "debit" in r and str(r["debit"]) in [str(d) for d in DEBITS_BUS]:
            self.var_debit.set(str(r["debit"]))
        if "ordre" in r:
            self.var_ordre.set(r["ordre"])
        if "attente" in r:
            self.var_attente.set(str(r["attente"]))
        if "journal" in r:
            self.var_journal.set(r["journal"])
        if "ack" in r:
            self.var_ack.set(r["ack"])

    # ---------------- reception ----------------
    def _depiler(self):
        for _ in range(200):
            try:
                genre, texte = self.file.get_nowait()
            except queue.Empty:
                break
            if genre == "erreur":
                self.ecrire(f"[interface] Erreur : {texte}", "erreur")
                self.lien.fermer()
                self.pret = False
                self._activer_commandes(False)
                self.bouton_connexion.config(text="Connecter")
                self.var_etat.set("Deconnecte (erreur)")
                continue
            if not self.pret and "pret" in texte:
                self._devenir_pret("message du banc")
            if est_ligne_erreur(texte):
                tag = "erreur"
            elif est_ligne_vitesse(texte):
                tag = "vitesse"
            elif "-> RX" in texte or "-> ACK" in texte:
                tag = "rx"
            else:
                tag = ""
            self.ecrire(texte, tag)
            self._appliquer_reglages(analyser_reglage(texte))
        if self.lien.ouvert and not self.pret and time.monotonic() - self.t_ouverture > DELAI_REDEMARRAGE_S:
            self._devenir_pret("delai ecoule")
        self.after(30, self._depiler)

    def ecrire(self, texte, tag=""):
        self.journal.configure(state="normal")
        self.journal.insert("end", texte + "\n", tag)
        lignes = int(self.journal.index("end-1c").split(".")[0])
        if lignes > LIGNES_JOURNAL_MAX:
            self.journal.delete("1.0", f"{lignes - LIGNES_JOURNAL_MAX}.0")
        self.journal.configure(state="disabled")
        if self.var_defilement.get():
            self.journal.see("end")

    def effacer_journal(self):
        self.journal.configure(state="normal")
        self.journal.delete("1.0", "end")
        self.journal.configure(state="disabled")

    # ---------------- emission ----------------
    def envoyer_commande(self, ligne):
        if not (self.lien.ouvert and self.pret):
            self.ecrire(f"[interface] Erreur : banc non connecte, '{ligne}' non envoye", "erreur")
            return False
        try:
            self.lien.envoyer(ligne)
        except serial.SerialException as e:
            self.ecrire(f"[interface] Erreur : envoi impossible : {e}", "erreur")
            return False
        self.ecrire(f"> {ligne}", "tx")
        return True

    def _mot_courant(self):
        adresse = lire_hex(self.var_adresse.get(), 1)
        donnees = lire_hex(self.var_donnees.get(), 3)
        return composer_mot(adresse, donnees)

    def envoyer_trame(self):
        try:
            mot = self._mot_courant()
        except ValueError as e:
            self.ecrire(f"[interface] Erreur : {e}", "erreur")
            return
        self.envoyer_commande(cmd_envoi(mot))

    def repeter(self):
        try:
            mot = self._mot_courant()
            periode = lire_periode_us(self.var_periode.get())
        except ValueError as e:
            self.ecrire(f"[interface] Erreur : {e}", "erreur")
            return
        self.envoyer_commande(cmd_repetition(mot, periode))

    def balayer(self):
        try:
            debut = lire_hex(self.var_bal_debut.get(), 4)
            fin = lire_hex(self.var_bal_fin.get(), 4)
            pas = lire_entier(self.var_bal_pas.get(), 1, PAS_MAX, "pas")
            periode = lire_periode_us(self.var_bal_periode.get())
            ligne = cmd_balayage(debut, fin, pas, periode)
        except ValueError as e:
            self.ecrire(f"[interface] Erreur : {e}", "erreur")
            return
        if self.envoyer_commande(ligne):
            self.var_duree.set(texte_duree_balayage(debut, fin, pas, periode))

    def regler_attente(self):
        try:
            v = lire_attente_ms(self.var_attente.get())
        except ValueError as e:
            self.ecrire(f"[interface] Erreur : {e}", "erreur")
            return
        self.envoyer_commande(f"ATTENTE {v}")

    def envoyer_libre(self):
        ligne = self.var_libre.get().strip()
        if not ligne:
            return
        if self.envoyer_commande(ligne):
            self.historique.append(ligne)
            self.index_historique = len(self.historique)
            self.var_libre.set("")

    def _historique(self, sens):
        if not self.historique:
            return "break"
        self.index_historique = max(0, min(len(self.historique), self.index_historique + sens))
        self.var_libre.set(self.historique[self.index_historique] if self.index_historique < len(self.historique) else "")
        return "break"

    # ---------------- synchronisation cases <-> hexadecimal ----------------
    def _poser_donnees(self, valeur):
        self.var_donnees.set(f"{valeur:03X}")
        self._maj_depuis_hex(envoi_auto=True)

    def _maj_depuis_bits(self):
        if self._maj_en_cours:
            return
        valeur = sum(v.get() << i for i, v in enumerate(self.vars_bits))
        self._maj_en_cours = True
        self.var_donnees.set(f"{valeur:03X}")
        self._maj_en_cours = False
        self._maj_depuis_hex(envoi_auto=True)

    def _maj_depuis_hex(self, envoi_auto=False):
        """Met a jour les cases et le mot affiche. envoi_auto : clic sur une case, Tout/Rien ou
        fleche d'adresse (pas pendant la frappe au clavier, pour ne pas envoyer 007 puis 07F...)."""
        if self._maj_en_cours:
            return
        try:
            mot = self._mot_courant()
        except ValueError:
            self.var_mot.set("Mot : ????")          # saisie en cours ou invalide : rien n'est envoye
            return
        _, donnees = decomposer_mot(mot)
        self._maj_en_cours = True
        for i, v in enumerate(self.vars_bits):
            v.set((donnees >> i) & 1)
        self._maj_en_cours = False
        self.var_mot.set(f"Mot : 0x{mot:04X}   (accuse attendu 0x{accuse_attendu(mot):04X})")
        if envoi_auto and self.var_auto.get() and self.pret:
            self.envoyer_commande(cmd_envoi(mot))

    def quitter(self):
        self.lien.fermer()
        self.racine.destroy()


def main():
    racine = tk.Tk()
    Application(racine)
    racine.mainloop()


if __name__ == "__main__":
    main()