//Nome: Andrea Manzo (a.manzo4@studenti.unica.it)
//Matricola: 60/61/66310
//Tipologia progetto: Avanzato

#include "Librerie/Libreria Bang.h"

//Entry point
int main() {
    //Impostazione seed casuale
    srand(time(NULL));

    //Inizializzazione variabile contenente l'esito della partita svolta
    int esito;

    //Inizializzazione variabile contenente la scelta della modalità di gioco
    char scelta;

    //Inizializzazione variabili contenenti le statistiche
    int vittorieSceriffoManuale = 0;
    int vittorieRinnegatoManuale = 0;
    int vittorieFuorileggeManuale = 0;

    int vittorieSceriffoAuto = 0;
    int vittorieRinnegatoAuto = 0;
    int vittorieFuorileggeAuto = 0;

    //Inizializzazione variabile di controllo lettura
    unsigned long controllo = 0;

    //Inizializzazione stringa contenente il percorso delle statistiche di gioco
    char percorsoStat[CHARMAXNOME] = {"Statistiche/Statistiche.bin"};

    //Inizializzazione puntatore a file delle statistiche
    FILE* statistiche = NULL;

    //Apertura file delle statistiche
    statistiche = fopen(percorsoStat, "rb");

    if(statistiche == NULL)
    {
        printf("Errore nell'apertura del file delle statistiche. Chiusura programma...\n");
        exit(-1);
    }

    //Lettura statistiche
    controllo += fread(&(vittorieSceriffoManuale), sizeof(int), 1, statistiche);
    controllo += fread(&(vittorieRinnegatoManuale), sizeof(int), 1, statistiche);
    controllo += fread(&(vittorieFuorileggeManuale), sizeof(int), 1, statistiche);

    controllo += fread(&(vittorieSceriffoAuto), sizeof(int), 1, statistiche);
    controllo += fread(&(vittorieRinnegatoAuto), sizeof(int), 1, statistiche);
    controllo += fread(&(vittorieFuorileggeAuto), sizeof(int), 1, statistiche);

    //Controllo sulla lettura
    if(controllo != NUMSTATS)
    {
        printf("Errore nella lettura delle statistiche. Chiusura programma...");
        exit(-1);
    }

    //Chiusura file delle statistiche
    fclose(statistiche);

    //Stampa logo
    StampaLogo();

    //Stampa statistiche
    printf("Statistiche:\n"
           "Manuale:\t\t\t\t\t\t\t\t\t\tAutomatica:\n"
           "Vittorie Sceriffo:   %4d\t\t\t\t\t\tVittorie Sceriffo:   %4d\n"
           "Vittorie Rinnegato:  %4d\t\t\t\t\t\tVittorie Rinnegato:  %4d\n"
           "Vittorie Fuorilegge: %4d\t\t\t\t\t\tVittorie Fuorilegge: %4d\n\n",
           vittorieSceriffoManuale, vittorieSceriffoAuto,
           vittorieRinnegatoManuale, vittorieRinnegatoAuto,
           vittorieFuorileggeManuale, vittorieFuorileggeAuto);

    //Stampa menù delle modalità di gioco e assegnazione scelta
    scelta = ScegliComeGiocare();

    if(scelta == '1')
    {
        //Svolgimento partita manuale e assegnazione dell'esito
        esito = SvolgiPartitaManuale();

        //Aggiornamento statistiche con l'esito
        switch(esito)
        {
            case VITTORIASCERIFFO:
                vittorieSceriffoManuale++;
                break;
            case VITTORIARINNEGATO:
                vittorieRinnegatoManuale++;
                break;
            case VITTORIAFUORILEGGE:
                vittorieFuorileggeManuale++;
                break;
            default:
                printf("Errore nell'aggiornamento delle statistiche. Chiusura programma...\n");
                exit(-1);
        }
    }
    else if(scelta == '2')
    {
        //Svolgimento simulazione
        esito = SvolgiSimulazione();

        //Aggiornamento statistiche con l'esito
        switch(esito)
        {
            case VITTORIASCERIFFO:
                vittorieSceriffoAuto++;
                break;
            case VITTORIARINNEGATO:
                vittorieRinnegatoAuto++;
                break;
            case VITTORIAFUORILEGGE:
                vittorieFuorileggeAuto++;
                break;
            default:
                printf("Errore nell'aggiornamento delle statistiche. Chiusura programma...\n");
                exit(-1);
        }
    }

    //Apertura file delle statistiche
    statistiche = NULL;

    statistiche = fopen(percorsoStat, "wb");

    if(statistiche == NULL)
    {
        printf("Errore nell'apertura del file delle statistiche. Chiusura programma...\n");
        exit(-1);
    }

    //Scrittura statistiche aggiornate
    fwrite(&(vittorieSceriffoManuale), sizeof(int), 1, statistiche);
    fwrite(&(vittorieRinnegatoManuale), sizeof(int), 1, statistiche);
    fwrite(&(vittorieFuorileggeManuale), sizeof(int), 1, statistiche);

    fwrite(&(vittorieSceriffoAuto), sizeof(int), 1, statistiche);
    fwrite(&(vittorieRinnegatoAuto), sizeof(int), 1, statistiche);
    fwrite(&(vittorieFuorileggeAuto), sizeof(int), 1, statistiche);

    printf("\nLe statistiche sono state aggiornate.\n");

    //Chiusura file delle statistiche
    fclose(statistiche);

    //Exit point
    return 0;
}