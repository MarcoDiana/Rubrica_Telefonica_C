/*
 * tasti.h
 *
 *  Created on: 15 ott 2025
 *      Author: MARCO DIANA
 */


#include "record.h"

/* FRECCE */
void gestione_frecce(int tasto,
                    contatto ** contatto_evidenziato,
                    contatto ** inizio_pagina_contatto,
                    contatto ** fine_pagina_contatto,
                    contatto * inizio_lista_contatto,
                    cercato ** cercato_evidenziato,
                    cercato ** inizio_pagina_cercato,
                    cercato ** fine_pagina_cercato,
                    cercato * inizio_lista_cercato);

void scorri_contatti(int direzione,
                     contatto **contatto_evidenziato,
                     contatto **inizio_pagina_contatto,
                     contatto **fine_pagina_contatto,
                     contatto *inizio_lista_contatto,
                     cercato **cercato_evidenziato,
                     cercato **inizio_pagina_cercato,
                     cercato **fine_pagina_cercato,
                     cercato *inizio_lista_cercato);

void cambia_pagina(int direzione,
                   contatto **contatto_evidenziato,
                   contatto **inizio_pagina_contatto,
                   contatto **fine_pagina_contatto,
                   contatto *inizio_lista_contatto,
                   cercato **cercato_evidenziato,
                   cercato **inizio_pagina_cercato,
                   cercato **fine_pagina_cercato,
                   cercato *inizio_lista_cercato);

/* CTRL */
void gestione_tasti_ctrl(int tasto,
                         contatto **inizio_lista_contatto,
                         contatto **contatto_evidenziato,
                         cercato **inizio_lista_cercato,
                         cercato **cercato_evidenziato,
                         contatto **inizio_pagina_contatto,
                         contatto **fine_pagina_contatto,
                         cercato **inizio_pagina_cercato,
                         cercato **fine_pagina_cercato);


/* BACKSPACE / INSERT / TAB */
void gestione_backspace(char *stringa);
void gestione_inserimento(char *stringa, char carattere, int limite);



void aggiorna_pagina(contatto *inizio_lista,
                     contatto **inizio_pagina,
                     contatto **fine_pagina);


void aggiorna_pagina_cercato(cercato *inizio_lista_cercato,
                             cercato **inizio_pagina_cercato,
                             cercato **fine_pagina_cercato,
                             cercato **cercato_evidenziato);
