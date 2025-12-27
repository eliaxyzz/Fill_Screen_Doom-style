# Screen Fill Doom-Style

Un esperimento di visualizzazione algoritmica in C che riproduce l'effetto di dissolvenza dello schermo in stile "Doom" (anni '90).

![Fill screen Doom-style Preview](screenshot.png)

A differenza di un semplice riempimento casuale (`rand()`), questo programma utilizza una **Rete di Feistel crittografica modificata** per generare una permutazione perfetta: ogni pixel dello schermo viene visitato **esattamente una volta**, in un ordine apparentemente caotico ma matematicamente deterministico.

![Status](https://img.shields.io/badge/Status-Completed-success)
![Language](https://img.shields.io/badge/Language-C-blue)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-lightgrey)

## Caratteristiche Principali

* **Permutazione Perfetta:** Utilizza un intero a 16 bit per mappare univocamente ogni pixel. Nessun pixel viene mai colorato due volte.
* **Caos "Puro":** Implementa una Rete di Feistel a **8 Round** con una funzione-F non lineare e uno **scrambling dei bit** finale per eliminare qualsiasi pattern visivo (strisce o blocchi).
* **Rendering Fluido:** Calibrato per disegnare 1 pixel alla volta con un timing preciso (~15 secondi per il riempimento totale).
* **Cross-Platform:** Funziona su Windows (tramite API `windows.h` per il Virtual Terminal) e su Linux/macOS (ANSI standard).
* **Grafica ANSI:** Disegna una "finestra" virtuale 40x20 con bordo e sfondo nero direttamente nel terminale.

## Come Funziona

Il cuore del programma non è un semplice generatore random, ma una struttura crittografica:

1.  **Spazio di Input:** Iteriamo un contatore `i` da 0 a 65535.
2.  **Feistel Network (8 Round):**
    * L'input viene diviso in due metà (Left e Right).
    * Per 8 volte, una metà viene modificata usando l'altra metà e una funzione caotica `F(x)`.
    * `F(x)` usa moltiplicazioni per numeri primi e operazioni XOR/Shift per massimizzare la "confusione".
3.  **Bit Scrambling:** L'output della rete viene "mischiato" scambiando il byte alto con quello basso (`(hash >> 8) | (hash << 8)`). Questo distrugge la linearità spaziale, impedendo che numeri vicini in input finiscano vicini sullo schermo.
4.  **Rejection Sampling:** Se il numero generato corrisponde a una coordinata valida (0-799), il pixel viene disegnato. Altrimenti, viene scartato istantaneamente.

## 🛠 Compilazione ed Esecuzione

### Prerequisiti
* Compilatore GCC o Clang.
* Terminale moderno (Windows Terminal, PowerShell, CMD aggiornato, Bash).

### Windows (MinGW)
```bash
gcc main.c -o main.exe
main.exe
```
