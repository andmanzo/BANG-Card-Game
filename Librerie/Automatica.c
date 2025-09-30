//
// Created by Andrea Manzo on 16/02/23.
//

#include "Automatica.h"

/**Funzione di svolgimento partita in modalità automatica
 * La funzione svolge una simulazione
 * @return: esito della partita
 */
int SvolgiSimulazione()
{
    //Inizializzazione vettore dei giocatori
    Giocatore* giocatore = NULL;

    //Inizializzazione vettore di sospetto dello Sceriffo
    int* vettoreSospetto = NULL;

    //Inizializzazione variabili
    int nGiocatori;
    int nGiocatoriVivi;
    int giocatoreCorrente;
    int finePartita = 0;
    int indiceCarta = 0;
    char sceltaSalvataggio;
    char simulazioneRapida;
    _Bool flagFineTurno = false;
    _Bool bangEsauriti = false;
    _Bool flagPrigione = false;

    //Inizializzazione mazzo di gioco
    Mazzo deck = {MAZZO_PESCA, CARTENELMAZZO,NULL};

    //Inizializzazione mazzo degli scarti
    Mazzo scarti = {MAZZO_SCARTO, 0, NULL};

    //Inizializzazione puntatore al salvataggio
    FILE* saveFile = NULL;

    //Inizializzazione puntatore a file log
    FILE* log = NULL;

    //Scelta simulazione rapida
    do
    {
        printf("1)Simulazione rapida\n"
               "2)Simulazione normale\n"
               "-->");

        scanf(" %c", &simulazioneRapida);

        if(simulazioneRapida != '1' && simulazioneRapida != '2')
        {
            printf("Scelta non valida. Reinserisci...\n");
        }
    }while(simulazioneRapida != '1' && simulazioneRapida != '2');

    //Inizializzazione stringhe contenenti il nome della simulazione e i percorsi
    char nomeSimulazione[CHARMAXNOME];
    char percorsoLogSimulazione[CHARMAXNOME] = {"Log di gioco/Simulazioni/"};
    char percorsoSalvSimulazione[CHARMAXNOME] = {"Salvataggi/Simulazioni/"};

    //Scelta di creazione nuova simulazione o caricamento salvataggio
    sceltaSalvataggio = SceltaMenuPrincAI();

    //Scelta del salvataggio
    if(sceltaSalvataggio == '2')
    {
        do
        {
            printf("\nInserisci il nome della simulazione da caricare:\n");
            printf("-->");
            scanf(" %s", nomeSimulazione);

            strcat(percorsoSalvSimulazione, nomeSimulazione);
            strcat(percorsoSalvSimulazione, ".sav");

            saveFile = fopen(percorsoSalvSimulazione, "rb");

            if(saveFile == NULL)
            {
                printf("Salvataggio non esistente.\n");
            }
        }while(saveFile == NULL);
    }

    if(sceltaSalvataggio == '2')
    {
        //Caricamento salvataggio
        giocatore = CaricaSalvataggioAI(saveFile, giocatore, &(nGiocatori), &(deck),
                                        &(scarti), &(giocatoreCorrente), &(vettoreSospetto));
    }
    else
    {
        //Richiesta nome del file di salvataggio della simulazione da creare
        printf("\nInserisci il nome della simulazione da creare:\n");
        printf("-->");
        scanf(" %s", nomeSimulazione);

        //Richiesta numero di giocatori all'utente
        nGiocatori = AcquisisciNumGiocatori(MINGIOCATORI, MAXGIOCATORI);

        //Allocazione dinamica tramite funzione del vettore dei giocatori
        giocatore = CreaGiocatori(nGiocatori);

        //Allocazione dinamica tramite funzione del vettore di sospetto dello Sceriffo
        vettoreSospetto = AllocaVettore(nGiocatori);

        //Assegnazione ruoli e punti vita
        ImpostaGiocatoriAI(giocatore, nGiocatori);

        //Impostazione valori di sospetto nel vettore
        for(int i = 0; i < nGiocatori; i++)
        {
            if(giocatore[i].ruolo == SCERIFFO)
            {
                vettoreSospetto[i] = 0;
            }
            else
            {
                vettoreSospetto[i] = 1;
            }
        }

        //Allocazione dinamica vettore delle carte
        deck.carta = AllocaMazzo(deck.numeroCarte);

        //Invocazioni funzioni per il caricamento del mazzo da file e mescolamento dello stesso
        CaricaMazzo(deck.carta, deck.numeroCarte);
        MescolaMazzo(deck.carta, deck.numeroCarte);

        //Allocazione dinamica vettore delle carte
        scarti.carta = AllocaMazzo(scarti.numeroCarte);

        //Distribuzione carte
        DistribuisciCarte(giocatore, nGiocatori, &deck, &scarti);

        //Impostazione indice giocatore iniziale
        giocatoreCorrente = trovaSceriffo(giocatore, nGiocatori);
    }

    //Costruzione percorso log della simulazione
    strcat(percorsoLogSimulazione, nomeSimulazione);
    strcat(percorsoLogSimulazione, ".txt");

    //Apertura file log della simulazione
    log = fopen(percorsoLogSimulazione, "w");

    if(log == NULL)
    {
        printf("Errore nella creazione del file log della simulazione. Chiudo il programma...");
        exit(-1);
    }

    //Inizio partita
    for(int turno = 1; finePartita == 0; turno++)
    {
        //Salvataggio
        SalvaPartitaAI(nomeSimulazione, giocatore, &(nGiocatori),
                     &(deck), &(scarti), &(giocatoreCorrente), vettoreSospetto);

        //Stampa turno e giocatore corrente
        printf("\n\nTurno %d: Tocca a %s!\n\n", turno, giocatore[giocatoreCorrente].nome);
        fprintf(log, "\nTurno %d: Tocca a %s!\n\n", turno, giocatore[giocatoreCorrente].nome);

        //Set del valore dei giocatori vivi
        nGiocatoriVivi = ContaVivi(giocatore, nGiocatori);

        //Set del flagPrigione a false
        flagPrigione = false;

        //Applicazione effetti carte in gioco (AI)
        ApplicaEffettiInGiocoAI(giocatore, &(giocatoreCorrente), &(nGiocatoriVivi),
                              &(deck), &(scarti), &(flagPrigione), log, vettoreSospetto);

        //Controllo post-applicazione effetti delle carte in gioco
        if(nGiocatoriVivi == ContaVivi(giocatore, nGiocatori) && flagPrigione == false)
        {
            //Set del flag di fine turno a 0
            flagFineTurno = false;

            //Set dell'indice della carta da giocare a 0
            indiceCarta = 0;

            //Pescata di inizio turno
            Pesca(giocatore, giocatoreCorrente, &deck, PESCAINIZIOTURNO, &scarti);

            //Stampa stato del giocatore corrente
            StampaStatoGiocatore(giocatore, giocatoreCorrente);
            printf("\n\n");

            do
            {
                //Invocazione funzione di gioco carte (AI)
                GiocaCartaAI(&(indiceCarta), giocatore, &giocatoreCorrente,
                             &deck, &scarti,&nGiocatoriVivi, &bangEsauriti,
                             log, &(flagFineTurno), vettoreSospetto);

                //Distribuisci Colt .45 in caso di disarmamento giocatore
                DistribuisciColt(giocatore, nGiocatoriVivi);

                //Controllo delle eventuali condizioni di fine partita
                finePartita = controllaFine(giocatore, nGiocatori);

                if(flagFineTurno == true)
                {
                    //Stampa fine turno
                    printf("\n%s ha passato il turno.\n\n", giocatore[giocatoreCorrente].nome);
                    fprintf(log, "%s ha passato il turno.\n", giocatore[giocatoreCorrente].nome);
                }
            }while(flagFineTurno == false && finePartita == 0);

            //Scarto carte in eccesso (AI)
            ScartaEccessoAI(giocatore, giocatoreCorrente, &scarti);

            //Reimpostazione flag di esaurimento Bang! giocabili
            bangEsauriti = false;

            //Stampa dello stato dei giocatori
            StampaStatoGiocatoriAI(giocatore, nGiocatori, vettoreSospetto);
            stampaDistanzeAI(giocatore, nGiocatori, nGiocatoriVivi, giocatoreCorrente);

            //Impostazione dell'indice del prossimo giocatore
            giocatoreCorrente = ProssimoGiocatore(giocatoreCorrente, nGiocatoriVivi);

            //Se la simulazione non è rapida
            if(simulazioneRapida == '2')
            {
                //Attesa input per continuare la simulazione
                printf("\n\nPremi due volte Invio per continuare la simulazione...\n\n");
                getchar();
                getchar();
            }
        }
        else
        {
            if(flagPrigione == true)
            {
                //Cambio indice giocatore in caso di giocatore corrente in prigione
                giocatoreCorrente = ProssimoGiocatore(giocatoreCorrente, nGiocatoriVivi);
            }

            //Controllo delle eventuali condizioni di fine partita
            finePartita = controllaFine(giocatore, nGiocatori);
        }
    }

    //Stampa esito partita
    printf("\n\nFine partita: ");
    fprintf(log, "\n\nFine partita: ");

    switch(finePartita)
    {
        case VITTORIASCERIFFO:
            if(nGiocatori == MINGIOCATORI)
            {
                printf("Vince lo Sceriffo!\n");
                fprintf(log, "Vince lo Sceriffo!\n");
            }
            else if(nGiocatori == MAXGIOCATORI)
            {
                printf("Vincono lo Sceriffo e i suoi Vice!\n");
                fprintf(log, "Vincono lo Sceriffo e i suoi Vice!\n");
            }
            else
            {
                printf("Vincono lo Sceriffo e il suo Vice!\n");
                fprintf(log, "Vincono lo Sceriffo e il suo Vice!\n");
            }

            break;
        case VITTORIAFUORILEGGE:
            printf("Vincono i Fuorilegge!\n");
            fprintf(log, "Vincono i Fuorilegge!\n");
            break;
        case VITTORIARINNEGATO:
            printf("Vince il Rinnegato!\n");
            fprintf(log, "Vince il Rinnegato!\n");
            break;
        default:
            printf("Errore inaspettato. Chiusura programma...\n");
            fprintf(log, "Errore inaspettato. Chiusura programma...\n");
            exit(-1);
    }

    //Liberamento della memoria allocata dinamicamente
    for(int i = 0; i < nGiocatori; i++)
    {
        free(giocatore[i].mano.carta);
        free(giocatore[i].inGioco.carta);
    }

    free(giocatore);
    free(deck.carta);
    free(scarti.carta);
    free(vettoreSospetto);

    //Chiusura file log della simulazione
    fclose(log);

    //Restituzione valore di ritorno
    return finePartita;
}
