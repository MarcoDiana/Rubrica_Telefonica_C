/*
 * tasti.c
 *
 *  Created on: 15 ott 2025
 *      Author: MARCO DIANA
 */


#include "tasti.h"

#include "record.h"
#include <stdio.h>
#include <windows.h>
#include "operazioni_schermo.h"
#include <conio.h>

// FRECCE


/***********************************************
* FUNZIONE: void gestione_frecce(               *
*     int tasto,                                *
*     contatto **contatto_evidenziato,          *
*     contatto **inizio_pagina_contatto,        *
*     contatto **fine_pagina_contatto,          *
*     contatto *inizio_lista_contatto,          *
*     cercato **cercato_evidenziato,            *
*     cercato **inizio_pagina_cercato,          *
*     cercato **fine_pagina_cercato,            *
*     cercato *inizio_lista_cercato)            *
*                                               *
* DESCRIZIONE: Gestisce i tasti freccia per     *
* lo scorrimento e il cambio pagina dei contatti*
* o dei risultati cercati.                      *
*                                               *
* ARGOMENTI:                                    *
* int tasto: codice del tasto premuto           *
* contatto **contatto_evidenziato: contatto att.*
* contatto **inizio_pagina_contatto: primo elem.*
* contatto **fine_pagina_contatto: ultimo elem. *
* contatto *inizio_lista_contatto: lista contatti*
* cercato **cercato_evidenziato: cercato attivo *
* cercato **inizio_pagina_cercato: primo elem.  *
* cercato **fine_pagina_cercato: ultimo elem.   *
* cercato *inizio_lista_cercato: lista cercati  *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/02 - Versione 3                       *
***********************************************/
void gestione_frecce(int tasto,
                    contatto ** contatto_evidenziato,
                    contatto ** inizio_pagina_contatto,
                    contatto ** fine_pagina_contatto,
                    contatto * inizio_lista_contatto,
                    cercato ** cercato_evidenziato,
                    cercato ** inizio_pagina_cercato,
                    cercato ** fine_pagina_cercato,
                    cercato * inizio_lista_cercato) {
    // freccia su - muoviti su nella lista contatti
    if (tasto == FRECCIA_SU)
        scorri_contatti(-1, contatto_evidenziato, inizio_pagina_contatto, fine_pagina_contatto, inizio_lista_contatto,
                            cercato_evidenziato, inizio_pagina_cercato, fine_pagina_cercato, inizio_lista_cercato);

    // freccia giù - muoviti giù nella lista contatti
    else if (tasto == FRECCIA_GIU)
        scorri_contatti(1,contatto_evidenziato, inizio_pagina_contatto, fine_pagina_contatto, inizio_lista_contatto,
                            cercato_evidenziato, inizio_pagina_cercato, fine_pagina_cercato, inizio_lista_cercato);

    // freccia sinistra - pagina precedente
    else if (tasto == FRECCIA_SX)
        cambia_pagina(-1, contatto_evidenziato, inizio_pagina_contatto, fine_pagina_contatto, inizio_lista_contatto,
                            cercato_evidenziato, inizio_pagina_cercato, fine_pagina_cercato, inizio_lista_cercato);

    // freccia destra - pagina successiva
    else if (tasto == FRECCIA_DX)
        cambia_pagina(1, contatto_evidenziato, inizio_pagina_contatto, fine_pagina_contatto, inizio_lista_contatto,
                            cercato_evidenziato, inizio_pagina_cercato, fine_pagina_cercato, inizio_lista_cercato);
}



/***********************************************
* FUNZIONE: void scorri_contatti(               *
*     int direzione,                            *
*     contatto **contatto_evidenziato,          *
*     contatto **inizio_pagina_contatto,        *
*     contatto **fine_pagina_contatto,          *
*     contatto *inizio_lista_contatto,          *
*     cercato **cercato_evidenziato,            *
*     cercato **inizio_pagina_cercato,          *
*     cercato **fine_pagina_cercato,            *
*     cercato *inizio_lista_cercato)            *
*                                               *
* DESCRIZIONE: Scorre la lista dei contatti o   *
* dei risultati cercati nella direzione indicata*
* aggiornando l'elemento evidenziato o la pagina*
* corrente.                                     *
*                                               *
* ARGOMENTI:                                    *
* int direzione: -1 per su, +1 per giù          *
* contatto **contatto_evidenziato: contatto att.*
* contatto **inizio_pagina_contatto: primo elem.*
* contatto **fine_pagina_contatto: ultimo elem. *
* contatto *inizio_lista_contatto: lista contatti*
* cercato **cercato_evidenziato: cercato attivo *
* cercato **inizio_pagina_cercato: primo elem.  *
* cercato **fine_pagina_cercato: ultimo elem.   *
* cercato *inizio_lista_cercato: lista cercati  *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/05 - Versione 4                       *
***********************************************/
void scorri_contatti(int direzione,
                     contatto **contatto_evidenziato,
                     contatto **inizio_pagina_contatto,
                     contatto **fine_pagina_contatto,
                     contatto *inizio_lista_contatto,
                     cercato **cercato_evidenziato,
                     cercato **inizio_pagina_cercato,
                     cercato **fine_pagina_cercato,
                     cercato *inizio_lista_cercato)
{
    if (inizio_lista_cercato)
    {
        if (   (*cercato_evidenziato == *inizio_pagina_cercato && direzione == 1)
            || (*cercato_evidenziato == *fine_pagina_cercato && direzione == -1)
            || (*cercato_evidenziato != *inizio_pagina_cercato && *cercato_evidenziato != *fine_pagina_cercato))
        {
            if (direzione == 1)
                *cercato_evidenziato = leggi_next_cercato(*cercato_evidenziato);
            else
                *cercato_evidenziato = leggi_prev_cercato(*cercato_evidenziato);
        }
        else
        {
            cambia_pagina(direzione,
                          contatto_evidenziato, inizio_pagina_contatto, fine_pagina_contatto, inizio_lista_contatto,
                          cercato_evidenziato, inizio_pagina_cercato, fine_pagina_cercato, inizio_lista_cercato);
        }
    }
    else
    {
        if (   (*contatto_evidenziato == *inizio_pagina_contatto && direzione == 1)
            || (*contatto_evidenziato == *fine_pagina_contatto && direzione == -1)
            || (*contatto_evidenziato != *inizio_pagina_contatto && *contatto_evidenziato != *fine_pagina_contatto))
        {
            if (direzione == 1)
                *contatto_evidenziato = leggi_next_contatto(*contatto_evidenziato);
            else
                *contatto_evidenziato = leggi_prev_contatto(*contatto_evidenziato);
        }
        else
        {
            cambia_pagina(direzione,
                          contatto_evidenziato, inizio_pagina_contatto, fine_pagina_contatto, inizio_lista_contatto,
                          cercato_evidenziato, inizio_pagina_cercato, fine_pagina_cercato, inizio_lista_cercato);
        }
    }
}



/***********************************************
* FUNZIONE: void cambia_pagina(                 *
*     int direzione,                            *
*     contatto **contatto_evidenziato,          *
*     contatto **inizio_pagina_contatto,        *
*     contatto **fine_pagina_contatto,          *
*     contatto *inizio_lista_contatto,          *
*     cercato **cercato_evidenziato,            *
*     cercato **inizio_pagina_cercato,          *
*     cercato **fine_pagina_cercato,            *
*     cercato *inizio_lista_cercato)            *
*                                               *
* DESCRIZIONE: Cambia la pagina visualizzata    *
* nella lista dei contatti o dei cercati,       *
* aggiornando gli estremi e l'evidenziato.      *
*                                               *
* ARGOMENTI:                                    *
* int direzione: -1 per indietro, +1 per avanti *
* contatto **contatto_evidenziato: contatto att.*
* contatto **inizio_pagina_contatto: primo elem.*
* contatto **fine_pagina_contatto: ultimo elem. *
* contatto *inizio_lista_contatto: lista contatti*
* cercato **cercato_evidenziato: cercato attivo *
* cercato **inizio_pagina_cercato: primo elem.  *
* cercato **fine_pagina_cercato: ultimo elem.   *
* cercato *inizio_lista_cercato: lista cercati  *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/03 - Versione 5                       *
***********************************************/
void cambia_pagina(int direzione,
                   contatto **contatto_evidenziato,
                   contatto **inizio_pagina_contatto,
                   contatto **fine_pagina_contatto,
                   contatto *inizio_lista_contatto,
                   cercato **cercato_evidenziato,
                   cercato **inizio_pagina_cercato,
                   cercato **fine_pagina_cercato,
                   cercato *inizio_lista_cercato)
{
    int i;

    if (inizio_lista_cercato) {
        if (direzione == 1) { // AVANTI
            i = 0;
            while (i < NUMERO_CONTATTI_PER_PAGINA &&
                   leggi_next_cercato(*fine_pagina_cercato) != inizio_lista_cercato) {
                *inizio_pagina_cercato = leggi_next_cercato(*inizio_pagina_cercato);
                i++;
            }
        }
        else if (direzione == -1) { // INDIETRO
            i = 0;
            while (i < NUMERO_CONTATTI_PER_PAGINA &&
                   *inizio_pagina_cercato != inizio_lista_cercato) {
                *inizio_pagina_cercato = leggi_prev_cercato(*inizio_pagina_cercato);
                i++;
            }
            if (*inizio_pagina_cercato == inizio_lista_cercato)
                *inizio_pagina_cercato = inizio_lista_cercato;
        }

        // Calcolo nuova fine pagina
        *fine_pagina_cercato = *inizio_pagina_cercato;
        i = 0;
        while (i < NUMERO_CONTATTI_PER_PAGINA &&
               leggi_next_cercato(*fine_pagina_cercato) != inizio_lista_cercato) {
            *fine_pagina_cercato = leggi_next_cercato(*fine_pagina_cercato);
            i++;
        }

        *cercato_evidenziato = *inizio_pagina_cercato;
    }
    else {
        if (direzione == 1) { // AVANTI
            i = 0;
            while (i < NUMERO_CONTATTI_PER_PAGINA &&
                   leggi_next_contatto(*fine_pagina_contatto) != inizio_lista_contatto) {
                *inizio_pagina_contatto = leggi_next_contatto(*inizio_pagina_contatto);
                i++;
            }
        }
        else if (direzione == -1) { // INDIETRO
            i = 0;
            while (i < NUMERO_CONTATTI_PER_PAGINA &&
                   *inizio_pagina_contatto != inizio_lista_contatto) {
                *inizio_pagina_contatto = leggi_prev_contatto(*inizio_pagina_contatto);
                i++;
            }
            if (*inizio_pagina_contatto == inizio_lista_contatto)
                *inizio_pagina_contatto = inizio_lista_contatto;
        }

        // Calcolo nuova fine pagina
        *fine_pagina_contatto = *inizio_pagina_contatto;
        i = 0;
        while (i < NUMERO_CONTATTI_PER_PAGINA &&
               leggi_next_contatto(*fine_pagina_contatto) != inizio_lista_contatto) {
            *fine_pagina_contatto = leggi_next_contatto(*fine_pagina_contatto);
            i++;
        }

        *contatto_evidenziato = *inizio_pagina_contatto;
    }
}



/***********************************************
* FUNZIONE: void gestione_tasti_ctrl(           *
*     int tasto,                                *
*     contatto **inizio_lista_contatto,         *
*     contatto **contatto_evidenziato,          *
*     cercato **inizio_lista_cercato,           *
*     cercato **cercato_evidenziato,            *
*     contatto **inizio_pagina_contatto,        *
*     contatto **fine_pagina_contatto,          *
*     cercato **inizio_pagina_cercato,          *
*     cercato **fine_pagina_cercato)            *
*                                               *
* DESCRIZIONE: Gestisce i comandi da tastiera   *
* con CTRL premuto, come aggiunta, modifica,    *
* cancellazione o visualizzazione comandi.      *
*                                               *
* ARGOMENTI:                                    *
* int tasto: codice del tasto premuto           *
* contatto **inizio_lista_contatto: lista cont. *
* contatto **contatto_evidenziato: contatto att.*
* cercato **inizio_lista_cercato: lista cercati *
* cercato **cercato_evidenziato: cercato attivo *
* contatto **inizio_pagina_contatto: primo elem.*
* contatto **fine_pagina_contatto: ultimo elem. *
* cercato **inizio_pagina_cercato: primo elem.  *
* cercato **fine_pagina_cercato: ultimo elem.   *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/06 - Versione 4                       *
***********************************************/
void gestione_tasti_ctrl(int tasto,
                         contatto **inizio_lista_contatto,
                         contatto **contatto_evidenziato,
                         cercato **inizio_lista_cercato,
                         cercato **cercato_evidenziato,
                         contatto **inizio_pagina_contatto,
                         contatto **fine_pagina_contatto,
                         cercato **inizio_pagina_cercato,
                         cercato **fine_pagina_cercato)
{
    contatto *modificato = NULL;

    // aggiungi contatto ctrl+a
    if (tasto == CTRL_A) {
        gotoxy(0,0);
        CentraSchermo("\n\n\n\nAGGIUNGI CONTATTO\nUSA LE FRECCE PER MUOVERTI TRA I CAMPI\nPREMI INVIO PER CONCLUDERE");
        aggiungi_contatto(inizio_lista_contatto);
        aggiorna_pagina(*inizio_lista_contatto, inizio_pagina_contatto, fine_pagina_contatto);
    }

    // cancella contatto ctrl+d
    if (tasto == CTRL_D) {
        if (*cercato_evidenziato) {
            contatto *da_cancellare = leggi_contatto_cercato(*cercato_evidenziato);

            // cancella dalla lista principale
            cancella_contatto(&da_cancellare, inizio_lista_contatto, inizio_pagina_contatto, fine_pagina_contatto);

            // rimuovi dalla lista filtrata
            elimina_ricercato(inizio_lista_cercato, cercato_evidenziato, da_cancellare);

            // aggiorna pagina filtrata
            aggiorna_pagina_cercato(*inizio_lista_cercato,
                        inizio_pagina_cercato,
                        fine_pagina_cercato,
                        cercato_evidenziato);
        }
        else if (*contatto_evidenziato) {
            cancella_contatto(contatto_evidenziato, inizio_lista_contatto, inizio_pagina_contatto, fine_pagina_contatto);
            aggiorna_pagina(*inizio_lista_contatto, inizio_pagina_contatto, fine_pagina_contatto);
        }
    }

    // modifica contatto ctrl+e
    if (tasto == CTRL_E) {
        gotoxy(0,0);
        CentraSchermo("\n\n\n\nMODIFICA CONTATTO\nUSA LE FRECCE PER MUOVERTI TRA I CAMPI\nPREMI INVIO PER CONCLUDERE");
        if (*cercato_evidenziato)
            *contatto_evidenziato = leggi_contatto_cercato(*cercato_evidenziato);

        inizializza_contatto(&modificato);
        modificato = *contatto_evidenziato;
        modifica_contatto(modificato, *inizio_lista_contatto);

        scrivi_next_contatto(leggi_prev_contatto(*contatto_evidenziato), leggi_next_contatto(*contatto_evidenziato));
        scrivi_prev_contatto(leggi_next_contatto(*contatto_evidenziato), leggi_prev_contatto(*contatto_evidenziato));
        inserisci_contatto_lista(modificato, inizio_lista_contatto);

        // riallinea pagina principale e filtrata
        aggiorna_pagina(*inizio_lista_contatto, inizio_pagina_contatto, fine_pagina_contatto);
        if (*inizio_lista_cercato)
            aggiorna_pagina_cercato(*inizio_lista_cercato,
                        inizio_pagina_cercato,
                        fine_pagina_cercato,
                        cercato_evidenziato);

        *contatto_evidenziato = *inizio_lista_contatto;
    }

    // elenco comandi ctrl+h
    if (tasto == CTRL_H) {
        CentraSchermo(COMANDI);
        system("pause");
    }
}



/***********************************************
* FUNZIONE: void gestione_backspace(            *
*     char *stringa)                            *
*                                               *
* DESCRIZIONE: Cancella l'ultimo carattere      *
* dalla stringa di input e aggiorna il cursore  *
* nella console per riflettere la modifica.     *
*                                               *
* ARGOMENTI:                                    *
* char *stringa: stringa da modificare          *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/04 - Versione 3                       *
***********************************************/
void gestione_backspace(char * stringa) {
    CONSOLE_SCREEN_BUFFER_INFO info; // informazioni della consolre
    COORD cursore; // la poszione del cursore
    HANDLE console;

    // se la lunghezza è diversa da 0 cancello a schermo il carattere e dal buffer di ricerca
    if(strlen(stringa) > 0){
        stringa[strlen(stringa)-1] = '\0'; // cancello l'ultimo carattere

        console = GetStdHandle(STD_OUTPUT_HANDLE); // su che console ci troviamo
        GetConsoleScreenBufferInfo(console, &info);
        cursore  = info.dwCursorPosition;

        cursore.X --;
        SetConsoleCursorPosition(console, cursore);
        putchar(' ');

        SetConsoleCursorPosition(console, cursore);
    }

}


/***********************************************
* FUNZIONE: void gestione_inserimento(          *
*     char *stringa,                            *
*     char carattere,                           *
*     int limite)                               *
*                                               *
* DESCRIZIONE: Inserisce un carattere alla fine *
* della stringa se non è stato raggiunto il     *
* limite massimo, e lo stampa a video.          *
*                                               *
* ARGOMENTI:                                    *
* char *stringa: stringa da modificare          *
* char carattere: carattere da inserire         *
* int limite: lunghezza massima consentita      *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/01 - Versione 3                       *
***********************************************/
void gestione_inserimento(char *stringa, char carattere, int limite) {
    // Aggiungi il carattere in memoria
    int len;
    len = strlen(stringa);

    if (len < limite -1) {
        // Aggiungi il carattere in memoria
        stringa[len] = carattere;
        stringa[len + 1] = '\0';

        putchar(carattere);

    }
}



/***********************************************
* FUNZIONE: void aggiorna_pagina(               *
*     contatto *inizio_lista,                   *
*     contatto **inizio_pagina,                 *
*     contatto **fine_pagina)                   *
*                                               *
* DESCRIZIONE: Aggiorna i puntatori di inizio e *
* fine pagina per la visualizzazione dei contatti*
* a partire dalla lista principale.             *
*                                               *
* ARGOMENTI:                                    *
* contatto *inizio_lista: lista dei contatti    *
* contatto **inizio_pagina: primo contatto vis. *
* contatto **fine_pagina: ultimo contatto vis.  *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/02 - Versione 4                       *
***********************************************/
void aggiorna_pagina(contatto *inizio_lista,
                     contatto **inizio_pagina,
                     contatto **fine_pagina) {
    contatto *scorri;
    int i;

    if (inizio_lista == NULL) {
        *inizio_pagina = NULL;
        *fine_pagina = NULL;
    } else {
        if (*inizio_pagina == NULL)
            *inizio_pagina = inizio_lista;

        *fine_pagina = *inizio_pagina;
        i = 0;
        while (i < NUMERO_CONTATTI_PER_PAGINA &&
               leggi_next_contatto(*fine_pagina) != inizio_lista) {
            *fine_pagina = leggi_next_contatto(*fine_pagina);
            i++;
        }
    }
}




/***********************************************
* FUNZIONE: void aggiorna_pagina_cercato(       *
*     cercato *inizio_lista_cercato,            *
*     cercato **inizio_pagina_cercato,          *
*     cercato **fine_pagina_cercato,            *
*     cercato **cercato_evidenziato)            *
*                                               *
* DESCRIZIONE: Aggiorna i puntatori di inizio e *
* fine pagina per la lista dei risultati        *
* cercati, e imposta l'elemento evidenziato.    *
*                                               *
* ARGOMENTI:                                    *
* cercato *inizio_lista_cercato: lista cercati  *
* cercato **inizio_pagina_cercato: primo elem.  *
* cercato **fine_pagina_cercato: ultimo elem.   *
* cercato **cercato_evidenziato: nodo attivo    *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/05 - Versione 3                       *
***********************************************/
void aggiorna_pagina_cercato(cercato *inizio_lista_cercato,
                             cercato **inizio_pagina_cercato,
                             cercato **fine_pagina_cercato,
                             cercato **cercato_evidenziato)
{
    int i;

    if (inizio_lista_cercato == NULL) {
        *inizio_pagina_cercato = NULL;
        *fine_pagina_cercato = NULL;
        *cercato_evidenziato = NULL;
    } else {
        if (*inizio_pagina_cercato == NULL)
            *inizio_pagina_cercato = inizio_lista_cercato;

        if (*cercato_evidenziato == NULL)
            *cercato_evidenziato = *inizio_pagina_cercato;

        // ricostruzione fine pagina
        *fine_pagina_cercato = *inizio_pagina_cercato;
        i = 0;
        while (i < NUMERO_CONTATTI_PER_PAGINA &&
               leggi_next_cercato(*fine_pagina_cercato) != inizio_lista_cercato)
        {
            *fine_pagina_cercato = leggi_next_cercato(*fine_pagina_cercato);
            i++;
        }
    }
}




