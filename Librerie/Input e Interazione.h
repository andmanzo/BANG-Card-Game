//
// Created by Andrea Manzo on 07/02/23.
//

#ifndef BANG_INPUT_E_INTERAZIONE_H
#define BANG_INPUT_E_INTERAZIONE_H

#include "Libreria Bang.h"

int AcquisisciNumGiocatori(int min, int max);

int SceltaCarta(Mazzo* mazzo);

char menuAzioni();

void ScegliScarto(Giocatore* giocatore, int indice, Mazzo* scarti);

char SceltaMenuPrinc();

char SceltaMenuPrincAI();

char ScegliComeGiocare();

#endif //BANG_INPUT_E_INTERAZIONE_H
