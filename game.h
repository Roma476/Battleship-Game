#ifndef GAME_H
#define GAME_H

#include <stdlib.h>
#include "game_types.h"
#include "bot.h"

void pulisci_buffer();
	
void stampa_titolo(bool pulisci);
void stampa_regole();
Modalita scelta_modalita();
void timer();

void modalita1(int campo1[DIM_CAMPO][DIM_CAMPO], int campo2[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore1, Giocatore *giocatore2);
void modalita2(int campo1[DIM_CAMPO][DIM_CAMPO], int campo2[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore1, Bot *bot);

bool gestisci_campo(int campo[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore);
bool controllo_vittoria(int campo[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore);

#endif