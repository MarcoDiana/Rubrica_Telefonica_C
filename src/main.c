/*
 ============================================================================
 Name        : main.c
 Author      : MARCO DIANA
 Created on	 : 15 ott 2025
 Version     : 4
 Description : Funzione principale del programma
 	 	 	   di gestione contatti. Inizializza le liste,
			   gestisce l'interfaccia utente e controlla il
 	 	 	   ciclo principale di input/output.
 ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>

#include "costanti.h"
#include "record.h"
#include "caricamento_salvataggio.h"
#include "operazioni_schermo.h"
#include "tasti.h"

int main(void) {
    contatto * inizio_lista_contatto;
    contatto * contatto_evidenziato;
    contatto * inizio_pagina_contatto;
    contatto * fine_pagina_contatto;

    cercato * inizio_lista_cercato;
    cercato * cercato_evidenziato;
    cercato * inizio_pagina_cercato;
    cercato * fine_pagina_cercato;

    int running; // variabile di controllo del ciclo principale
    int tasto;  // tasto o carattere premuto
    int i;

    char * ricerca_nome;
    char * ricerca_telefono;    // numero di telefono cercato
    int tipo_ricerca;   // che barra di ricerca è attiva


    inizio_lista_cercato = NULL;
    inizio_lista_contatto = NULL;
    contatto_evidenziato = NULL;
    inizio_pagina_contatto = NULL;
    ricerca_nome = NULL;
    ricerca_telefono = NULL;
    cercato_evidenziato = NULL;
    inizio_pagina_cercato = NULL;
    fine_pagina_contatto = NULL;


    tipo_ricerca = 0; // 0 = nome e cognome, 1 = numero di telefono

    inizializza_stringa(&ricerca_nome, 2*LUNGHEZZA_RICERCA_NOME +1); // nome e cognome cercati + spazio centrale
    inizializza_stringa(&ricerca_telefono, LUNGHEZZA_NUMERO_TELEFONO);

    inizializza_contatto(&inizio_lista_contatto);


    caricamento(&inizio_lista_contatto);

    contatto_evidenziato = inizio_lista_contatto;
    inizio_pagina_contatto = inizio_lista_contatto;
    fine_pagina_contatto = inizio_lista_contatto;

    CentraSchermo(INTESTAZIONE);
    putch('\n');
    printf("%s", INTESTAZIONE_RICERCA);

    i=0;
    while (i < NUMERO_CONTATTI_PER_PAGINA && leggi_next_contatto(fine_pagina_contatto) != inizio_lista_contatto){
        fine_pagina_contatto = leggi_next_contatto(fine_pagina_contatto);
        i++;
    }


    scrivi_lista(inizio_lista_cercato,
                    &inizio_pagina_cercato,
                    &fine_pagina_cercato,
                    &cercato_evidenziato,
                    inizio_lista_contatto,
                    &inizio_pagina_contatto,
                    &fine_pagina_contatto,
                    &contatto_evidenziato);


    i=0;
    running = 1;
    while (running) {

        if (!tipo_ricerca) gotoxy(COLONNA_RICERCA_NOME + strlen(ricerca_nome), INIZIO_RICERCA_NOME + tipo_ricerca);
        else gotoxy(COLONNA_RICERCA_TELEFONO + strlen(ricerca_telefono), INIZIO_RICERCA_NOME + tipo_ricerca);

        tasto = _getch();

        if (tasto == ESC)
            running = 0;

        else if (tasto == TASTO_SPECIALE_1 || tasto == TASTO_SPECIALE_2) {
            tasto = _getch();
            gestione_frecce(tasto,
                        &contatto_evidenziato,
                        &inizio_pagina_contatto,
                        &fine_pagina_contatto,
                        inizio_lista_contatto,
                        &cercato_evidenziato,
                        &inizio_pagina_cercato,
                        &fine_pagina_cercato,
                        inizio_lista_cercato);

            scrivi_lista(inizio_lista_cercato,
             &inizio_pagina_cercato,
             &fine_pagina_cercato,
             &cercato_evidenziato,
             inizio_lista_contatto,
             &inizio_pagina_contatto,
             &fine_pagina_contatto,
             &contatto_evidenziato);
        }

        else if (GetAsyncKeyState(VK_CONTROL) & 0x8000) {
            printf("\033[H\033[J");

            gestione_tasti_ctrl(tasto,
                         &inizio_lista_contatto,
                         &contatto_evidenziato,
                         &inizio_lista_cercato,
                         &cercato_evidenziato,
                         &inizio_pagina_contatto,
                         &fine_pagina_contatto,
                         &inizio_pagina_cercato,
                         &fine_pagina_cercato);

            printf("\033[H\033[J");
            scrivi_instestazione(ricerca_nome, ricerca_telefono);

            scrivi_lista(inizio_lista_cercato,
             &inizio_pagina_cercato,
             &fine_pagina_cercato,
             &cercato_evidenziato,
             inizio_lista_contatto,
             &inizio_pagina_contatto,
             &fine_pagina_contatto,
             &contatto_evidenziato);
        }

        else if (tasto == TAB)
            tipo_ricerca = !tipo_ricerca;

        else if (tasto == BACKSPACE) {
            if (!tipo_ricerca)
                gestione_backspace(ricerca_nome);
            else
                gestione_backspace(ricerca_telefono);

            // Se entrambe le stringhe sono vuote, azzera la lista filtrata
            if ((ricerca_nome[0] == '\0') && (ricerca_telefono[0] == '\0')) {
                elimina_ricerca(&inizio_lista_cercato);
                inizio_pagina_cercato = NULL;
                fine_pagina_cercato = NULL;
                cercato_evidenziato = NULL;
            }

            else {
                nuova_ricerca_filtrata(&inizio_lista_cercato, inizio_lista_contatto, ricerca_nome, ricerca_telefono);

                    inizio_pagina_cercato = NULL;
                    fine_pagina_cercato = NULL;
                    cercato_evidenziato = NULL;

                scrivi_lista(inizio_lista_cercato,
                    &inizio_pagina_cercato,
                    &fine_pagina_cercato,
                    &cercato_evidenziato,
                    inizio_lista_contatto,
                    &inizio_pagina_contatto,
                    &fine_pagina_contatto,
                    &contatto_evidenziato);
            }

                scrivi_lista(inizio_lista_cercato,
                            &inizio_pagina_cercato,
                            &fine_pagina_cercato,
                            &cercato_evidenziato,
                            inizio_lista_contatto,
                            &inizio_pagina_contatto,
                            &fine_pagina_contatto,
                            &contatto_evidenziato);
        }

        else if (tasto == INVIO) {
            printf("\033[H\033[J");
            if (inizio_lista_cercato) mostra_contatto(leggi_contatto_cercato(cercato_evidenziato));
            else mostra_contatto(contatto_evidenziato);
            system("pause");
            printf("\033[H\033[J");

            scrivi_instestazione(ricerca_nome, ricerca_telefono);
            scrivi_lista(inizio_lista_cercato,
             &inizio_pagina_cercato,
             &fine_pagina_cercato,
             &cercato_evidenziato,
             inizio_lista_contatto,
             &inizio_pagina_contatto,
             &fine_pagina_contatto,
             &contatto_evidenziato);
        }

        else if ((tasto >= 48 && tasto <= 57) || (tasto >= 65 && tasto <= 90) || (tasto >= 97 && tasto <= 122) || tasto == ' ') {
            if (!tipo_ricerca)
                gestione_inserimento(ricerca_nome, tasto, LUNGHEZZA_RICERCA_NOME);
            else
                gestione_inserimento(ricerca_telefono, tasto, LUNGHEZZA_NUMERO_TELEFONO);

            nuova_ricerca_filtrata(&inizio_lista_cercato, inizio_lista_contatto, ricerca_nome, ricerca_telefono);

            inizio_pagina_cercato = NULL;
            fine_pagina_cercato = NULL;
            cercato_evidenziato = NULL;

            scrivi_lista(inizio_lista_cercato,
             &inizio_pagina_cercato,
             &fine_pagina_cercato,
             &cercato_evidenziato,
             inizio_lista_contatto,
             &inizio_pagina_contatto,
             &fine_pagina_contatto,
             &contatto_evidenziato);
        }

    }

    return 0;
}
