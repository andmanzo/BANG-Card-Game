//
// Created by Andrea Manzo on 07/02/23.
//

#ifndef BANG_TIPI_E_MACRO_H
#define BANG_TIPI_E_MACRO_H

//Definizione Macro
#define NUMSTATS 6

#define MINGIOCATORI 4
#define MAXGIOCATORI 7

#define VITTORIASCERIFFO 101
#define VITTORIARINNEGATO 102
#define VITTORIAFUORILEGGE 103

#define PESCAINIZIOTURNO 2

#define CHARMAXNOME 50
#define CHARMAXCARTA 15

#define NESSUNBERSAGLIO 404

#define PVINIZSCERIFFO 5
#define PVINIZGIOCATORE 4

#define CARTENELMAZZO 80

#define PESCAWELLSFARGO 3
#define PESCADILIGENZA 2

#define TAGLIAFUORILEGGE 3

#define GITTATACARABINA 4
#define GITTATAREMINGTON 3
#define GITTATASCHOFIELD 2
#define GITTATAWINCHESTER 5
#define GITTATAVOLCANIC 1
#define GITTATACOLT 1

#define SCALATAVOLO 3


//Definizione tipo enumerativo (Ruolo Giocatore)
typedef enum {SCERIFFO, VICESCERIFFO, FUORILEGGE, RINNEGATO} Ruolo;

//Definizione tipo enumerativo (Tipologia della Carta)
typedef enum {NULLA, ISTANTANEA, ISTANTANEA_SPECIAL, ARMA, EFFETTO} TipologiaCarta;

//Definizione tipo enumerativo (Tipologia del Mazzo)
typedef enum {MAZZO_PESCA, MAZZO_SCARTO, GIOC_MANO, GIOC_GIOCO} TipologiaMazzo;

//Definizione tipo enumerativo (Seme della Carta)
typedef enum {CUORI, QUADRI, FIORI, PICCHE} Seme;

//Definizione struttura (Carta)
typedef struct
{
    char nome[CHARMAXCARTA];
    TipologiaCarta tipo;
    int numCarta;
    Seme semeCarta;
} Carta;

//Definizione struttura (Mazzo)
typedef struct
{
    TipologiaMazzo tipo;
    int numeroCarte;
    Carta* carta;
} Mazzo;

//Definizione struttura (Giocatore)
typedef struct
{
    char nome[CHARMAXNOME];
    Ruolo ruolo;
    int puntiVita;
    Mazzo mano;
    Mazzo inGioco;
    int gittata;
} Giocatore;


#endif //BANG_TIPI_E_MACRO_H
