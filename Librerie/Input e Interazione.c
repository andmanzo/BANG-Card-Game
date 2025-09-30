//
// Created by Andrea Manzo on 07/02/23.
//

#include "Input e Interazione.h"

/**Funzione di acquisizione numero di giocatori
 * La funzione acquisisce in input il numero di giocatori desiderato
 * La funzione prevede i dovuti controlli
 * @param min: il minimo dei giocatori consentiti
 * @param max: il massimo dei giocatori consentiti
 * @return: valore acquisito in input
 */
int AcquisisciNumGiocatori(int min, int max)
{
    //Inizializzazione valore di ritorno
    int nGiocatori;

    do{
        //Acquisizione
        printf("\nInserisci il numero di giocatori (minimo 4, massimo 7): ");
        scanf(" %d", &nGiocatori);

        //Controllo validità del valore inserito
        if(nGiocatori < min || nGiocatori > max)
        {
            //Stampa errore
            printf("Valore non valido. Reinserire...");
        }
    }while(nGiocatori < min || nGiocatori > max);

    //Restituzione valore di ritorno
    return nGiocatori;
}

/**Funzione di scelta carta da giocare
 * La funzione fa scegliere all'utente la carta che vuole giocare
 * La funzione restituisce l'indice della carta scelta
 * @param mazzo: vettore di carte da cui scegliere
 * @return: indice della carta scelta
 */
int SceltaCarta(Mazzo* mazzo)
{
    //Inizializzazione variabile di ritorno
    int scelta;

    do
    {
        //Stampa carte del vettore
        printf("\nScegli la carta: ");
        for(int i = 0; i < mazzo->numeroCarte; i++)
        {
            printf("\n%d): %s", i + 1, mazzo->carta[i].nome);
        }

        printf("\n");

        //Acquisizione scelta in input
        printf("-->");
        scanf(" %d", &scelta);

        //Controllo correttezza dell'input
        if(scelta < 1 || scelta > mazzo->numeroCarte)
        {
            printf("\nCarta non esistente. Scegli di nuovo...");
        }
    }while(scelta < 1 || scelta > mazzo->numeroCarte);

    //Restituzione valore di ritorno
    return (scelta - 1);
}


/**Funzione di scelta azioni
 * La funzione fa scegliere l'azione da compiere tra quelle proposte nel menù
 * La funzione restituisce il carattere corrispondente alla scelta
 * @return: valore corrispondente all'azione scelta
 */
char menuAzioni()
{
    //Inizializzazione variabile di ritorno
    char scelta = '\0';

    //Stampa del menù tramite l'apposita procedura
    stampaMenu();

    do
    {
        //Acquisizione valore in input
        printf("-->");
        scanf(" %c", &scelta);

        //Controllo correttezza dell'input
        if(!(scelta == '1' || scelta == '2' || scelta == '3'))
        {
            printf("\nLa tua scelta non risulta presente. Riprova...\n");
        }
    }while(!(scelta == '1' || scelta == '2' || scelta == '3'));

    //Restituzione valore di ritorno
    return scelta;
}


/**Procedura di scelta carta da scartare
 * La procedura non restituisce nessun valore
 * Viene chiesto al giocatore la carta che desidera scartare
 * Una volta acquisito un input valido, passa le variabili necessarie alla funzione "Scarta"
 * @param giocatore: vettore dei giocatori
 * @param indice: indice del giocatore che deve scartare una carta
 * @param scarti: pila degli scarti
 */
void ScegliScarto(Giocatore* giocatore, int indice, Mazzo* scarti)
{
    //Inizializzazione variabile di ritorno
    int scelta;

    do
    {
        //Stampa carte nella mano del giocatore
        printf("\nScegli la carta da scartare: ");
        for(int i = 0; i < giocatore[indice].mano.numeroCarte; i++)
        {
            printf("\n%d): %s", i + 1, giocatore[indice].mano.carta[i].nome);
        }

        printf("\n-->");

        //Acquisizione valore in input
        scanf(" %d", &scelta);

        //Decremento valore inserito (per allinearlo all'indice effettivo della carta)
        scelta--;

        //Controllo correttezza dell'input
        if(scelta < 0 || scelta >= giocatore[indice].mano.numeroCarte)
        {
            printf("\nCarta non esistente. Scegli di nuovo...");
        }
    }while(scelta < 0 || scelta >= giocatore[indice].mano.numeroCarte);

    //Scarto della carta scelta
    Scarta(&(giocatore[indice].mano), scelta, scarti);
}

/**Funzione di scelta nel menù principale
 * La funzione fa scegliere all'utente se iniziare una nuova partita o caricare un salvataggio
 * @return: valore corrispondente alla scelta effettuata
 */
char SceltaMenuPrinc()
{
    //Inizializzazione variabile di ritorno
    char scelta = '\0';

    do
    {
        //Stampa possibili scelte
        printf("1)Nuova partita\n"
               "2)Carica partita\n");

        //Acquisizione valore in input
        printf("-->");
        scanf(" %c", &scelta);

        //Controllo correttezza dell'input
        if(scelta != '1' && scelta != '2')
        {
            printf("\nScelta non valida. Reinserire...\n");
        }
    }while(scelta != '1' && scelta != '2');

    //Restituzione valore di ritorno
    return scelta;
}

/**Funzione di scelta nel menù principale (AI)
 * La funzione fa scegliere all'utente se iniziare una nuova simulazione o caricare un salvataggio
 * @return: valore corrispondente alla scelta effettuata
 */
char SceltaMenuPrincAI()
{
    //Inizializzazione variabile di ritorno
    char scelta = '\0';

    do
    {
        //Stampa possibili scelte
        printf("1)Nuova simulazione\n"
               "2)Carica simulazione\n");

        //Acquisizione valore in input
        printf("-->");
        scanf(" %c", &scelta);

        //Controllo correttezza dell'input
        if(scelta != '1' && scelta != '2')
        {
            printf("\nScelta non valida. Reinserire...\n");
        }
    }while(scelta != '1' && scelta != '2');

    //Restituzione valore di ritorno
    return scelta;
}

/**Funzione di scelta modalità
 * La funzione fa scegliere all'utente la modalità di gioco
 * @return: valore corrispondente alla scelta effettuata
 */
char ScegliComeGiocare()
{
    char scelta;

    //Scelta modalità
    printf("Scegli:\n"
           "1) Manuale\t\t\t\t\t\t\t\t\t\t2) Automatica\n"
           "Gioca una partita con i tuoi amici! \t\t\tFai partire una simulazione con giocatori CPU!\n");

    //Acquisizione valore in input
    do{
        printf("-->");
        scanf(" %c", &scelta);

        if(scelta != '1' && scelta != '2')
        {
            printf("Scelta non valida. Reinserisci...\n");
        }
    }while(scelta != '1' && scelta != '2');

    return scelta;
}