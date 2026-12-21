#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#define LETTERE "ABCDEFGHIJ"

#define DIM_CAMPO 10

#define NAVE_3A 3
#define NAVE_3B 3
#define NAVE_3C 3
#define NAVE_1  1

typedef enum {
    ACQUA = 0,
    COLPITO = 1,
    NAVE = 2,
    MANCATO = 3
} StatoCella;

typedef struct {
	char nome[20];
	int navi_rimaste;
	int colpi_dati;
	int colpi_a_segno;
} Giocatore;

typedef enum {
    MODALITA_ERRORE = 0,
    LOCAL_PVP = 1,
    PVE = 2,
    ONLINE_PVP = 3 // For when I'll implement sockets
} Modalita;

#endif