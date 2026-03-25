#ifndef BOT_H
#define BOT_H

#include <stdbool.h>

#define DIM_CAMPO 10

struct Bot {
    char nome[20];
    int navi_rimaste;
    int colpi_dati;
    int colpi_ricevuti;
    int colpi_a_segno;
};

void BOTposiziona_navi(int campo[DIM_CAMPO][DIM_CAMPO], struct Bot *bot);
bool BOTgestisci_campo(int campo[DIM_CAMPO][DIM_CAMPO], struct Bot *bot);

#endif
