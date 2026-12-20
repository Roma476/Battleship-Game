#include <stdbool.h>
#include <string.h>
#include "game.h"
#include "color.h"

// Friciu Robert Gabriel, es_Battaglia-Navale, inizio: 2026.01.27  -  fine: 2026.03.03, righe: 708
	
int main(int argc, char *argv[]) {
	bool colors_disabled = false;
	if (argc > 1 && (strcmp(argv[1], "--no-color") == 0 || strcmp(argv[1], "-nc") == 0)) {
		colors_disabled = true;
	}
	initialize_colors(colors_disabled);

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
