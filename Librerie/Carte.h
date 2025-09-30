//
// Created by Andrea Manzo on 11/02/23.
//

#ifndef BANG_CARTE_H
#define BANG_CARTE_H

#include "Libreria Bang.h"
#include <stdio.h>

void GiocaCarta(int indiceCarta, Giocatore* giocatore, int* indiceGiocatore, Mazzo* mazzo, Mazzo* scarti,
                int* nGiocatori, _Bool* bangEsauriti, FILE* log);

void ApplicaEffettiInGioco(Giocatore* giocatore, int* indiceGiocatore, int* nGiocatori,
                           Mazzo* deck, Mazzo* scarti, _Bool* flagPrigione, FILE* log);

void Bang(Giocatore* giocatore, int indiceGiocatore, int indiceBersaglio,
          Mazzo* deck, Mazzo* scarti, FILE* log);

#endif //BANG_CARTE_H

