#ifndef BOARD_H
#define BOARD_H

#include "game_types.h"

void posiziona_navi(int campo[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore);
void inserisci_nave(int campo[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore, int lunghezza);
void stampa_campoPos(int campo[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore);
void stampa_campo(int campo1[DIM_CAMPO][DIM_CAMPO], int campo2[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore1, Giocatore *giocatore2);

#endif