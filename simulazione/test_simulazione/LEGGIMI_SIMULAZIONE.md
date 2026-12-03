# Casi di test per la simulazione d'esame (parte C)

Casi di test pubblici per i sei programmi della simulazione: `cesare1.c`, `cesare2.c`,
`vita1.c`, `vita2.c`, `mazzo.c`, `palindromo.c`. Il test `01` di ogni esercizio è l'esempio del testo; gli altri sono
casi nuovi. **All'esame la correzione userà altri casi di test**: provate anche casi vostri.

## Come si usano

Serve il kit di autoverifica (`verifica.py`). Scompattate questo archivio nella cartella dove
avete i vostri file `.c` e lanciate, per esempio:

```
python3 verifica.py cesare1.c
python3 verifica.py vita2.c
```

Lo script trova da solo la cartella `test_cesare1/`, `test_vita2/`, ... accanto al file.
Se l'avete messa altrove: `python3 verifica.py cesare1.c percorso/test_cesare1`.

## Cosa controllano

| Cartella | Test | Cosa viene controllato |
|---|---|---|
| `test_cesare1` | 6 | l'output: solo la riga cifrata/decifrata. Chiave oltre 26, negativa, lettere minuscole, punteggiatura |
| `test_cesare2` | 5 | il **file scritto** (cartelle `NN.expect/`): i messaggi a schermo sono ammessi e non vengono confrontati. Il test 04 risponde `n` e il 05 usa un file che non esiste: lo script mostra cosa stampate e controlla solo che il programma non vada in crash |
| `test_vita1` | 7 | lo stato finale: blinker, beehive, glider, `G = 0`, un angolo e il bordo sinistro (le celle ai bordi hanno meno vicini: niente "effetto pacman") |
| `test_vita2` | 5 | tutti i `G+1` stati: l'esempio del testo, un glider, due pattern, un pattern i cui zeri coprono un blocco (gli zeri del pattern sovrascrivono), un file inesistente |
| `test_mazzo` | 4 | il **file scritto**: le stesse carte in qualsiasi ordine (`NN.expect_unordered/`) e, per i mazzi da 10 e 40 carte, un ordine diverso da quello di partenza (`NN.differ/`). Anche una carta sola. Lo schermo non viene confrontato |
| `test_palindromo` | 7 | l'output: solo `1` o `0`. Numeri che finiscono con 0, una cifra, prima e ultima cifra uguali ma non palindromo |

I file che il programma deve leggere (il testo da cifrare, i pattern, il mazzo) sono nelle cartelle
`NN.files/` e vengono copiati accanto al programma prima di ogni test.
