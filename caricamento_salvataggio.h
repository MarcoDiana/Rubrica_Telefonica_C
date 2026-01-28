/*
 * caricamento_salvataggio.h
 *
 *  Created on: 15 ott 2025
 *      Author: MARCO DIANA
 */

#ifndef CARICAMENTO_SALVATAGGIO_H_
#define CARICAMENTO_SALVATAGGIO_H_

#include "record.h"

/* CARICAMENTO E SALVATAGGIO */
void caricamento(contatto **inizio_lista);
void salvataggio(contatto *inizio_lista);

/* crea ricerca filtrata*/
void nuova_ricerca_filtrata(cercato **inizio_lista_cercato, contatto *inizio_lista_contatto, char *nome, char *telefono);
int contiene_case_insensitive(const char *testo, const char *filtro);
int contiene_case_insensitive_len(const char *testo, const char *filtro, int lunghezza);

void libera_nodi_inutili(cercato **lista_vecchia, cercato *lista_nuova);
int contatto_corrisponde(contatto *c, char *nome, char *telefono);

#endif /* CARICAMENTO_SALVATAGGIO_H_ */
