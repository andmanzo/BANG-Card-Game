//
// Created by Andrea Manzo on 16/02/23.
//

#include "Manuale.h"

/**Funzione di svolgimento partita in modalità manuale
 * La funzione permette all'utente di giocare una partita in modalità manuale
 * @return: esito della partita
 */
int SvolgiPartitaManuale()
{
    //Inizializzazione variabili di scelta salvataggio
    char sceltaSalvataggio;
    char nomeSalvataggio[CHARMAXNOME];
    char percorsoSalvataggio[CHARMAXNOME] = {"Salvataggi/"};

    //Scelta di creazione nuova partita o caricamento salvataggio
    sceltaSalvataggio = SceltaMenuPrinc();

    //Inizializzazione vettore dei giocatori
    Giocatore* giocatore = NULL;

    //Inizializzazione variabili
    int nGiocatori;
    int nGiocatoriVivi;
    int giocatoreCorrente;
    int finePartita = 0;
    char sceltaMenu;
    _Bool flagFineTurno = false;
    _Bool bangEsauriti = false;
    _Bool flagPrigione = false;
    FILE* saveFile = NULL;
    FILE* log = NULL;

    //Inizializzazione mazzo di gioco
    Mazzo deck = {MAZZO_PESCA, CARTENELMAZZO,NULL};

    //Inizializzazione mazzo degli scarti
    Mazzo scarti = {MAZZO_SCARTO, 0, NULL};

    //Scelta del salvataggio
    if(sceltaSalvataggio == '2')
    {
        do
        {
            printf("\nInserisci il nome del salvataggio da caricare:\n");
            printf("-->");
            scanf(" %s", nomeSalvataggio);

            strcat(percorsoSalvataggio, nomeSalvataggio);
            strcat(percorsoSalvataggio, ".sav");

            saveFile = fopen(percorsoSalvataggio, "rb");

            if(saveFile == NULL)
            {
                printf("Salvataggio non esistente.\n");
            }
        }while(saveFile == NULL);
    }

    if(sceltaSalvataggio == '2')
    {
        //Caricamento salvataggio
        giocatore = CaricaSalvataggio(saveFile, giocatore, &(nGiocatori),
                                      &(deck), &(scarti), &(giocatoreCorrente));

        //Inizializzazione log della partita
        log = CreaLog(nomeSalvataggio);
    }
    else
    {
        //Richiesta nome del file di salvataggio da creare
        printf("\nInserisci il nome del salvataggio da creare:\n");
        printf("-->");
        scanf(" %s", nomeSalvataggio);

        //Inizializzazione log della partita
        log = CreaLog(nomeSalvataggio);

        //Richiesta numero di giocatori all'utente
        nGiocatori = AcquisisciNumGiocatori(MINGIOCATORI, MAXGIOCATORI);

        //Allocazione dinamica tramite funzione del vettore dei giocatori
        giocatore = CreaGiocatori(nGiocatori);

        //Assegnazione ruoli e punti vita
        ImpostaGiocatori(giocatore, nGiocatori);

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

    //Inizio partita
    for(int turno = 1; finePartita == 0; turno++)
    {
        //Salvataggio
        SalvaPartita(nomeSalvataggio, giocatore, &(nGiocatori),
                     &(deck), &(scarti), &(giocatoreCorrente));

        //Stampa turno e giocatore corrente
        printf("\n\nTurno %d: Tocca a %s!\n\n", turno, giocatore[giocatoreCorrente].nome);
        fprintf(log, "Turno %d: Tocca a %s!\n", turno, giocatore[giocatoreCorrente].nome);

        //Set del valore dei giocatori vivi
        nGiocatoriVivi = ContaVivi(giocatore, nGiocatori);

        //Set del flagPrigione a false
        flagPrigione = false;

        //Applicazione effetti carte in gioco
        ApplicaEffettiInGioco(giocatore, &(giocatoreCorrente), &(nGiocatoriVivi),
                              &(deck), &(scarti), &(flagPrigione), log);

        //Controllo post-applicazione effetti delle carte in gioco
        if(nGiocatoriVivi == ContaVivi(giocatore, nGiocatori) && flagPrigione == false)
        {
            //Set del flag di fine turno a 0
            flagFineTurno = false;

            //Pescata di inizio turno
            Pesca(giocatore, giocatoreCorrente, &deck, PESCAINIZIOTURNO, &scarti);

            //Stampa dello stato dei giocatori
            StampaStatoGiocatori(giocatore, nGiocatori);
            stampaDistanze(giocatore, nGiocatori, nGiocatoriVivi, giocatoreCorrente);

            do
            {
                //Stampa stato del giocatore corrente
                StampaStatoGiocatore(giocatore, giocatoreCorrente);

                //Scelta azione da compiere
                sceltaMenu = menuAzioni();

                //Passa il turno
                if(sceltaMenu == '2')
                {
                    //Passa il turno
                    printf("\n%s ha passato il turno.\n", giocatore[giocatoreCorrente].nome);
                    fprintf(log, "%s ha passato il turno.\n\n", giocatore[giocatoreCorrente].nome);

                    //Cambio flag
                    flagFineTurno = true;
                }
                else
                {
                    //Gioca carta
                    if(sceltaMenu == '1')
                    {
                        if(giocatore[giocatoreCorrente].mano.numeroCarte != 0)
                        {
                            //Scegli e gioca una carta
                            GiocaCarta(SceltaCarta(&(giocatore[giocatoreCorrente].mano)),
                                       giocatore, &giocatoreCorrente,&deck,
                                       &scarti, &nGiocatoriVivi, &bangEsauriti, log);

                            //Distribuisci Colt .45 in caso di disarmamento giocatore
                            DistribuisciColt(giocatore, nGiocatoriVivi);

                            //Stampa stato giocatori aggiornato
                            StampaStatoGiocatori(giocatore, nGiocatori);
                            stampaDistanze(giocatore, nGiocatori, nGiocatoriVivi, giocatoreCorrente);
                        }
                        else
                        {
                            printf("\nNon possiedi carte in mano da giocare.\n");
                        }
                    }

                    //Chiudi il gioco
                    if (sceltaMenu == '3')
                    {
                        //Chiusura file log
                        fclose(log);

                        //Chiusura gioco
                        exit(0);
                    }
                }

                //Controllo delle eventuali condizioni di fine partita
                finePartita = controllaFine(giocatore, nGiocatori);
            }while(flagFineTurno == false && finePartita == 0);


            //Scarto carte in eccesso
            if(finePartita == 0)
            {
                ScartaEccesso(giocatore, giocatoreCorrente, &scarti);
            }

            //Reimpostazione flag di esaurimento Bang! giocabili
            bangEsauriti = false;

            //Impostazione dell'indice del prossimo giocatore
            giocatoreCorrente = ProssimoGiocatore(giocatoreCorrente, nGiocatoriVivi);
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

    //Chiusura file log
    fclose(log);

    //Restituzione valore di ritorno
    return finePartita;
}