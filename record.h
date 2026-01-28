/*
 * record.h
 *
 *  	Created on: 15 ott 2025
 *      Author: MARCO DIANA
 */

#ifndef RECORD_H_
#define RECORD_H_

#include "costanti.h"
#include <windows.h>

/* tipi autoreferenziali corretti */
typedef struct contatto {
    char nome[LUNGHEZZA_NOME_COGNOME];
    char cognome[LUNGHEZZA_NOME_COGNOME];
    char qualifica[LUNGHEZZA_QUALIFICA];
    char telefono[LUNGHEZZA_NUMERO_TELEFONO];
    char email[LUNGHEZZA_EMAIL];
    char indirizzo[LUNGHEZZA_INDIRIZZO];
    char info[LUNGHEZZA_INFO];

    struct contatto *prev;
    struct contatto *next;
} contatto;

typedef struct cercato {
    contatto *contatto;
    struct cercato *prev;
    struct cercato *next;
} cercato;


/* INIZIALIZZAZIONI */
void inizializza_contatto( contatto ** c);
void inizializza_cercato( cercato ** c);
void elimina_ricerca(cercato ** lista);


/* OPERAZIONI SU LISTA CONTATTI */
void inserisci_contatto_lista(contatto *aggiungere, contatto **inizio);
void aggiungi_contatto(contatto **inizio);
void cancella_contatto(contatto **c, contatto **inizio_lista, contatto ** inizio_pagina, contatto ** fine_pagina);
void modifica_contatto(contatto *c, contatto * inizio_lista);

/* OPERZIONI SU LISTA CERCATO */
void elimina_ricercato(cercato **inizio_lista_cercato, cercato **cercato_evidenziato, contatto *da_cancellare);

/* ACCESSO E SCRITTURA CAMPI CONTATTO */
char* leggi_nome_contatto(const contatto *c);
void scrivi_nome_contatto(contatto *c, const char* nome);

char* leggi_cognome_contatto(const contatto *c);
void scrivi_cognome_contatto(contatto *c, const char* cognome);

char* leggi_qualifica_contatto(const contatto *c);
void scrivi_qualifica_contatto(contatto *c, const char* qualifica);

char* leggi_telefono_contatto(const contatto *c);
void scrivi_telefono_contatto(contatto *c, const char* telefono);

char* leggi_email_contatto(const contatto *c);
void scrivi_email_contatto(contatto *c, const char* email);

char* leggi_indirizzo_contatto(const contatto *c);
void scrivi_indirizzo_contatto(contatto *c, const char* indirizzo);

char* leggi_info_contatto(const contatto *c);
void scrivi_info_contatto(contatto *c, const char* info);

contatto* leggi_prev_contatto(const contatto *c);
void scrivi_prev_contatto(contatto *c, contatto *prev);

contatto* leggi_next_contatto(const contatto *c);
void scrivi_next_contatto(contatto *c, contatto *next);


/* ACCESSO AI CAMPI DI CERCATO */
contatto* leggi_contatto_cercato(const cercato *c);
void scrivi_contatto_cercato(cercato *c, contatto *cont);

cercato* leggi_next_cercato(const cercato *c);
void scrivi_next_cercato(cercato *c, cercato *next);

cercato* leggi_prev_cercato(const cercato *c);
void scrivi_prev_cercato(cercato *c, cercato *prev);


/* STRINGHE E BUFFER */
void inizializza_stringa(char **s, const int d); /* passare indirizzo del char* per allocare */
char leggi_carattere_stringa(const char *s, const int p);
char * concatena_stringhe(const char* s1, const char* s2);

void scrivi_carattere_buffer(CHAR_INFO *buffer, int p, char c);
void scrivi_attributo_buffer(CHAR_INFO *buffer, int p, WORD a);

#endif /* RECORD_H_ */
