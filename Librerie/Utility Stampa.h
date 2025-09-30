//
// Created by Andrea Manzo on 07/02/23.
//

#ifndef BANG_UTILITY_STAMPA_H
#define BANG_UTILITY_STAMPA_H

#include "Libreria Bang.h"

void StampaTavolo(Giocatore* giocatore, int* vettorePosizioni, int nGiocatori, int scalaTavolo);

void StampaStatoGiocatori(Giocatore* giocatore, int nGiocatori);

void StampaStatoGiocatoriAI(Giocatore* giocatore, int nGiocatori, int* vettoreSospetto);

void StampaStatoGiocatore(Giocatore* giocatore, int indice);

void stampaMenu();

void stampaDistanze(Giocatore* giocatore, int nGiocatori, int nGiocatoriVivi, int indice);

void stampaDistanzeAI(Giocatore* giocatore, int nGiocatori, int nGiocatoriVivi, int indice);

void StampaLogo();


#endif //BANG_UTILITY_STAMPA_H

