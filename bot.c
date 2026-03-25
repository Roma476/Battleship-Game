#include "bot.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define ACQUA 0
#define COLPITO 1
#define NAVE 2
#define MANCATO 3

static bool inizializzato = false;

void BOTinit_random() {
    if (!inizializzato) {
        srand(time(NULL));
        inizializzato = true;
    }
}

bool cella_valida(int r, int c) {
    return r >= 0 && r < DIM_CAMPO && c >= 0 && c < DIM_CAMPO;
}

void BOTposiziona_navi(int campo[DIM_CAMPO][DIM_CAMPO], struct Bot *bot) {
    BOTinit_random();
    bot->navi_rimaste = 4;

    int lunghezze[4] = {4, 3, 2, 2};

    for (int n = 0; n < 4; n++) {
        bool posizionata = false;

        while (!posizionata) {
            int r = rand() % DIM_CAMPO;
            int c = rand() % DIM_CAMPO;
            int orizzontale = rand() % 2;

            bool valida = true;

            for (int i = 0; i < lunghezze[n]; i++) {
                int nr = r + (orizzontale ? 0 : i);
                int nc = c + (orizzontale ? i : 0);

                if (!cella_valida(nr, nc) || campo[nr][nc] != ACQUA) {
                    valida = false;
                    break;
                }
            }

            if (valida) {
                for (int i = 0; i < lunghezze[n]; i++) {
                    int nr = r + (orizzontale ? 0 : i);
                    int nc = c + (orizzontale ? i : 0);
                    campo[nr][nc] = NAVE;
                }
                posizionata = true;
            }
        }
    }
}

bool BOTgestisci_campo(int campo[DIM_CAMPO][DIM_CAMPO], struct Bot *bot) {
    BOTinit_random();

    int r = -1, c = -1;

    // cerca celle vicine a colpito
    for (int i = 0; i < DIM_CAMPO; i++) {
        for (int j = 0; j < DIM_CAMPO; j++) {
            if (campo[i][j] == COLPITO) {
                int dir[4][2] = { {-1,0}, {1,0}, {0,-1}, {0,1} };
                for (int d = 0; d < 4; d++) {
                    int nr = i + dir[d][0];
                    int nc = j + dir[d][1];
                    if (cella_valida(nr, nc) && (campo[nr][nc]==ACQUA || campo[nr][nc]==NAVE)) {
                        r = nr; c = nc; goto SHOOT;
                    }
                }
            }
        }
    }

    // scelta casuale
    do {
        r = rand() % DIM_CAMPO;
        c = rand() % DIM_CAMPO;
    } while ((r+c)%2!=0 || (campo[r][c]!=ACQUA && campo[r][c]!=NAVE));

SHOOT:

    bot->colpi_dati++;  

    if (campo[r][c] == NAVE) {
        campo[r][c] = COLPITO;
        bot->colpi_a_segno++; 
        return true;
    } else {
        campo[r][c] = MANCATO;
        return false;
    }
}

