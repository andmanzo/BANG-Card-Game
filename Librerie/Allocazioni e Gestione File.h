//
// Created by Andrea Manzo on 07/02/23.
//

#ifndef BANG_ALLOCAZIONI_E_GESTIONE_FILE_H
#define BANG_ALLOCAZIONI_E_GESTIONE_FILE_H

#include "Libreria Bang.h"

void Mescola(int* vettore, int dimensione);

void MescolaMazzo(Carta* vettore, int dimensione);

int* AllocaVettore(int dimensione);

void RiempiVettore(int* vettore, int dimensione);

int valoreCasuale(int randMin, int randMax);

int MaxVettore(int* vettore, int dimensione);

Carta* AllocaMazzo(int numeroCarte);

void CaricaMazzo(Carta* mazzo, int dimensione);

#endif //BANG_ALLOCAZIONI_E_GESTIONE_FILE_H
