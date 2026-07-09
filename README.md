# Rubrica in C

Un programma gestionale per una rubrica contatti da riga di comando implementato in linguaggio C.

## Struttura del Progetto

Il progetto utilizza un'organizzazione standard:
- `src/`: Contiene i file sorgente `.c`.
- `include/`: Contiene i file header `.h`.

## Compilazione

Il progetto utilizza CMake per una compilazione multipiattaforma.

1. Crea la cartella di build e configura il progetto:
   ```bash
   cmake -S . -B build
   ```
2. Compila i file sorgente:
   ```bash
   cmake --build build
   ```

## Esecuzione

Dopo aver compilato, esegui il programma con:

```bash
./build/rubrica
```
*(Su Windows: `./build/Debug/rubrica.exe` a seconda del generatore CMake).*

## Licenza

Questo progetto è distribuito sotto la licenza MIT. Vedi il file `LICENSE` per maggiori dettagli.
