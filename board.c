#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "board.h"
#include "game.h"

void posiziona_navi(int campo[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore) {
	giocatore->navi_rimaste = 4;
	
	printf("\t\t\t\t\t\t\t\t     POSIZIONE LE TUE NAVI\n");
	printf("\nBenvenuto %s\n", giocatore->nome);
	printf("Terreno di gioco:\n");
	stampa_campoPos(campo, giocatore);
	
	printf("\n\nNavi disponibili:\n");
	printf("NNN\tNNN\tNNN\tN");
	inserisci_nave(campo, giocatore, NAVE_3A);
	
	printf("\n\nNavi disponibili:\n");
	printf("NNN\tNNN\tN");
	inserisci_nave(campo, giocatore, NAVE_3B);
	
	printf("\n\nNavi disponibili:\n");
	printf("NNN\tN");
	inserisci_nave(campo, giocatore, NAVE_3C);
	
	printf("\n\nNavi disponibili:\n");
	printf("N");
	inserisci_nave(campo, giocatore, NAVE_1);
}

void inserisci_nave(int campo[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore, int lunghezza) {
    int riga, colonna;
    char col;
    char orientamento;
    bool valido;
	
    do {
        valido = true;
	
        printf("\nPosiziona una nave lunga %d\n", lunghezza);
        printf("Riga (1-%d): ", DIM_CAMPO);
        scanf("%d", &riga);
        pulisci_buffer();
	
        printf("Colonna (A-J): ");
        scanf(" %c", &col);
        pulisci_buffer();
	
        col = toupper(col);
        colonna = col - 'A';
	
        // Orientamento automatico navi 1x1
        if (lunghezza == 1) {
            orientamento = 'O';
        } else {
            printf("Orientamento (O = Orizzontale, V = Verticale): ");
            orientamento = getchar();
            orientamento = toupper(orientamento);
            pulisci_buffer();
        }
	
        // Controllo base coordinate
        if (riga < 1 || riga > DIM_CAMPO || colonna < 0 || colonna >= DIM_CAMPO) {
            printf("ERRORE! Coordinate fuori dal campo! Ritenta.\n");
            valido = false;
            continue;
        }
	
        // Controllo orientamento
        if (orientamento != 'O' && orientamento != 'V') {
            printf("ERRORE! Orientamento non valido! Usa O oppure V.\n");
            valido = false;
            continue;
        }
	
        // Controllo se la nave entra tutta nel campo
        if ((orientamento == 'O') && (colonna + lunghezza > DIM_CAMPO)) {
            printf("ERRORE! La nave esce dal bordo orizzontale! Ritenta.\n");
            valido = false;
            continue;
        }
        if ((orientamento == 'V') && (riga - 1 + lunghezza > DIM_CAMPO)) {
            printf("ERRORE! La nave esce dal bordo verticale! Ritenta.\n");
            valido = false;
            continue;
        }
	
        // Controllo celle libere
        for (int i = 0; i < lunghezza; i++) {
            int r = riga - 1 + ((orientamento == 'V') ? i : 0);
            int c = colonna + ((orientamento == 'O') ? i : 0);
            if (campo[r][c] != 0) {
                printf("ERRORE! Spazio occupato! Ritenta.\n");
                valido = false;
                break;
            }
        }
	
    } while (!valido);
	
    // Inserimento nave nel campo
    for (int i = 0; i < lunghezza; i++) {
        int r = riga - 1 + ((orientamento == 'V') ? i : 0);
        int c = colonna + ((orientamento == 'O') ? i : 0);
        campo[r][c] = 2;
    }
	
    printf("Nave posizionata con successo!\n");
    stampa_titolo(true);
    stampa_campoPos(campo, giocatore);
}
	
void stampa_campoPos(int campo[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore) {
	bool turno_giocatore1 = true;
	stampa_titolo(true);
	
	if (turno_giocatore1) {
		printf("Campo %s\n", giocatore->nome);
		// PRIMA RIGA DELLA TABELLA - LETTERE
		for (int i = 0; i < DIM_CAMPO+1; i++) {
			if (i == 0) {
				printf("%5c |", LETTERE[i]);
			} else if (i == DIM_CAMPO) {
				printf("%2c", LETTERE[i]);
			} else {
				printf("%2c |", LETTERE[i]);
			}
		}
	
		// PRIMA COLONNA DELLA TABELLA - NUMERI + separatori celle
		for (int i = 0; i < DIM_CAMPO; i++) {
			printf("\n%d", i+1);
	
			for (int j = 0; j < DIM_CAMPO; j++) {
				if (j == 0 && i == DIM_CAMPO-1) {
					switch (campo[i][j]) {
						case 0: printf("| ~ |"); break;
						case 2: printf("| N |"); break;
						default: system("cls"); printf("\nERRORE! Il programma ha riscontrato un errore sconosciuto alla riga 281!"); break;
					}
				} else if (j == 0) {
					switch (campo[i][j]) {
						case 0: printf(" | ~ |"); break;
						case 2: printf(" | N |"); break;
						default: system("cls"); printf("\nERRORE! Il programma ha riscontrato un errore sconosciuto alla riga 281!"); break;
					}
				} else {
					switch (campo[i][j]) {
						case 0: printf(" ~ |"); break;
						case 2: printf(" N |"); break;
						default: system("cls"); printf("\nERRORE! Il programma ha riscontrato un errore sconosciuto alla riga 281!"); break;
					}
				}
			}
		}
	}
}

void stampa_campo(int campo1[DIM_CAMPO][DIM_CAMPO], int campo2[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore1, Giocatore *giocatore2) {
	bool turno_giocatore1 = true;
	
	// CAMPO DEL GIOCATORE PRINCIPALE
	if (turno_giocatore1) {
		printf("\n\nCampo %s\n", giocatore1->nome);
		// PRIMA RIGA DELLA TABELLA - LETTERE
		for (int i = 0; i < DIM_CAMPO; i++) {
			if (i == 0) {
				printf("%5c |", LETTERE[i]);
			} else if (i == DIM_CAMPO) {
				printf("%2c", LETTERE[i]);
			} else {
				printf("%2c |", LETTERE[i]);
			}
		}
	
		// PRIMA COLONNA DELLA TABELLA - NUMERI + separatori celle
		for (int i = 0; i < DIM_CAMPO; i++) {
			printf("\n%d", i+1);
	
			for (int j = 0; j < DIM_CAMPO; j++) {
				if (j == 0 && i == DIM_CAMPO-1) {
					switch (campo1[i][j]) {
						case 0: printf("| ~ |"); break;
						case 1: printf("| X |"); break;
						case 2: printf("| ~ |"); break;
						case 3: printf("| : |"); break;
						default: system("cls"); printf("\nERRORE! Il programma ha riscontrato un errore sconosciuto alla riga 448!"); break;
					}
				} else if (j == 0) {
					switch (campo1[i][j]) {
						case 0: printf(" | ~ |"); break;
						case 1: printf(" | X |"); break;
						case 2: printf(" | ~ |"); break;
						case 3: printf(" | : |"); break;
						default: system("cls"); printf("\nERRORE! Il programma ha riscontrato un errore sconosciuto alla riga 456!"); break;
					}
				} else {
					switch (campo1[i][j]) {
						case 0: printf(" ~ |"); break;
						case 1: printf(" X |"); break;
						case 2: printf(" ~ |"); break;
						case 3: printf(" : |"); break;
						default: system("cls"); printf("\nERRORE! Il programma ha riscontrato un errore sconosciuto alla riga 464!"); break;
					}
				}
			}
		}
	}
		
	// CAMPO DELL'AVVERSARIO
	if (turno_giocatore1) {
		printf("\n\nCampo %s\n", giocatore2->nome);
		// PRIMA RIGA DELLA TABELLA - LETTERE
		for (int i = 0; i < DIM_CAMPO; i++) {
			if (i == 0) {
				printf("%5c |", LETTERE[i]);
			} else if (i == DIM_CAMPO) {
				printf("%2c", LETTERE[i]);
			} else {
				printf("%2c |", LETTERE[i]);
			}
		}
	
		// PRIMA COLONNA DELLA TABELLA - NUMERI + separatori celle
		for (int i = 0; i < DIM_CAMPO; i++) {
			printf("\n%d", i+1);
	
			for (int j = 0; j < DIM_CAMPO; j++) {
				if (j == 0 && i == DIM_CAMPO-1) {
					switch (campo2[i][j]) {
						case 0: printf("| ~ |"); break;
						case 1: printf("| X |"); break;
						case 2: printf("| ~ |"); break;
						case 3: printf("| : |"); break;
						default: system("cls"); printf("\nERRORE! Il programma ha riscontrato un errore sconosciuto alla riga 496!"); break;
					}
				} else if (j == 0) {
					switch (campo2[i][j]) {
						case 0: printf(" | ~ |"); break;
						case 1: printf(" | X |"); break;
						case 2: printf(" | ~ |"); break;
						case 3: printf(" | : |"); break;
						default: system("cls"); printf("\nERRORE! Il programma ha riscontrato un errore sconosciuto alla riga 504!"); break;
					}
				} else {
					switch (campo2[i][j]) {
						case 0: printf(" ~ |"); break;
						case 1: printf(" X |"); break;
						case 2: printf(" ~ |"); break;
						case 3: printf(" : |"); break;
						default: system("cls"); printf("\nERRORE! Il programma ha riscontrato un errore sconosciuto alla riga 512!"); break;
					}
				}
			}
		}
	}
}
