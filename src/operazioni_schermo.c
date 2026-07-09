/*
 * operazioni_schermo.c
 *
 *  Created on: 15 ott 2025
 *      Author: MARCO DIANA
 */


#include "costanti.h"
#include "operazioni_schermo.h"
#include <windows.h>
#include "record.h"
#include <stdio.h>
#include <string.h>

/***********************************************
* FUNZIONE: void mostra_contatto(               *
*     const contatto *c)                        *
*                                               *
* DESCRIZIONE: Visualizza a schermo le          *
* informazioni del contatto formattate in       *
* un buffer grafico, inclusi nome, cognome,     *
* qualifica, telefono, email, indirizzo e info. *
*                                               *
* ARGOMENTI:                                    *
* const contatto *c: contatto da visualizzare   *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/03 - Versione 5                       *
***********************************************/
void mostra_contatto(const contatto * c) {
    HANDLE console;
    COORD dimensioni_buffer;
    COORD coordinate = {0 , 0};
    SMALL_RECT angoli;

    CHAR_INFO * buffer;
    char * campi[] = {
        "Nome: ",
        "Cognome: ",
        "Qualifica: ",
        "Telefono: ",
        "Email: ",
        "Indirizzo: ",
        "Info: "
    };
    char * contenuti[] = {
        leggi_nome_contatto(c),
        leggi_cognome_contatto(c),
        leggi_qualifica_contatto(c),
        leggi_telefono_contatto(c),
        leggi_email_contatto(c),
        leggi_indirizzo_contatto(c),
    };

    char * scrivi;

    int larghezza;
    int altezza;
    int dimensioni;

    int i;
    int k;
    int j;





    larghezza = CARATTERI_RIGA - 2*X_MOSTRA_CONTATTO;
    altezza = 2* (CAMPI_CONTATTO -1); // non consideriamo le info
    altezza += LUNGHEZZA_INFO / larghezza +2; // aggiungo lo spazio per le info

    dimensioni_buffer.X = larghezza;
    dimensioni_buffer.Y = altezza;

    angoli.Top = Y_MOSTRA_CONTATTO;
    angoli.Right = Y_MOSTRA_CONTATTO + larghezza;
    angoli.Left = X_MOSTRA_CONTATTO;
    angoli.Bottom = X_MOSTRA_CONTATTO + altezza;


    dimensioni = larghezza * altezza;

    buffer = malloc( dimensioni * sizeof(CHAR_INFO));

    i=0;
    while (i < CAMPI_CONTATTO -1)
    {
        k = i * larghezza;
        scrivi = concatena_stringhe(campi[i], contenuti[i]);
        j=0;
        while (j < strlen(scrivi)) {
            scrivi_carattere_buffer(buffer, k, leggi_carattere_stringa(scrivi, j));
            scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
            k++;
            j++;
        }
        while (j < larghezza)
        {
            scrivi_carattere_buffer(buffer, k, ' ');
            scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
            k++;
            j++;
        }
        j=0;
        while (j < larghezza){
            scrivi_carattere_buffer(buffer, k, ' ');
            scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
            k++;
            j++;
        }
        i++;
        free(scrivi);
    }

    // scrivo "Info: "

    k = i*larghezza;
    i=0;
    scrivi = campi[CAMPI_CONTATTO-1];
    while (i < strlen(scrivi))
    {
        scrivi_carattere_buffer(buffer, k+i, leggi_carattere_stringa(scrivi, i));
        scrivi_attributo_buffer(buffer, k+i, COLORE_STANDARD);
        i++;
    }

    while (i < larghezza)
    {
        scrivi_carattere_buffer(buffer, k+i, ' ');
        scrivi_attributo_buffer(buffer, k+i, COLORE_STANDARD);
        i++;
    }




    k += i;
    i=0;
    while (k < dimensioni && leggi_carattere_stringa(leggi_info_contatto(c), i) != '\0')
    {
        scrivi_carattere_buffer(buffer, k, leggi_carattere_stringa(leggi_info_contatto(c), i));
        scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
        k++;
        i++;
    }

    while (k < dimensioni)
    {
        scrivi_carattere_buffer(buffer, k, ' ');
        scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
        k++;
    }

    console = GetStdHandle(STD_OUTPUT_HANDLE);

    WriteConsoleOutput(console, buffer, dimensioni_buffer, coordinate, &angoli);
}



/***********************************************
* FUNZIONE: void CentraSchermo(                 *
*     char testo[])                             *
*                                               *
* DESCRIZIONE: Stampa a schermo il testo        *
* centrato orizzontalmente, riga per riga,      *
* rispettando la larghezza massima consentita.  *
*                                               *
* ARGOMENTI:                                    *
* char testo[]: stringa da visualizzare         *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/06 - Versione 4                       *
***********************************************/
void CentraSchermo(char testo[]){
    char *puntatoreTesto;
    char *fineRiga;
    char *puntoTaglio;
    char *limiteLinea;
    char *spazioTaglio;
    char *lettoreCaratteri;
    int lunghezzaRiga;
    int spaziPrima;

    puntatoreTesto = testo;
    while (*puntatoreTesto != '\0') {
        /* Determina dove finisce la riga corrente */
        fineRiga = puntatoreTesto;
        while (*fineRiga != '\0' && *fineRiga != '\n') {
            fineRiga++;
        }

        /* Calcola il punto di taglio iniziale */
        puntoTaglio   = fineRiga;
        lunghezzaRiga = puntoTaglio - puntatoreTesto;

        /* Se la riga supera la larghezza, trova l’ultimo spazio entro il limite */
        if (lunghezzaRiga > CARATTERI_RIGA) {
            limiteLinea = puntatoreTesto + CARATTERI_RIGA;
            spazioTaglio = limiteLinea;
            while (spazioTaglio > puntatoreTesto && *spazioTaglio != ' ') {
                spazioTaglio--;
            }
            puntoTaglio   = spazioTaglio;
            lunghezzaRiga = puntoTaglio - puntatoreTesto;
        }

        /* Calcola e stampa il padding di sinistra */
        spaziPrima = (CARATTERI_RIGA - lunghezzaRiga) / 2;
        while (spaziPrima > 0) {
            putchar(' ');
            spaziPrima--;
        }

        /* Stampa i caratteri della riga centrata */
        lettoreCaratteri = puntatoreTesto;
        while (lettoreCaratteri < puntoTaglio) {
            putchar(*lettoreCaratteri);
            lettoreCaratteri++;
        }
        putchar('\n');

        /* Avanza oltre il testo stampato e salta spazi o newline */
        puntatoreTesto = puntoTaglio;
        while (*puntatoreTesto == ' ' || *puntatoreTesto == '\n') {
            puntatoreTesto++;
        }
    }

}



/***********************************************
* FUNZIONE: void lista_contatti(                *
*     contatto *inizio_pagina,                  *
*     contatto *fine_pagina,                    *
*     contatto *evidenziato)                    *
*                                               *
* DESCRIZIONE: Visualizza a schermo una pagina  *
* di contatti formattata in un buffer grafico,  *
* evidenziando il contatto selezionato.         *
*                                               *
* ARGOMENTI:                                    *
* contatto *inizio_pagina: primo contatto vis.  *
* contatto *fine_pagina: ultimo contatto vis.   *
* contatto *evidenziato: contatto selezionato   *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/01 - Versione 3                       *
***********************************************/
void lista_contatti(contatto * inizio_pagina, contatto * fine_pagina, contatto * evidenziato)
{
    HANDLE console;
    COORD dimensioni = {LARGHEZZA_BUFFER, NUMERO_CONTATTI_PER_PAGINA};
    COORD coordinate = {0 , 0};
    SMALL_RECT angoli = { X_INIZIO_LISTA_CONTATTI, Y_INIZIO_LISTA_CONTATTI, X_INIZIO_LISTA_CONTATTI + LARGHEZZA_BUFFER, Y_INIZIO_LISTA_CONTATTI + NUMERO_CONTATTI_PER_PAGINA};
    contatto * scrivere;
    CHAR_INFO * buffer;

    const char * cognome;
    const char * nome;
    const char * telefono;

    int i;
    int k;
    int j;

    if (inizio_pagina == NULL) return;

    buffer = (CHAR_INFO *)calloc(LARGHEZZA_BUFFER * NUMERO_CONTATTI_PER_PAGINA, sizeof(CHAR_INFO));
    if (buffer == NULL) return;

    scrivere = inizio_pagina;
    i = 0;
    k = 0;

    while (i < NUMERO_CONTATTI_PER_PAGINA && scrivere != NULL && scrivere != fine_pagina)
    {
        cognome = leggi_cognome_contatto(scrivere);
        nome = leggi_nome_contatto(scrivere);
        telefono = leggi_telefono_contatto(scrivere);

        if (cognome == NULL) cognome = "\0";
        if (nome == NULL) nome = "\0";
        if (telefono == NULL) telefono = "\0";

        // cognome
        j = 0;
        while (j < strlen(cognome))
        {
            scrivi_carattere_buffer(buffer, k, leggi_carattere_stringa(cognome, j));
            if (scrivere == evidenziato) scrivi_attributo_buffer(buffer, k, GRASSETTO);
            else scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
            k++;
            j++;
        }

        // riempimento fino alla zona nome
        while (j < DISTANZA_NOME_COGNOME + LUNGHEZZA_NOME_COGNOME)
        {
            scrivi_carattere_buffer(buffer, k, ' ');
            scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
            k++;
            j++;
        }

        // nome
        j = 0;
        while (j < strlen(nome))
        {
            scrivi_carattere_buffer(buffer, k, leggi_carattere_stringa(nome, j));
            if (scrivere == evidenziato) scrivi_attributo_buffer(buffer, k, GRASSETTO);
            else scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
            k++;
            j++;
        }

        // riempimento tra nome e telefono
        while (j < LUNGHEZZA_NOME_COGNOME + DISTANZA_COGNOME_TELEFONO)
        {
            scrivi_carattere_buffer(buffer, k, ' ');
            scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
            k++;
            j++;
        }

        // telefono
        j = 0;
        while (j < strlen(telefono))
        {
            scrivi_carattere_buffer(buffer, k, leggi_carattere_stringa(telefono, j));
            if (scrivere == evidenziato) scrivi_attributo_buffer(buffer, k, GRASSETTO);
            else scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
            k++;
            j++;
        }

        // riempimento finale riga
        while (j < LUNGHEZZA_NUMERO_TELEFONO)
        {
            scrivi_carattere_buffer(buffer, k, ' ');
            scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
            k++;
            j++;
        }

        scrivere = leggi_next_contatto(scrivere);
        i++;
    }

    // riempimento residuo del buffer
    while (k < LARGHEZZA_BUFFER * NUMERO_CONTATTI_PER_PAGINA)
    {
        scrivi_carattere_buffer(buffer, k, ' ');
        scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
        k++;
    }

    console = GetStdHandle(STD_OUTPUT_HANDLE);
    WriteConsoleOutput(console, buffer, dimensioni, coordinate, &angoli);

    free(buffer);
}



/***********************************************
* FUNZIONE: void lista_cercato(                 *
*     cercato *inizio_pagina,                   *
*     cercato *fine_pagina,                     *
*     cercato *evidenziato)                     *
*                                               *
* DESCRIZIONE: Visualizza a schermo una pagina  *
* di risultati cercati formattata in un buffer, *
* evidenziando il contatto selezionato.         *
*                                               *
* ARGOMENTI:                                    *
* cercato *inizio_pagina: primo risultato vis.  *
* cercato *fine_pagina: ultimo risultato vis.   *
* cercato *evidenziato: risultato selezionato   *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/04 - Versione 5                       *
***********************************************/
void lista_cercato(cercato *inizio_pagina, cercato *fine_pagina, cercato *evidenziato) {
    HANDLE console;
    COORD dimensioni = {LARGHEZZA_BUFFER, NUMERO_CONTATTI_PER_PAGINA};
    COORD coordinate = {0, 0};
    SMALL_RECT angoli = {
        X_INIZIO_LISTA_CONTATTI,
        Y_INIZIO_LISTA_CONTATTI,
        X_INIZIO_LISTA_CONTATTI + LARGHEZZA_BUFFER,
        Y_INIZIO_LISTA_CONTATTI + NUMERO_CONTATTI_PER_PAGINA
    };

    cercato *scrivere;
    contatto *c;
    CHAR_INFO *buffer;
    const char *cognome;
    const char *nome;
    const char *telefono;
    int i;
    int j;
    int k;
    int condizione_valida;

    buffer = (CHAR_INFO *)calloc(LARGHEZZA_BUFFER * NUMERO_CONTATTI_PER_PAGINA, sizeof(CHAR_INFO));

    scrivere = inizio_pagina;
    c = NULL;
    cognome = NULL;
    nome = NULL;
    telefono = NULL;
    i = 0;
    k = 0;
    condizione_valida = 1;

    if (inizio_pagina == NULL || buffer == NULL) condizione_valida = 0;

    if (condizione_valida == 1)
    {
        while (i < NUMERO_CONTATTI_PER_PAGINA && scrivere != NULL && (scrivere != fine_pagina || i == 0))
        {
            c = leggi_contatto_cercato(scrivere);
            cognome = leggi_cognome_contatto(c);
            nome = leggi_nome_contatto(c);
            telefono = leggi_telefono_contatto(c);

            if (cognome == NULL) cognome = "\0";
            if (nome == NULL) nome = "\0";
            if (telefono == NULL) telefono = "\0";

            // cognome
            j = 0;
            while (j < strlen(cognome))
            {
                scrivi_carattere_buffer(buffer, k, leggi_carattere_stringa(cognome, j));
                scrivi_attributo_buffer(buffer, k, (scrivere == evidenziato) ? GRASSETTO : COLORE_STANDARD);
                k++;
                j++;
            }
            while (j < DISTANZA_NOME_COGNOME + LUNGHEZZA_NOME_COGNOME)
            {
                scrivi_carattere_buffer(buffer, k, ' ');
                scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
                k++;
                j++;
            }

            // nome
            j = 0;
            while (j < strlen(nome))
            {
                scrivi_carattere_buffer(buffer, k, leggi_carattere_stringa(nome, j));
                scrivi_attributo_buffer(buffer, k, (scrivere == evidenziato) ? GRASSETTO : COLORE_STANDARD);
                k++;
                j++;
            }
            while (j < LUNGHEZZA_NOME_COGNOME + DISTANZA_COGNOME_TELEFONO)
            {
                scrivi_carattere_buffer(buffer, k, ' ');
                scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
                k++;
                j++;
            }

            // telefono
            j = 0;
            while (j < strlen(telefono))
            {
                scrivi_carattere_buffer(buffer, k, leggi_carattere_stringa(telefono, j));
                scrivi_attributo_buffer(buffer, k, (scrivere == evidenziato) ? GRASSETTO : COLORE_STANDARD);
                k++;
                j++;
            }
            while (j < LUNGHEZZA_NUMERO_TELEFONO)
            {
                scrivi_carattere_buffer(buffer, k, ' ');
                scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
                k++;
                j++;
            }

            scrivere = leggi_next_cercato(scrivere);
            i++;
        }
    }

    // riempimento residuo del buffer
    while (k < LARGHEZZA_BUFFER * NUMERO_CONTATTI_PER_PAGINA)
    {
        scrivi_carattere_buffer(buffer, k, ' ');
        scrivi_attributo_buffer(buffer, k, COLORE_STANDARD);
        k++;
    }

    console = GetStdHandle(STD_OUTPUT_HANDLE);

    if (condizione_valida == 1)
        WriteConsoleOutput(console, buffer, dimensioni, coordinate, &angoli);

    if (buffer != NULL)
        free(buffer);
}



/***********************************************
* FUNZIONE: void gotoxy(                        *
*     int x,                                    *
*     int y)                                    *
*                                               *
* DESCRIZIONE: Sposta il cursore della console  *
* alla posizione (x, y) specificata.            *
*                                               *
* ARGOMENTI:                                    *
* int x: coordinata orizzontale                 *
* int y: coordinata verticale                   *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/05 - Versione 3                       *
***********************************************/
void gotoxy(int x, int y) {
    COORD pos;
    HANDLE console;
    pos.X = x;
    pos.Y = y;
    console = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(console, pos);
}



/***********************************************
* FUNZIONE: void scrivi_instestazione(          *
*     char *ricerca_nome,                       *
*     char *ricerca_telefono)                   *
*                                               *
* DESCRIZIONE: Pulisce lo schermo e stampa      *
* l'intestazione principale e le barre di       *
* ricerca per nome e telefono.                  *
*                                               *
* ARGOMENTI:                                    *
* char *ricerca_nome: stringa di ricerca nome   *
* char *ricerca_telefono: stringa di telefono   *
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/06 - Versione 4                       *
***********************************************/
void scrivi_instestazione(char * ricerca_nome, char * ricerca_telefono) {
    // Visualizzazione unica e centralizzata
        printf("\033[H\033[J");
        CentraSchermo(INTESTAZIONE);
        putchar('\n');
        printf("%s", INTESTAZIONE_RICERCA);
        gotoxy(COLONNA_RICERCA_NOME, INIZIO_RICERCA_NOME);
        printf("%s", ricerca_nome);
        gotoxy(COLONNA_RICERCA_TELEFONO, INIZIO_RICERCA_NOME + 1);
        printf("%s", ricerca_telefono);


}



/***********************************************
* FUNZIONE: void scrivi_lista(                  *
*     cercato *inizio_lista_cercato,            *
*     cercato **inizio_pagina_cercato,          *
*     cercato **fine_pagina_cercato,            *
*     cercato **cercato_evidenziato,            *
*     contatto *inizio_lista_contatto,          *
*     contatto **inizio_pagina_contatto,        *
*     contatto **fine_pagina_contatto,          *
*     contatto **contatto_evidenziato)          *
*                                               *
* DESCRIZIONE: Visualizza a schermo la lista    *
* dei contatti o dei risultati cercati,         *
* aggiornando i puntatori di pagina e           *
* l'evidenziato se necessario.                  *
*                                               *
* ARGOMENTI:                                    *
* cercato *inizio_lista_cercato: lista cercati  *
* cercato **inizio_pagina_cercato: primo elem.  *
* cercato **fine_pagina_cercato: ultimo elem.   *
* cercato **cercato_evidenziato: nodo attivo    *
* contatto *inizio_lista_contatto: lista contatti*
* contatto **inizio_pagina_contatto: primo elem.*
* contatto **fine_pagina_contatto: ultimo elem. *
* contatto **contatto_evidenziato: contatto att.*
*                                               *
* RITORNO: Nessuno                              *
*                                               *
* MODIFICHE:                                    *
* 2025/11/02 - Versione 4                       *
***********************************************/
void scrivi_lista(cercato *inizio_lista_cercato,
                  cercato **inizio_pagina_cercato,
                  cercato **fine_pagina_cercato,
                  cercato **cercato_evidenziato,
                  contatto *inizio_lista_contatto,
                  contatto **inizio_pagina_contatto,
                  contatto **fine_pagina_contatto,
                  contatto **contatto_evidenziato) {
    int i;
    if (inizio_lista_cercato) {
        if(!*inizio_pagina_cercato || !*fine_pagina_cercato){
            *inizio_pagina_cercato = inizio_lista_cercato;
            *cercato_evidenziato = *inizio_pagina_cercato;
            *fine_pagina_cercato = *inizio_pagina_cercato;
            i=0;
            while (i < NUMERO_CONTATTI_PER_PAGINA && leggi_next_cercato(*fine_pagina_cercato) != inizio_lista_cercato)
            {
                *fine_pagina_cercato = leggi_next_cercato(*fine_pagina_cercato);
                i++;
            }
        }

        lista_cercato(*inizio_pagina_cercato, *fine_pagina_cercato, *cercato_evidenziato);
    }else
        lista_contatti(*inizio_pagina_contatto, *fine_pagina_contatto, *contatto_evidenziato);

}









