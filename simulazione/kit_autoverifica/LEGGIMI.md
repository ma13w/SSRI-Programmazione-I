# Kit di autoverifica per gli esercizi in C

All'esame i vostri programmi in C vengono **compilati ed eseguiti automaticamente** su
alcuni casi di test: il programma riceve un input e si controlla che stampi l'output atteso.
Con questo kit potete fare la stessa cosa a casa, e allenarvi a rispettare il formato di
input e di output richiesto.

## Cosa serve

- **gcc**: su Linux è già installato o si installa con `sudo apt install gcc`; su macOS con
  `xcode-select --install`; su Windows con [MSYS2](https://www.msys2.org) oppure usando WSL.
- **Python 3.8 o successivo**: su Windows scrivete `python` o `py` al posto di `python3`.

## Contenuto

```
verifica.py              lo script che compila e prova il programma
es2.c                    l'esercizio di prova (palindromo), da completare
test_es2/                i test di esempio per es2.c
    01.in   01.out       input dato al programma / output che deve stampare
    02.in   02.out
    ...
esempi/                  due soluzioni SBAGLIATE, per vedere come si presenta un errore
```

## Come si usa

Aprite un terminale nella cartella del kit e scrivete:

```
python3 verifica.py es2.c
```

Lo script:

1. compila `es2.c` con lo **stesso comando dell'esame**: `gcc -std=gnu11 -Wall es2.c -o es2 -lm`;
2. per ogni test della cartella `test_es2/`, esegue il programma dandogli il contenuto di
   `01.in` come se lo scriveste da tastiera, e confronta quello che stampa con `01.out`
   (per usare un'altra cartella: `python3 verifica.py es2.c miei_test`, vedi sotto);
3. stampa `OK` o `FALLITO` per ogni test e, per quelli falliti, mostra l'input,
   l'output atteso e quello del vostro programma.

Prima di scrivere la soluzione, provate lo script sullo scheletro: la funzione restituisce
sempre 0, quindi alcuni test passano e altri no. Poi completate `palindromo` e riprovate.

Provate anche gli esempi sbagliati:

```
python3 verifica.py esempi/es2_con_messaggi.c
python3 verifica.py esempi/es2_prima_ultima.c
```

## Standard input, standard output e redirezione

- **standard input** (stdin) è quello che il programma legge con `scanf`, `fgets`, `getchar`.
  Di solito è la tastiera.
- **standard output** (stdout) è quello che il programma scrive con `printf`, `puts`, `putchar`.
  Di solito è lo schermo.

Il terminale può collegarli a dei file con la **redirezione**, ed è quello che fa la
correzione automatica:

```
gcc -std=gnu11 -Wall es2.c -o es2 -lm
./es2 < test_es2/01.in                 # legge da 01.in invece che dalla tastiera
./es2 < test_es2/01.in > mio.txt       # e scrive in mio.txt invece che sullo schermo
```

(su Windows: `es2.exe < test_es2\01.in`)

## Come viene confrontato l'output

- gli spazi in fondo alle righe e le righe vuote **non** contano;
- tutto il resto **sì**: se l'esercizio dice di stampare solo `1` o `0`, un messaggio come
  `Inserisci un numero:` fa fallire il test, anche se il risultato è giusto. Il computer non sa
  che quella frase è "solo un messaggio".

## Errori frequenti

| Messaggio | Cosa significa |
|---|---|
| `Il programma NON compila` | all'esame un file che non compila non viene corretto. Leggete il **primo** errore |
| `Compila, ma con dei warning` | compila, ma leggete i warning: spesso indicano un errore vero (es. `%d` usato con una stringa) |
| `hai stampato anche altro` | il risultato c'è, ma ci sono messaggi in più da togliere |
| `non termina entro 2 secondi` | ciclo infinito, oppure il programma legge più valori di quelli presenti nell'input |
| `si è interrotto con un errore` | crash: puntatore sbagliato, indice fuori dall'array, divisione per zero... |

## Scrivere i propri casi di test

I test di esempio sono pochi, e **all'esame i test saranno altri**: scrivetene di vostri.
Un caso di test è una coppia di **file di testo** con lo stesso numero:

| File | Contenuto |
|---|---|
| `01.in` | quello che il programma legge dallo standard input, esattamente come lo scrivereste da tastiera (una riga per ogni `Invio`) |
| `01.out` | quello che il programma deve stampare sullo standard output |

Poi `02.in` / `02.out`, `03.in` / `03.out` e così via. Sono normali file di testo: potete
crearli con qualsiasi editor (VS Code, Blocco note, TextEdit in modalità "testo semplice").
Se l'editor aggiunge da solo l'estensione `.txt` va bene lo stesso: `01.in.txt` e
`01.out.txt` vengono riconosciuti.

Esempio per il palindromo: `06.in` contiene `1001`, `06.out` contiene `1`.

### Cartella dei test

Mettete i casi in una cartella e indicatela come secondo argomento:

```
python3 verifica.py es2.c miei_test
```

Se non indicate la cartella, lo script usa `test_es2/` (per `es2.c`), `test_es1/` (per `es1.c`), ...

### File dati

Alcuni esercizi leggono dei file (ad esempio un mazzo di carte `mazzo.txt`, il cui nome
viene scritto nello standard input). Mettete questi file **nella stessa cartella dei test**:
vengono copiati accanto al programma prima di ogni test, e il programma li trova con
`fopen("mazzo.txt", "r")`. Se un file serve solo a un test, mettetelo in una sottocartella
con il numero del test, ad esempio `03.files/mazzo.txt`. Ogni test parte da una cartella
pulita, quindi i file scritti dal programma in un test non restano per il successivo.

```
miei_test/
    01.in        mazzo.txt            <- standard input: il nome del file da leggere...
                 mescolato.txt        <- ...e quello da scrivere
    01.out       (vuoto, se il programma non stampa nulla)
    mazzo.txt    il file dati, disponibile in tutti i test
    02.in
    02.out
    02.files/
        mazzo.txt    un mazzo diverso, solo per il test 02
```

### File scritti dal programma

Se l'esercizio chiede di **scrivere** un file (ad esempio il mazzo mescolato), mettete il file
atteso in una sottocartella `01.expect/` con lo stesso nome che il programma deve usare:

```
miei_test/
    01.in            testo.txt
                     cifrato.txt      <- il nome del file da scrivere
    01.files/
        testo.txt                     <- file letto dal programma
    01.expect/
        cifrato.txt                   <- come deve essere il file scritto
```

Lo script controlla che il programma crei `cifrato.txt` e che il contenuto sia quello atteso
(spazi in fondo alle righe e righe vuote non contano). Se in questo caso non c'è `01.out`,
quello che il programma stampa a schermo non viene confrontato.

Per i programmi con un risultato casuale, come un mazzo mescolato, ci sono due varianti:

| Cartella | Controllo |
|---|---|
| `01.expect_unordered/` | il file scritto deve contenere le stesse righe del file atteso, **in qualsiasi ordine** (ogni riga tante volte quante nel file atteso) |
| `01.differ/` | il file scritto **non** deve essere identico a questo (ad esempio: il mazzo non deve restare nell'ordine di partenza) |

Si possono usare insieme nello stesso test: "stesse carte, ma mescolate".

### Se manca il file .out

Se per un test c'è solo `01.in` (senza `01.out` né `01.expect/`), lo script esegue il
programma e mostra quello che stampa, senza confrontarlo con nulla (`ESEGUITO`): il test
fallisce solo se il programma va in crash o non termina. È utile per vedere come si comporta il programma
su un input nuovo, prima di scrivere l'output atteso.

### Consigli per i casi di test

Pensate ai casi limite: per il palindromo `0`, un numero di una cifra, numeri che finiscono
con 0 (`10`, `100`), numeri con 9 cifre; per un file, un file con un solo elemento, un file
che non esiste (il programma non deve andare in crash).
