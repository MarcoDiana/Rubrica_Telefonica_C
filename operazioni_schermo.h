/*
 * operazioni_schermo.h
 *
 *  Created on: 15 ott 2025
 *      Author: MARCO DIANA
 */

#ifndef OPERAZIONI_SCHERMO_H_
#define OPERAZIONI_SCHERMO_H_

#include "record.h"
#include <windows.h>

/* VISUALIZZAZIONE A SCHERMO */
void mostra_contatto(const contatto *c);

void CentraSchermo(char testo[]);

void lista_contatti(contatto *inizio_pagina, contatto *fine_pagina, contatto * evidenziato);

void lista_cercato(cercato *inizio_pagina, cercato *fine_pagina, cercato *evidenziato);

void gotoxy(int x, int y);

void scrivi_instestazione(char * ricerca_nome, char * ricerca_telefono);

void scrivi_lista(cercato *inizio_lista_cercato,
                  cercato **inizio_pagina_cercato,
                  cercato **fine_pagina_cercato,
                  cercato **cercato_evidenziato,
                  contatto *inizio_lista_contatto,
                  contatto **inizio_pagina_contatto,
                  contatto **fine_pagina_contatto,
                  contatto **contatto_evidenziato);

#endif /* OPERAZIONI_SCHERMO_H_ */
