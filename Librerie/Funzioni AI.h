//
// Created by Andrea Manzo on 16/02/23.
//

#ifndef BANG_FUNZIONI_AI_H
#define BANG_FUNZIONI_AI_H

#include "Libreria Bang.h"

void ImpostaGiocatoriAI(Giocatore* giocatore, int nGiocatori);

void GiocaCartaAI(int* indiceCarta, Giocatore* giocatore, int* indiceGiocatore, Mazzo* deck, Mazzo* scarti,
                  int* nGiocatori, _Bool* bangEsauriti, FILE* log, _Bool* flagFineTurno, int* vettoreSospetto);

void ScartaEccessoAI(Giocatore* giocatore, int giocatoreCorrente, Mazzo* scarti);

void ScartaPeggioreAI(Giocatore* giocatore, int giocatoreCorrente, Mazzo* scarti);

int ScegliBersaglioAI(Giocatore* giocatore, int indiceGiocatore, int nGiocatori, int gittata, int* vettoreSospetto);

int trovaMustang(Mazzo* inGioco);

int trovaMirino(Mazzo* inGioco);

int trovaDinamite(Mazzo* inGioco);

int trovaBarile(Mazzo* inGioco);

int trovaVolcanic(Mazzo* inGioco);

int trovaArma(Mazzo* inGioco);

void ControllaEliminatoAI(Giocatore* giocatore, int* nGiocatori, int* indiceKiller,
                          int indiceVittima, Mazzo* deck, Mazzo* scarti, FILE* log, int* vettoreSospetto);

void EliminaGiocatoreAI(Giocatore* giocatore, int* nGiocatori, int indiceGiocatore,
                        Mazzo* scarti, int* vettoreSospetto);

int ScegliMigliore(Giocatore* giocatore, int indice, Mazzo* pilaEmporio);

void ApplicaEffettiInGiocoAI(Giocatore* giocatore, int* indiceGiocatore, int* nGiocatori,
                             Mazzo* deck, Mazzo* scarti, _Bool* flagPrigione, FILE* log, int* vettoreSospetto);

Giocatore* CaricaSalvataggioAI(FILE* salvataggio, Giocatore* giocatore, int* nGiocatori, Mazzo* deck, Mazzo* scarti,
                             int* giocatoreCorrente, int** vettoreSospetto);

void SalvaPartitaAI(char* nomeSalvataggio, Giocatore* giocatore, int* nGiocatori, Mazzo* deck, Mazzo* scarti,
                  int* giocatoreCorrente, int* vettoreSospetto);


#endif //BANG_FUNZIONI_AI_H
