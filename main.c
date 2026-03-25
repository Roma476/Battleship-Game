#include "bot.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <windows.h>
#include <unistd.h>
	
// Friciu Robert Gabriel, es_Battaglia-Navale, inizio: 2026.01.27  -  fine: 2026.03.03, righe: 708
	
// TO DO LIST: Aggiungere colori
	
#define LETTERE "ABCDEFGHIJ"
	
#define NAVE_3A 3
#define NAVE_3B 3
#define NAVE_3C 3
#define NAVE_1  1

struct Giocatore {
	char nome[20];
	int navi_rimaste;
	int colpi_dati;
	int colpi_a_segno;
};
	
void pulisci_buffer();
	
void stampa_titolo(bool pulisci);
void stampa_regole();
	
int scelta_modalita();
	
void modalita1(int campo1[DIM_CAMPO][DIM_CAMPO], int campo2[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore1, struct Giocatore *giocatore2);
void modalita2(int campo1[DIM_CAMPO][DIM_CAMPO], int campo2[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore1, struct Bot *bot);
	
// Funzioni usate in modalita
void timer();
void posiziona_navi(int campo[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore);
void stampa_campoPos(int campo[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore);
void inserisci_nave(int campo[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore, int lunghezza);
void stampa_campo(int campo1[DIM_CAMPO][DIM_CAMPO], int campo2[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore1, struct Giocatore *giocatore2);
bool gestisci_campo(int campo[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore);
bool controllo_vittoria(int campo[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore);
	
// MAIN - MAIN - MAIN - MAIN - MAIN - MAIN - MAIN - MAIN - MAIN - MAIN - MAIN - MAIN - MAIN - MAIN - MAIN - MAIN
	
int main() {
	int campo1[DIM_CAMPO][DIM_CAMPO] = {0};
	int campo2[DIM_CAMPO][DIM_CAMPO] = {0};
	
	struct Giocatore giocatore1 = {0};
	struct Giocatore giocatore2 = {0};
	giocatore1.colpi_dati = 0;
	giocatore1.colpi_a_segno = 0;
	giocatore2.colpi_dati = 0;
	giocatore2.colpi_a_segno = 0;
	struct Bot bot;
	
	
	stampa_titolo(true);
	stampa_regole();
	
	if (scelta_modalita() == 1) {
		modalita1(campo1, campo2, &giocatore1, &giocatore2);
	} else {
		modalita2(campo1, campo2, &giocatore1, &bot);
	}
	
	return 0;
}
	
// FUNZIONI - FUNZIONI - FUNZIONI - FUNZIONI - FUNZIONI - FUNZIONI - FUNZIONI - FUNZIONI - FUNZIONI - FUNZIONI - FUNZIONI - FUNZIONI
	
void pulisci_buffer() {
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}
	
void stampa_titolo(bool pulisci) {
	if (pulisci) {
		system("cls");
	}
	
	printf("\t\t\t\t\t\t\t============================================\n");
	printf("\t\t\t\t\t\t\t\t\tBATTAGLIA NAVALE\n");
	printf("\t\t\t\t\t\t\t\t Made by Robert Gabriel Friciu\n");
	printf("\t\t\t\t\t\t\t============================================\n\n");
}
	
void stampa_regole() {
	char consenso;
	
	printf("Leggere prima di giocare:\n");
	printf("Dopo aver posizionato le navi, si attachera\' a turni.\nSe il colpo finira\' in acqua verra\' segnato con ~, se invece colpira\' una nave sara\' segnato con X e quando si affondera\' una nave verra segnata di arancione.\n");
	printf("Clicca 'INVIO' per dichiarare di aver letto le regole: ");
	consenso = getchar();
	
	while (consenso != '\n') {
		pulisci_buffer();
		stampa_titolo(true);
		printf("\n\t\t\t\tATTENZIONE: NON PUOI COMINCIARE A GIOCARE SENZA AVER DICHIARATO DI AVER LETTO LE REGOLE!\n\n");
		printf("Leggere prima di giocare:\n");
		printf("Dopo aver posizionato le navi, si attachera\' a turni, prima il giocatore poi il bot.\nSe il colpo finira\' in acqua verra\' segnato con *, se invece colpira\' una nave sara\' segnato con 0 quando si affondera\'la nave sara\' segnata con =\n");
		printf("Clicca 'INVIO' per dichiarare di aver letto le regole?: ");
		consenso = getchar();
	}
	stampa_titolo(true);
}
	
int scelta_modalita() {
	int scelta;
	printf("Seleziona il tuo sfidante:\n\t1.Persona Fisica\n\t2.Bot\nSCELTA: ");
	scanf("%d", &scelta);
	while (scelta != 1 && scelta != 2) {
		pulisci_buffer();
		stampa_titolo(true);
		printf("\n\t\t\t\t\t\tATTENZIONE: PER SELEZIONARE LA PROPRIA SCELTA INSERIRE 1 O 2!\n\n");
		printf("Seleziona il tuo sfidante:\n\t1.Persona Fisica\n\t2.Bot\nSCELTA: ");
		scanf("%d", &scelta);
	}
	if (scelta == 1) {
		return 1;
	} else {
		return 2;
	}
}
	
void modalita1(int campo1[DIM_CAMPO][DIM_CAMPO], int campo2[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore1, struct Giocatore *giocatore2) {
	pulisci_buffer();
	stampa_titolo(true);

	printf("\t\t\tATTENZIONE: Quando il programma fa partire un countdown di 5 secondi passa il pc al tuo avversario e non guardare lo schermo.\n\n");
	printf("\tGIOCATORE 1\n");
	printf("Nome:\t");
	fgets(giocatore1->nome, sizeof(giocatore1->nome), stdin);
	giocatore1->nome[strcspn(giocatore1->nome, "\n")] = '\0';
	stampa_titolo(true);
	
	posiziona_navi(campo1, giocatore1);
	timer();
		
	stampa_titolo(true);
	printf("\t\t\tATTENZIONE: Quando il programma fa partire un countdown di 5 secondi passa il pc al tuo avversario e non guardare lo schermo.\n\n");
	printf("\tGIOCATORE 2\n");
	printf("Nome:\t");
	fgets(giocatore2->nome, sizeof(giocatore2->nome), stdin);
	giocatore2->nome[strcspn(giocatore2->nome, "\n")] = '\0';
	stampa_titolo(true);
	
	posiziona_navi(campo2, giocatore2);
		
	// LOGICA GIOCO
	bool running = true;
	while (running) {
		do {
			stampa_titolo(true);
			printf("\t\t\t\t\t\t\t\t\tTURNO DI: %s\n", giocatore1->nome);
			stampa_campo(campo1, campo2, giocatore1, giocatore2);
			if (controllo_vittoria(campo2, giocatore1)) {
				running = false;
				return;
			}
		} while (gestisci_campo(campo2, giocatore1) == true);
		stampa_titolo(true);
		printf("\t\t\t\t\t\t\t\t\tTURNO DI: %s\n", giocatore1->nome);
		stampa_campo(campo1, campo2, giocatore1, giocatore2);
			
			
		do {
			stampa_titolo(true);
			printf("\t\t\t\t\t\t\t\t\tTURNO DI: %s\n", giocatore2->nome);
			stampa_campo(campo1, campo2, giocatore1, giocatore2);
			if (controllo_vittoria(campo1, giocatore2)) {
				running = false;
				return;
			}
		} while (gestisci_campo(campo1, giocatore2) == true);
		stampa_titolo(true);
		printf("\t\t\t\t\t\t\t\t\tTURNO DI: %s\n", giocatore2->nome);
		stampa_campo(campo1, campo2, giocatore1, giocatore2);
	}
}
	
void modalita2(int campo1[DIM_CAMPO][DIM_CAMPO], int campo2[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore1, struct Bot *bot) {
    // Struct solo per le stampe
    struct Giocatore bot_giocatore = {0};
    strcpy(bot_giocatore.nome, "BOT");
    bot_giocatore.navi_rimaste = 4;
    bot_giocatore.colpi_dati = 0;
    bot_giocatore.colpi_a_segno = 0;

    pulisci_buffer();
    stampa_titolo(true);

    printf("\tGIOCATORE 1\n");
    printf("Nome:\t");
    fgets(giocatore1->nome, sizeof(giocatore1->nome), stdin);
    giocatore1->nome[strcspn(giocatore1->nome, "\n")] = '\0';
    stampa_titolo(true);

    posiziona_navi(campo1, giocatore1);
    BOTposiziona_navi(campo2, bot);

    // LOGICA GIOCO
    bool running = true;
    while (running) {
        do {
            stampa_titolo(true);
            printf("\t\t\t\t\t\t\t\t\tTURNO DI: %s\n", giocatore1->nome);
            stampa_campo(campo1, campo2, giocatore1, &bot_giocatore);
            if (controllo_vittoria(campo2, giocatore1)) {
                running = false;
                return;
            }
        } while (gestisci_campo(campo2, giocatore1) == true);
        
        // aggiorna valori per stats
        bot_giocatore.colpi_dati = bot->colpi_dati;
		bot_giocatore.colpi_a_segno = bot->colpi_a_segno;
		bot_giocatore.navi_rimaste = bot->navi_rimaste;

        stampa_titolo(true);
        printf("\t\t\t\t\t\t\t\t\tTURNO DI: %s\n", giocatore1->nome);
        stampa_campo(campo1, campo2, giocatore1, &bot_giocatore);

        do {
            stampa_titolo(true);
            printf("\t\t\t\t\t\t\t\t\tTURNO DEL BOT\n");
            stampa_campo(campo1, campo2, giocatore1, &bot_giocatore);
            if (controllo_vittoria(campo1, &bot_giocatore)) {
                running = false;
                return;
            }
        } while (BOTgestisci_campo(campo1, bot) == true);

        stampa_titolo(true);
        printf("\t\t\t\t\t\t\t\t\tTURNO DEL BOT\n");
        stampa_campo(campo1, campo2, giocatore1, &bot_giocatore);
    }
}
	
void posiziona_navi(int campo[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore) {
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

void timer() {
	stampa_titolo(true);
	printf("\t\t\t\t\t     ATTENZIONE: PASSA IL PC AL TUO AVVERSARIO E NON GUARDARE LO SCHERMO!\n\n");
	for (int i = 3; i > 0; i--) {
		printf("\t\t\t\t\t\t\t\t\t   %d", i);
		for (int j = 0; j < 4; j++) {
			printf(".");
			Sleep(250);
		}
		printf("\n");
	}
	printf("\t\t\t\t\t\t\t\t\t  !!!!!!");
	Sleep(750);
	stampa_titolo(true);
}
	
// LEGENDA: campo 0 = acqua, 2 = nave non posizionata
void inserisci_nave(int campo[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore, int lunghezza) {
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
	
void stampa_campoPos(int campo[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore) {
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
	
bool gestisci_campo(int campo[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore) {
    int riga;
    int colonna;
    char col;
	
    // input
    printf("\n\nInserisci la coordinata del colpo:\n");
    printf("Riga (1-%d): ", DIM_CAMPO);
    scanf("%d", &riga);
    pulisci_buffer();
	
    printf("Colonna (A-J): ");
    scanf(" %c", &col);
    pulisci_buffer();
	
    col = toupper(col);
    riga = riga - 1;          
    colonna = col - 'A';      
	
    if (riga < 0 || riga >= DIM_CAMPO || colonna < 0 || colonna >= DIM_CAMPO) {
        printf("\nERRORE: coordinata fuori dal campo!\n");
        Sleep(1000);
        return false;
    }
	
    giocatore->colpi_dati++;
	
    // gestione
    if (campo[riga][colonna] == 0) {
        campo[riga][colonna] = 3;  
        return false; 
    } 
    else if (campo[riga][colonna] == 2) {
        campo[riga][colonna] = 1;   
        giocatore->colpi_a_segno++;
        return true;
    }
	
    return false;
}
	
// LEGENDA:  campo 0 = acqua, 2 = nave non colpita, 1 = nave colpita, 3 = acqua colpita
void stampa_campo(int campo1[DIM_CAMPO][DIM_CAMPO], int campo2[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore1, struct Giocatore *giocatore2) {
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
	
bool controllo_vittoria(int campo[DIM_CAMPO][DIM_CAMPO], struct Giocatore *giocatore) {
	int percentuale;
	
    for (int i = 0; i < DIM_CAMPO; i++) {
        for (int j = 0; j < DIM_CAMPO; j++) {
            if (campo[i][j] == 2) {
                return false; 
            }
        }
    }
	
    // stampa
    stampa_titolo(true);
    printf("\n\nIL GIOCATORE %s HA VINTO!\n\n", giocatore->nome);
	    
    printf("Stats:\n");
    printf("Colpi totali sparati: %d\n", giocatore->colpi_dati);
    printf("Colpi a segno: %d\n", giocatore->colpi_a_segno);
    if (giocatore->colpi_dati > 0)
	    percentuale = ((float)giocatore->colpi_a_segno / giocatore->colpi_dati) * 100;
	else
	    percentuale = 0;
    printf("Percentuale di riuscita: %d%%", percentuale);
	    
    printf("\n\nClicca INVIO volte per chiudere il gioco.");
   	getchar();
    	
    return true;
}

