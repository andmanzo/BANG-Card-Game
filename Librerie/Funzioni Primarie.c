//
// Created by Andrea Manzo on 11/02/23.
//

#include "Funzioni Primarie.h"

/**Funzione di ricerca sceriffo
 * La funzione controlla tutti i giocatori e restituisce l'indice dello Sceriffo
 * @param giocatore: vettore dei giocatori
 * @param nGiocatori: dimensione del vettore dei giocatori
 * @return: indice dello Sceriffo
 */
int trovaSceriffo(Giocatore* giocatore, int nGiocatori)
{
    //Inizializzazione variabile di ritorno
    int indiceSceriffo = 0;

    for(int i = 0; i < nGiocatori; i++)
    {
        if(giocatore[i].ruolo == SCERIFFO)
        {
            //Assegnazione indice dello sceriffo alla variabile di ritorno
            indiceSceriffo = i;
        }
    }

    //Restituzione valore di ritorno
    return indiceSceriffo;
}

/**Funzione di calcolo numero massimo di carte in gioco
 * La funzione restituisce il massimo valore assunto da "numeroCarte"
 * fra i campi "inGioco" del vettore dei giocatori
 * Questa funzione agevola la stampa dello stato dei giocatori, permettendo
 * alla funzione apposita di accomodare tutte le carte in gioco
 * @param giocatore: vettore dei giocatori
 * @param nGiocatori: dimensione del vettore dei giocatori
 * @return: il massimo numero delle carte in gioco di tutti i giocatori
 */
int maxCarteInGioco(Giocatore* giocatore, int nGiocatori)
{
    //Inizializzazione variabile di ritorno
    int ritorno;

    //Inizializzazione e allocazione vettore di interi
    //(dimensione del vettore: numero dei giocatori totali)
    int* vettore = NULL;
    vettore = AllocaVettore(nGiocatori);

    for(int i = 0; i < nGiocatori; i++)
    {
        //Assegnazione numero di carte in gioco di ogni giocatore al vettore
        vettore[i] = giocatore[i].inGioco.numeroCarte;
    }

    //Assegnazione del maggior valore del vettore alla variabile di ritorno
    ritorno = MaxVettore(vettore, nGiocatori);

    //Liberamento della memoria allocata dinamicamente
    free(vettore);

    //Restituzione del valore di ritorno
    return ritorno;
}

/**Funzione che conta quanti giocatori sono ancora vivi
 * La funzione restituisce un intero contenente il numero di giocatori ancora vivi
 * @param giocatore: vettore dei giocatori
 * @param nGiocatori: dimensione del vettore dei giocatori
 * @return: numero di giocatori ancora in vita
 */
int ContaVivi(Giocatore* giocatore, int nGiocatori)
{
    //Inizializzazione variabile di ritorno (valore iniziale: numero dei giocatori totali)
    int contatore = nGiocatori;

    //Decremento contatore per ogni giocatore senza punti vita trovato
    for(int i = 0; i < nGiocatori; i++)
    {
        if(giocatore[i].puntiVita <= 0)
        {
            contatore--;
        }
    }

    //Restituzione valore di ritorno
    return contatore;
}

/**Funzione che restituisce l'indice del prossimo giocatore
 * La funzione restituisce l'indice del prossimo giocatore, in linea
 * con le regole di gioco.
 * @param giocatoreCorrente: indice del giocatore corrente
 * @param nGiocatori: numero dei giocatori vivi
 * @return: indice del prossimo giocatore
 */
int ProssimoGiocatore(int giocatoreCorrente, int nGiocatori)
{
    //Se il giocatore è l'ultimo del vettore o è out of bound
    if(giocatoreCorrente + 1 >= nGiocatori)
    {
        //Il prossimo giocatore sarà il primo
        giocatoreCorrente = 0;
    }
    else
    {
        //Altrimenti, quello subito dopo nel vettore
        giocatoreCorrente++;
    }

    //Restituzione valore di ritorno
    return giocatoreCorrente;
}

/**Procedura di caricamento pila degli scarti nel mazzo
 * La procedura non restituisce nessun valore
 * La procedura va chiamata quando il mazzo da cui si pesca viene esaurito
 * Sposta la pila degli scarti nel mazzo da cui si pesca e lo mescola
 * Vengono effettuate le dovute riallocazioni di memoria
 * @param mazzo: mazzo di pesca
 * @param scarti: pila degli scarti
 */
void RefillMazzo(Mazzo* mazzo, Mazzo* scarti)
{
    //Stampa messaggio di esaurimento carte nel mazzo
    printf("\nLe carte nel mazzo sono esaurite. Spostamento pila degli scarti nel mazzo...");

    //Riallocazione mazzo delle carte da cui pescare
    mazzo->numeroCarte = scarti->numeroCarte;
    mazzo->carta = realloc(mazzo->carta, sizeof(Carta) * mazzo->numeroCarte);

    //Spostamento mazzo degli scarti nel mazzo delle carte da pescare
    for(int j = 0; j < scarti->numeroCarte; j++)
    {
        mazzo->carta[j] = scarti->carta[j];
    }

    //Riallocazione pila degli scarti
    scarti->numeroCarte = 0;
    scarti->carta = realloc(scarti->carta, sizeof(Carta) * scarti->numeroCarte);

    //Stampa mescolamento mazzo
    printf("\nMescolo il mazzo...\n\n");

    //Mescolamento mazzo
    MescolaMazzo(mazzo->carta, mazzo->numeroCarte);
}

/**Procedura di pescaggio carte
 * La procedura non restituisce nessun valore
 * Aggiunge alla mano del giocatore interessato
 * l'ultima carta della pila del mazzo per "nCarte" volte
 * Vengono effettuate le dovute riallocazioni di memoria
 * @param giocatore: vettore dei giocatori
 * @param indice: indice del giocatore che deve pescare
 * @param nCarte: numero di carte da pescare
 * @param mazzo: mazzo di pesca
 */
void Pesca(Giocatore* giocatore, int indice, Mazzo* mazzo, int nCarte, Mazzo* scarti)
{
    for(int i = 0; i < nCarte; i++)
    {
        //Aggiunta di uno slot alla mano giocatore
        giocatore[indice].mano.numeroCarte++;
        giocatore[indice].mano.carta = realloc
                (giocatore[indice].mano.carta, (giocatore[indice].mano.numeroCarte) * sizeof(Carta));


        //Controllo della presenza di carte nel mazzo da cui pescare
        if(mazzo->numeroCarte == 0)
        {
            RefillMazzo(mazzo, scarti);
        }

        //Pescata
        giocatore[indice].mano.carta[giocatore[indice].mano.numeroCarte - 1] = mazzo->carta[mazzo->numeroCarte - 1];

        //Rimozione di uno slot dal mazzo
        mazzo->numeroCarte--;
        mazzo->carta = realloc
                (mazzo->carta, sizeof(Carta) * (mazzo->numeroCarte));

    }
}

/**Procedura di scarto carta
 * La procedura non restituisce nessun valore
 * Toglie la carta del mazzo "mazzo" di indice "indiceCarta" e la mette nella pila degli scarti
 * Vengono effettuate le dovute riallocazioni di memoria
 * @param mazzo: mazzo da cui scartare
 * @param indiceCarta: indice della carta da scartare
 * @param scarti: pila degli scarti
 */
void Scarta(Mazzo* mazzo, int indiceCarta, Mazzo* scarti)
{
    //Aggiunta di uno slot al mazzo degli scarti
    scarti->numeroCarte++;
    scarti->carta = realloc(scarti->carta, sizeof(Carta) * (scarti->numeroCarte));

    //Scarto
    scarti->carta[scarti->numeroCarte - 1] = mazzo->carta[indiceCarta];

    for(int i = indiceCarta; i < (mazzo->numeroCarte - 1); i++)
    {
        mazzo->carta[i] = mazzo->carta[i + 1];
    }

    //Rimozione di uno slot dalla mano del giocatore
    mazzo->numeroCarte--;
    mazzo->carta =
            realloc(mazzo->carta, sizeof(Carta) * (mazzo->numeroCarte));
}

/**Procedura di furto carta
 * La procedura non restituisce nessun valore
 * Trasferisce la carta di indice "indiceCarta" dal mazzoVittima al mazzoLadro
 * La procedura si presta anche al trasferimento di una carta da un mazzo a un altro
 * @param mazzoLadro: mazzo a cui aggiungere la carta
 * @param indiceCarta: indice della carta da prendere
 * @param mazzoVittima: mazzo da cui prendere la carta
 */
void Ruba(Mazzo* mazzoLadro, int indiceCarta, Mazzo* mazzoVittima)
{
    //Aggiunta di uno slot alla mano del ladro
    mazzoLadro->numeroCarte++;
    mazzoLadro->carta = realloc
            (mazzoLadro->carta, (mazzoLadro->numeroCarte) * sizeof(Carta));

    //Furto
    mazzoLadro->carta[mazzoLadro->numeroCarte - 1] = mazzoVittima->carta[indiceCarta];

    for(int i = indiceCarta; i < (mazzoVittima->numeroCarte - 1); i++)
    {
        mazzoVittima->carta[i] = mazzoVittima->carta[i + 1];
    }

    //Rimozione di uno slot dal mazzo della vittima
    mazzoVittima->numeroCarte--;
    mazzoVittima->carta = realloc
            (mazzoVittima->carta, sizeof(Carta) * (mazzoVittima->numeroCarte));
}

/**Funzione di estrazione carta per effetto di Barile
 * La funzione estrae una carta dal mazzo di gioco e controlla se il seme corrisponde a quello fornito
 * Vengono effettuate le dovute riallocazioni di memoria.
 * @param deck: mazzo di pesca
 * @param semeVoluto: seme della carta desiderato
 * @param scarti: pila degli scarti
 * @param log: puntatore al file log della partita
 * @return: valore booleano ("true" se il seme corrisponde, altrimenti "false")
 */
_Bool EstraiBarile(Mazzo* deck, Seme semeVoluto, Mazzo* scarti, FILE* log)
{
    //Inizializzazione variabile di ritorno
    _Bool flagMatch = false;

    //Inizializzazione variabile destinata a contenere la carta estratta
    Carta cartaEstratta;

    //Controllo della presenza di carte nel mazzo da cui estrarre
    if(deck->numeroCarte == 0)
    {
        //Riempimento mazzo con la pila degli scarti e mescolamento dello stesso
        RefillMazzo(deck, scarti);
    }

    //Estrazione
    cartaEstratta = deck->carta[deck->numeroCarte - 1];

    //Rimozione di uno slot dal mazzo
    deck->numeroCarte--;
    deck->carta = realloc
            (deck->carta, sizeof(Carta) * (deck->numeroCarte));



    //Stampa carta estratta (a video e sul log)
    printf("Carta estratta per l'effetto di Barile: %s, ", cartaEstratta.nome);
    fprintf(log, "Carta estratta per l'effetto di Barile: %s, ", cartaEstratta.nome);

    switch(cartaEstratta.numCarta)
    {
        case 11:
            printf("J");
            fprintf(log, "J");
            break;
        case 12:
            printf("Q");
            fprintf(log, "Q");
            break;
        case 13:
            printf("K");
            fprintf(log, "K");
            break;
        default:
            printf("%d", cartaEstratta.numCarta);
            fprintf(log, "%d", cartaEstratta.numCarta);
            break;
    }

    printf(" di ");
    fprintf(log, " di ");

    switch (cartaEstratta.semeCarta)
    {
        case CUORI:
        {
            printf("Cuori.\n");
            fprintf(log, "Cuori.\n");
            break;
        }
        case QUADRI:
        {
            printf("Quadri.\n");
            fprintf(log, "Quadri.\n");
            break;
        }
        case FIORI:
        {
            printf("Fiori.\n");
            fprintf(log, "Fiori.\n");
            break;
        }
        case PICCHE:
        {
            printf("Picche.\n");
            fprintf(log, "Picche.\n");
            break;
        }
        default:
        {
            printf("Errore: chiudo il programma...\n");
            exit(-1);
        }

    }

    //Controllo del match tra seme carta estratta e seme desiderato
    if(cartaEstratta.semeCarta == semeVoluto)
    {
        //Set del flag a true
        flagMatch = true;
    }

    //Aggiunta di uno slot al mazzo degli scarti
    scarti->numeroCarte++;
    scarti->carta = realloc(scarti->carta, sizeof(Carta) * (scarti->numeroCarte));

    //Scarto
    scarti->carta[scarti->numeroCarte - 1] = cartaEstratta;

    //Restituzione valore di ritorno
    return flagMatch;
}

/**Funzione di estrazione carta per effetto di Dinamite
 * La funzione estrae una carta dal mazzo di gioco e controlla se
 * seme e numero corrispondono alle condizioni di esplosione della Dinamite
 * Vengono effettuate le dovute riallocazioni di memoria.
 * @param deck: mazzo di pesca
 * @param scarti: pila degli scarti
 * @param log: puntatore al file log della partita
 * @return: valore booleano ("true" se seme e numero corrispondono, altrimenti "false")
 */
_Bool EstraiDinamite(Mazzo* deck, Mazzo* scarti, FILE* log)
{
    //Inizializzazione variabile di ritorno
    _Bool flagMatch = false;

    //Inizializzazione variabile destinata a contenere la carta estratta
    Carta cartaEstratta;

    //Controllo della presenza di carte nel mazzo da cui estrarre
    if(deck->numeroCarte == 0)
    {
        //Riempimento mazzo con la pila degli scarti e mescolamento dello stesso
        RefillMazzo(deck, scarti);
    }

    //Estrazione
    cartaEstratta = deck->carta[deck->numeroCarte - 1];

    //Rimozione di uno slot dal mazzo
    deck->numeroCarte--;
    deck->carta = realloc
            (deck->carta, sizeof(Carta) * (deck->numeroCarte));

    //Stampa carta estratta (a video e sul log)
    printf("Carta estratta per l'effetto di Dinamite: %s, ", cartaEstratta.nome);
    fprintf(log, "Carta estratta per l'effetto di Dinamite: %s, ", cartaEstratta.nome);

    switch(cartaEstratta.numCarta)
    {
        case 11:
            printf("J");
            fprintf(log, "J");
            break;
        case 12:
            printf("Q");
            fprintf(log, "Q");
            break;
        case 13:
            printf("K");
            fprintf(log, "K");
            break;
        default:
            printf("%d", cartaEstratta.numCarta);
            fprintf(log, "%d", cartaEstratta.numCarta);
            break;
    }

    printf(" di ");
    fprintf(log, " di ");

    switch (cartaEstratta.semeCarta)
    {
        case CUORI:
        {
            printf("Cuori.\n");
            fprintf(log, "Cuori.\n");
            break;
        }
        case QUADRI:
        {
            printf("Quadri.\n");
            fprintf(log, "Quadri.\n");
            break;
        }
        case FIORI:
        {
            printf("Fiori.\n");
            fprintf(log, "Fiori.\n");
            break;
        }
        case PICCHE:
        {
            printf("Picche.\n");
            fprintf(log, "Picche.\n");
            break;
        }
        default:
        {
            printf("Errore: chiudo il programma...\n");
            exit(-1);
        }

    }

    //Controllo del match tra seme e numero della carta estratta e seme e numero desiderati
    if(cartaEstratta.semeCarta == PICCHE &&
       (cartaEstratta.numCarta >= 2 && cartaEstratta.numCarta <= 9))
    {
        //Set del flag a true
        flagMatch = true;
    }

    //Aggiunta di uno slot al mazzo degli scarti
    scarti->numeroCarte++;
    scarti->carta = realloc(scarti->carta, sizeof(Carta) * (scarti->numeroCarte));

    //Scarto
    scarti->carta[scarti->numeroCarte - 1] = cartaEstratta;

    //Restituzione valore di ritorno
    return flagMatch;
}

/**Funzione di estrazione carta per effetto di Prigione
 * La funzione estrae una carta dal mazzo di gioco e controlla se il seme corrisponde a quello fornito
 * Vengono effettuate le dovute riallocazioni di memoria.
 * @param deck: mazzo di pesca
 * @param semeVoluto: seme desiderato
 * @param scarti: pila degli scarti
 * @param log: puntatore al file log della partita
 * @return: valore booleano ("true" se il seme corrisponde, altrimenti "false")
 */
_Bool EstraiPrigione(Mazzo* deck, Seme semeVoluto, Mazzo* scarti, FILE* log)
{
    //Inizializzazione variabile di ritorno
    _Bool flagMatch = false;

    //Inizializzazione variabile destinata a contenere la carta estratta
    Carta cartaEstratta;

    //Controllo della presenza di carte nel mazzo da cui estrarre
    if(deck->numeroCarte == 0)
    {
        RefillMazzo(deck, scarti);
    }

    //Estrazione
    cartaEstratta = deck->carta[deck->numeroCarte - 1];

    //Rimozione di uno slot dal mazzo
    deck->numeroCarte--;
    deck->carta = realloc
            (deck->carta, sizeof(Carta) * (deck->numeroCarte));

    //Stampa carta estratta (a video e sul log)
    printf("Carta estratta per l'effetto di Prigione: %s, ", cartaEstratta.nome);
    fprintf(log, "Carta estratta per l'effetto di Prigione: %s, ", cartaEstratta.nome);

    switch(cartaEstratta.numCarta)
    {
        case 11:
            printf("J");
            fprintf(log, "J");
            break;
        case 12:
            printf("Q");
            fprintf(log, "Q");
            break;
        case 13:
            printf("K");
            fprintf(log, "K");
            break;
        default:
            printf("%d", cartaEstratta.numCarta);
            fprintf(log, "%d", cartaEstratta.numCarta);
            break;
    }

    printf(" di ");
    fprintf(log, " di ");

    switch (cartaEstratta.semeCarta)
    {
        case CUORI:
        {
            printf("Cuori.\n");
            fprintf(log, "Cuori.\n");
            break;
        }
        case QUADRI:
        {
            printf("Quadri.\n");
            fprintf(log, "Quadri.\n");
            break;
        }
        case FIORI:
        {
            printf("Fiori.\n");
            fprintf(log, "Fiori.\n");
            break;
        }
        case PICCHE:
        {
            printf("Picche.\n");
            fprintf(log, "Picche.\n");
            break;
        }
        default:
        {
            printf("Errore: chiudo il programma...\n");
            exit(-1);
        }

    }

    //Controllo del match tra seme carta estratta e seme desiderato
    if(cartaEstratta.semeCarta == semeVoluto)
    {
        //Set del flag a true
        flagMatch = true;
    }

    //Aggiunta di uno slot al mazzo degli scarti
    scarti->numeroCarte++;
    scarti->carta = realloc(scarti->carta, sizeof(Carta) * (scarti->numeroCarte));

    //Scarto
    scarti->carta[scarti->numeroCarte - 1] = cartaEstratta;

    //Restituzione valore di ritorno
    return flagMatch;
}

/**Procedura di danneggiamento giocatore
 * La procedura non restituisce nessun valore
 * Toglie un punto vita al giocatore di indice "indiceGiocatore" fornito in input
 * Si assicura di non portare la vita del giocatore a un numero negativo
 * @param giocatore: vettore dei giocatori
 * @param indiceGiocatore: indice del giocatore da danneggiare
 */
void Danneggia(Giocatore* giocatore, int indiceGiocatore)
{
    //Se il giocatore ha punti vita
    if(giocatore[indiceGiocatore].puntiVita != 0)
    {
        //Danneggia giocatore
        giocatore[indiceGiocatore].puntiVita--;
    }
}

/**Funzione di ricerca "Bang!" fra le carte in mano
 * @param mano: mano del giocatore
 * @return: indice della carta "Bang!" se presente, altrimenti "-1"
 */
int scanBang(Mazzo* mano)
{
    //Inizializzazione variabile di ritorno (valore assegnato corrispondente a "carta non trovata")
    int indiceBang = -1;

    for(int i = 0; i < mano->numeroCarte; i++)
    {
        if(strcmp(mano->carta[i].nome, "Bang!") == 0)
        {
            //Assegnazione dell'indice del "Bang!" trovato alla variabile di ritorno
            indiceBang = i;
        }
    }

    //Restituzione valore di ritorno
    return indiceBang;
}

/**Funzione di ricerca "Birra" fra le carte in mano
 * @param mano: mano del giocatore
 * @return: indice della carta "Birra" se presente, altrimenti "-1"
 */
int scanBirra(Mazzo* mano)
{
    //Inizializzazione variabile di ritorno (valore assegnato corrispondente a "carta non trovata")
    int indiceBirra = -1;

    for(int i = 0; i < mano->numeroCarte; i++)
    {
        if(strcmp(mano->carta[i].nome, "Birra") == 0)
        {
            //Assegnazione indice della "Birra" trovata alla variabile di ritorno
            indiceBirra = i;
        }
    }

    //Restituzione valore di ritorno
    return indiceBirra;
}

/**Funzione di ricerca "Mancato" fra le carte in mano
 * @param mano: mano del giocatore
 * @return: indice della carta "Mancato" se presente, altrimenti "-1"
 */
int scanMancato(Mazzo* mano)
{
    //Inizializzazione variabile di ritorno (valore assegnato corrispondente a "carta non trovata")
    int indiceMancato = -1;

    for(int i = 0; i < mano->numeroCarte; i++)
    {
        if(strcmp(mano->carta[i].nome, "Mancato") == 0)
        {
            //Assegnazione indice del "Mancato" trovato alla variabile di ritorno
            indiceMancato = i;
        }
    }

    //Restituzione valore di ritorno
    return indiceMancato;
}

/**Funzione di ricerca "Volcanic" fra le carte in gioco
 * @param inGioco: carte in gioco del giocatore
 * @return: valore booleano ("true" se è presente una carta "Volcanic", altrimenti "false")
 */
_Bool scanVolcanic(Mazzo* inGioco)
{
    //Inizializzazione variabile di ritorno
    _Bool scanVolcanic = false;

    for(int i = 0; i < inGioco->numeroCarte; i++)
    {
        if(strcmp(inGioco->carta[i].nome, "Volcanic") == 0)
        {
            //Assegnazione valore "true" alla variabile di ritorno
            scanVolcanic = true;
        }
    }

    //Restituzione valore di ritorno
    return scanVolcanic;
}

/**Funzione di ricerca "Barile" fra le carte in gioco
 * @param inGioco: carte in gioco del giocatore
 * @return: valore booleano ("true" se è presente una carta "Barile", altrimenti "false")
 */
_Bool scanBarile(Mazzo* inGioco)
{
    //Inizializzazione variabile di ritorno
    int flagBarile = false;

    for(int i = 0; i < inGioco->numeroCarte; i++)
    {
        if(strcmp(inGioco->carta[i].nome, "Barile") == 0)
        {
            //Assegnazione valore "true" alla variabile di ritorno
            flagBarile = true;
        }
    }

    //Restituzione valore di ritorno
    return flagBarile;
}

/**Funzione di ricerca "Dinamite" fra le carte in gioco
 * @param inGioco: carte in gioco del giocatore
 * @return: valore booleano ("true" se è presente una carta "Barile", altrimenti "false")
 */
_Bool scanDinamite(Mazzo* inGioco)
{
    //Inizializzazione variabile di ritorno
    int flagDinamite = false;

    for(int i = 0; i < inGioco->numeroCarte; i++)
    {
        if(strcmp(inGioco->carta[i].nome, "Dinamite") == 0)
        {
            //Assegnazione valore "true" alla variabile di ritorno
            flagDinamite = true;
        }
    }

    //Restituzione valore di ritorno
    return flagDinamite;
}

/**Funzione di ricerca "Mirino" fra le carte in gioco
 * @param inGioco: carte in gioco del giocatore
 * @return valore booleano ("true" se è presente una carta "Mirino", altrimenti "false")
 */
_Bool scanMirino(Mazzo* inGioco)
{
    //Inizializzazione variabile di ritorno
    int flagMirino = false;

    for(int i = 0; i < inGioco->numeroCarte; i++)
    {
        if(strcmp(inGioco->carta[i].nome, "Mirino") == 0)
        {
            //Assegnazione valore "true" alla variabile di ritorno
            flagMirino = true;
        }
    }

    //Restituzione valore di ritorno
    return flagMirino;
}

/**Funzione di ricerca "Mustang" fra le carte in gioco
 * @param inGioco: carte in gioco del giocatore
 * @return: valore booleano ("true" se è presente una carta "Mustang", altrimenti "false")
 */
_Bool scanMustang(Mazzo* inGioco)
{
    //Inizializzazione variabile di ritorno
    int flagMustang = false;

    for(int i = 0; i < inGioco->numeroCarte; i++)
    {
        if(strcmp(inGioco->carta[i].nome, "Mustang") == 0)
        {
            //Assegnazione valore "true" alla variabile di ritorno
            flagMustang = true;
        }
    }

    //Restituzione valore di ritorno
    return flagMustang;
}

/**Funzione di ricerca "Prigione" fra le carte in gioco
 * @param inGioco: carte in gioco del giocatore
 * @return: valore booleano ("true" se è presente una carta "Prigione", altrimenti "false")
 */
_Bool scanPrigione(Mazzo* inGioco)
{
    //Inizializzazione variabile di ritorno
    int flagPrigione = false;

    for(int i = 0; i < inGioco->numeroCarte; i++)
    {
        if(strcmp(inGioco->carta[i].nome, "Prigione") == 0)
        {
            //Assegnazione valore "true" alla variabile di ritorno
            flagPrigione = true;
        }
    }

    //Restituzione valore di ritorno
    return flagPrigione;
}

/**Procedura di recupero vita
 * La procedura non restituisce nessun valore.
 * La procedura fa recuperare un Punto Vita al giocatore di indice "indiceGiocatore".
 * Se il giocatore ha già il massimo di Punti Vita non può guadagnarne un altro.
 * @param giocatore: vettore dei giocatori
 * @param indiceGiocatore: indice del giocatore
 */
void RecuperaVita(Giocatore* giocatore, int indiceGiocatore, FILE* log)
{
    //Controllo soglia massima dei punti vita
    if((giocatore[indiceGiocatore].ruolo == SCERIFFO &&
        giocatore[indiceGiocatore].puntiVita == PVINIZSCERIFFO) ||
       (giocatore[indiceGiocatore].ruolo != SCERIFFO &&
        giocatore[indiceGiocatore].puntiVita == PVINIZGIOCATORE))
    {
        //Stampa impossibilità di guadagnare un punto vita (a video e sul log)
        printf("%s ha il massimo consentito di Pallottole.\n", giocatore[indiceGiocatore].nome);
        fprintf(log, "%s ha il massimo consentito di Pallottole.\n", giocatore[indiceGiocatore].nome);
    }
    else
    {
        //Aggiungi punto vita
        giocatore[indiceGiocatore].puntiVita++;

        //Stampa avvenuto guadagno di un punto vita (a video e sul log)
        printf("%s ha guadagnato una Pallottola.\n", giocatore[indiceGiocatore].nome);
        fprintf(log, "%s ha guadagnato una Pallottola.\n", giocatore[indiceGiocatore].nome);
    }
}

/**Procedura di eliminazione giocatore
 * La procedura non restituisce nessun valore
 * Elimina dal vettore dei giocatori il giocatore di indice "indiceGiocatore"
 * La sua mano e le sue carta in gioco vengono prima scartate
 * Vengono effettuate le dovute riallocazioni di memoria
 * @param giocatore: vettore dei giocatori
 * @param nGiocatori: numero dei giocatori vivi
 * @param indiceGiocatore: indice del giocatore da eliminare
 * @param scarti: pila degli scarti
 */
void EliminaGiocatore(Giocatore* giocatore, int* nGiocatori, int indiceGiocatore, Mazzo* scarti)
{
    //Inizializzazione variabile di appoggio
    Giocatore appoggio;

    //Scarto carte in mano
    for(int i = giocatore[indiceGiocatore].mano.numeroCarte - 1; i >= 0; i--)
    {
        Scarta(&(giocatore[indiceGiocatore].mano), i, scarti);
    }

    //Scarto carte in gioco
    for(int i = giocatore[indiceGiocatore].inGioco.numeroCarte - 1; i >= 0; i--)
    {
        Scarta(&(giocatore[indiceGiocatore].inGioco), i, scarti);
    }


    //Assegnazione giocatore eliminato all'appoggio
    appoggio = giocatore[indiceGiocatore];

    //Rimodulazione vettore del giocatore
    for(int i = indiceGiocatore; i < *nGiocatori; i++)
    {
        giocatore[i] = giocatore[i + 1];
    }

    //Riposizionamento giocatore morto nell'ultima posizione del vettore
    giocatore[*nGiocatori - 1] = appoggio;

    //Decremento giocatori vivi
    *nGiocatori = *nGiocatori - 1;
}
