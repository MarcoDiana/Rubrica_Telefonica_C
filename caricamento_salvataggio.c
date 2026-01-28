/*
 * caricamento_salvataggio.c
 *
 *  Created on: 15 ott 2025
 *      Author: MARCO DIANA
 */


#include "caricamento_salvataggio.h"
#include <stdio.h>
#include <ctype.h>


// CARICAMENTO DA FILE

/***********************************************
* FUNZIONE: void caricamento(                   *
*     contatto **inizio_lista)                 *
*                                               *
* DESCRIZIONE: Carica da file binario la lista  *
* dei contatti, creando una lista circolare     *
* doppiamente collegata.                        *
*                                               *
* ARGOMENTI:                                    *
* contatto **inizio_lista: puntatore alla testa *
* della lista da inizializzare                  *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/03 - Versione 5                       *
***********************************************/
void caricamento(contatto **inizio_lista) {
    FILE *fp;
    contatto *caricare;
    contatto *caricato;
    int letto;

    caricare = NULL;
    caricato = NULL;

    fp = fopen("Contatti.bin", "rb");
    if (fp) {

        // alloca il primo nodo
        inizializza_contatto(inizio_lista);
        if (*inizio_lista) {
            letto = fread(*inizio_lista, sizeof(contatto), 1, fp);
            if (letto) {
                caricato = *inizio_lista;

                // ciclo per i successivi
                inizializza_contatto(&caricare);
                letto = fread(caricare, sizeof(contatto), 1, fp);

                while (letto) {
                    scrivi_prev_contatto(caricare, caricato);
                    scrivi_next_contatto(caricato, caricare);

                    caricato = caricare;

                    inizializza_contatto(&caricare);
                    letto = fread(caricare, sizeof(contatto), 1, fp);
                }

                // se l’ultimo malloc non è stato usato, liberalo


            } else {
                free(*inizio_lista);
                *inizio_lista = NULL;
            }

            if (*inizio_lista && caricato) {
                scrivi_next_contatto(caricato, *inizio_lista);
                scrivi_prev_contatto(*inizio_lista, caricato);
            }

            fclose(fp);
        }
    }
}



// SALVATAGGIO DA FILE

/***********************************************
* FUNZIONE: void salvataggio(                   *
*     contatto *inizio_lista)                  *
*                                               *
* DESCRIZIONE: Salva su file binario la lista   *
* dei contatti, scrivendo ogni nodo in ordine   *
* fino a tornare al primo.                      *
*                                               *
* ARGOMENTI:                                    *
* contatto *inizio_lista: testa della lista     *
* circolare dei contatti                        *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/05 - Versione 4                       *
***********************************************/
void salvataggio(contatto * inizio_lista) {
    FILE *fp;
    contatto *caricato;
    contatto *caricare;

    fp = fopen("Contatti.bin", "wb");
    if (fp) {
        caricato = inizio_lista;

        if (caricato) {
            // scrivi il primo contatto
            fwrite(caricato, sizeof(contatto), 1, fp);

            // prepara il successivo
            caricare = leggi_next_contatto(caricato);

            // ciclo di scrittura
            while (caricare && leggi_next_contatto(caricato) != inizio_lista) {
                fwrite(caricare, sizeof(contatto), 1, fp);

                // avanza
                caricato = caricare;
                caricare = leggi_next_contatto(caricato);
            }
        }

        fclose(fp);
    }
}


// CREA UNA NUOVA LISTA DI RICERCA

/***********************************************
* FUNZIONE: void nuova_ricerca_filtrata(        *
*     cercato **inizio_lista_cercato,           *
*     contatto *inizio_lista_contatto,          *
*     char *nome,                               *
*     char *telefono)                           *
*                                               *
* DESCRIZIONE: Crea una nuova lista filtrata    *
* dei contatti che corrispondono ai criteri     *
* di ricerca per nome e telefono.               *
*                                               *
* ARGOMENTI:                                    *
* cercato **inizio_lista_cercato: lista risult. *
* contatto *inizio_lista_contatto: lista orig.  *
* char *nome: filtro sul nome                   *
* char *telefono: filtro sul telefono           *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/01 - Versione 3                       *
***********************************************/
void nuova_ricerca_filtrata(cercato **inizio_lista_cercato, contatto *inizio_lista_contatto, char *nome, char *telefono) {
    // --- DICHIARAZIONI ---
    contatto *corr;
    cercato *nuovo;
    cercato *ultimo;
    cercato *inizio;

    // --- INIZIALIZZAZIONI ---
    corr = NULL;
    nuovo = NULL;
    ultimo = NULL;
    inizio = NULL;

    // --- SCANSIONE LISTA CONTATTI ---
    corr = inizio_lista_contatto;
    if (corr != NULL) {
        do {
            if (contatto_corrisponde(corr, nome, telefono) == 1) {
                inizializza_cercato(&nuovo);
                if (nuovo != NULL) {
                    scrivi_contatto_cercato(nuovo, corr);

                    if (inizio == NULL) {
                        // primo nodo della lista filtrata
                        inizio = nuovo;
                        scrivi_next_cercato(nuovo, nuovo);
                        scrivi_prev_cercato(nuovo, nuovo);
                        ultimo = nuovo;
                    } else {
                        // inserimento nodo successivo
                        scrivi_next_cercato(ultimo, nuovo);
                        scrivi_prev_cercato(nuovo, ultimo);
                        scrivi_next_cercato(nuovo, inizio);
                        scrivi_prev_cercato(inizio, nuovo);
                        ultimo = nuovo;
                    }
                }
            }
            corr = leggi_next_contatto(corr);
        } while (corr != inizio_lista_contatto);
    }

    // --- AGGIORNA PUNTATORE LISTA FILTRATA ---
    *inizio_lista_cercato = inizio;
}




/***********************************************
* FUNZIONE: int contiene_case_insensitive(      *
*     const char *testo,                        *
*     const char *filtro)                       *
*                                               *
* DESCRIZIONE: Verifica se la stringa `filtro`  *
* è contenuta in `testo`, ignorando le          *
* differenze tra maiuscole e minuscole.         *
*                                               *
* ARGOMENTI:                                    *
* const char *testo: stringa da analizzare      *
* const char *filtro: sottostringa da cercare   *
*                                               *
* RITORNO: 1 se il filtro è contenuto,          *
* 0 altrimenti                                  *
*                                               *
* MODIFICHE:                                    *
* 2025/11/06 - Versione 3                       *
***********************************************/
int contiene_case_insensitive(const char *testo, const char *filtro) {
    const char *p;
    const char *t;
    int i;
    int trovato;

    trovato = 0;

    if (filtro == NULL || filtro[0] == '\0')
        trovato = 1;
    else if (testo != NULL) {
        p = testo;

        while (*p != '\0' && trovato == 0) {
            t = p;
            i = 0;

            while (tolower((unsigned char)t[i]) == tolower((unsigned char)filtro[i]) &&
                   filtro[i] != '\0' && t[i] != '\0') {
                i++;
            }

            if (filtro[i] == '\0')
                trovato = 1;
            else
                p++;
        }
    }

    return trovato;
}



/***********************************************
* FUNZIONE: int contiene_case_insensitive_len(  *
*     const char *testo,                        *
*     const char *filtro,                       *
*     int lunghezza)                            *
*                                               *
* DESCRIZIONE: Verifica se i primi `lunghezza`  *
* caratteri di `filtro` sono contenuti in `testo*
* ignorando le differenze tra maiuscole/minusc. *
*                                               *
* ARGOMENTI:                                    *
* const char *testo: stringa da analizzare      *
* const char *filtro: sottostringa da cercare   *
* int lunghezza: numero di caratteri da confront*
*                                               *
* RITORNO: 1 se il filtro è contenuto,          *
* 0 altrimenti                                  *
*                                               *
* MODIFICHE:                                    *
* 2025/11/06 - Versione 4                       *
***********************************************/
int contiene_case_insensitive_len(const char *testo, const char *filtro, int lunghezza) {
    const char *p;
    int i;
    int trovato;

    // --- INIZIALIZZAZIONI ---
    trovato = 0;

    if (filtro == NULL || lunghezza == 0) {
        trovato = 1;
    } else if (testo != NULL) {
        p = testo;
        while (*p != '\0' && trovato == 0) {
            i = 0;
            while (i < lunghezza && tolower((unsigned char)p[i]) == tolower((unsigned char)filtro[i])) {
                i++;
            }
            if (i == lunghezza)
                trovato = 1;
            else
                p++;
        }
    }

    return trovato;
}



/***********************************************
* FUNZIONE: void libera_nodi_inutili(           *
*     cercato **lista_vecchia,                  *
*     cercato *lista_nuova)                     *
*                                               *
* DESCRIZIONE: Libera dalla memoria i nodi      *
* della lista cercata precedente che non sono   *
* presenti nella nuova lista filtrata.          *
*                                               *
* ARGOMENTI:                                    *
* cercato **lista_vecchia: lista da aggiornare  *
* cercato *lista_nuova: nuova lista filtrata    *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/04 - Versione 4                       *
***********************************************/
void libera_nodi_inutili(cercato **lista_vecchia, cercato *lista_nuova) {
    // --- DICHIARAZIONI ---
    cercato *scan_vecchia;
    cercato *next_vecchia;
    cercato *scan_nuova;
    int presente;

    // --- INIZIALIZZAZIONE ---
    scan_vecchia = NULL;
    next_vecchia = NULL;
    scan_nuova = NULL;
    presente = 0;

    if (lista_vecchia != NULL && *lista_vecchia != NULL) {
        scan_vecchia = *lista_vecchia;

        do {
            next_vecchia = leggi_next_cercato(scan_vecchia);

            // --- CONTROLLA SE IL NODO È PRESENTE NELLA NUOVA LISTA ---
            presente = 0;
            if (lista_nuova != NULL) {
                scan_nuova = lista_nuova;
                do {
                    if (scan_nuova == scan_vecchia) {
                        presente = 1;
                    }
                    scan_nuova = leggi_next_cercato(scan_nuova);
                } while (scan_nuova != lista_nuova && presente == 0);
            }

            // --- SE NON È PRESENTE, LIBERA IL NODO ---
            if (presente == 0) {
                free(scan_vecchia);
            }

            scan_vecchia = next_vecchia;
        } while (scan_vecchia != *lista_vecchia);

        // --- AGGIORNA IL PUNTATORE DELLA LISTA VECCHIA ---
        *lista_vecchia = lista_nuova;
    }
}



/***********************************************
* FUNZIONE: int contatto_corrisponde(           *
*     contatto *c,                              *
*     char *nome,                               *
*     char *telefono)                           *
*                                               *
* DESCRIZIONE: Verifica se il contatto `c`      *
* corrisponde ai criteri di ricerca forniti     *
* per nome e telefono, ignorando maiuscole.     *
*                                               *
* ARGOMENTI:                                    *
* contatto *c: contatto da confrontare          *
* char *nome: filtro sul nome/cognome           *
* char *telefono: filtro sul numero             *
*                                               *
* RITORNO: 1 se il contatto corrisponde,        *
* 0 altrimenti                                  *
*                                               *
* MODIFICHE:                                    *
* 2025/11/06 - Versione 3                       *
***********************************************/
int contatto_corrisponde(contatto *c, char *nome, char *telefono) {
    // --- DICHIARAZIONI ---
    int match_nome;
    int match_telefono;
    char *p;
    char *q;
    int lunghezza_parola;
    char *nome_contatto;
    char *cognome_contatto;
    char *telefono_contatto;
    int parola_trovata;

    // --- INIZIALIZZAZIONI ---
    match_nome = 1;       // Assume match iniziale per nome, poi verifichiamo ogni parola
    match_telefono = 0;
    p = NULL;
    q = NULL;
    lunghezza_parola = 0;
    nome_contatto = NULL;
    cognome_contatto = NULL;
    telefono_contatto = NULL;
    parola_trovata = 0;

    // --- LETTURA CONTATTO ---
    nome_contatto = leggi_nome_contatto(c);
    cognome_contatto = leggi_cognome_contatto(c);
    telefono_contatto = leggi_telefono_contatto(c);
    if (nome_contatto == NULL) nome_contatto = "";
    if (cognome_contatto == NULL) cognome_contatto = "";
    if (telefono_contatto == NULL) telefono_contatto = "";

    // --- CONTROLLO NOME/COGNOME ---
    if (nome[0] != '\0') {
        match_nome = 1;  // partiamo con true, verifichiamo tutte le parole
        p = nome;
        while (*p != '\0') {
            // salta spazi
            while (*p == ' ' && *p != '\0') p++;
            q = p;
            while (*q != ' ' && *q != '\0') q++;
            lunghezza_parola = q - p;
            parola_trovata = 0;

            if (lunghezza_parola > 0) {
                if (contiene_case_insensitive_len(nome_contatto, p, lunghezza_parola) ||
                    contiene_case_insensitive_len(cognome_contatto, p, lunghezza_parola)) {
                    parola_trovata = 1;
                }
            }

            if (lunghezza_parola > 0 && parola_trovata == 0) {
                match_nome = 0;  // una parola non è stata trovata → fallisce
            }

            p = q;
        }
    }

    // --- CONTROLLO TELEFONO ---
    if (telefono[0] == '\0') {
        match_telefono = 1;
    } else {
        if (contiene_case_insensitive(telefono_contatto, telefono)) {
            match_telefono = 1;
        }
    }

    // --- VERIFICA FINALE ---
    return (match_nome == 1 && match_telefono == 1);
}
