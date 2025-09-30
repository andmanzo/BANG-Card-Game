//
// Created by Andrea Manzo on 05/02/23.
//

#ifndef BANG_LIBRERIA_BANG_H
#define BANG_LIBRERIA_BANG_H

#include "Tipi e Macro.h"
#include "Input e Interazione.h"
#include "Utility Stampa.h"
#include "Allocazioni e Gestione File.h"
#include "Carte.h"
#include "Funzioni Primarie.h"
#include "Manuale.h"
#include "Automatica.h"
#include "Funzioni AI.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

//Dichiarazione prototipi di funzione
Giocatore* CreaGiocatori(int numeroGiocatori);

void AssegnaRuoli(Giocatore* vettoreGiocatori, int numeroGiocatori);

void ImpostaPV(Giocatore* vettoreGiocatori, int numeroGiocatori);

void ImpostaGiocatori(Giocatore* vettoreGiocatori, int numeroGiocatori);

void DistribuisciCarte(Giocatore* giocatore, int nGiocatori, Mazzo* mazzo, Mazzo* scarti);

int controllaFine(Giocatore* giocatore, int nGiocatori);

int* calcolaDistanze(Giocatore* giocatore, int nGiocatori, int indice);

int ScegliBersaglio(Giocatore* giocatore, int indiceGiocatore, int nGiocatori, int gittata);

void ScartaEccesso(Giocatore* giocatore, int indice, Mazzo* scarti);

void ScartaArma(Giocatore* giocatore, int indiceGiocatore, Mazzo* scarti);

void DistribuisciColt(Giocatore* giocatore, int nGiocatori);

void AssegnaGittata(Giocatore* giocatore, int indiceGiocatore, char* nomeArma);

void MettiInGioco(Giocatore* giocatore, int indiceGiocatore, int indiceCarta);

void ControllaEliminato(Giocatore* giocatore, int* nGiocatori, int* indiceKiller,
                        int indiceGiocatore, Mazzo* deck, Mazzo* scarti, FILE* log);

Giocatore* CaricaSalvataggio(FILE* salvataggio, Giocatore* giocatore, int* nGiocatori, Mazzo* deck, Mazzo* scarti,
                       int* giocatoreCorrente);

void SalvaPartita(char* nomeSalvataggio, Giocatore* giocatore, int* nGiocatori, Mazzo* deck, Mazzo* scarti,
                  int* giocatoreCorrente);

FILE* CreaLog(char* nomeSalvataggio);

#endif //BANG_LIBRERIA_BANG_H