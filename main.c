#include "game.h"

// Friciu Robert Gabriel, es_Battaglia-Navale, inizio: 2026.01.27  -  fine: 2026.03.03, righe: 708
	
// TO DO LIST: Aggiungere colori
	
int main() {
	int campo1[DIM_CAMPO][DIM_CAMPO] = {0};
	int campo2[DIM_CAMPO][DIM_CAMPO] = {0};
	
	Giocatore giocatore1 = {0};
	Giocatore giocatore2 = {0};
	Bot bot = {0};
	
	stampa_titolo(true);
	stampa_regole();
	
	if (scelta_modalita() == 1) {
		modalita1(campo1, campo2, &giocatore1, &giocatore2);
	} else {
		modalita2(campo1, campo2, &giocatore1, &bot);
	}
	
	return 0;
}
