//
// Created by Andrea Manzo on 07/02/23.
//

#include "Allocazioni e Gestione File.h"

/**Definizione procedura di mescolamento vettore di interi
 * La procedura non restituisce valori
 * I valori contenuti nel vettore vengono mescolati di posizione
 * @param vettore
 * @param dimensione
 */
void Mescola(int* vettore, int dimensione)
{
    //Inizializzazione indice di mescolamento
    int appoggioIndice;

    //Inizializzazione variabile di appoggio
    int appoggioValore;

    //Per ogni valore del vettore
    for(int i = 0; i < dimensione; i++)
    {
        //Prendi un altro valore casuale nel vettore
        do
        {
            appoggioIndice = valoreCasuale(0, dimensione - 1);
        }while(appoggioIndice == i);

        //Sostituisci il valore "i" con il valore "appoggioIndice"
        appoggioValore = vettore[appoggioIndice];
        vettore[appoggioIndice] = vettore[i];
        vettore[i] = appoggioValore;
    }
}


/**Procedura di mescolamento mazzo
 * La procedura, preso un vettore di carte in input, lo mescola
 * @param vettore: vettore di carte da mescolare
 * @param dimensione: dimensione del vettore di carte
 */
void MescolaMazzo(Carta* vettore, int dimensione)
{
    //Inizializzazione indice di mescolamento
    int appoggioIndice;

    //Inizializzazione variabile di appoggio
    Carta appoggioValore;

    //Per ogni carta del vettore
    for(int i = 0; i < dimensione; i++)
    {
        //Prendi un'altra carta casuale all'interno del mazzo
        do
        {
            appoggioIndice = valoreCasuale(0, dimensione - 1);
        }while(appoggioIndice == i);

        //Sostituisci la carta "i" con la carta "appoggioIndice"
        appoggioValore = vettore[appoggioIndice];
        vettore[appoggioIndice] = vettore[i];
        vettore[i] = appoggioValore;
    }
}

/**Definizione funzione che alloca dinamicamente un vettore di interi
 * La funzione restituisce l'indirizzo di memoria iniziale del vettore allocato dinamicamente
 * Viene effettuata l'allocazione dinamica di un vettore di interi di dimensione "dimensione"
 * il puntatore restituito dalla calloc() viene assegnato alla variabile puntatore di ritorno "posizione"
 * @param dimensione: la dimensione del vettore di interi da allocare dinamicamente
 * @return: puntatore al vettore di interi allocato dinamicamente
 */
int* AllocaVettore(int dimensione)
{
    //Inizializzazione e allocazione dinamica del vettore di interi
    int* posizione = (int*)calloc(dimensione, sizeof(int));

    //Controllo sull'avvenuta allocazione dinamica
    if(posizione == NULL)
    {
        printf("Errore nell'allocazione dinamica. Il programma non può proseguire l'esecuzione.");
        exit(-1);
    }

    //Restituzione valore di ritorno
    return posizione;
}

/**Definizione procedura di riempimento vettore di interi
 * La procedura non restituisce valori
 * Ad ogni posizione del vettore viene assegnato il valore che corrisponde al suo indice
 * @param vettore: puntatore al vettore di interi da riempire
 * @param dimensione: dimensione del vettore di interi
 */
void RiempiVettore(int* vettore, int dimensione)
{
    //Riempimento vettore
    for(int i = 0; i < dimensione; i++)
    {
        vettore[i] = i;
    }
}

/**Definizione funzione di generazione valore casuale in un dato range
 * Necessaria invocazione di srand() prima dell'invocazione di questa funzione
 * La funzione restituisce un valore casuale generato all'interno del range fornito (tipo intero)
 * @param randMin: minimo del range
 * @param randMax: massimo del range
 * @return: valore generato casualmente
 */
int valoreCasuale(int randMin, int randMax)
{
    //Restituzione valore di ritorno (con calcolo dello stesso)
    return randMin + rand() % (randMax - randMin + 1);
}

/**Funzione di calcolo numero massimo di un vettore
 * La funzione restituisce il valore massimo di un vettore di interi
 * @param vettore: puntatore al vettore di interi di cui trovare il massimo
 * @param dimensione: dimensione del vettore di interi
 * @return: il valore massimo trovato nel vettore
 */
int MaxVettore(int* vettore, int dimensione)
{
    //Inizializzazione valore di ritorno
    int ritorno = 0;

    //Ricerca del massimo del vettore e assegnazione al valore di ritorno
    for(int i = 0; i < dimensione; i++)
    {
        if(ritorno < vettore[i])
        {
            ritorno = vettore[i];
        }
    }

    //Restituzione valore di ritorno
    return ritorno;
}

/**Funzione di allocazione dinamica vettore di carte
 * La funzione alloca dinamicamente un vettore di "numeroCarte" carte e restituisce un puntatore
 * di tipo "Carta" alla prima posizione.
 * @param numeroCarte: gli slot da allocare
 * @return: la posizione in memoria del vettore di carte allocato
 */
Carta* AllocaMazzo(int numeroCarte)
{
    //Inizializzazione puntatore al vettore di carte
    Carta* posizione = NULL;

    //Allocazione dinamica di memoria
    posizione = (Carta*)calloc(numeroCarte, sizeof(Carta));

    //Controllo sull'avvenuta allocazione
    if(posizione == NULL)
    {
        printf("Errore nell'allocazione dinamica. Chiusura del programma...");
        exit(-1);
    }

    //Restituzione valore di ritorno
    return posizione;
}

/**Procedura di caricamento mazzo di gioco da file
 * La procedura carica un mazzo da file esterno e lo inserisce nel vettore "mazzo"
 * @param mazzo: puntatore al mazzo
 * @param dimensione: numero slot del mazzo da caricare
 */
void CaricaMazzo(Carta* mazzo, int dimensione)
{
    //Inizializzazione variabile di controllo
    int controllo;

    //Inizializzazione puntatore al file del mazzo
    FILE* fileMazzo = NULL;
    fileMazzo = fopen("mazzo_bang.txt", "rb");

    //Controllo sull'avvenuta apertura del file
    if(fileMazzo == NULL)
    {
        printf("Errore nel caricamento del mazzo. Chiusura programma...");
        exit(-1);
    }

    //Riempimento vettore delle carte del mazzo
    for(int i = 0; i < dimensione; i++)
    {
        controllo = 0;
        controllo = fscanf(fileMazzo, "%d %d %d %s\n", &mazzo[i].tipo, &mazzo[i].numCarta,
               &mazzo[i].semeCarta, mazzo[i].nome);

        if(controllo != 4)
        {
            printf("Il file del mazzo non è formattato correttamente. Chiusura programma...\n");
            exit(-1);
        }
    }

    //Chiusura file del mazzo
    fclose(fileMazzo);
}
