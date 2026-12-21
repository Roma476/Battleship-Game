#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "board.h"
#include "game.h"
#include "platform.h"

void pulisci_buffer() {
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}
	
void stampa_titolo(bool pulisci) {
	if (pulisci) {
		platform_clean();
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
	
Modalita scelta_modalita() {
	int scelta;
	int risultato;

	printf("Seleziona il tuo sfidante:\n\t1.Persona Fisica\n\t2.Bot\nSCELTA: ");
	while ((risultato = scanf("%d", &scelta)) != 1 || (scelta != 1 && scelta != 2)) {
		if (risultato == EOF) {
			printf("Errore: il programma ha ricevuto un EOF in input.");
			return MODALITA_ERRORE;
		}
		pulisci_buffer();
		stampa_titolo(true);
		// Change the printfs here when implementing sockets
		printf("\n\t\t\t\t\t\tATTENZIONE: PER SELEZIONARE LA PROPRIA SCELTA INSERIRE 1 O 2!\n\n");
		printf("Seleziona il tuo sfidante:\n\t1.Persona Fisica\n\t2.Bot\nSCELTA: ");
	}
	pulisci_buffer();

	switch (scelta) { // Change case 2 to ONLINE_PVP and case 3 to PVE when implementing sockets
		case 1:
			return LOCAL_PVP;
		case 2:
			return PVE;
		default:
			printf("Errore Sconosciuto: lo switch di scelta_modalita() in game.c è entrato nel default.");
			return MODALITA_ERRORE;
	}
}
	
void modalita1(int campo1[DIM_CAMPO][DIM_CAMPO], int campo2[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore1, Giocatore *giocatore2) {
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
	
void modalita2(int campo1[DIM_CAMPO][DIM_CAMPO], int campo2[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore1, Bot *bot) {
    // Struct solo per le stampe
    Giocatore bot_giocatore = {0};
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
	
void timer() {
	stampa_titolo(true);
	printf("\t\t\t\t\t     ATTENZIONE: PASSA IL PC AL TUO AVVERSARIO E NON GUARDARE LO SCHERMO!\n\n");
	for (int i = 3; i > 0; i--) {
		printf("\t\t\t\t\t\t\t\t\t   %d", i);
		for (int j = 0; j < 4; j++) {
			printf(".");
			platform_sleep(250);
		}
		printf("\n");
	}
	printf("\t\t\t\t\t\t\t\t\t  !!!!!!");
	platform_sleep(750);
	stampa_titolo(true);
}
	
// LEGENDA: campo 0 = acqua, 2 = nave non posizionata
	
bool gestisci_campo(int campo[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore) {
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
        platform_sleep(1000);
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
	
bool controllo_vittoria(int campo[DIM_CAMPO][DIM_CAMPO], Giocatore *giocatore) {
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
