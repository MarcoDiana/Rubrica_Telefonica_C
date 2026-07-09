/*
 * record.c
 *
 *  Created on: 15 ott 2025
 *      Author: MARCO DIANA
 */


#include "record.h"
#include <windows.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>
#include "tasti.h"
#include "operazioni_schermo.h"
#include "caricamento_salvataggio.h"


// INIZIALIZZAZIONI

/************************************************
* FUNZIONE: void inizializza_contatto(          *
*           contatto **c)                       *
*                                               *
* DESCRIZIONE: Alloca e inizializza un nuovo    *
* contatto impostando campi e puntatori a NULL. *
*                                               *
* RITORNO: Nessuno                              *
 * 												*
 * MODIFICHE:                                   *
 * 2025/11/01 - Versione 2                      *
 ***********************************************/
void inizializza_contatto(contatto ** c) {
    *c = malloc(sizeof(contatto));
    if(*c){
        scrivi_next_contatto(*c, NULL);
        scrivi_prev_contatto(*c, NULL);
        scrivi_nome_contatto(*c, "");
        scrivi_cognome_contatto(*c, "");
        scrivi_qualifica_contatto(*c, "");
        scrivi_telefono_contatto(*c, "");
        scrivi_indirizzo_contatto(*c, "");
        scrivi_email_contatto(*c, "");
        scrivi_info_contatto(*c, "");
    }
}



/************************************************
* FUNZIONE: void inizializza_cercato(           *
*           cercato **c)                        *
*                                               *
* DESCRIZIONE: Alloca e inizializza un nuovo    *
* elemento della lista cercato.                 *
*                                               *
* RITORNO: Nessuno                              *
 * 												*
 * MODIFICHE:                                   *
 * 2025/11/01 - Versione 2                      *
 ***********************************************/
void inizializza_cercato( cercato ** c) {
    *c = malloc(sizeof(cercato));
    if (*c){
    scrivi_contatto_cercato(*c, NULL);
    scrivi_next_cercato(*c, NULL);
    scrivi_prev_cercato(*c, NULL);
    }
}


/************************************************
* FUNZIONE: void elimina_ricerca(               *
*           cercato **lista)                    *
*                                               *
* DESCRIZIONE: Elimina e dealloca tutti gli     *
* elementi della lista cercato.                 *
*                                               *
* RITORNO: Nessuno                              *
 * 												*
 * MODIFICHE:                                   *
 * 2025/11/01 - Versione 2                      *
 ***********************************************/
void elimina_ricerca(cercato **lista) {
    // --- DICHIARAZIONI ---
    cercato *attuale;
    cercato *successivo;
    cercato *inizio;

    // --- INIZIALIZZAZIONI ---
    attuale = NULL;
    successivo = NULL;
    inizio = NULL;

    if (lista != NULL && *lista != NULL) {
        inizio = *lista;
        attuale = inizio;

        do {
            successivo = leggi_next_cercato(attuale);
            free(attuale);
            attuale = successivo;
        } while (attuale != inizio);

        // --- AZZERAMENTO PUNTATORE PRINCIPALE ---
        *lista = NULL;
    }
}


// OPERAZIONI SULLA LISTA DEI CONTATTI

/************************************************
* FUNZIONE: void inserisci_contatto_lista(      *
*           contatto *aggiungere,               *
*           contatto **inizio)                  *
*                                               *
* DESCRIZIONE: Inserisce un contatto nella      *
* lista ordinata per cognome.                   *
*                                               *
* RITORNO: Nessuno                              *
 * 												*
 * MODIFICHE:                                   *
 * 2025/11/01 - Versione 2                      *
 ***********************************************/
void inserisci_contatto_lista(contatto *aggiungere, contatto **inizio) {
    contatto *corr;
    contatto *prev;
    contatto *ultimo;
    int trovato;

    // --- CONTROLLO VALIDITÀ ---
    if (aggiungere != NULL && inizio != NULL) {

        // --- LISTA VUOTA ---
        if (*inizio == NULL) {
            scrivi_next_contatto(aggiungere, aggiungere);
            scrivi_prev_contatto(aggiungere, aggiungere);
            *inizio = aggiungere;
        } else {
            corr = *inizio;
            prev = NULL;
            trovato = 0;

            // --- RICERCA POSIZIONE ---
            do {
                if (_stricmp(leggi_cognome_contatto(aggiungere), leggi_cognome_contatto(corr)) < 0 && !trovato) {
                    trovato = 1;
                } else if (!trovato) {
                    prev = corr;
                    corr = leggi_next_contatto(corr);
                }
            } while (corr != *inizio && !trovato);

            // --- INSERIMENTO ---
            if (prev == NULL) {
                // inserimento in testa
                ultimo = leggi_prev_contatto(*inizio);

                scrivi_next_contatto(ultimo, aggiungere);
                scrivi_prev_contatto(aggiungere, ultimo);
                scrivi_next_contatto(aggiungere, *inizio);
                scrivi_prev_contatto(*inizio, aggiungere);

                *inizio = aggiungere;
            } else {
                // inserimento in mezzo o in coda
                scrivi_next_contatto(prev, aggiungere);
                scrivi_prev_contatto(aggiungere, prev);
                scrivi_next_contatto(aggiungere, corr);
                scrivi_prev_contatto(corr, aggiungere);
            }
        }
    }
}



/************************************************
* FUNZIONE: void aggiungi_contatto(             *
*           contatto **inizio)                  *
*                                               *
* DESCRIZIONE: Crea e aggiunge un contatto      *
* alla lista, aggiornando anche il file.        *
*                                               *
* RITORNO: Nessuno                              *
 * 												*
 * MODIFICHE:                                   *
 * 2025/11/01 - Versione 2                      *
 ***********************************************/
void aggiungi_contatto(contatto ** inizio) {
    contatto * aggiungere;
    contatto * prev;
    contatto * next;

    inizializza_contatto(&aggiungere);

    modifica_contatto(aggiungere, *inizio);


    if (inizio == NULL)
        // Lista vuota: il nuovo nodo punta a sé stesso
        *inizio = aggiungere;

    inserisci_contatto_lista(aggiungere, inizio);
    salvataggio(*inizio);

}



/************************************************
* FUNZIONE: void cancella_contatto(             *
*           contatto **c,                       *
*           contatto **inizio_lista,            *
*           contatto **inizio_pagina,           *
*           contatto **fine_pagina)             *
*                                               *
* DESCRIZIONE: Cancella un contatto dalla lista *
* e aggiorna i puntatori di pagina.             *
*                                               *
* RITORNO: Nessuno                              *
 * 												*
 * MODIFICHE:                                   *
 * 2025/11/01 - Versione 2                      *
 ***********************************************/
void cancella_contatto(contatto **c,
                       contatto **inizio_lista,
                       contatto **inizio_pagina,
                       contatto **fine_pagina) {
    contatto *prev;
    contatto *next;
    contatto *nuovo_evidenziato;
    int unico;

    prev = NULL;
    next = NULL;
    unico = 0;
    nuovo_evidenziato = NULL;

    if (*c != NULL && inizio_lista != NULL && *inizio_lista != NULL) {

        prev = leggi_prev_contatto(*c);
        next = leggi_next_contatto(*c);

        // unico elemento
        if (*c == prev && *c == next)
            unico = 1;

        if (!unico) {
            scrivi_next_contatto(prev, next);
            scrivi_prev_contatto(next, prev);

            // aggiornamento testa
            if (*c == *inizio_lista)
                *inizio_lista = next;

            // scelta nuovo evidenziato
            if (next != NULL && next != *c)
                nuovo_evidenziato = next;
            else
                nuovo_evidenziato = prev;

            if (inizio_pagina && *c == *inizio_pagina)
                *inizio_pagina = nuovo_evidenziato;

            if (fine_pagina && *c == *fine_pagina)
                *fine_pagina = leggi_prev_contatto(*inizio_pagina);
        } else {
            *inizio_lista = NULL;
            if (inizio_pagina) *inizio_pagina = NULL;
            if (fine_pagina) *fine_pagina = NULL;
        }

        // dealloca dopo aggiornamenti
        free(*c);

        *c = nuovo_evidenziato;
    }
    salvataggio(*inizio_lista);
}



/************************************************
* FUNZIONE: void modifica_contatto(             *
*           contatto *c,                        *
*           contatto *inizio_lista)             *
*                                               *
* DESCRIZIONE: Permette di modificare i campi   *
* di un contatto tramite input da tastiera.     *
*                                               *
* RITORNO: Nessuno                              *
 * 												*
 * MODIFICHE:                                   *
 * 2025/11/01 - Versione 2                      *
 ***********************************************/
void modifica_contatto(contatto *c, contatto * inizio_lista) {
    // --- DICHIARAZIONI ---
    int tasto;
    int campo;
    int i;
    char *campi[CAMPI_CONTATTO];
    char *contenuti[CAMPI_CONTATTO];
    int lunghezze_massime[CAMPI_CONTATTO];
    int inserimento_valido;

    // --- INIZIALIZZAZIONI ---
    tasto = 0;
    campo = 0;
    inserimento_valido = 0;

    campi[0] = "Nome: ";
    campi[1] = "Cognome: ";
    campi[2] = "Qualifica: ";
    campi[3] = "Telefono: ";
    campi[4] = "Email: ";
    campi[5] = "Indirizzo: ";
    campi[6] = "Info: ";

    contenuti[0] = leggi_nome_contatto(c);
    contenuti[1] = leggi_cognome_contatto(c);
    contenuti[2] = leggi_qualifica_contatto(c);
    contenuti[3] = leggi_telefono_contatto(c);
    contenuti[4] = leggi_email_contatto(c);
    contenuti[5] = leggi_indirizzo_contatto(c);
    contenuti[6] = leggi_info_contatto(c);

    lunghezze_massime[0] = LUNGHEZZA_NOME_COGNOME;
    lunghezze_massime[1] = LUNGHEZZA_NOME_COGNOME;
    lunghezze_massime[2] = LUNGHEZZA_QUALIFICA;
    lunghezze_massime[3] = LUNGHEZZA_NUMERO_TELEFONO;
    lunghezze_massime[4] = LUNGHEZZA_EMAIL;
    lunghezze_massime[5] = LUNGHEZZA_INDIRIZZO;
    lunghezze_massime[6] = LUNGHEZZA_INFO;

    mostra_contatto(c);
    gotoxy(strlen(campi[campo]) + strlen(contenuti[campo]) + X_MOSTRA_CONTATTO,
                   Y_MOSTRA_CONTATTO + campo);

    // --- CICLO DI MODIFICA ---
    while (tasto != INVIO) {
        tasto = _getch();

        // --- GESTIONE FRECCE ---
        if (tasto == TASTO_SPECIALE_1 || tasto == TASTO_SPECIALE_2) {
            tasto = _getch();
            if (tasto == FRECCIA_SU) {
                if (campo > 0) campo--;
                else campo = CAMPI_CONTATTO - 1;
            } else if (tasto == FRECCIA_GIU) {
                if (campo < CAMPI_CONTATTO - 1) campo++;
                else campo = 0;
            }

            // posiziona cursore
            gotoxy(strlen(campi[campo]) + strlen(contenuti[campo]) + X_MOSTRA_CONTATTO,
                   Y_MOSTRA_CONTATTO + campo);

        } else {
            // --- GESTIONE CARATTERI ---
            inserimento_valido = 0;
            if ((tasto >= 32 && tasto <= 126)) // caratteri stampabili
                inserimento_valido = 1;

            if (inserimento_valido)
                gestione_inserimento(contenuti[campo], tasto, lunghezze_massime[campo]);
            else if (tasto == BACKSPACE)
                gestione_backspace(contenuti[campo]);
        }
    }
    salvataggio(inizio_lista);
}


// OPERAZIONI SULLA LISTA CERCATO
/*******************************************************
 * FUNZIONE: void elimina_ricercato(                   *
 *     cercato **inizio_lista_cercato,                 *
 *     cercato **cercato_evidenziato,                  *
 *     contatto *da_cancellare)                        *
 *                                                     *
 * DESCRIZIONE: Elimina dalla lista dei risultati      *
 * cercati il nodo corrispondente al contatto da       *
 * cancellare, aggiornando i puntatori e liberando     *
 * la memoria.                                         *
 *                                                     *
 * RITORNO: Nessuno                                    *
 * 													   *
 * MODIFICHE:                                          *
 * 2025/11/01 - Versione 2                             *
 *******************************************************/
void elimina_ricercato(cercato **inizio_lista_cercato, cercato **cercato_evidenziato, contatto *da_cancellare)
{
    cercato *prev = NULL;
    cercato *curr = *inizio_lista_cercato;

    if (curr == NULL) return;

    do {
        if (leggi_contatto_cercato(curr) == da_cancellare) {
            if (prev != NULL)
                scrivi_next_cercato(prev, leggi_next_cercato(curr));
            else
                *inizio_lista_cercato = leggi_next_cercato(curr);

            if (*cercato_evidenziato == curr)
                *cercato_evidenziato = leggi_next_cercato(curr);

            free(curr);
            return;
        }
        prev = curr;
        curr = leggi_next_cercato(curr);
    } while (curr != *inizio_lista_cercato);
}



/* FUNZIONI DI ACCESSO */

/***********************************************
* FUNZIONE: char *leggi_nome_contatto(          *
*     const contatto *c)                        *
*                                               *
* DESCRIZIONE: Restituisce il nome del contatto *
* se presente, altrimenti NULL.                 *
*                                               *
* ARGOMENTI:                                    *
* const contatto *c: puntatore al contatto      *
* da cui leggere il nome                        *
*                                               *
* RITORNO: Puntatore a stringa o NULL           *
*                                               *
* MODIFICHE:                                    *
* 2025/11/01 - Versione 2                       *
***********************************************/

char *leggi_nome_contatto(const contatto *c) {
    char *res;
    res = NULL;
    if (c) res = (char *) c->nome;
    return res;
}


/***********************************************
* FUNZIONE: void scrivi_nome_contatto(          *
*     contatto *c,                              *
*     const char *nome)                         *
*                                               *
* DESCRIZIONE: Scrive il nome nel campo         *
* corrispondente del contatto, garantendo la    *
* terminazione della stringa.                   *
*                                               *
* ARGOMENTI:                                    *
* contatto *c: puntatore al contatto da         *
* modificare                                    *
* const char *nome: stringa da copiare nel      *
* campo nome                                    *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/03 - Versione 2                       *
***********************************************/

void scrivi_nome_contatto(contatto *c, const char* nome) {
    if (c && nome) {
        strncpy(c->nome, nome, LUNGHEZZA_NOME_COGNOME - 1);
        c->nome[LUNGHEZZA_NOME_COGNOME - 1] = '\0';
    }
}



/***********************************************
* FUNZIONE: char *leggi_cognome_contatto(       *
*     const contatto *c)                        *
*                                               *
* DESCRIZIONE: Restituisce il cognome del       *
* contatto se presente, altrimenti NULL.        *
*                                               *
* ARGOMENTI:                                    *
* const contatto *c: puntatore al contatto      *
* da cui leggere il cognome                     *
*                                               *
* RITORNO: Puntatore a stringa o NULL           *
*                                               *
* MODIFICHE:                                    *
* 2025/11/06 - Versione 2                       *
***********************************************/
char *leggi_cognome_contatto(const contatto *c) {
    char *res;
    res = NULL;
    if (c) res = (char *) c->cognome;
    return res;
}



/***********************************************
* FUNZIONE: void scrivi_cognome_contatto(       *
*     contatto *c,                              *
*     const char *cognome)                      *
*                                               *
* DESCRIZIONE: Scrive il cognome nel campo      *
* corrispondente del contatto, garantendo la    *
* terminazione della stringa.                   *
*                                               *
* ARGOMENTI:                                    *
* contatto *c: puntatore al contatto da         *
* modificare                                    *
* const char *cognome: stringa da copiare nel   *
* campo cognome                                 *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/05 - Versione 2                       *
***********************************************/
void scrivi_cognome_contatto(contatto *c, const char* cognome) {
    if (c && cognome) {
        strncpy(c->cognome, cognome, LUNGHEZZA_NOME_COGNOME - 1);
        c->cognome[LUNGHEZZA_NOME_COGNOME - 1] = '\0';
    }
}



/***********************************************
* FUNZIONE: char *leggi_qualifica_contatto(     *
*     const contatto *c)                        *
*                                               *
* DESCRIZIONE: Restituisce la qualifica del     *
* contatto se presente, altrimenti NULL.        *
*                                               *
* ARGOMENTI:                                    *
* const contatto *c: puntatore al contatto      *
* da cui leggere la qualifica                   *
*                                               *
* RITORNO: Puntatore a stringa o NULL           *
*                                               *
* MODIFICHE:                                    *
* 2025/11/02 - Versione 2                       *
***********************************************/
char *leggi_qualifica_contatto(const contatto *c) {
    char *res;
    res = NULL;
    if (c) res = (char *) c->qualifica;
    return res;
}



/***********************************************
* FUNZIONE: void scrivi_qualifica_contatto(     *
*     contatto *c,                              *
*     const char *qualifica)                    *
*                                               *
* DESCRIZIONE: Scrive la qualifica nel campo    *
* corrispondente del contatto.                  *
*                                               *
* ARGOMENTI:                                    *
* contatto *c: puntatore al contatto da         *
* modificare                                    *
* const char *qualifica: stringa da copiare     *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/05 - Versione 2                       *
***********************************************/
void scrivi_qualifica_contatto(contatto *c, const char *qualifica) {
    if (c && qualifica) {
        strncpy(c->qualifica, qualifica, LUNGHEZZA_QUALIFICA - 1);
        c->qualifica[LUNGHEZZA_QUALIFICA - 1] = '\0';
    }
}



/***********************************************
* FUNZIONE: char *leggi_telefono_contatto(      *
*     const contatto *c)                        *
*                                               *
* DESCRIZIONE: Restituisce il numero di telefono*
* del contatto se presente, altrimenti NULL.    *
*                                               *
* ARGOMENTI:                                    *
* const contatto *c: puntatore al contatto      *
* da cui leggere il telefono                    *
*                                               *
* RITORNO: Puntatore a stringa o NULL           *
*                                               *
* MODIFICHE:                                    *
* 2025/11/06 - Versione 2                       *
***********************************************/
char *leggi_telefono_contatto(const contatto *c) {
    char *res;
    res = NULL;
    if (c) res = (char *) c->telefono;
    return res;
}



/***********************************************
* FUNZIONE: void scrivi_telefono_contatto(      *
*     contatto *c,                              *
*     const char *telefono)                     *
*                                               *
* DESCRIZIONE: Scrive il numero di telefono nel *
* campo corrispondente del contatto.            *
*                                               *
* ARGOMENTI:                                    *
* contatto *c: puntatore al contatto da         *
* modificare                                    *
* const char *telefono: stringa da copiare      *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/01 - Versione 2                       *
***********************************************/
void scrivi_telefono_contatto(contatto *c, const char* telefono) {
    if (c && telefono) {
        strncpy(c->telefono, telefono, LUNGHEZZA_NUMERO_TELEFONO - 1);
        c->telefono[LUNGHEZZA_NUMERO_TELEFONO - 1] = '\0';
    }
}



/***********************************************
* FUNZIONE: char *leggi_email_contatto(         *
*     const contatto *c)                        *
*                                               *
* DESCRIZIONE: Restituisce l'email del contatto *
* se presente, altrimenti NULL.                 *
*                                               *
* ARGOMENTI:                                    *
* const contatto *c: puntatore al contatto      *
* da cui leggere l'email                        *
*                                               *
* RITORNO: Puntatore a stringa o NULL           *
*                                               *
* MODIFICHE:                                    *
* 2025/11/04 - Versione 2                       *
***********************************************/
char *leggi_email_contatto(const contatto *c) {
    char *res;
    res = NULL;
    if (c) res = (char *) c->email;
    return res;
}




/***********************************************
* FUNZIONE: void scrivi_email_contatto(         *
*     contatto *c,                              *
*     const char *email)                        *
*                                               *
* DESCRIZIONE: Scrive l'email nel campo         *
* corrispondente del contatto.                  *
*                                               *
* ARGOMENTI:                                    *
* contatto *c: puntatore al contatto da         *
* modificare                                    *
* const char *email: stringa da copiare         *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/06 - Versione 2                       *
***********************************************/
void scrivi_email_contatto(contatto *c, const char* email) {
    if (c && email) {
        strncpy(c->email, email, LUNGHEZZA_EMAIL - 1);
        c->email[LUNGHEZZA_EMAIL - 1] = '\0';
    }
}



/***********************************************
* FUNZIONE: char *leggi_indirizzo_contatto(     *
*     const contatto *c)                        *
*                                               *
* DESCRIZIONE: Restituisce l'indirizzo del      *
* contatto se presente, altrimenti NULL.        *
*                                               *
* ARGOMENTI:                                    *
* const contatto *c: puntatore al contatto      *
* da cui leggere l'indirizzo                    *
*                                               *
* RITORNO: Puntatore a stringa o NULL           *
*                                               *
* MODIFICHE:                                    *
* 2025/11/01 - Versione 2                       *
***********************************************/
char *leggi_indirizzo_contatto(const contatto *c) {
    char *res;
    res = NULL;
    if (c) res = (char *) c->indirizzo;
    return res;
}



/***********************************************
* FUNZIONE: void scrivi_indirizzo_contatto(     *
*     contatto *c,                              *
*     const char *indirizzo)                    *
*                                               *
* DESCRIZIONE: Scrive l'indirizzo nel campo     *
* corrispondente del contatto.                  *
*                                               *
* ARGOMENTI:                                    *
* contatto *c: puntatore al contatto da         *
* modificare                                    *
* const char *indirizzo: stringa da copiare     *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/03 - Versione 2                       *
***********************************************/
void scrivi_indirizzo_contatto(contatto *c, const char* indirizzo) {
    if (c && indirizzo) {
        strncpy(c->indirizzo, indirizzo, LUNGHEZZA_INDIRIZZO - 1);
        c->indirizzo[LUNGHEZZA_INDIRIZZO - 1] = '\0';
    }
}



/***********************************************
* FUNZIONE: char *leggi_info_contatto(          *
*     const contatto *c)                        *
*                                               *
* DESCRIZIONE: Restituisce le informazioni      *
* aggiuntive del contatto se presenti.          *
*                                               *
* ARGOMENTI:                                    *
* const contatto *c: puntatore al contatto      *
* da cui leggere le info                        *
*                                               *
* RITORNO: Puntatore a stringa o NULL           *
*                                               *
* MODIFICHE:                                    *
* 2025/11/06 - Versione 2                       *
***********************************************/
char *leggi_info_contatto(const contatto *c) {
    char *res;
    res = NULL;
    if (c) res = (char *) c->info;
    return res;
}



/***********************************************
* FUNZIONE: void scrivi_info_contatto(          *
*     contatto *c,                              *
*     const char *info)                         *
*                                               *
* DESCRIZIONE: Scrive le informazioni aggiuntive*
* nel campo corrispondente del contatto.        *
*                                               *
* ARGOMENTI:                                    *
* contatto *c: puntatore al contatto da         *
* modificare                                    *
* const char *info: stringa da copiare          *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/02 - Versione 2                       *
***********************************************/
void scrivi_info_contatto(contatto *c, const char* info) {
    if (c && info) {
        strncpy(c->info, info, LUNGHEZZA_INFO - 1);
        c->info[LUNGHEZZA_INFO - 1] = '\0';
    }
}



/***********************************************
* FUNZIONE: contatto *leggi_prev_contatto(      *
*     const contatto *c)                        *
*                                               *
* DESCRIZIONE: Restituisce il puntatore al nodo *
* precedente nella lista contatti.              *
*                                               *
* ARGOMENTI:                                    *
* const contatto *c: contatto da cui leggere il *
* campo prev                                    *
*                                               *
* RITORNO: Puntatore al contatto precedente     *
*                                               *
* MODIFICHE:                                    *
* 2025/11/04 - Versione 2                       *
***********************************************/
contatto *leggi_prev_contatto(const contatto *c) {
    contatto *res;
    res = NULL;
    if (c) res = c->prev;
    return res;
}



/***********************************************
* FUNZIONE: void scrivi_prev_contatto(          *
*     contatto *c,                              *
*     contatto *prev)                           *
*                                               *
* DESCRIZIONE: Scrive il puntatore al contatto  *
* precedente nel campo prev.                    *
*                                               *
* ARGOMENTI:                                    *
* contatto *c: contatto da modificare           *
* contatto *prev: nuovo valore da assegnare     *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/05 - Versione 2                       *
***********************************************/
void scrivi_prev_contatto(contatto *c, contatto *prev) {
    if (c) c->prev = prev;
}



/***********************************************
* FUNZIONE: contatto *leggi_next_contatto(      *
*     const contatto *c)                        *
*                                               *
* DESCRIZIONE: Restituisce il puntatore al nodo *
* successivo nella lista contatti.              *
*                                               *
* ARGOMENTI:                                    *
* const contatto *c: contatto da cui leggere il *
* campo next                                    *
*                                               *
* RITORNO: Puntatore al contatto successivo     *
*                                               *
* MODIFICHE:                                    *
* 2025/11/01 - Versione 2                       *
***********************************************/
contatto *leggi_next_contatto(const contatto *c) {
    contatto *res;
    res = NULL;
    if (c) res = c->next;
    return res;
}



/***********************************************
* FUNZIONE: void scrivi_next_contatto(          *
*     contatto *c,                              *
*     contatto *next)                           *
*                                               *
* DESCRIZIONE: Scrive il puntatore al contatto  *
* successivo nel campo next.                    *
*                                               *
* ARGOMENTI:                                    *
* contatto *c: contatto da modificare           *
* contatto *next: nuovo valore da assegnare     *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/06 - Versione 2                       *
***********************************************/
void scrivi_next_contatto(contatto *c, contatto *next) {
    if (c) c->next = next;
}



/* CERCATO */

/***********************************************
* FUNZIONE: contatto *leggi_contatto_cercato(   *
*     const cercato *c)                         *
*                                               *
* DESCRIZIONE: Restituisce il contatto          *
* associato al nodo cercato.                    *
*                                               *
* ARGOMENTI:                                    *
* const cercato *c: nodo cercato da cui leggere *
* il contatto associato                         *
*                                               *
* RITORNO: Puntatore al contatto associato      *
*                                               *
* MODIFICHE:                                    *
* 2025/11/01 - Versione 2                       *
***********************************************/
contatto *leggi_contatto_cercato(const cercato *c) {
    contatto *res;
    res = NULL;
    if (c) res = c->contatto;
    return res;
}



/***********************************************
* FUNZIONE: void scrivi_contatto_cercato(      *
*     cercato *c,                              *
*     contatto *cont)                          *
*                                               *
* DESCRIZIONE: Scrive il contatto associato al  *
* nodo cercato.                                 *
*                                               *
* ARGOMENTI:                                    *
* cercato *c: nodo cercato da modificare        *
* contatto *cont: contatto da associare         *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/03 - Versione 2                       *
***********************************************/
void scrivi_contatto_cercato(cercato *c, contatto *cont) {
    if (c) c->contatto = cont;
}



/***********************************************
* FUNZIONE: cercato *leggi_next_cercato(       *
*     const cercato *c)                        *
*                                               *
* DESCRIZIONE: Restituisce il puntatore al nodo*
* successivo nella lista dei cercati.           *
*                                               *
* ARGOMENTI:                                    *
* const cercato *c: nodo da cui leggere il next *
*                                               *
* RITORNO: Puntatore al nodo successivo         *
*                                               *
* MODIFICHE:                                    *
* 2025/11/06 - Versione 2                       *
***********************************************/
cercato *leggi_next_cercato(const cercato *c) {
    cercato *res;
    res = NULL;
    if (c) res = c->next;
    return res;
}



/***********************************************
* FUNZIONE: void scrivi_next_cercato(          *
*     cercato *c,                              *
*     cercato *next)                           *
*                                              *
* DESCRIZIONE: Scrive il puntatore al nodo     *
* successivo nel campo next.                   *
*                                              *
* ARGOMENTI:                                   *
* cercato *c: nodo da modificare               *
* cercato *next: nuovo valore da assegnare     *
*                                              *
* RITORNO: Nessuno                             *
*                                              *
* MODIFICHE:                                   *
* 2025/11/02 - Versione 2                      *
***********************************************/
void scrivi_next_cercato(cercato *c, cercato *next) {
    if (c) c->next = next;
}



/************************************************
* FUNZIONE: cercato *leggi_prev_cercato(        *
*     const cercato *c)                         *
*                                               *
* DESCRIZIONE: Restituisce il puntatore al nodo *
* precedente nella lista dei cercati.           *
*                                               *
* ARGOMENTI:                                    *
* const cercato *c: nodo da cui leggere il prev *
*                                               *
* RITORNO: Puntatore al nodo precedente         *
*                                               *
* MODIFICHE:                                    *
* 2025/11/04 - Versione 2                       *
***********************************************/
cercato *leggi_prev_cercato(const cercato *c) {
    cercato *res;
    res = NULL;
    if (c) res = c->prev;
    return res;
}



/************************************************
* FUNZIONE: void scrivi_prev_cercato(           *
*     cercato *c,                               *
*     cercato *prev)                            *
*                                               *
* DESCRIZIONE: Scrive il puntatore al nodo      *
* precedente nel campo prev.                    *
*                                               *
* ARGOMENTI:                                    *
* cercato *c: nodo da modificare                *
* cercato *prev: nuovo valore da assegnare      *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/05 - Versione 2                       *
************************************************/
void scrivi_prev_cercato(cercato *c, cercato *prev) {
    if (c) c->prev = prev;
}



/* STRINGHE */

/***********************************************
* FUNZIONE: void inizializza_stringa(          *
*     char **s,                                *
*     const int d)                             *
*                                              *
* DESCRIZIONE: Alloca memoria per una stringa  *
* di dimensione d e la inizializza a vuoto.    *
*                                              *
* ARGOMENTI:                                   *
* char **s: puntatore alla stringa da inizial. *
* const int d: dimensione da allocare          *
*                                              *
* RITORNO: Nessuno                             *
*                                              *
* MODIFICHE:                                   *
* 2025/11/06 - Versione 2                      *
***********************************************/
void inizializza_stringa(char **s, const int d) {
    if (s && d > 0) {
        *s = (char *) malloc(d * sizeof(char));
        if (*s) (*s)[0] = '\0';
    }
}



/***********************************************
* FUNZIONE: char leggi_carattere_stringa(      *
*     const char *s,                           *
*     const int p)                             *
*                                              *
* DESCRIZIONE: Restituisce il carattere alla   *
* posizione p della stringa s.                 *
*                                              *
* ARGOMENTI:                                   *
* const char *s: stringa da cui leggere        *
* const int p: posizione del carattere         *
*                                              *
* RITORNO: Carattere letto o '\0'              *
*                                              *
* MODIFICHE:                                   *
* 2025/11/01 - Versione 2                      *
***********************************************/
char leggi_carattere_stringa(const char *s, const int p) {
    char res = '\0';
    if (s && p >= 0) res = s[p];
    return res;
}



/***********************************************
* FUNZIONE: char *concatena_stringhe(          *
*     const char *s1,                          *
*     const char *s2)                          *
*                                              *
* DESCRIZIONE: Alloca e restituisce una nuova  *
* stringa ottenuta dalla concatenazione di s1  *
* e s2.                                        *
*                                              *
* ARGOMENTI:                                   *
* const char *s1: prima stringa                *
* const char *s2: seconda stringa              *
*                                              *
* RITORNO: Puntatore alla stringa concatenata  *
*                                              *
* MODIFICHE:                                   *
* 2025/11/03 - Versione 2                      *
***********************************************/
char * concatena_stringhe(const char* s1, const char* s2) {
    int len1;
    int len2;
    int total;
    char* result;
    int errore;

    // Inizializzazione variabili
    len1 = 0;
    len2 = 0;
    total = 0;
    result = NULL;
    errore = 0;

    // Controllo input
    if (s1 == NULL || s2 == NULL) {
        errore = 1;
    }

    // Se input valido, calcolo lunghezze e alloco memoria
    if (!errore) {
        len1 = strlen(s1);
        len2 = strlen(s2);
        total = len1 + len2 + 1;

        result = (char*) malloc(total * sizeof(char));
        if (result == NULL) {
            errore = 1;
        }
    }

    // Se allocazione riuscita, eseguo la copia
    if (!errore) {
        strcpy(result, s1);
        strcat(result, s2);
    }

    // Unico return alla fine
    return result;
}




/* BUFFER */

/***********************************************
* FUNZIONE: void scrivi_carattere_buffer(      *
*     CHAR_INFO *buffer,                       *
*     int p,                                   *
*     char c)                                  *
*                                              *
* DESCRIZIONE: Scrive il carattere c nella     *
* posizione p del buffer.                      *
*                                              *
* ARGOMENTI:                                   *
* CHAR_INFO *buffer: buffer da modificare      *
* int p: posizione nel buffer                  *
* char c: carattere da scrivere                *
*                                              *
* RITORNO: Nessuno                             *
*                                              *
* MODIFICHE:                                   *
* 2025/11/04 - Versione 2                      *
***********************************************/
void scrivi_carattere_buffer(CHAR_INFO *buffer, int p, char c) {
    if (buffer && p >= 0) buffer[p].Char.AsciiChar = c;
}



/***********************************************
* FUNZIONE: void scrivi_attributo_buffer(      *
*     CHAR_INFO *buffer,                       *
*     int p,                                   *
*     WORD a)                                  *
*                                              *
* DESCRIZIONE: Scrive l'attributo a nella      *
* posizione p del buffer.                      *
*                                              *
* ARGOMENTI:                                   *
* CHAR_INFO *buffer: buffer da modificare      *
* int p: posizione nel buffer                  *
* WORD a: attributo da scrivere                *
*                                              *
* RITORNO: Nessuno                             *
*                                              *
* MODIFICHE:                                   *
* 2025/11/06 - Versione 2                      *
***********************************************/
void scrivi_attributo_buffer(CHAR_INFO *buffer, int p, WORD a) {
    if (buffer && p >= 0) buffer[p].Attributes = a;
}

