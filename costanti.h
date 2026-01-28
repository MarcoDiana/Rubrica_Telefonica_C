/*
 * costanti.h
 *
 *  Created on: 15 ott 2025
 *      Author: MARCO DIANA
 */

#ifndef COSTANTI_H_
#define COSTANTI_H_

// dimensioni
#define LUNGHEZZA_NOME_COGNOME 21 // 20 + terminale, caratteri nome e cognome
#define LUNGHEZZA_QUALIFICA 21 // 20 + terminale
#define LUNGHEZZA_NUMERO_TELEFONO 15 // prefisso + numero + terminale
#define LUNGHEZZA_EMAIL 51 // 100 + terminale
#define LUNGHEZZA_INDIRIZZO 51 // 100 + terminale
#define LUNGHEZZA_INFO 201 // 200 + terminale  ---- consigliato < 1000

#define CAMPI_CONTATTO 7 // numero di campi contatto

#define LUNGHEZZA_RICERCA_NOME (2*LUNGHEZZA_NOME_COGNOME +1)

// formattazione
#define DISTANZA_COGNOME_TELEFONO 10
#define DISTANZA_NOME_COGNOME 4

#define CARATTERI_RIGA 80
#define CARATTERI_COLONNA 24

#define INDENTAZIONE_RICERCA 10
#define INIZIO_RICERCA_NOME 3

#define INDENTAZIONE_LISTA 3

#define INIZIO_SCRITTURA_CAMPI 11

#define COLONNA_RICERCA_NOME 28
#define COLONNA_RICERCA_TELEFONO 32


// testi standard
#define INTESTAZIONE \
"RUBRICA TELEFONICA\n" \
"Per comandi CTRL + H  |  Per uscire ESC\n\n\n"

#define INTESTAZIONE_RICERCA \
"          Nome e Cognome: \n" \
"          Numero di Telefono: \n\n" \
"   cognome                  nome                           telefono\n"



#define COMANDI \
"Elenco comandi:\n" \
"CTRL+A: Aggiungi contatto\n" \
"CTRL+D: Cancella contatto\n" \
"CTRL+E: Modifica contatto\n" \
"ESC: Esci dal programma\n" \
"TAB: Cambia campo di ricerca\n" \
"Freccia SU: Spostati su nella lista contatti\n" \
"Freccia GIU: Spostati giu nella lista contatti\n" \
"Freccia SINISTRA: prossima pagina contatti\n" \
"Freccia DESTRA: pagina precedente contatti\n" \
"INVIO: visualizza tutte le informazioni del contatto \n "



// posizioni inizio interfacce
#define X_INIZIO_LISTA_CONTATTI 3
#define Y_INIZIO_LISTA_CONTATTI 8

#define NUMERO_CONTATTI_PER_PAGINA 12
#define LARGHEZZA_BUFFER 71 // larghezza buffer dell'elenco di contatti, 20 nome + 20 cognome + 14 telefono + 10 distanza cognome telefono + 4 distanza nome cognome
// l'altezza è pari al numero di contatti per pagina

#define Y_MOSTRA_CONTATTO 6 // rigo di inizio delle informazioni del contatto
#define X_MOSTRA_CONTATTO 4 // colonna di inizo scrittura campi contatto


// colori testo

#define COLORE_STANDARD (FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE)
#define GRASSETTO (COLORE_STANDARD | FOREGROUND_INTENSITY | BACKGROUND_INTENSITY)


// codici dei tasti
#define FRECCIA_SU       72
#define FRECCIA_GIU      80
#define FRECCIA_DX       77
#define FRECCIA_SX       75
#define ESC              27
#define TASTO_SPECIALE_1 224
#define TASTO_SPECIALE_2 0
#define CTRL_A           1
#define CTRL_D           4
#define CTRL_E           5
#define CTRL_H           8
#define BACKSPACE        8
#define TAB              9
#define INVIO            13

#endif /* COSTANTI_H_ */
