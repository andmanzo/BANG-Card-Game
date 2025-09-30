//
// Created by Andrea Manzo on 11/02/23.
//

#ifndef BANG_FUNZIONI_PRIMARIE_H
#define BANG_FUNZIONI_PRIMARIE_H

#include "Libreria Bang.h"
#include <stdio.h>

int maxCarteInGioco(Giocatore* giocatore, int nGiocatori);

int trovaSceriffo(Giocatore* giocatore, int nGiocatori);

int ContaVivi(Giocatore* giocatore, int nGiocatori);

int ProssimoGiocatore(int giocatoreCorrente, int nGiocatori);

void RefillMazzo(Mazzo* mazzo, Mazzo* scarti);

void Pesca(Giocatore* giocatore, int indice, Mazzo* mazzo,  int nCarte, Mazzo* scarti);

void Scarta(Mazzo* mazzo, int indiceCarta, Mazzo* scarti);

void Ruba(Mazzo* mazzoLadro, int indiceCarta, Mazzo* mazzoVittima);

_Bool EstraiBarile(Mazzo* deck, Seme semeVoluto, Mazzo* scarti, FILE* log);

_Bool EstraiDinamite(Mazzo* deck, Mazzo* scarti, FILE* log);

_Bool EstraiPrigione(Mazzo* deck, Seme semeVoluto, Mazzo* scarti, FILE* log);

void Danneggia(Giocatore* giocatore, int indiceGiocatore);

int scanBang(Mazzo* mano);

int scanBirra(Mazzo* mano);

int scanMancato(Mazzo* mano);

_Bool scanVolcanic(Mazzo* inGioco);

_Bool scanBarile(Mazzo* inGioco);

_Bool scanDinamite(Mazzo* inGioco);

_Bool scanMirino(Mazzo* inGioco);

_Bool scanMustang(Mazzo* inGioco);

_Bool scanPrigione(Mazzo* inGioco);

void RecuperaVita(Giocatore* giocatore, int indiceGiocatore, FILE* log);

void EliminaGiocatore(Giocatore* giocatore, int* nGiocatori, int indiceGiocatore, Mazzo* scarti);

#endif //BANG_FUNZIONI_PRIMARIE_H
