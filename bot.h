#ifndef BOT_H
#define BOT_H

#include <stdbool.h>
#include "game_types.h"

typedef struct {
    char nome[20];
    int navi_rimaste;
    int colpi_dati;
    int colpi_ricevuti;
    int colpi_a_segno;
} Bot;

void BOTposiziona_navi(int campo[DIM_CAMPO][DIM_CAMPO], Bot *bot);
bool BOTgestisci_campo(int campo[DIM_CAMPO][DIM_CAMPO], Bot *bot);

#endif
