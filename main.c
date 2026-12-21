#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "game.h"
#include "color.h"

// Friciu Robert Gabriel, es_Battaglia-Navale, inizio: 2026.01.27  -  fine: 2026.03.03, righe: 708
	
/* TO DO:
	Give colors to printf
	Implement sockets for online mode
*/

int main(int argc, char *argv[]) {
	bool colors_disabled = false;
	if (argc > 1 && (strcmp(argv[1], "--no-color") == 0 || strcmp(argv[1], "-nc") == 0)) {
		colors_disabled = true;
	}
	initialize_colors(colors_disabled);

	int campo1[DIM_CAMPO][DIM_CAMPO] = {ACQUA};
	int campo2[DIM_CAMPO][DIM_CAMPO] = {ACQUA};
	
	Giocatore giocatore1 = {0};
	Giocatore giocatore2 = {0};
	Bot bot = {0};
	
	stampa_titolo(true);
	stampa_regole();

	switch (scelta_modalita()) {
		case LOCAL_PVP:
			modalita1(campo1, campo2, &giocatore1, &giocatore2);
			break;
		case PVE:
			modalita2(campo1, campo2, &giocatore1, &bot);
			break;
		case ONLINE_PVP:
		case MODALITA_ERRORE:
			return 1;
		default:
			printf("Errore: modalita non supportata.\n");
			return 1;
	}
	
	return 0;
}
