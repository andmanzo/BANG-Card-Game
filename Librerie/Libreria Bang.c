//
// Created by Andrea Manzo on 05/02/23.
//

#include "Libreria Bang.h"

//Definizione subroutine
/**Definizione funzione di allocazione dinamica di un vettore di tipo "Giocatore"
 * La funzione restituisce l'indirizzo di memoria iniziale del vettore allocato dinamicamente
 * Viene effettuata l'allocazione dinamica di un vettore di dimensione "numeroGiocatori"
 * il puntatore restituito dalla calloc() viene assegnato alla variabile puntatore di ritorno "posizione"
 * @param numeroGiocatori: dimensione del vettore da creare
 * @return: puntatore al vettore di giocatori creato
 */
Giocatore* CreaGiocatori(int numeroGiocatori)
{
    //Inizializzazione puntatore di ritorno e assegnazione vettore allocato dinamicamente
    Giocatore* posizione = (Giocatore*) calloc(numeroGiocatori, sizeof(Giocatore));

    //Controllo sull'avvenuta allocazione
    if(posizione == NULL)
    {
        printf("Errore nell'allocazione dinamica. Il programma non può proseguire l'esecuzione.");
        exit(-1);
    }

    //Restituzione valore di ritorno
    return posizione;
}

/**Definizione procedura di assegnazione ruoli
 * La procedura non restituisce valori
 * I campi "ruolo" del vettore di tipo "Giocatore" vengono riempiti con i rispettivi ruoli
 * @param vettoreGiocatori: vettore dei giocatori
 * @param numeroGiocatori: dimensione del vettore dei giocatori
 */
void AssegnaRuoli(Giocatore* vettoreGiocatori, int numeroGiocatori)
{
    //Inizializzazione del vettore contenente tutti gli indici dei giocatori
    int* vettoreRuoli = NULL;

    //Allocazione del vettore degli indici dei giocatori
    vettoreRuoli = AllocaVettore(numeroGiocatori);

    //Riempimento e mescolamento del vettore degli indici dei giocatori
    RiempiVettore(vettoreRuoli, numeroGiocatori);
    Mescola(vettoreRuoli, numeroGiocatori);

    //Come da regolamento del gioco, in base al numero dei giocatori vengono assegnati i ruoli
    //L'uso del "vettoreRuoli" rende l'assegnazione dei ruoli casuale
    switch (numeroGiocatori)
    {
        case 4:
            vettoreGiocatori[vettoreRuoli[0]].ruolo = SCERIFFO;
            vettoreGiocatori[vettoreRuoli[1]].ruolo = RINNEGATO;
            vettoreGiocatori[vettoreRuoli[2]].ruolo = FUORILEGGE;
            vettoreGiocatori[vettoreRuoli[3]].ruolo = FUORILEGGE;
            break;
        case 5:
            vettoreGiocatori[vettoreRuoli[0]].ruolo = SCERIFFO;
            vettoreGiocatori[vettoreRuoli[1]].ruolo = RINNEGATO;
            vettoreGiocatori[vettoreRuoli[2]].ruolo = FUORILEGGE;
            vettoreGiocatori[vettoreRuoli[3]].ruolo = FUORILEGGE;
            vettoreGiocatori[vettoreRuoli[4]].ruolo = VICESCERIFFO;
            break;
        case 6:
            vettoreGiocatori[vettoreRuoli[0]].ruolo = SCERIFFO;
            vettoreGiocatori[vettoreRuoli[1]].ruolo = RINNEGATO;
            vettoreGiocatori[vettoreRuoli[2]].ruolo = FUORILEGGE;
            vettoreGiocatori[vettoreRuoli[3]].ruolo = FUORILEGGE;
            vettoreGiocatori[vettoreRuoli[4]].ruolo = FUORILEGGE;
            vettoreGiocatori[vettoreRuoli[5]].ruolo = VICESCERIFFO;
            break;
        case 7:
            vettoreGiocatori[vettoreRuoli[0]].ruolo = SCERIFFO;
            vettoreGiocatori[vettoreRuoli[1]].ruolo = RINNEGATO;
            vettoreGiocatori[vettoreRuoli[2]].ruolo = FUORILEGGE;
            vettoreGiocatori[vettoreRuoli[3]].ruolo = FUORILEGGE;
            vettoreGiocatori[vettoreRuoli[4]].ruolo = FUORILEGGE;
            vettoreGiocatori[vettoreRuoli[5]].ruolo = VICESCERIFFO;
            vettoreGiocatori[vettoreRuoli[6]].ruolo = VICESCERIFFO;
            break;
        default:
            printf("Errore inaspettato. Chiusura programma...");
            exit(-1);

    }

    //Liberamento della memoria allocata dinamicamente
    free(vettoreRuoli);
}

/**Procedura di impostazione punti vita
 * La procedura non restituisce nessun valore
 * La procedura assegna ad ogni giocatore i rispettivi punti vita in base al loro ruolo
 * @param vettoreGiocatori: vettore dei giocatori
 * @param numeroGiocatori: dimensione del vettore dei giocatori
 */
void ImpostaPV(Giocatore* vettoreGiocatori, int numeroGiocatori)
{
    for(int i = 0; i < numeroGiocatori; i++)
    {
        //Se il giocatore è uno Sceriffo
        if(vettoreGiocatori[i].ruolo == SCERIFFO)
        {
            //Assegna i punti vita iniziali dello Sceriffo
            vettoreGiocatori[i].puntiVita = PVINIZSCERIFFO;
        }
        else //Altrimenti
        {
            //Assegna i punti vita iniziali degli altri ruoli
            vettoreGiocatori[i].puntiVita = PVINIZGIOCATORE;
        }
    }
}

/**Procedura di impostazione statistiche giocatori
 * La procedura invoca le altre funzioni necessarie ad assegnare ai giocatori i loro valori iniziali
 * @param vettoreGiocatori: vettore dei giocatori
 * @param numeroGiocatori: numero dei giocatori totali
 */
void ImpostaGiocatori(Giocatore* vettoreGiocatori, int numeroGiocatori)
{
    //Acquisizione nomi dei giocatori
    for(int i = 0; i < numeroGiocatori; i++)
    {
        printf("\nInserisci il nome del giocatore %d: ", i + 1);
        scanf("%s", vettoreGiocatori[i].nome);
    }

    //Inizializzazione mano e carte in gioco dei giocatori
    for(int i = 0; i < numeroGiocatori; i++)
    {
        vettoreGiocatori[i].mano.tipo = GIOC_MANO;
        vettoreGiocatori[i].inGioco.tipo = GIOC_GIOCO;
    }

    //Richiamo ulteriori funzioni di inizializzazione giocatori
    AssegnaRuoli(vettoreGiocatori, numeroGiocatori);
    ImpostaPV(vettoreGiocatori, numeroGiocatori);
    DistribuisciColt(vettoreGiocatori, numeroGiocatori);
}

/**Procedura di distribuzione iniziale carte
 * La procedura fa pescare una carta ad ogni giocatore per ogni punto vita che possiede
 * @param giocatore: vettore dei giocatori
 * @param nGiocatori: numero dei giocatori totali
 * @param mazzo: mazzo di pesca
 * @param scarti: pila degli scarti
 */
void DistribuisciCarte(Giocatore* giocatore, int nGiocatori, Mazzo* mazzo, Mazzo* scarti)
{
    //Ogni giocatore
    for(int i = 0; i < nGiocatori; i++)
    {
        //Pesca un numero di carte pari ai propri punti vita
        Pesca(giocatore, i, mazzo, giocatore[i].puntiVita, scarti);
    }
}

/**Funzione di controllo fine partita
 * La funzione controlla se la partita è finita
 * Restituisce 0 se è ancora in corso oppure i corrispondenti valori in base a chi ha vinto
 * @param giocatore: vettore dei giocatori
 * @param nGiocatori: numero dei giocatori totali
 * @return: esito della controllo
 */
int controllaFine(Giocatore* giocatore, int nGiocatori)
{
    //Inizializzazione flag che indica la presenza di Fuorilegge vivi
    _Bool flagFuorileggeVivi;

    //Inizializzazione variabili contenenti gli indici dello Sceriffo e del Rinnegato
    int indiceSceriffo;
    int indiceRinnegato;

    //Assegnazione indice Sceriffo all'apposita variabile
    indiceSceriffo = trovaSceriffo(giocatore, nGiocatori);

    //Assegnazione indice Rinnegato all'apposita variabile
    for(int i = 0; i < nGiocatori; i++)
    {
        if(giocatore[i].ruolo == RINNEGATO)
        {
            indiceRinnegato = i;
        }
    }

    //Se lo Sceriffo è morto
    if(giocatore[indiceSceriffo].puntiVita == 0)
    {
        //Se il Rinnegato è vivo
        if(giocatore[indiceRinnegato].puntiVita > 0)
        {
            for(int i = 0; i < nGiocatori; i++)
            {
                //Se c'è un Fuorilegge o un Vice-Sceriffo vivo
                if((giocatore[i].ruolo == FUORILEGGE || giocatore[i].ruolo == VICESCERIFFO) &&
                    giocatore[i].puntiVita > 0)
                {
                    //Vincono i Fuorilegge
                    return VITTORIAFUORILEGGE;
                }
            }

            //Se non c'è un Fuorilegge o un Vice-Sceriffo vivo, vince il Rinnegato
            return VITTORIARINNEGATO;
        }
        else //Altrimenti, se il rinnegato è morto
        {
            //Vincono i Fuorilegge
            return VITTORIAFUORILEGGE;
        }
    }
    else //Altrimenti, se lo Sceriffo è vivo
    {
        //Controlla se ci sono Fuorilegge vivi
        for(int i = 0; i < nGiocatori; i++)
        {
            if((giocatore[i].ruolo == FUORILEGGE || giocatore[i].ruolo == RINNEGATO) &&
                giocatore[i].puntiVita > 0)
            {
                //Assegnazione valore "true" al flag indicante la presenza di Fuorilegge vivi
                flagFuorileggeVivi = true;
            }
        }

        //Se ci sono dei Fuorilegge vivi
        if(flagFuorileggeVivi == true)
        {
            //La partita può proseguire
            return 0;
        }
        else //Altrimenti
        {
            //Vince lo Sceriffo
            return VITTORIASCERIFFO;
        }
    }
}

/**Funzione di calcolo distanze
 * La funzione restituisce un vettore contenente le distanze tra il giocatore "indice" e tutti gli altri.
 * @param giocatore: vettore dei giocatori
 * @param nGiocatori: numero di giocatori vivi
 * @param indice: indice del giocatore da cui calcolare la distanza
 * @return vettoreDistanze: vettore contenente le distanze nei rispettivi indici
 *                          L'indice del valore "0" è del giocatore da cui sono state calcolate
 */
int* calcolaDistanze(Giocatore* giocatore, int nGiocatori, int indice)
{
    //Inizializzazione vettore di ritorno
    int* vettoreDistanze = NULL;

    //Inizializzazione variabile intera di appoggio
    int appoggio;

    //Allocazione dinamica vettore delle distanze
    vettoreDistanze = AllocaVettore(nGiocatori);

    //Riempi le distanze a destra dell'indice finché "i" non supera la metà del numero di giocatori
    for(int i = 0; (i + indice) < nGiocatori && i < ((nGiocatori / 2) + 1); i++)
    {
        vettoreDistanze[indice + i] = i;
    }

    //Riempi le distanze a sinistra dell'indice finché "i" non supera la metà del numero di giocatori
    for(int i = 0; (indice - i) >= 0 && i < ((nGiocatori / 2) + 1); i++)
    {
        vettoreDistanze[indice - i] = i;
    }

    //Riempi gli slot rimanenti
    //Se il giocatore non è in prima posizione e questa non è stata riempita
    if(indice != 0 && vettoreDistanze[0] == 0)
    {
        //Assegnazione ultimo valore del vettoreDistanze all'appoggio
        appoggio = vettoreDistanze[nGiocatori - 1];

        //Riempimento dall'inizio verso destra a partire dall'ultimo valore del vettoreDistanze
        for(int i = 0; (vettoreDistanze[i] == 0 && i != indice) && (i < nGiocatori); i++)
        {
            appoggio++;

            vettoreDistanze[i] = appoggio;
        }
    }
    else if(vettoreDistanze[0] == 0) //Altrimenti, se quello in prima posizione
    {                                //è il giocatore da cui si calcola
        //Assegnazione ultimo valore del vettoreDistanze all'appoggio
        appoggio = vettoreDistanze[nGiocatori - 1];

        //Riempimento dalla seconda posizione verso destra a partire dall'ultimo valore del vettoreDistanze
        for(int i = 1; (vettoreDistanze[i] == 0 && i != indice) && (i < nGiocatori); i++)
        {
            appoggio++;

            vettoreDistanze[i] = appoggio;
        }
    }

    //Se il giocatore non è in ultima posizione e questa non è stata riempita
    if(indice != (nGiocatori - 1) && vettoreDistanze[nGiocatori - 1] == 0)
    {
        //Assegnazione primo valore del vettoreDistanze all'appoggio
        appoggio = vettoreDistanze[0];

        //Riempimento dall'ultima posizione verso sinistra a partire dal primo valore del vettoreDistanze
        for(int i = (nGiocatori - 1); (vettoreDistanze[i] == 0 && i != indice) && (i >= 0); i--)
        {
            appoggio++;

            vettoreDistanze[i] = appoggio;
        }
    }
    else if(vettoreDistanze[nGiocatori - 1] == 0) //Altrimenti, se quello in ultima posizione
    {                                             //è il giocatore da cui si calcola
        //Assegnazione primo valore del vettoreDistanze all'appoggio
        appoggio = vettoreDistanze[0];

        //Riempimento dalla penultima posizione verso sinistra a partire dal primo valore del vettoreDistanze
        for(int i = (nGiocatori - 2); (vettoreDistanze[i] == 0 && i != indice) && (i >= 0); i--)
        {
            appoggio++;

            vettoreDistanze[i] = appoggio;
        }
    }


    //Applicazione effetto di Mustang
    for(int i = 0; i < nGiocatori; i++)
    {
        if(scanMustang(&(giocatore[i].inGioco)) == true && i != indice)
        {
            vettoreDistanze[i]++;
        }
    }

    //Applicazione effetto di Mirino
    if(scanMirino(&(giocatore[indice].inGioco)) == true)
    {
        for(int i = 0; i < nGiocatori; i++)
        {
            if(vettoreDistanze[i] > 1 && i != indice)
            {
                vettoreDistanze[i]--;
            }
        }
    }

    //Restituzione vettore di ritorno
    return vettoreDistanze;
}

/**Funzione di scelta bersaglio
 * La funzione fa scegliere all'utente quale giocatore bersagliare
 * Calcola e tiene conto di distanze e gittata giocatore
 * @param giocatore: vettore dei giocatori
 * @param indiceGiocatore: indice del giocatore che deve scegliere
 * @param nGiocatori: numero dei giocatori vivi
 * @param gittata: gittata da considerare
 * @return: indice del giocatore bersagliato
 */
int ScegliBersaglio(Giocatore* giocatore, int indiceGiocatore, int nGiocatori, int gittata)
{
    //Creazione vettore delle distanze
    int* vettoreDistanze = calcolaDistanze(giocatore, nGiocatori, indiceGiocatore);

    //Inizializzazione vettore dei giocatori bersagliabili
    int* vettoreBersagliabili = NULL;

    //Inizializzazione indice di scorrimento del vettoreBersagliabili
    int indiceBersagliabili = 0;

    //Inizializzazione contatore dei giocatori in range
    int contatore = 0;

    //Inizializzazione variabile di ritorno
    int scelta;

    //Controlla quanti giocatori sono in range
    for(int i = 0; i < nGiocatori; i++)
    {
        if(vettoreDistanze[i] <= gittata && vettoreDistanze[i] != 0)
        {
            contatore++;
        }
    }

    //Se nessuno è in range
    if(contatore == 0)
    {
        //Restituisci il segnale indicante che nessun giocatore è in range
        return NESSUNBERSAGLIO;
    }
    else //Altrimenti
    {
        //Alloca il vettore dei bersagliabili per "contatore" posizioni
        vettoreBersagliabili = (int*)calloc(sizeof(int), contatore);

        //Riempi il vettore dei bersagliabili con gli indici dei giocatori in range
        for(int i = 0; i < nGiocatori; i++)
        {
            if(vettoreDistanze[i] <= gittata && vettoreDistanze[i] != 0)
            {
                vettoreBersagliabili[indiceBersagliabili] = i;
                indiceBersagliabili++;
            }
        }

        //Stampa dei giocatori bersagliabili
        printf("Che bersaglio vuoi colpire? (Inserisci il numero corrispondente)");
        for(int i = 0; i < contatore; i++)
        {
            printf("\n%d) %s", i + 1, giocatore[vettoreBersagliabili[i]].nome);
        }

        do
        {
            //Acquisizione valore in input
            printf("\n-->");

            scanf("%d", &scelta);

            //Controllo sulla validità del valore inserito
            if(scelta < 1 || scelta > contatore)
            {
                printf("\nBersaglio non valido. Scegli di nuovo...");
            }
        }while(scelta < 1 || scelta > contatore);

        //Assegnazione valore scelto alla variabile di ritorno
        scelta = vettoreBersagliabili[scelta - 1];

        //Liberamento della memoria allocata dinamicamente
        free(vettoreDistanze);
        free(vettoreBersagliabili);

        //Restituzione valore di ritorno
        return (scelta);
    }
}

/**Procedura di scarto eccesso carte
 * La procedura non restituisce nessun valore
 * Se il giocatore di indice "indice" ha più carte in mano che punti vita, sceglie le carte da scartare
 * @param giocatore: vettore dei giocatori
 * @param indice: indice del giocatore a cui controllare le carte in mano
 * @param scarti: pila degli scarti
 */
void ScartaEccesso(Giocatore* giocatore, int indice, Mazzo* scarti)
{
    //Inizializzazione variabile contenente la quantità di carte in mano
    //prima di iniziare a scartare
    int carteInMano;

    //Se il giocatore ha più carte in mano che punti vita
    if(giocatore[indice].puntiVita < giocatore[indice].mano.numeroCarte)
    {
        //Stampa quantità di carte in eccesso
        printf("\nHai delle carte in eccesso (%d/%d).",
               giocatore[indice].mano.numeroCarte, giocatore[indice].puntiVita);

        //Assegnazione numero di carte in mano pre-scarto
        carteInMano = giocatore[indice].mano.numeroCarte;

        //Scarto delle carte in eccesso
        for(int i = 0; i < (carteInMano - giocatore[indice].puntiVita); i++)
        {
            ScegliScarto(giocatore, indice, scarti);
        }
    }
}

/**Procedura di scarto arma
 * La procedura non restituisce nessun valore
 * Va chiamata quando si gioca una nuova arma: quella già in gioco viene scartata.
 * @param giocatore: vettore dei giocatori
 * @param indiceGiocatore: indice del giocatore da considerare
 * @param scarti: pila degli scarti
 */
void ScartaArma(Giocatore* giocatore, int indiceGiocatore, Mazzo* scarti)
{
    //Scorri tutte le carte in gioco
    for(int i = 0; i < giocatore[indiceGiocatore].inGioco.numeroCarte; i++)
    {
        //Se la carta in esame è un'arma
        if(giocatore[indiceGiocatore].inGioco.carta[i].tipo == ARMA)
        {
            //Scartala
            Scarta(&(giocatore[indiceGiocatore].inGioco), i, scarti);
        }
    }
}

/**Procedura di distribuzione Colt .45
 * La procedura non restituisce nessun valore
 * Assegna a tutti i giocatori disarmati la gittata di una Colt .45
 * @param giocatore: vettore dei giocatori
 * @param nGiocatori: numero dei giocatori vivi
 */
void DistribuisciColt(Giocatore* giocatore, int nGiocatori)
{
    //Inizializzazione flag che segnala se il giocatore in esame è armato
    _Bool flagArmato;

    //Scorri tutti i giocatori
    for(int i = 0; i < nGiocatori; i++)
    {
        //Set del flag a "false"
        flagArmato = false;

        //Scorri tutte le carte in gioco del giocatore in esame
        for(int j = 0; j < giocatore[i].inGioco.numeroCarte; j++)
        {
            //Se trovi un'arma
            if(giocatore[i].inGioco.carta[j].tipo == ARMA)
            {
                //Set del flag a "true"
                flagArmato = true;
            }
        }

        //Se il giocatore in esame non è armato
        if(flagArmato == false)
        {
            //Assegnagli la gittata della "Colt .45"
            AssegnaGittata(giocatore, i, "Colt .45");
        }
    }
}

/**Procedura di assegnazione gittata
 * La procedura assegna al giocatore la gittata dell'arma equipaggiata
 * @param giocatore: vettore dei giocatori
 * @param indiceGiocatore: indice del giocatore a cui assegnare la gittata
 * @param nomeArma: stringa contenente il nome dell'arma di cui assegnare la gittata
 */
void AssegnaGittata(Giocatore* giocatore, int indiceGiocatore, char* nomeArma)
{
    if(strcmp(nomeArma, "Carabina") == 0)
    {
        giocatore[indiceGiocatore].gittata = GITTATACARABINA;
    }

    if(strcmp(nomeArma, "Remington") == 0)
    {
        giocatore[indiceGiocatore].gittata = GITTATAREMINGTON;
    }

    if(strcmp(nomeArma, "Schofield") == 0)
    {
        giocatore[indiceGiocatore].gittata = GITTATASCHOFIELD;
    }

    if(strcmp(nomeArma, "Winchester") == 0)
    {
        giocatore[indiceGiocatore].gittata = GITTATAWINCHESTER;
    }

    if(strcmp(nomeArma, "Volcanic") == 0)
    {
        giocatore[indiceGiocatore].gittata = GITTATAVOLCANIC;
    }

    if(strcmp(nomeArma, "Colt .45") == 0)
    {
        giocatore[indiceGiocatore].gittata = GITTATACOLT;
    }
}

/**Procedura di messa in gioco carta
 * La procedura mette in gioco una carta dalla mano
 * Vengono effettuate le dovute riallocazioni di memoria
 * @param giocatore: vettore dei giocatori
 * @param indiceGiocatore: indice del giocatore che sta giocando la carta
 * @param indiceCarta: indice della carta
 */
void MettiInGioco(Giocatore* giocatore, int indiceGiocatore, int indiceCarta)
{
    //Aggiunta di uno slot alle carte in gioco
    giocatore[indiceGiocatore].inGioco.numeroCarte++;
    giocatore[indiceGiocatore].inGioco.carta = realloc
            (giocatore[indiceGiocatore].inGioco.carta,
             sizeof(Carta) * (giocatore[indiceGiocatore].inGioco.numeroCarte));

    //Trasferimento della carta dalla mano alle carte in gioco
    giocatore[indiceGiocatore].inGioco.carta[giocatore[indiceGiocatore].inGioco.numeroCarte - 1] =
            giocatore[indiceGiocatore].mano.carta[indiceCarta];

    //Riordinamento mano
    for(int i = indiceCarta; i < (giocatore[indiceGiocatore].mano.numeroCarte - 1); i++)
    {
        giocatore[indiceGiocatore].mano.carta[i] = giocatore[indiceGiocatore].mano.carta[i + 1];
    }

    //Rimozione di uno slot dalla mano del giocatore
    giocatore[indiceGiocatore].mano.numeroCarte--;
    giocatore[indiceGiocatore].mano.carta =
            realloc(giocatore[indiceGiocatore].mano.carta,
                    sizeof(Carta) * (giocatore[indiceGiocatore].mano.numeroCarte));
}

/**Procedura di controllo eliminazione giocatore
 * La procedura non restituisce nessun valore
 * Controlla se il giocatore di indice "indiceVittima" ha esaurito le Pallottole
 * Se sì, lo elimina dal gioco.
 * @param giocatore: vettore dei giocatori
 * @param nGiocatori: numero dei giocatori vivi
 * @param indiceKiller: indice del killer
 * @param indiceVittima: indice della vittima
 * @param deck: mazzo di pesca
 * @param scarti: pila degli scarti
 * @param log: puntatore al file log della partita
 */
void ControllaEliminato(Giocatore* giocatore, int* nGiocatori, int* indiceKiller,
                        int indiceVittima, Mazzo* deck, Mazzo* scarti, FILE* log)
{
    //Se la vittima è morta
    if(giocatore[indiceVittima].puntiVita == 0)
    {
        //Se non è stata un'auto-eliminazione
        if(*indiceKiller != indiceVittima)
        {
            //Se la vittima era un Fuorilegge
            if(giocatore[indiceVittima].ruolo == FUORILEGGE)
            {
                //Stampa bonus uccisione Fuorilegge (a video e sul log)
                printf("%s ha ucciso %s, Fuorilegge: incassa la taglia sulla sua testa!\n"
                       "%s pesca %d carte.\n\n",
                       giocatore[*indiceKiller].nome, giocatore[indiceVittima].nome,
                       giocatore[*indiceKiller].nome, TAGLIAFUORILEGGE);
                fprintf(log, "%s ha ucciso %s, Fuorilegge: incassa la taglia sulla sua testa!\n"
                       "%s pesca %d carte.\n",
                       giocatore[*indiceKiller].nome, giocatore[indiceVittima].nome,
                       giocatore[*indiceKiller].nome, TAGLIAFUORILEGGE);

                //Applicazione bonus uccisione Fuorilegge (pesca 3 carte)
                Pesca(giocatore, *indiceKiller, deck, TAGLIAFUORILEGGE, scarti);
            }
            else if(giocatore[*indiceKiller].ruolo == SCERIFFO &&    //Altrimenti, se lo Sceriffo ha
                    giocatore[indiceVittima].ruolo == VICESCERIFFO)  //ucciso il Vice-Sceriffo
            {
                //Stampa malus Sceriffo uccide Vice-Sceriffo (a video e sul log)
                printf("Lo Sceriffo ha ucciso %s, Vice-Sceriffo: subisce l'ira di tutta la contea!\n"
                       "%s scarta tutta la sua mano!\n\n",
                       giocatore[indiceVittima].nome,
                       giocatore[*indiceKiller].nome);
                fprintf(log, "Lo Sceriffo ha ucciso %s, Vice-Sceriffo: subisce l'ira di tutta la contea!\n"
                       "%s scarta tutta la sua mano!\n",
                       giocatore[indiceVittima].nome,
                       giocatore[*indiceKiller].nome);

                //Applicazione malus Sceriffo uccide Vice-Sceriffo (scarta tutta la mano)
                for(int i = (giocatore[*indiceKiller].mano.numeroCarte - 1); i >= 0; i--)
                {
                    Scarta(&(giocatore[*indiceKiller].mano), i, scarti);
                }

            }
            else    //Altrimenti, se non c'è nessun bonus o malus da applicare
            {
                //Stampa eliminazione (a video e sul log)
                printf("%s ha ucciso %s!\n\n",
                       giocatore[*indiceKiller].nome, giocatore[indiceVittima].nome);
                fprintf(log, "%s ha ucciso %s!\n",
                       giocatore[*indiceKiller].nome, giocatore[indiceVittima].nome);
            }

            //Elimina il giocatore
            EliminaGiocatore(giocatore, nGiocatori, indiceVittima, scarti);

            //Se la vittima era prima del killer nel vettore
            if(*indiceKiller > indiceVittima)
            {
                //Compensa il riordinamento del vettore
                *indiceKiller = *indiceKiller - 1;
            }
        }
        else    //Altrimenti, se è stata un'auto-eliminazione
        {
            //Stampa auto-eliminazione (a video e sul log)
            printf("%s esala l'ultimo respiro!\n\n", giocatore[indiceVittima].nome);
            fprintf(log, "%s esala l'ultimo respiro!\n", giocatore[indiceVittima].nome);

            //Elimina il giocatore
            EliminaGiocatore(giocatore, nGiocatori, indiceVittima, scarti);

            //Se l'indice del giocatore è fuori posto dopo il riordinamento del vettore
            if(*indiceKiller == *nGiocatori)
            {
                //Riportalo a 0
                *indiceKiller = 0;
            }
        }
    }
}

/**Funzione di caricamento salvataggio
 * La funzione carica i valori presenti nel file di salvataggio indicato
 * La funzione restituisce il puntatore al vettore dei giocatori.
 * @param salvataggio: puntatore al file di salvataggio
 * @param giocatore: vettore dei giocatori
 * @param nGiocatori: numero dei giocatori totali
 * @param deck: mazzo di pesca
 * @param scarti: pila degli scarti
 * @param giocatoreCorrente: indice del giocatore corrente
 * @return giocatore: puntatore al vettore dei giocatori
 */
Giocatore* CaricaSalvataggio(FILE* salvataggio, Giocatore* giocatore, int* nGiocatori, Mazzo* deck, Mazzo* scarti,
                       int* giocatoreCorrente)
{
    //Inizializzazione variabile di controllo
    int controllo;

    //Leggi il numero dei giocatori
    controllo = fread(nGiocatori, sizeof(int), 1, salvataggio);

    //Controllo lettura effettuata con successo
    if(controllo != 1)
    {
        printf("Il file non risulta formattato correttamente. Impossibile caricare il salvataggio.\n");
        exit(-1);
    }

    //Inizializzazione variabile di appoggio
    Giocatore appoggio;

    //Inizializzazione vettore dei giocatori
    giocatore = CreaGiocatori(*nGiocatori);

    //Per ogni giocatore
    for(int i = 0; i < *nGiocatori; i++)
    {
        //Leggi il blocco "Giocatore"
        controllo = fread(&(giocatore[i]), sizeof(Giocatore), 1, salvataggio);

        //Controllo lettura effettuata con successo
        if(controllo != 1)
        {
            printf("Il file non risulta formattato correttamente. Impossibile caricare il salvataggio.\n");
            exit(-1);
        }

        //Alloca la mano
        giocatore[i].mano.carta = AllocaMazzo(giocatore[i].mano.numeroCarte);

        //Leggi tutte le carte in mano
        for(int j = 0; j < giocatore[i].mano.numeroCarte; j++)
        {
            controllo = fread(&(giocatore[i].mano.carta[j]), sizeof(Carta), 1, salvataggio);

            //Controllo lettura effettuata con successo
            if(controllo != 1)
            {
                printf("Il file non risulta formattato correttamente. Impossibile caricare il salvataggio.\n");
                exit(-1);
            }
        }

        //Alloca le carte in gioco
        giocatore[i].inGioco.carta = AllocaMazzo(giocatore[i].inGioco.numeroCarte);

        //Leggi tutte le carte in gioco
        for(int j = 0; j < giocatore[i].inGioco.numeroCarte; j++)
        {
            controllo = fread(&(giocatore[i].inGioco.carta[j]), sizeof(Carta), 1, salvataggio);

            //Controllo lettura effettuata con successo
            if(controllo != 1)
            {
                printf("Il file non risulta formattato correttamente. Impossibile caricare il salvataggio.\n");
                exit(-1);
            }
        }
    }

    //Leggi il prossimo giocatore a dover giocare
    controllo = fread(giocatoreCorrente, sizeof(int), 1, salvataggio);

    //Controllo lettura effettuata con successo
    if(controllo != 1)
    {
        printf("Il file non risulta formattato correttamente. Impossibile caricare il salvataggio.\n");
        exit(-1);
    }

    //Leggi il mazzo di pesca
    controllo = fread(deck, sizeof(Mazzo), 1, salvataggio);

    //Controllo lettura effettuata con successo
    if(controllo != 1)
    {
        printf("Il file non risulta formattato correttamente. Impossibile caricare il salvataggio.\n");
        exit(-1);
    }

    //Alloca il mazzo di pesca
    deck->carta = AllocaMazzo(deck->numeroCarte);

    //Leggi tutte le carte del mazzo di pesca
    for(int i = 0; i < deck->numeroCarte; i++)
    {
        controllo = fread(&(deck->carta[i]), sizeof(Carta), 1, salvataggio);

        //Controllo lettura effettuata con successo
        if(controllo != 1)
        {
            printf("Il file non risulta formattato correttamente. Impossibile caricare il salvataggio.\n");
            exit(-1);
        }
    }

    //Leggi la pila degli scarti
    controllo = fread(scarti, sizeof(Mazzo), 1, salvataggio);

    //Controllo lettura effettuata con successo
    if(controllo != 1)
    {
        printf("Il file non risulta formattato correttamente. Impossibile caricare il salvataggio.\n");
        exit(-1);
    }

    //Alloca la pila degli scarti
    scarti->carta = AllocaMazzo(scarti->numeroCarte);

    //Leggi tutte le carte nella pila degli scarti
    for(int i = 0; i < scarti->numeroCarte; i++)
    {
        controllo = fread(&(scarti->carta[i]), sizeof(Carta), 1, salvataggio);

        //Controllo lettura effettuata con successo
        if(controllo != 1)
        {
            printf("Il file non risulta formattato correttamente. Impossibile caricare il salvataggio.\n");
            exit(-1);
        }
    }

    //Adattamento al fine di rendere il programma compatibile con salvataggi esterni:
    for(int i = 0; i < *nGiocatori; i++)
    {
        if(giocatore[i].puntiVita == 0)
        {
            //Rimodulazione indice del giocatore corrente
            if(*giocatoreCorrente > i)
            {
                *giocatoreCorrente = *giocatoreCorrente - 1;
            }

            //Spostamento dei giocatori morti a fine vettore
            appoggio = giocatore[i];

            for(int j = i; j < *nGiocatori - 1; j++)
            {
                giocatore[j] = giocatore[j + 1];
            }

            giocatore[*nGiocatori - 1] = appoggio;
        }
    }

    //Restituzione valore di ritorno
    return giocatore;
}

/**Procedura di salvataggio partita
 * La procedura non restituisce nessun valore
 * Salva la partita nel file di percorso "Salvataggi/nomeSalvataggio.sav"
 * @param nomeSalvataggio: stringa contenente il nome del salvataggio
 * @param giocatore:vettore dei giocatori
 * @param nGiocatori: numero dei giocatori totale
 * @param deck: mazzo di pesca
 * @param scarti: pila degli scarti
 * @param giocatoreCorrente: indice del prossimo giocatore
 */
void SalvaPartita(char* nomeSalvataggio, Giocatore* giocatore, int* nGiocatori, Mazzo* deck, Mazzo* scarti,
                  int* giocatoreCorrente)
{
    //Inizializzazione puntatore al file di salvataggio
    FILE* fileSalvataggio = NULL;

    //Inizializzazione stringa contenente il percorso completo del file
    char percorso[CHARMAXNOME] = "Salvataggi/";

    //Inizializzazione stringa di appoggio
    char appoggioNome[CHARMAXNOME] = "\0";

    //Impostazione stringa contenente percorso, nome ed estensione del salvataggio
    strcpy(appoggioNome, nomeSalvataggio);
    strcat(appoggioNome, ".sav");
    strcat(percorso, appoggioNome);

    //Apertura del file di salvataggio
    fileSalvataggio = fopen(percorso, "wb");

    //Controllo sull'apertura del file di salvataggio
    if(fileSalvataggio == NULL)
    {
        printf("Errore inaspettato durante il salvataggio. Chiudo il programma...\n");
        exit(-1);
    }

    //Scrittura del numero di giocatori
    fwrite(nGiocatori, sizeof(int), 1, fileSalvataggio);

    //Per ogni giocatore
    for(int i = 0; i < *nGiocatori; i++)
    {
        //Scrivi il blocco del giocatore
        fwrite(&(giocatore[i]), sizeof(Giocatore), 1, fileSalvataggio);

        //Scrivi tutte le carte nella sua mano
        for(int j = 0; j < giocatore[i].mano.numeroCarte; j++)
        {
            fwrite(&(giocatore[i].mano.carta[j]), sizeof(Carta), 1, fileSalvataggio);
        }

        //Scrivi tutte le sue carte in gioco
        for(int j = 0; j < giocatore[i].inGioco.numeroCarte; j++)
        {
            fwrite(&(giocatore[i].inGioco.carta[j]), sizeof(Carta), 1, fileSalvataggio);
        }
    }

    //Scrivi l'indice del prossimo giocatore
    fwrite(giocatoreCorrente, sizeof(int), 1, fileSalvataggio);

    //Scrivi il blocco del mazzo di pesca
    fwrite(deck, sizeof(Mazzo), 1, fileSalvataggio);

    //Scrivi tutte le carte nel mazzo di pesca
    for(int i = 0; i < deck->numeroCarte; i++)
    {
        fwrite(&(deck->carta[i]), sizeof(Carta), 1, fileSalvataggio);
    }

    //Scrivi il blocco della pila degli scarti
    fwrite(scarti, sizeof(Mazzo), 1, fileSalvataggio);

    //Scrivi tutte le carte nella pila degli scarti
    for(int i = 0; i < scarti->numeroCarte; i++)
    {
        fwrite(&(scarti->carta[i]), sizeof(Carta), 1, fileSalvataggio);
    }

    //Chiusura del puntatore a file
    fclose(fileSalvataggio);
}

/**Funzione di creazione log della partita
 * La funzione apre un log di salvataggio nel percorso Log di gioco/nomeSalvataggio2
 *
 * Se non esiste, lo crea
 * @param nomeSalvataggio: stringa contenente il nome del salvataggio
 * @return log: puntatore al file log della partita
 */
FILE* CreaLog(char* nomeSalvataggio)
{
    //Inizializzazione puntatore a file
    FILE* log = NULL;

    //Inizializzazione stringa contenente il percorso completo del file log
    char percorsoFile[CHARMAXNOME] = "Log di gioco/";

    //Impostazione stringa contenente percorso, nome ed estensione del file log
    strcat(percorsoFile, nomeSalvataggio);
    strcat(percorsoFile, ".txt");

    //Apertura del file log
    log = fopen(percorsoFile, "w");

    //Controllo sull'apertura del file log
    if(log == NULL)
    {
        printf("Errore nella creazione del file log: chiudo il programma.");
        exit(-1);
    }

    //Restituzione valore di ritorno
    return log;
}