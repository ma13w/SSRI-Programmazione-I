#!/usr/bin/env python3
"""
verifica.py - prova il tuo programma C sui casi di test, come farà la correzione automatica.

Uso:
    python3 verifica.py es2.c                  usa la cartella test_es2/ accanto al file
    python3 verifica.py es2.c miei_test        usa la cartella miei_test/

Il programma viene compilato con lo stesso comando usato all'esame:
    gcc -std=gnu11 -Wall es2.c -o es2 -lm
poi viene eseguito su ogni caso di test della cartella:
    01.in   (o 01.in.txt)   -> quello che il programma riceve sullo standard input
    01.out  (o 01.out.txt)  -> quello che il programma deve stampare sullo standard output
    altri file (es. mazzo.txt)  -> copiati accanto al programma per tutti i test
    01.files/                   -> cartella facoltativa: file copiati solo per il test 01
    01.expect/                  -> cartella facoltativa: file che il programma deve scrivere
    01.expect_unordered/        -> come .expect, ma le righe possono essere in qualsiasi ordine
    01.differ/                  -> file scritti che NON devono essere identici a questi
                                   (es. un mazzo mescolato non deve restare nell'ordine iniziale)
Spazi in fondo alle righe e righe vuote non contano; tutto il resto sì.

Serve solo Python 3 (nessun pacchetto da installare) e gcc.
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

TIMEOUT = 2  # secondi per ogni test
CFLAGS = ["-std=gnu11", "-Wall"]
WINDOWS = os.name == "nt"

if WINDOWS:
    os.system("")  # abilita i colori nel terminale di Windows 10/11
COLORI = sys.stdout.isatty() and not os.environ.get("NO_COLOR")


def colore(testo, codice):
    return "\033[{}m{}\033[0m".format(codice, testo) if COLORI else testo


def verde(t):
    return colore(t, "32;1")


def rosso(t):
    return colore(t, "31;1")


def giallo(t):
    return colore(t, "33")


def grigio(t):
    return colore(t, "90")


def leggi_testo(path):
    """Legge un file di testo: toglie il BOM che a volte aggiunge Blocco note e usa \\n come a capo."""
    testo = path.read_bytes().decode("utf-8", errors="replace")
    return testo.lstrip("﻿").replace("\r\n", "\n").replace("\r", "\n")


def normalizza(testo):
    """Toglie gli spazi in eccesso e le righe vuote: '  1  \\n\\n' diventa ['1']."""
    righe = testo.replace("\r\n", "\n").replace("\r", "\n").split("\n")
    return [" ".join(r.split()) for r in righe if r.strip()]


def mostra(titolo, testo):
    print("    " + grigio(titolo))
    righe = testo.rstrip("\n").split("\n") if testo.strip() else ["(niente)"]
    for r in righe[:15]:
        print("      | " + r)
    if len(righe) > 15:
        print("      | ... ({} righe in tutto)".format(len(righe)))


# Codici di uscita di Windows per i crash più comuni
CRASH_WINDOWS = {
    0xC0000005: "accesso a memoria non valida (puntatore sbagliato, indice fuori dall'array?)",
    0xC0000094: "divisione intera per zero",
    0xC00000FD: "stack overflow (ricorsione infinita?)",
}
CRASH_UNIX = {
    11: "segmentation fault: accesso a memoria non valida (puntatore sbagliato, indice fuori dall'array?)",
    10: "bus error: accesso a memoria non valida",
    8: "errore aritmetico (divisione intera per zero?)",
    6: "abort (assert fallita, free sbagliata?)",
}

TEST_IN = re.compile(r"^(.+)\.in(\.txt)?$", re.IGNORECASE)
TEST_OUT = re.compile(r"^(.+)\.out(\.txt)?$", re.IGNORECASE)


def trova_cartella(sorgente):
    """test_es2/ per es2.c; per esempi/es2_con_messaggi.c prova anche test_es2_con/, test_es2/."""
    nomi = sorgente.stem.split("_")
    cartelle = [sorgente.parent, Path.cwd(), Path(__file__).resolve().parent]
    for k in range(len(nomi), 0, -1):
        nome = "test_" + "_".join(nomi[:k])
        for c in cartelle:
            if (c / nome).is_dir():
                return c / nome
    return None


def leggi_casi(cartella):
    """Restituisce (casi, file_comuni, out_senza_in).
    casi = [(nome, file_in, file_out o None, cartella .files o None, {tipo: cartella})]
    dove tipo è "expect", "expect_unordered" o "differ"."""
    ingressi, uscite, comuni = {}, {}, []
    for f in sorted(cartella.iterdir()):
        if f.name.startswith("."):
            continue
        if f.is_dir():
            continue                          # le cartelle NN.files/ sono cercate più sotto
        m_in, m_out = TEST_IN.match(f.name), TEST_OUT.match(f.name)
        if m_in:
            ingressi[m_in.group(1)] = f
        elif m_out:
            uscite[m_out.group(1)] = f
        else:
            comuni.append(f)
    casi = []
    for nome in sorted(ingressi):
        extra = cartella / (nome + ".files")
        controlli = {tipo: cartella / (nome + "." + tipo) for tipo in ("expect", "expect_unordered", "differ")
                     if (cartella / (nome + "." + tipo)).is_dir()}
        casi.append((nome, ingressi[nome], uscite.get(nome), extra if extra.is_dir() else None, controlli))
    senza_in = sorted(set(uscite) - set(ingressi))
    return casi, comuni, senza_in


def prepara_cartella(dest, comuni, extra):
    dest.mkdir()
    for f in comuni:
        shutil.copy(f, dest / f.name)
    if extra:
        shutil.copytree(extra, dest, dirs_exist_ok=True)
    nomi = [f.name for f in comuni] + ([p.name for p in sorted(extra.iterdir())] if extra else [])
    return nomi


def main():
    if not 2 <= len(sys.argv) <= 3 or sys.argv[1] in ("-h", "--help"):
        print(__doc__)
        return 2
    sorgente = Path(sys.argv[1])
    if not sorgente.is_file():
        print(rosso("Non trovo il file {}".format(sorgente)))
        return 2
    if len(sys.argv) == 3:
        cartella = Path(sys.argv[2])
        if not cartella.is_dir():
            print(rosso("Non trovo la cartella dei test {}".format(cartella)))
            return 2
    else:
        cartella = trova_cartella(sorgente)
        if cartella is None:
            print(rosso("Non trovo la cartella dei test: create test_{}/ accanto al file, "
                        "oppure indicatela: python3 verifica.py {} CARTELLA".format(sorgente.stem, sorgente.name)))
            return 2
    casi, comuni, senza_in = leggi_casi(cartella)
    if not casi:
        print(rosso("La cartella {} non contiene casi di test (01.in, 02.in, ...)".format(cartella)))
        return 2
    print("Casi di test: {} ({} casi)".format(cartella, len(casi)))
    if comuni:
        print("File dati copiati accanto al programma: " + ", ".join(f.name for f in comuni))
    for nome in senza_in:
        print(giallo("Attenzione: {} non ha il file {}.in corrispondente, ignorato".format(nome + ".out", nome)))

    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        eseguibile = tmp / ("programma.exe" if WINDOWS else "programma")
        comando = ["gcc", *CFLAGS, str(sorgente), "-o", str(eseguibile), "-lm"]
        print("Compilo: " + " ".join(["gcc", *CFLAGS, sorgente.name, "-o", sorgente.stem, "-lm"]))
        try:
            r = subprocess.run(comando, capture_output=True, text=True, errors="replace")
        except FileNotFoundError:
            print(rosso("gcc non trovato. Installa un compilatore C (vedi LEGGIMI.md)."))
            return 2
        messaggi = (r.stdout + r.stderr).strip()
        if r.returncode != 0:
            print(messaggi)
            print(rosso("\nIl programma NON compila: all'esame non verrebbe corretto. "
                        "Correggi il primo errore in alto e riprova."))
            return 1
        if messaggi:
            print(giallo(messaggi))
            print(giallo("Compila, ma con dei warning: leggili, spesso indicano un errore vero.\n"))
        else:
            print(verde("Compila senza warning.\n"))

        superati = 0
        for nome, f_in, f_out, extra, controlli in casi:
            ingresso = leggi_testo(f_in)
            atteso = leggi_testo(f_out) if f_out else None
            input_breve = " ".join(ingresso.split())
            if len(input_breve) > 40:
                input_breve = input_breve[:40] + "..."
            # ogni test gira in una cartella nuova, con i file dati appena copiati
            cartella_run = tmp / ("run_" + re.sub(r"[^\w.-]", "_", nome))
            file_dati = prepara_cartella(cartella_run, comuni, extra)
            try:
                p = subprocess.run([str(eseguibile)], input=ingresso.encode("utf-8"), capture_output=True,
                                   timeout=TIMEOUT, cwd=cartella_run)
            except subprocess.TimeoutExpired:
                print(rosso("FALLITO") + "  test {} (input: {})".format(nome, input_breve))
                print("    Il programma non termina entro {} secondi: ciclo infinito, oppure aspetta "
                      "un input che non arriva (legge più valori di quelli dati?)\n".format(TIMEOUT))
                continue
            uscita = p.stdout.decode("utf-8", errors="replace")
            codice = p.returncode
            problema = None
            if (not WINDOWS and codice < 0) or (WINDOWS and (codice & 0xFFFFFFFF) in CRASH_WINDOWS):
                spiegazione = (CRASH_UNIX.get(-codice) if not WINDOWS
                               else CRASH_WINDOWS[codice & 0xFFFFFFFF])
                problema = "Il programma si è interrotto con un errore: {}".format(
                    spiegazione or "segnale {}".format(-codice))
            elif atteso is not None and normalizza(uscita) != normalizza(atteso):
                problema = "L'output non è quello atteso."
                a, u = normalizza(atteso), normalizza(uscita)
                if a and " ".join(a) in " ".join(u):
                    problema += (" Il risultato giusto c'è, ma hai stampato anche altro "
                                 "(es. \"Inserisci un numero:\"): va stampato solo il risultato.")

            confronti_file = []          # (nome, testo atteso, testo scritto o None)
            identici = []                # file che dovevano cambiare e sono rimasti uguali
            if problema is None:
                for tipo, cart in controlli.items():
                    for fa in sorted(f for f in cart.rglob("*") if f.is_file() and not f.name.startswith(".")):
                        rel = fa.relative_to(cart)
                        scritto = cartella_run / rel
                        testo_atteso = leggi_testo(fa)
                        testo_scritto = leggi_testo(scritto) if scritto.is_file() else None
                        if tipo == "differ":
                            if testo_scritto is not None and normalizza(testo_scritto) == normalizza(testo_atteso):
                                identici.append(str(rel))
                            continue
                        a, b = normalizza(testo_atteso), (normalizza(testo_scritto) if testo_scritto is not None else None)
                        if tipo == "expect_unordered" and b is not None:
                            a, b = sorted(a), sorted(b)
                        if b is None or a != b:
                            confronti_file.append((str(rel), testo_atteso, testo_scritto))
                mancanti = [n for n, _, t in confronti_file if t is None]
                if mancanti:
                    problema = "Il programma non ha creato il file " + ", ".join(mancanti) + "."
                elif confronti_file:
                    problema = "Il file scritto dal programma non è quello atteso."
                    if "expect_unordered" in controlli:
                        problema += " (L'ordine delle righe non conta: mancano righe, o ce ne sono in più.)"
                elif identici:
                    problema = ("Il file " + ", ".join(identici) + " è rimasto identico, ma doveva cambiare "
                                "(ad esempio: il mazzo non è stato rimescolato?).")

            if problema is None and atteso is None and not controlli:
                superati += 1
                print(giallo("ESEGUITO") + " test {} (input: {}): manca {}.out, ecco cosa stampa"
                      .format(nome, input_breve, nome))
                mostra("output del tuo programma:", uscita)
                print()
            elif problema is None:
                superati += 1
                print(verde("OK      ") + " test {} (input: {})".format(nome, input_breve))
            else:
                print(rosso("FALLITO ") + " test {} (input: {})".format(nome, input_breve))
                print("    " + problema)
                if file_dati:
                    print("    " + grigio("file dati disponibili: " + ", ".join(file_dati)))
                mostra("standard input:", ingresso)
                if atteso is not None:
                    mostra("output atteso:", atteso)
                mostra("output del tuo programma:", uscita)
                for nome_f, testo_atteso, testo_scritto in confronti_file:
                    mostra("file {} atteso:".format(nome_f), testo_atteso)
                    if testo_scritto is not None:
                        mostra("file {} scritto dal tuo programma:".format(nome_f), testo_scritto)
                if codice not in (0, None) and problema.startswith("L'output"):
                    print("    " + grigio("(il main ha restituito {}: di solito si usa return 0)".format(codice)))
                print()

        print()
        totale = len(casi)
        riepilogo = "{} test superati su {}".format(superati, totale)
        print(verde(riepilogo) if superati == totale else rosso(riepilogo))
        if superati == totale:
            print("Ottimo! Ricorda che all'esame i test saranno altri: prova anche casi tuoi "
                  "(vedi LEGGIMI.md).")
        return 0 if superati == totale else 1


if __name__ == "__main__":
    sys.exit(main())
