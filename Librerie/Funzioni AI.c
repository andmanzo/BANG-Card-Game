//
// Created by Andrea Manzo on 16/02/23.
//

#include "Funzioni AI.h"

/**Procedura di impostazione giocatori (AI)
 * La procedura non restituisce nessun valore
 * Inizializza il vettore dei giocatori assegnando gli appropriati valori e ruoli
 * @param giocatore
 * @param nGiocatori
 */
void ImpostaGiocatoriAI(Giocatore* giocatore, int nGiocatori)
{
    //Impostazione nomi dei bot
    strcpy(giocatore[0].nome, "Lalo");
    strcpy(giocatore[1].nome, "Kim");
    strcpy(giocatore[2].nome, "Saul");
    strcpy(giocatore[3].nome, "Howard");

    if(nGiocatori > 4)
    {
        strcpy(giocatore[4].nome, "Gus");
    }

    if(nGiocatori > 5)
    {
        strcpy(giocatore[5].nome, "Mike");
    }

    if(nGiocatori > 6)
    {
        strcpy(giocatore[6].nome, "Chuck");
    }


    //Inizializzazione mano e carte in gioco dei giocatori
    for(int i = 0; i < MAXGIOCATORI; i++)
    {
        giocatore[i].mano.tipo = GIOC_MANO;
        giocatore[i].inGioco.tipo = GIOC_GIOCO;
    }

    //Richiamo ulteriori funzioni di inizializzazione giocatori
    AssegnaRuoli(giocatore, nGiocatori);
    ImpostaPV(giocatore, nGiocatori);
    DistribuisciColt(giocatore, nGiocatori);
}

/**Procedura di gioco carta (AI)
 * La procedura non restituisce nessun valore
 * Viene richiamata per ogni carta in mano, aggiornando "indiceCarta" ad ogni invocazione
 * Ad ogni invocazione, valuta se giocare la carta in mano di indice "indiceCarta"
 * @param indiceCarta: indice corrente della carta da esaminare
 * @param giocatore: vettore dei giocatori
 * @param indiceGiocatore: indice del giocatore che sta giocando il turno
 * @param deck: mazzo di pesca
 * @param scarti: pila degli scarti
 * @param nGiocatori: numero dei giocatori vivi
 * @param bangEsauriti: flag di esaurimento Bang! giocabili
 * @param log: puntatore al file log della simulazione
 * @param flagFineTurno: flag di fine turno
 * @param vettoreSospetto: vettore di sospetto dello Sceriffo
 */
void GiocaCartaAI(int* indiceCarta, Giocatore* giocatore, int* indiceGiocatore, Mazzo* deck, Mazzo* scarti,
                int* nGiocatori, _Bool* bangEsauriti, FILE* log, _Bool* flagFineTurno, int* vettoreSospetto)
{
    //Inizializzazione flag armato
    _Bool flagArmato = false;
    _Bool flagBersaglioArmato = false;

    //Inizializzazione variabile contenente il bersaglio
    int bersaglio;

    //Inizializzazione variabile contenente l'indice della carta scelta
    int cartascelta;

    //Se quella in esame è una carta "ARMA"
    if(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].tipo == ARMA)
    {
        //Set del valore del flag Armato
        for(int i = 0; i < giocatore[*indiceGiocatore].inGioco.numeroCarte; i++)
        {
            if(giocatore[*indiceGiocatore].inGioco.carta[i].tipo == ARMA)
            {
                flagArmato = true;
            }
        }

        //Se il giocatore è disarmato oppure
        //la carta in esame è una "Volcanic" oppure
        //è una "Carabina" e il giocatore non ha "Volcanic" in gioco
        if(flagArmato == false ||
           strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Volcanic") == 0 ||
           (strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Carabina") == 0 &&
            scanVolcanic(&(giocatore[*indiceGiocatore].mano))))
        {
            //Scarta l'arma già in gioco
            ScartaArma(giocatore, *indiceGiocatore, scarti);

            //Assegna la nuova gittata al giocatore
            AssegnaGittata(giocatore, *indiceGiocatore,
                           giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome);

            //Stampa della nuova arma equipaggiata (a video e sul log)
            printf("\n%s ha equipaggiato %s.\n",
                   giocatore[*indiceGiocatore].nome,
                   giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome);
            fprintf(log, "%s ha equipaggiato %s.\n",
                    giocatore[*indiceGiocatore].nome,
                    giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome);

            //Messa in gioco dell'arma equipaggiata
            MettiInGioco(giocatore, *indiceGiocatore, *indiceCarta);

            //Reset dell'indice della carta da prendere in esame
            //In questo modo, se il bot equipaggia una Volcanic, può sparare i Bang!
            //che prima non poteva
            *indiceCarta = -1;
        }
    }

    //Se quella in esame è una carta "EFFETTO" che non sia "Prigione"
    else if(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].tipo == EFFETTO &&
            strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Prigione") != 0)
    {
        //Se la carta in esame non è già in gioco
        if(!((scanMustang(&giocatore[*indiceGiocatore].inGioco) == true &&
            strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Mustang") == 0) ||
           (scanMirino(&giocatore[*indiceGiocatore].inGioco) == true &&
            strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Mirino") == 0) ||
           (scanBarile(&giocatore[*indiceGiocatore].inGioco) == true &&
            strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Barile") == 0) ||
           (scanDinamite(&giocatore[*indiceGiocatore].inGioco) == true &&
            strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Dinamite") == 0)))
        {
            //Stampa della carta messa in gioco (a video e sul log)
            printf("\n%s ha messo in gioco %s.\n",
                   giocatore[*indiceGiocatore].nome,
                   giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome);
            fprintf(log, "%s ha messo in gioco %s.\n",
                    giocatore[*indiceGiocatore].nome,
                    giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome);

            //Messa in gioco della carta giocata
            MettiInGioco(giocatore, *indiceGiocatore, *indiceCarta);

            //Decremento dell'indice della carta da prendere in esame
            *indiceCarta = *indiceCarta - 1;
        }
    }

    //Se la carta in esame è "WellsFargo"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "WellsFargo") == 0)
    {
        //Stampa avvenuto pescaggio (a video e sul log)
        printf("\n%s gioca %s: pesca tre carte.\n", giocatore[*indiceGiocatore].nome,
               giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome);
        fprintf(log, "%s gioca %s: pesca tre carte.\n", giocatore[*indiceGiocatore].nome,
                giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome);

        //Applicazione effetto (pescare 3 carte)
        Pesca(giocatore, *indiceGiocatore, deck, PESCAWELLSFARGO, scarti);

        //Scarto della carta giocata
        Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

        //Decremento dell'indice della carta da prendere in esame
        *indiceCarta = *indiceCarta - 1;

        //Stampa stato giocatore
        StampaStatoGiocatore(giocatore, *indiceGiocatore);
        printf("\n");
    }

    //Se la carta in esame è "Diligenza"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Diligenza") == 0)
    {
        //Stampa avvenuto pescaggio (a video e sul log)
        printf("\n%s gioca %s: pesca due carte.\n", giocatore[*indiceGiocatore].nome,
               giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome);
        fprintf(log, "%s gioca %s: pesca due carte.\n", giocatore[*indiceGiocatore].nome,
                giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome);

        //Applicazione effetto (pescare 2 carte)
        Pesca(giocatore, *indiceGiocatore, deck, PESCADILIGENZA, scarti);

        //Scarto della carta giocata
        Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

        //Decremento dell'indice della carta da prendere in esame
        *indiceCarta = *indiceCarta - 1;

        //Stampa stato giocatore
        StampaStatoGiocatore(giocatore, *indiceGiocatore);
        printf("\n");
    }

    //Se la carta in esame è "CatBalou"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "CatBalou") == 0)
    {
        //Scelta del bersaglio su cui giocarla
        bersaglio = ScegliBersaglioAI(giocatore, *indiceGiocatore, *nGiocatori, *nGiocatori, vettoreSospetto);

        //Incremento del valore di sospetto in caso di bersagliamento Sceriffo
        if(giocatore[bersaglio].ruolo == SCERIFFO && bersaglio != NESSUNBERSAGLIO)
        {
            vettoreSospetto[*indiceGiocatore]++;
        }

        //Se è possibile bersagliare qualcuno
        if(bersaglio != NESSUNBERSAGLIO)
        {
            //Se il giocatore ha carte da scartare
            if(!(giocatore[bersaglio].mano.numeroCarte == 0 &&
               giocatore[bersaglio].inGioco.numeroCarte == 0))
            {
                //Se è ha carte in mano
                if(giocatore[bersaglio].mano.numeroCarte != 0)
                {
                    //Stampa bersaglio (a video e sul log)
                    printf("\n%s ha giocato %s su %s, che sceglie di scartare una carta dalla sua mano!\n",
                           giocatore[*indiceGiocatore].nome,
                           giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome,
                           giocatore[bersaglio].nome);
                    fprintf(log, "%s ha giocato %s su %s!, che sceglie di scartare una carta dalla sua mano!\n",
                           giocatore[*indiceGiocatore].nome,
                           giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome,
                           giocatore[bersaglio].nome);

                    //Il bersaglio scarta la carta dalla sua mano
                    ScartaPeggioreAI(giocatore, bersaglio, scarti);

                    //Scarto della carta giocata
                    Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

                    //Decremento dell'indice della carta da prendere in esame
                    *indiceCarta = *indiceCarta - 1;
                }
                else    //Altrimenti, se ha carte in gioco
                {
                    //Stampa bersaglio (a video e sul log)
                    printf("\n%s ha giocato %s su %s, che sceglie di scartare una carta "
                           "dalle sue carte in gioco!\n",
                           giocatore[*indiceGiocatore].nome,
                           giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome,
                           giocatore[bersaglio].nome);
                    fprintf(log, "%s ha giocato %s su %s!, che sceglie di scartare una carta "
                                 "dalle sue carte in gioco!\n",
                            giocatore[*indiceGiocatore].nome,
                            giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome,
                            giocatore[bersaglio].nome);

                    //Il bersaglio scarta la prima tra le sue carte in gioco
                    Scarta(&(giocatore[bersaglio].inGioco), 0, scarti);

                    //Scarto della carta giocata
                    Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

                    //Decremento dell'indice della carta da prendere in esame
                    *indiceCarta = *indiceCarta - 1;
                }
            }
        }
    }

    //Se la carta in esame è "Saloon"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Saloon") == 0)
    {
        //Se al giocatore mancano punti vita o
        //Lo sceriffo ha pochi punti vita e chi ha il Saloon è il Vice-Sceriffo
        if(giocatore[*indiceGiocatore].puntiVita <= 3 ||
          (giocatore[*indiceGiocatore].ruolo == VICESCERIFFO &&
           giocatore[trovaSceriffo(giocatore, *nGiocatori)].puntiVita <= 3))
        {
            //Stampa giocata (a video e sul log)
            printf("\n%s gioca %s!\n", giocatore[*indiceGiocatore].nome,
                   giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome);
            fprintf(log, "%s gioca %s!\n", giocatore[*indiceGiocatore].nome,
                   giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome);

            //Applicazione effetto (ogni giocatore recupera un punto vita)
            for(int i = 0; i < *nGiocatori; i++)
            {
                RecuperaVita(giocatore, i, log);
            }

            printf("\n");

            //Scarto carta giocata
            Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

            //Decremento dell'indice della carta da prendere in esame
            *indiceCarta = *indiceCarta - 1;
        }
    }

    //Se la carta in esame è "Panico!"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Panico!") == 0)
    {
        //Scelta del bersaglio
        bersaglio = ScegliBersaglioAI(giocatore, *indiceGiocatore, *nGiocatori, 1, vettoreSospetto);

        //Incremento del valore di sospetto in caso di bersagliamento Sceriffo
        if(giocatore[bersaglio].ruolo == SCERIFFO && bersaglio != NESSUNBERSAGLIO)
        {
            vettoreSospetto[*indiceGiocatore]++;
        }

        //Se è possibile bersagliare qualcuno
        if(bersaglio != NESSUNBERSAGLIO)
        {
            //Controllo presenza di carte da rubare
            if(!(giocatore[bersaglio].mano.numeroCarte == 0 &&
               giocatore[bersaglio].inGioco.numeroCarte == 0))
            {
                //Set del valore del flag Bersaglio Armato
                for(int i = 0; i < giocatore[bersaglio].inGioco.numeroCarte; i++)
                {
                    if(giocatore[bersaglio].inGioco.carta[i].tipo == ARMA)
                    {
                        flagBersaglioArmato = true;
                    }
                }

                //Se il bersaglio ha un Barile
                if(scanBarile(&(giocatore[bersaglio].inGioco)) == true)
                {
                    //Scarta la carta giocata
                    Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

                    //Stampa giocata (a video e sul log)
                    printf("\n%s ha giocato Panico! su %s: ha rubato Barile dalle sue carte in gioco!\n",
                           giocatore[*indiceGiocatore].nome, giocatore[bersaglio].nome);
                    fprintf(log, "%s ha giocato Panico! su %s: ha rubato Barile dalle sue carte in gioco!\n",
                           giocatore[*indiceGiocatore].nome, giocatore[bersaglio].nome);

                    //Furto carta
                    Ruba(&(giocatore[*indiceGiocatore].mano),
                         trovaBarile(&(giocatore[bersaglio].inGioco)),
                         &(giocatore[bersaglio].inGioco));

                    //Decremento dell'indice della carta da prendere in esame
                    *indiceCarta = *indiceCarta - 1;
                }

                //Altrimenti, se ha un Mustang
                else if(scanMustang(&(giocatore[bersaglio].inGioco)) == true)
                {
                    //Scarta la carta giocata
                    Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

                    //Stampa giocata (a video e sul log)
                    printf("\n%s ha giocato Panico! su %s: ha rubato Mustang dalle sue carte in gioco!\n",
                           giocatore[*indiceGiocatore].nome, giocatore[bersaglio].nome);
                    fprintf(log, "%s ha giocato Panico! su %s: ha rubato Mustang dalle sue carte in gioco!\n",
                            giocatore[*indiceGiocatore].nome, giocatore[bersaglio].nome);

                    //Furto carta
                    Ruba(&(giocatore[*indiceGiocatore].mano),
                         trovaMustang(&(giocatore[bersaglio].inGioco)),
                         &(giocatore[bersaglio].inGioco));

                    //Decremento dell'indice della carta da prendere in esame
                    *indiceCarta = *indiceCarta - 1;
                }

                //Altrimenti, se ha un Mirino
                else if(scanMirino(&(giocatore[bersaglio].inGioco)) == true)
                {
                    //Scarta la carta giocata
                    Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

                    //Stampa giocata (a video e sul log)
                    printf("\n%s ha giocato Panico! su %s: ha rubato Mirino dalle sue carte in gioco!\n",
                           giocatore[*indiceGiocatore].nome, giocatore[bersaglio].nome);
                    fprintf(log, "%s ha giocato Panico! su %s: ha rubato Mirino dalle sue carte in gioco!\n",
                            giocatore[*indiceGiocatore].nome, giocatore[bersaglio].nome);

                    //Furto carta
                    Ruba(&(giocatore[*indiceGiocatore].mano),
                         trovaMirino(&(giocatore[bersaglio].inGioco)),
                         &(giocatore[bersaglio].inGioco));

                    //Decremento dell'indice della carta da prendere in esame
                    *indiceCarta = *indiceCarta - 1;
                }

                //Altrimenti, se ha una Volcanic
                else if(scanVolcanic(&(giocatore[bersaglio].inGioco)) == true)
                {
                    //Scarta la carta giocata
                    Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

                    //Stampa giocata (a video e sul log)
                    printf("\n%s ha giocato Panico! su %s: ha rubato Volcanic dalle sue carte in gioco!\n",
                           giocatore[*indiceGiocatore].nome, giocatore[bersaglio].nome);
                    fprintf(log, "%s ha giocato Panico! su %s: ha rubato Volcanic dalle sue carte in gioco!\n",
                            giocatore[*indiceGiocatore].nome, giocatore[bersaglio].nome);

                    //Furto carta
                    Ruba(&(giocatore[*indiceGiocatore].mano),
                         trovaVolcanic(&(giocatore[bersaglio].inGioco)),
                         &(giocatore[bersaglio].inGioco));

                    //Decremento dell'indice della carta da prendere in esame
                    *indiceCarta = *indiceCarta - 1;
                }

                //Altrimenti, se è armato
                else if(flagBersaglioArmato == true)
                {
                    //Scarta la carta giocata
                    Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

                    //Stampa giocata (a video e sul log)
                    printf("\n%s ha giocato Panico! su %s: ha rubato %s dalle sue carte in gioco!\n",
                           giocatore[*indiceGiocatore].nome, giocatore[bersaglio].nome,
                           giocatore[bersaglio].inGioco.carta[trovaArma(&(giocatore[bersaglio].inGioco))].nome);
                    fprintf(log, "%s ha giocato Panico! su %s: ha rubato %s dalle sue carte in gioco!\n",
                            giocatore[*indiceGiocatore].nome, giocatore[bersaglio].nome,
                            giocatore[bersaglio].inGioco.carta[trovaArma(&(giocatore[bersaglio].inGioco))].nome);

                    //Furto carta
                    Ruba(&(giocatore[*indiceGiocatore].mano),
                         trovaArma(&(giocatore[bersaglio].inGioco)),
                         &(giocatore[bersaglio].inGioco));

                    //Decremento dell'indice della carta da prendere in esame
                    *indiceCarta = *indiceCarta - 1;
                }

                //Altrimenti, se non ci sono carte appetibili in gioco, prendine una a caso dalla mano
                else if(giocatore[bersaglio].mano.numeroCarte != 0)
                {
                    //Scarta la carta giocata
                    Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

                    //Assegnazione valore casuale all'indice della carta da rubare
                    cartascelta = valoreCasuale(0, giocatore[bersaglio].mano.numeroCarte - 1);

                    //Stampa avvenuto furto della carta (a video e sul log)
                    printf("%s ha giocato Panico! su %s: ha rubato %s dalla sua mano!\n\n",
                           giocatore[*indiceGiocatore].nome,
                           giocatore[bersaglio].nome,
                           giocatore[bersaglio].mano.carta[cartascelta].nome);
                    fprintf(log, "%s ha giocato Panico! su %s: ha rubato %s dalla sua mano!\n",
                           giocatore[*indiceGiocatore].nome,
                           giocatore[bersaglio].nome,
                           giocatore[bersaglio].mano.carta[cartascelta].nome);

                    //Furto carta
                    Ruba(&(giocatore[*indiceGiocatore].mano),
                         cartascelta, &(giocatore[bersaglio].mano));

                    //Decremento dell'indice della carta da prendere in esame
                    *indiceCarta = *indiceCarta - 1;
                }
            }
        }
    }

    //Se la carta in esame è "Bang!"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Bang!") == 0)
    {
        //Controllo possibilità di giocare "Bang!"
        if(*bangEsauriti == false || scanVolcanic(&(giocatore[*indiceGiocatore].inGioco)) == true)
        {
            //Scelta del bersaglio
            bersaglio = ScegliBersaglioAI(giocatore, *indiceGiocatore,
                                        *nGiocatori, giocatore[*indiceGiocatore].gittata, vettoreSospetto);

            //Incremento del valore di sospetto in caso di bersagliamento Sceriffo
            if(giocatore[bersaglio].ruolo == SCERIFFO && bersaglio != NESSUNBERSAGLIO)
            {
                vettoreSospetto[*indiceGiocatore]++;
            }

            //Se è possibile bersagliare qualcuno
            if(bersaglio != NESSUNBERSAGLIO)
            {
                //Stampa bersaglio scelto (a video e sul log)
                printf("\n%s ha scelto come bersaglio del suo Bang %s!\n", giocatore[*indiceGiocatore].nome,
                       giocatore[bersaglio].nome);
                fprintf(log, "%s ha scelto come bersaglio del suo Bang %s!\n", giocatore[*indiceGiocatore].nome,
                        giocatore[bersaglio].nome);

                //Scarta la carta giocata
                Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

                //Spara
                Bang(giocatore, *indiceGiocatore, bersaglio, deck, scarti, log);

                //Controllo eliminazione
                ControllaEliminatoAI(giocatore, nGiocatori, indiceGiocatore,
                                   bersaglio, deck, scarti, log, vettoreSospetto);

                //Se il giocatore non possiede una "Volcanic"
                if(scanVolcanic(&(giocatore[*indiceGiocatore].inGioco)) == false)
                {
                    //Imposta il flag di esaurimento "Bang!" giocabili a "true"
                    *bangEsauriti = true;
                }

                //Decremento dell'indice della carta da prendere in esame
                *indiceCarta = *indiceCarta - 1;
            }
        }
    }

    //Se la carta in esame è "Birra"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Birra") == 0)
    {
        //Se al giocatore mancano punti vita
        if(giocatore[*indiceGiocatore].puntiVita < PVINIZGIOCATORE)
        {
            //Stampa giocata (a video e sul log)
            printf("%s ha giocato Birra.\n", giocatore[*indiceGiocatore].nome);
            fprintf(log, "%s ha giocato Birra.\n", giocatore[*indiceGiocatore].nome);

            //Applicazione effetto di "Birra" (recupero di un punto vita)
            RecuperaVita(giocatore, *indiceGiocatore, log);

            //Scarta la carta giocata
            Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

            //Decremento dell'indice della carta da prendere in esame
            *indiceCarta = *indiceCarta - 1;
        }

    }

    //Se la carta in esame è "Gatling"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Gatling") == 0)
    {
        //Se il giocatore non è il Vice-Sceriffo mentre lo Sceriffo ha poche Pallottole
        if(!(giocatore[*indiceGiocatore].ruolo == VICESCERIFFO &&
           giocatore[trovaSceriffo(giocatore, *nGiocatori)].puntiVita < 3))
        {
            //Stampa giocata (a video e sul log)
            printf("%s ha giocato Gatling!\n", giocatore[*indiceGiocatore].nome);
            fprintf(log, "%s ha giocato Gatling!\n", giocatore[*indiceGiocatore].nome);

            //Scarta la carta giocata
            Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

            //Spara tutti i giocatori eccetto chi ha giocato la carta
            for(int i = 0; i < *nGiocatori; i++)
            {
                if(i != *indiceGiocatore)
                {
                    Bang(giocatore, *indiceGiocatore, i, deck, scarti, log);
                }
            }

            //Controlla eventuali eliminazioni
            for(int i = 0; i < *nGiocatori; i++)
            {
                ControllaEliminatoAI(giocatore, nGiocatori, indiceGiocatore,
                                   i, deck, scarti, log, vettoreSospetto);
            }

            //Decremento dell'indice della carta da prendere in esame
            *indiceCarta = *indiceCarta - 1;
        }
    }

    //Se la carta in esame è "Prigione"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Prigione") == 0)
    {
        //Scelta bersaglio
        bersaglio = ScegliBersaglioAI(giocatore, *indiceGiocatore, *nGiocatori, *nGiocatori, vettoreSospetto);

        //Se è possibile bersagliare qualcuno
        if(bersaglio != NESSUNBERSAGLIO)
        {
            //Se il giocatore bersagliato è uno Sceriffo
            if(giocatore[bersaglio].ruolo != SCERIFFO && scanPrigione(&(giocatore[bersaglio].inGioco)) == false)
            {
                //Metti la Prigione nelle carte in gioco del bersaglio
                Ruba(&(giocatore[bersaglio].inGioco), *indiceCarta,
                     &(giocatore[*indiceGiocatore].mano));

                //Stampa avvenuta messa in Prigione del bersaglio
                printf("%s ha messo in Prigione %s!\n", giocatore[*indiceGiocatore].nome,
                       giocatore[bersaglio].nome);
                fprintf(log, "%s ha messo in Prigione %s!\n", giocatore[*indiceGiocatore].nome,
                        giocatore[bersaglio].nome);

                //Decremento dell'indice della carta da prendere in esame
                *indiceCarta = *indiceCarta - 1;
            }
        }
    }

    //Se la carta in esame è "Emporio"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Emporio") == 0)
    {
        //Stampa giocata (a video e sul log)
        printf("%s ha giocato %s.\n", giocatore[*indiceGiocatore].nome,
               giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome);
        fprintf(log, "%s ha giocato %s.\n", giocatore[*indiceGiocatore].nome,
               giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome);

        //Inizializzazione indice carta da prendere
        int indiceCartaVoluta;

        //Inizializzazione indice di scorrimento vettore dei giocatori
        int indice = *indiceGiocatore;

        //Inizializzazione mazzo dell'Emporio
        Mazzo pilaEmporio = {GIOC_GIOCO, 0, NULL};

        //Allocazione dinamica del campo "carta" dell'Emporio
        pilaEmporio.carta = AllocaMazzo(pilaEmporio.numeroCarte);

        //Riempimento carte dell'Emporio
        for(int i = 0; i < *nGiocatori; i++)
        {
            //Controllo di refill mazzo
            if(deck->numeroCarte == 0)
            {
                RefillMazzo(deck, scarti);
            }

            //Aggiunta di una carta dal mazzo all'Emporio
            Ruba(&(pilaEmporio), deck->numeroCarte - 1, deck);
        }

        //Stampa carte nell'Emporio
        printf("Carte nell'Emporio: \n");

        for(int i = 0; i < pilaEmporio.numeroCarte; i++)
        {
            printf("%s\n", pilaEmporio.carta[i].nome);
        }

        printf("\n");

        do
        {
            indiceCartaVoluta = ScegliMigliore(giocatore, indice, &(pilaEmporio));

            //Stampa carta presa (a video e su log)
            printf("%s prende %s dall'Emporio.\n", giocatore[indice].nome,
                   pilaEmporio.carta[indiceCartaVoluta].nome);
            fprintf(log, "%s prende %s dall'Emporio.\n", giocatore[indice].nome,
                    pilaEmporio.carta[indiceCartaVoluta].nome);

            //Trasferimento carta scelta nella mano del giocatore
            Ruba(&(giocatore[indice].mano), indiceCartaVoluta, &(pilaEmporio));

            //Cambio indice di scorrimento del vettore
            indice = ProssimoGiocatore(indice, *nGiocatori);

            printf("\n");
        }while(indice != *indiceGiocatore); //Quando si ritorna al giocatore che ha giocato "Emporio",
                                            //finisce l'effetto della carta

        //Scarto carta giocata
        Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

        //Decremento dell'indice della carta da prendere in esame
        *indiceCarta = *indiceCarta - 1;

        //Liberamento della memoria allocata dinamicamente
        free(pilaEmporio.carta);
    }

    //Se la carta in esame è "Indiani"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Indiani") == 0)
    {
        if(!(giocatore[*indiceGiocatore].ruolo == VICESCERIFFO &&
            giocatore[trovaSceriffo(giocatore, *nGiocatori)].puntiVita < PVINIZGIOCATORE))
        {
            //Stampa giocata (a video e sul log)
            printf("%s ha giocato %s!\n", giocatore[*indiceGiocatore].nome,
                   giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome);

            //Inizializzazione indice di scorrimento del vettore
            int indice = ProssimoGiocatore(*indiceGiocatore, *nGiocatori);

            //Inizializzazione variabile di controllo morte giocatori
            int giocatoriVivi = *nGiocatori;

            //Scarto della carta giocata
            Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

            //Decremento dell'indice della carta da prendere in esame
            *indiceCarta = *indiceCarta - 1;

            do
            {
                //Se il giocatore attaccato ha un "Bang!"
                if(scanBang(&(giocatore[indice].mano)) != -1)
                {
                    //Stampa avvenuta difesa (a video e sul log)
                    printf("%s ha usato un Bang! per difendersi dagli Indiani!\n", giocatore[indice].nome);
                    fprintf(log, "%s ha usato un Bang! per difendersi dagli Indiani!\n", giocatore[indice].nome);

                    //Scarto "Bang!" usato per la difesa
                    Scarta(&(giocatore[indice].mano),
                           scanBang(&(giocatore[indice].mano)), scarti);
                }
                else //Altrimenti
                {
                    //Stampa danno subito (a video e sul log)
                    printf("%s non ha un Bang! per difendersi dagli Indiani. Perde una Pallottola!\n",
                           giocatore[indice].nome);
                    fprintf(log, "%s non ha un Bang! per difendersi dagli Indiani. Perde una Pallottola!\n",
                            giocatore[indice].nome);

                    //Danneggiamento giocatore
                    Danneggia(giocatore, indice);

                    //Controllo eliminazione
                    ControllaEliminatoAI(giocatore, nGiocatori, indiceGiocatore,
                                       indice, deck, scarti, log, vettoreSospetto);
                }

                //Cambio indice del giocatore bersaglio.
                //Se l'ultimo sparato è morto, l'indice non viene aggiornato.
                //Questo consente di evitare malfunzionamenti con il riordinamento del vettore
                if(giocatoriVivi == *nGiocatori || indice == *nGiocatori)
                {
                    indice = ProssimoGiocatore(indice, *nGiocatori);
                }

                giocatoriVivi = *nGiocatori;

            }while(indice != *indiceGiocatore); //Quando si ritorna al giocatore che ha giocato "Indiani",
            //finisce l'effetto della carta

            printf("\n");
        }
    }

    //Se la carta in esame è "Duello" e il giocatore ha almeno un "Bang!" in mano
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, "Duello") == 0 &&
            scanBang(&(giocatore[*indiceGiocatore].mano)) != -1)
    {
        //Scelta del bersaglio
        bersaglio = ScegliBersaglioAI(giocatore, *indiceGiocatore, *nGiocatori, *nGiocatori, vettoreSospetto);

        //Incremento del valore di sospetto in caso di bersagliamento Sceriffo
        if(giocatore[bersaglio].ruolo == SCERIFFO && bersaglio != NESSUNBERSAGLIO)
        {
            vettoreSospetto[*indiceGiocatore]++;
        }

        //Se è possibile bersagliare qualcuno
        if(bersaglio != NESSUNBERSAGLIO)
        {

            //Stampa bersaglio scelto (a video e sul log)
            printf("%s ha giocato %s scegliendo come bersaglio %s!\n",
                   giocatore[*indiceGiocatore].nome,
                   giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, giocatore[bersaglio].nome);
            fprintf(log, "%s ha giocato %s scegliendo come bersaglio %s!\n",
                    giocatore[*indiceGiocatore].nome,
                    giocatore[*indiceGiocatore].mano.carta[*indiceCarta].nome, giocatore[bersaglio].nome);

            //Scarta la carta giocata
            Scarta(&(giocatore[*indiceGiocatore].mano), *indiceCarta, scarti);

            //Decremento dell'indice della carta da prendere in esame
            *indiceCarta = *indiceCarta - 1;

            //Inizializzazione indice del prossimo giocatore a dover scartare il "Bang!"
            //Il cambio tra giocatore e bersaglio avviene all'inizio del costrutto iterativo
            //Per questo motivo va assegnato per primo l'indice del giocatore che ha giocato il "Duello"
            int indice = *indiceGiocatore;

            //Inizializzazione flag di fine duello
            _Bool flagFineDuello = false;

            do
            {
                //Cambio indice al prossimo giocatore che deve scartare
                if(indice == *indiceGiocatore)
                {
                    indice = bersaglio;
                }
                else if(indice == bersaglio)
                {
                    indice = *indiceGiocatore;
                }

                //Se ha un "Bang!"
                if(scanBang(&(giocatore[indice].mano)) > -1)
                {
                    //Stampa avvenuto scarto (a video e sul log)
                    printf("%s scarta un Bang!\n", giocatore[indice].nome);
                    fprintf(log, "%s scarta un Bang!\n", giocatore[indice].nome);

                    //Scarto "Bang!"
                    Scarta(&(giocatore[indice].mano),
                           scanBang(&(giocatore[indice].mano)), scarti);
                }
                else //Altrimenti
                {
                    //Stampa esito del Duello (a video e sul log)
                    printf("%s non ha un Bang! da scartare: ha perso il duello!\n\n",
                           giocatore[indice].nome);
                    fprintf(log, "%s non ha un Bang! da scartare: ha perso il duello!\n",
                            giocatore[indice].nome);

                    //Danneggiamento giocatore che ha perso il Duello
                    Danneggia(giocatore, indice);

                    //Controllo avvenuta eliminazione
                    //Da regole di gioco, il responsabile dell'eliminazione è chi ha giocato la carta
                    //Quindi se chi ha giocato il Duello perde e muore, è considerata un'auto-eliminazione
                    if(indice == *indiceGiocatore)
                    {
                        ControllaEliminatoAI(giocatore, nGiocatori, indiceGiocatore,
                                           *(indiceGiocatore), deck, scarti, log, vettoreSospetto);
                    }
                    else if(indice == bersaglio)
                    {
                        ControllaEliminatoAI(giocatore, nGiocatori, indiceGiocatore,
                                           bersaglio, deck, scarti, log, vettoreSospetto);
                    }

                    //Assegnazione valore "true" al flag di fine Duello
                    flagFineDuello = true;
                }
            }while(flagFineDuello == false); //Finché il Duello non finisce
        }
    }


    //Controllo sulla fine del turno
    if(*indiceCarta >= giocatore[*indiceGiocatore].mano.numeroCarte)
    {
        *flagFineTurno = true;
    }
    else    //Altrimenti
    {
        //Incremento dell'indice della carta da prendere in esame
        *indiceCarta = *indiceCarta + 1;

        //Fine turno se l'indice finisce Out of Bounds
        if(*indiceCarta >= giocatore[*indiceGiocatore].mano.numeroCarte)
        {
            *flagFineTurno = true;
        }
    }
}

/**Procedura di scarto carte in eccesso (AI)
 * La procedura non restituisce nessun valore
 * Controlla se il giocatore in esame ha più carte in mano che punti vita
 * Se sì, per ogni carta in eccesso viene richiamata "ScartaPeggioreAI"
 * @param giocatore: vettore dei giocatori
 * @param giocatoreCorrente: indice del giocatore corrente
 * @param scarti: pila degli scarti
 */
void ScartaEccessoAI(Giocatore* giocatore, int giocatoreCorrente, Mazzo* scarti)
{
    //Inizializzazione variabile contenente la quantità di carte in mano
    //prima di iniziare a scartare
    int carteInMano;

    //Se il giocatore ha più carte in mano che punti vita
    if(giocatore[giocatoreCorrente].puntiVita < giocatore[giocatoreCorrente].mano.numeroCarte)
    {
        //Stampa quantità di carte in eccesso
        printf("%s ha delle carte in eccesso (%d/%d).\n", giocatore[giocatoreCorrente].nome,
               giocatore[giocatoreCorrente].mano.numeroCarte, giocatore[giocatoreCorrente].puntiVita);

        //Assegnazione numero di carte in mano pre-scarto
        carteInMano = giocatore[giocatoreCorrente].mano.numeroCarte;

        //Scarto delle carte in eccesso
        for(int i = 0; i < (carteInMano - giocatore[giocatoreCorrente].puntiVita); i++)
        {
            ScartaPeggioreAI(giocatore, giocatoreCorrente, scarti);
        }
    }
}

/**Procedura di scarto carta peggiore in mano
 * La procedura non restituisce nessun valore
 * Scarta la carta meno utile nella mano del giocatore
 * @param giocatore
 * @param giocatoreCorrente
 * @param scarti
 */
void ScartaPeggioreAI(Giocatore* giocatore, int giocatoreCorrente, Mazzo* scarti)
{
    //Inizializzazione flag di avvenuto scarto carta
    _Bool flagScartata = false;

    //Inizializzazione flag armato
    _Bool flagArmato = false;

    //Set del valore del flag Armato
    for(int i = 0; i < giocatore[giocatoreCorrente].inGioco.numeroCarte; i++)
    {
        if(giocatore[giocatoreCorrente].inGioco.carta[i].tipo == ARMA)
        {
            flagArmato = true;
        }
    }

    for(int i = 0; flagScartata == false; i++)
    {
        //Scarta arma se il giocatore è già armato
        if(giocatore[giocatoreCorrente].mano.carta[i].tipo == ARMA && flagArmato == true)
        {
            //Stampa carta scartata
            printf("%s ha scartato %s.\n",
                   giocatore[giocatoreCorrente].nome,
                   giocatore[giocatoreCorrente].mano.carta[i].nome);

            Scarta(&(giocatore[giocatoreCorrente].mano), i, scarti);
            flagScartata = true;
        }

        //Scarta carta effetto (se fosse servita la avrebbe già giocata)
        else if(giocatore[giocatoreCorrente].mano.carta[i].tipo == EFFETTO)
        {
            //Stampa carta scartata
            printf("%s ha scartato %s.\n",
                   giocatore[giocatoreCorrente].nome,
                   giocatore[giocatoreCorrente].mano.carta[i].nome);

            Scarta(&(giocatore[giocatoreCorrente].mano), i, scarti);
            flagScartata = true;
        }

        //Scarta Birra se il giocatore ha tante Pallottole
        else if(strcmp(giocatore[giocatoreCorrente].mano.carta[i].nome, "Birra") == 0 &&
                giocatore[giocatoreCorrente].puntiVita >= 4)
        {
            //Stampa carta scartata
            printf("%s ha scartato %s.\n",
                   giocatore[giocatoreCorrente].nome,
                   giocatore[giocatoreCorrente].mano.carta[i].nome);

            Scarta(&(giocatore[giocatoreCorrente].mano), i, scarti);
            flagScartata = true;
        }

        //Scarta Saloon se il giocatore ha tante Pallottole
        else if((strcmp(giocatore[giocatoreCorrente].mano.carta[i].nome, "Saloon")) == 0 &&
                giocatore[giocatoreCorrente].puntiVita >= 4)
        {
            //Stampa carta scartata
            printf("%s ha scartato %s.\n",
                   giocatore[giocatoreCorrente].nome,
                   giocatore[giocatoreCorrente].mano.carta[i].nome);

            Scarta(&(giocatore[giocatoreCorrente].mano), i, scarti);
            flagScartata = true;
        }

        else if(i == giocatore[giocatoreCorrente].mano.numeroCarte - 1)
        {
            //Stampa carta scartata
            printf("%s ha scartato %s.\n",
                   giocatore[giocatoreCorrente].nome,
                   giocatore[giocatoreCorrente].mano.carta[i].nome);

            Scarta(&(giocatore[giocatoreCorrente].mano), i, scarti);
            flagScartata = true;
        }
    }

}

/**Funzione di scelta bersaglio (AI)
 * La funzione fa scegliere all'AI quale giocatore bersagliare
 * Calcola e tiene conto di distanze e gittata giocatore
 * @param giocatore: vettore dei giocatori
 * @param indiceGiocatore: indice del giocatore che deve scegliere
 * @param nGiocatori: numero dei giocatori vivi
 * @param gittata: gittata da considerare
 * @return: indice del giocatore bersagliato
 */
int ScegliBersaglioAI(Giocatore* giocatore, int indiceGiocatore, int nGiocatori, int gittata, int* vettoreSospetto)
{
    //Creazione vettore delle distanze
    int* vettoreDistanze = calcolaDistanze(giocatore, nGiocatori, indiceGiocatore);

    //Inizializzazione vettore dei giocatori bersagliabili
    int* vettoreBersagliabili = NULL;

    //Inizializzazione indice di scorrimento del vettoreBersagliabili
    int indiceBersagliabili = 0;

    //Inizializzazione contatore dei giocatori in range
    int contatore = 0;

    //Inizializzazione variabile booleana indicante se ci sono giocatori in range eccetto Sceriffo
    _Bool flagNonSceriffoInRange = false;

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

        //Scelta bersaglio (Sceriffo/Vice-Sceriffo)
        if(giocatore[indiceGiocatore].ruolo == SCERIFFO || giocatore[indiceGiocatore].ruolo == VICESCERIFFO)
        {
            //Assegnazione temporanea primo bersaglio
            scelta = vettoreBersagliabili[0];

            //Assegnazione definitiva bersaglio (quello con l'indice di sospetto più alto)
            for(int i = 0; i < contatore; i++)
            {
                if(vettoreSospetto[scelta] < vettoreSospetto[vettoreBersagliabili[i]])
                {
                    scelta = vettoreBersagliabili[i];
                }
            }

            //Se l'unico bersaglio colpibile dal Vice-Sceriffo è lo Sceriffo, non bersagliare nessuno
            if(giocatore[scelta].ruolo == SCERIFFO &&
                giocatore[indiceGiocatore].ruolo == VICESCERIFFO)
            {
                return NESSUNBERSAGLIO;
            }
        }
        else if(giocatore[indiceGiocatore].ruolo == FUORILEGGE) //Scelta bersaglio (Fuorilegge)
        {
            //Assegnazione temporanea primo bersaglio
            scelta = vettoreBersagliabili[0];

            //Assegnazione definitiva bersaglio (Lo Sceriffo se è in range, altrimenti rimane il primo bersagliabile)
            for(int i = 0; i < contatore; i++)
            {
                if(giocatore[vettoreBersagliabili[i]].ruolo == SCERIFFO)
                {
                    scelta = vettoreBersagliabili[i];
                }
            }
        }
        else //Scelta bersaglio (Rinnegato)
        {
            //Assegnazione temporanea primo bersaglio
            scelta = vettoreBersagliabili[0];

            //Assegnazione definitiva bersaglio (un non-Sceriffo se in range, altrimenti lo Sceriffo)
            for(int i = 0; i < contatore; i++)
            {
                if(giocatore[vettoreBersagliabili[i]].ruolo != SCERIFFO)
                {
                    flagNonSceriffoInRange = true;
                    scelta = vettoreBersagliabili[i];
                }
            }

            if(flagNonSceriffoInRange == false)
            {
                for(int i = 0; i < contatore; i++)
                {
                    if(giocatore[vettoreBersagliabili[i]].ruolo == SCERIFFO)
                    {
                        scelta = vettoreBersagliabili[i];
                    }
                }
            }
        }



        //Liberamento della memoria allocata dinamicamente
        free(vettoreDistanze);
        free(vettoreBersagliabili);

        //Restituzione valore di ritorno
        if(scelta == indiceGiocatore)
        {
            return NESSUNBERSAGLIO;
        }
        else
        {
            return scelta;
        }

    }
}

/**Funzione di ricerca "Volcanic" fra le carte in gioco
 * @param inGioco: carte in gioco del giocatore
 * @return: indice del Volcanic trovato, altrimenti "-1"
 */
int trovaVolcanic(Mazzo* inGioco)
{
    //Inizializzazione variabile di ritorno
    int scanVolcanic = -1;

    for(int i = 0; i < inGioco->numeroCarte; i++)
    {
        if(strcmp(inGioco->carta[i].nome, "Volcanic") == 0)
        {
            //Assegnazione valore "true" alla variabile di ritorno
            scanVolcanic = i;
        }
    }

    //Restituzione valore di ritorno
    return scanVolcanic;
}

/**Funzione di ricerca "Barile" fra le carte in gioco
 * @param inGioco: carte in gioco del giocatore
 * @return: indice del Barile trovato, altrimenti "-1"
 */
int trovaBarile(Mazzo* inGioco)
{
    //Inizializzazione variabile di ritorno
    int flagBarile = -1;

    for(int i = 0; i < inGioco->numeroCarte; i++)
    {
        if(strcmp(inGioco->carta[i].nome, "Barile") == 0)
        {
            //Assegnazione valore "true" alla variabile di ritorno
            flagBarile = i;
        }
    }

    //Restituzione valore di ritorno
    return flagBarile;
}

/**Funzione di ricerca "Dinamite" fra le carte in gioco
 * @param inGioco: carte in gioco del giocatore
 * @return: indice della Dinamite trovata, altrimenti "-1"
 */
int trovaDinamite(Mazzo* inGioco)
{
    //Inizializzazione variabile di ritorno
    int flagDinamite = -1;

    for(int i = 0; i < inGioco->numeroCarte; i++)
    {
        if(strcmp(inGioco->carta[i].nome, "Dinamite") == 0)
        {
            //Assegnazione valore "true" alla variabile di ritorno
            flagDinamite = i;
        }
    }

    //Restituzione valore di ritorno
    return flagDinamite;
}

/**Funzione di ricerca "Mirino" fra le carte in gioco
 * @param inGioco: carte in gioco del giocatore
 * @return indice del Mirino trovato, altrimenti "-1"
 */
int trovaMirino(Mazzo* inGioco)
{
    //Inizializzazione variabile di ritorno
    int flagMirino = -1;

    for(int i = 0; i < inGioco->numeroCarte; i++)
    {
        if(strcmp(inGioco->carta[i].nome, "Mirino") == 0)
        {
            //Assegnazione valore "true" alla variabile di ritorno
            flagMirino = i;
        }
    }

    //Restituzione valore di ritorno
    return flagMirino;
}

/**Funzione di ricerca "Mustang" fra le carte in gioco
 * @param inGioco: carte in gioco del giocatore
 * @return: indice del Mustang trovato, altrimenti "-1"
 */
int trovaMustang(Mazzo* inGioco)
{
    //Inizializzazione variabile di ritorno
    int flagMustang = -1;

    for(int i = 0; i < inGioco->numeroCarte; i++)
    {
        if(strcmp(inGioco->carta[i].nome, "Mustang") == 0)
        {
            //Assegnazione valore "true" alla variabile di ritorno
            flagMustang = i;
        }
    }

    //Restituzione valore di ritorno
    return flagMustang;
}

/**Funzione di ricerca carta di tipo "ARMA" fra le carte in gioco
 * @param inGioco: carte in gioco del giocatore
 * @return: indice dell'arma trovata, altrimenti "-1"
 */
int trovaArma(Mazzo* inGioco)
{
    //Inizializzazione variabile di ritorno
    int indiceArma = -1;

    for(int i = 0; i < inGioco->numeroCarte; i++)
    {
        if(inGioco->carta[i].tipo == ARMA)
        {
            //Assegnazione valore alla variabile di ritorno
            indiceArma = i;
        }
    }

    //Restituzione valore di ritorno
    return indiceArma;
}

/**Procedura di controllo eliminazione giocatore (AI)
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
void ControllaEliminatoAI(Giocatore* giocatore, int* nGiocatori, int* indiceKiller,
                        int indiceVittima, Mazzo* deck, Mazzo* scarti, FILE* log, int* vettoreSospetto)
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
            EliminaGiocatoreAI(giocatore, nGiocatori, indiceVittima, scarti, vettoreSospetto);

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
            EliminaGiocatoreAI(giocatore, nGiocatori, indiceVittima, scarti, vettoreSospetto);

            //Se l'indice del giocatore è fuori posto dopo il riordinamento del vettore
            if(*indiceKiller == *nGiocatori)
            {
                //Riportalo a 0
                *indiceKiller = 0;
            }
        }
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
void EliminaGiocatoreAI(Giocatore* giocatore, int* nGiocatori, int indiceGiocatore,
                        Mazzo* scarti, int* vettoreSospetto)
{
    //Inizializzazione variabili di appoggio
    Giocatore appoggio;
    int appoggioSospetto;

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
    appoggioSospetto = vettoreSospetto[indiceGiocatore];

    //Rimodulazione vettore del giocatore e di sospetto
    for(int i = indiceGiocatore; i < *nGiocatori; i++)
    {
        giocatore[i] = giocatore[i + 1];

        vettoreSospetto[i] = vettoreSospetto[i + 1];
    }

    //Riposizionamento giocatore e morto e relativo valore di sospetto nell'ultima posizione dei vettori
    giocatore[*nGiocatori - 1] = appoggio;
    vettoreSospetto[*nGiocatori - 1] = appoggioSospetto;

    //Decremento giocatori vivi
    *nGiocatori = *nGiocatori - 1;
}

/**Funzione di scelta carta migliore dell'Emporio (AI)
 * La funzione valuta quale sia la carta migliore che il giocatore può prendere dall'Emporio
 * Restituisce l'indice della carta migliore
 * @param giocatore: vettore dei giocatori
 * @param indice: indice del giocatore che deve prendere la carta
 * @param pilaEmporio: pila di carte dell'Emporio
 * @return: indice della carta migliore
 */
int ScegliMigliore(Giocatore* giocatore, int indice, Mazzo* pilaEmporio)
{
    //Inizializzazione flag Armato
    _Bool flagArmato = false;

    //Set del valore del flag Armato
    for(int i = 0; i < giocatore[indice].inGioco.numeroCarte; i++)
    {
        if(giocatore[indice].inGioco.carta[i].tipo == ARMA)
        {
            flagArmato = true;
        }
    }

    //Se il giocatore non ha un Barile, prendilo se presente
    if(scanBarile(&giocatore[indice].inGioco) == false &&
       scanBarile(&giocatore[indice].mano) == false)
    {
        for(int i = 0; i < pilaEmporio->numeroCarte; i++)
        {
            if(strcmp(pilaEmporio->carta[i].nome, "Barile") == 0)
            {
                return i;
            }
        }
    }

    //Se il giocatore ha pochi punti vita, prendi una Birra, un Saloon o un Mancato se presente
    if(giocatore[indice].puntiVita <= 2)
    {
        for(int i = 0; i < pilaEmporio->numeroCarte; i++)
        {
            if(strcmp(pilaEmporio->carta[i].nome, "Birra") == 0 ||
               strcmp(pilaEmporio->carta[i].nome, "Saloon") == 0 ||
               strcmp(pilaEmporio->carta[i].nome, "Mancato") == 0)
            {
                return i;
            }
        }
    }

    //Se il giocatore non ha un Mustang, prendilo se presente
    if(scanMustang(&giocatore[indice].inGioco) == false &&
       scanMustang(&giocatore[indice].mano) == false)
    {
        for(int i = 0; i < pilaEmporio->numeroCarte; i++)
        {
            if(strcmp(pilaEmporio->carta[i].nome, "Mustang") == 0)
            {
                return i;
            }
        }
    }

    //Se il giocatore non ha un Mirino, prendilo se presente
    if(scanMirino(&giocatore[indice].inGioco) == false &&
       scanMirino(&giocatore[indice].mano) == false)
    {
        for(int i = 0; i < pilaEmporio->numeroCarte; i++)
        {
            if(strcmp(pilaEmporio->carta[i].nome, "Mirino") == 0)
            {
                return i;
            }
        }
    }

    //Se il giocatore non ha una Prigione ed è Sceriffo o Vice-Sceriffo, prendila se presente
    if((scanPrigione(&giocatore[indice].inGioco) == false &&
       scanPrigione(&giocatore[indice].mano) == false) &&
       (giocatore[indice].ruolo == SCERIFFO ||
       giocatore[indice].ruolo == VICESCERIFFO))
    {
        for(int i = 0; i < pilaEmporio->numeroCarte; i++)
        {
            if(strcmp(pilaEmporio->carta[i].nome, "Prigione") == 0)
            {
                return i;
            }
        }
    }

    //Altrimenti prendi un'arma se disarmato
    if(flagArmato == false)
    {
        for(int i = 0; i < pilaEmporio->numeroCarte; i++)
        {
            if(pilaEmporio->carta->tipo == ARMA)
            {
                return i;
            }
        }
    }

    //Altrimenti prendi Diligenza o WellsFargo se presente
    for(int i = 0; i < pilaEmporio->numeroCarte; i++)
    {
        if(strcmp(pilaEmporio->carta[i].nome, "Diligenza") == 0 ||
           strcmp(pilaEmporio->carta[i].nome, "WellsFargo") == 0)
        {
            return i;
        }
    }

    //In caso non ci sia niente di utile, prendi la prima carta dell'Emporio
    return 0;
}

/**Procedura di applicazione effetti in gioco (AI)
 * La procedura non restituisce nessun valore
 * Applica gli effetti delle carte in gioco del giocatore di indice "indiceGiocatore"
 * @param giocatore: vettore dei giocatori
 * @param indiceGiocatore: indice del giocatore di cui controllare le carte in gioco
 * @param nGiocatori: numero dei giocatori vivi
 * @param deck: mazzo di pesca
 * @param scarti: pila degli scarti
 * @param flagPrigione: puntatore alla flag di imprigionamento
 * @param log: puntatore al file log della partita
 * @param vettoreSospetto: vettore di sospetto dello Sceriffo
 */
void ApplicaEffettiInGiocoAI(Giocatore* giocatore, int* indiceGiocatore, int* nGiocatori,
                           Mazzo* deck, Mazzo* scarti, _Bool* flagPrigione, FILE* log, int* vettoreSospetto)
{
    //Per ogni carta in gioco del giocatore
    for(int i = 0; i < giocatore[*indiceGiocatore].inGioco.numeroCarte; i++)
    {
        //Se c'è una Dinamite
        if(strcmp(giocatore[*indiceGiocatore].inGioco.carta[i].nome, "Dinamite") == 0)
        {
            //Stampa applicazione effetto di Dinamite (a video e sul log)
            printf("Si applica l'effetto di Dinamite!\n");
            fprintf(log, "Si applica l'effetto di Dinamite!\n");

            //Se l'estrazione da esito positivo
            if(EstraiDinamite(deck, scarti, log) == true)
            {
                //Stampa esplosione Dinamite (a video e sul log)
                printf("La dinamite esplode!\n");
                fprintf(log, "La dinamite esplode!\n");

                //Per tre volte
                for(int j = 0; j < 3; j++)
                {
                    //Danneggia il giocatore
                    Danneggia(giocatore, *indiceGiocatore);
                }

                //Scarta la dinamite
                Scarta(&(giocatore[*indiceGiocatore].inGioco), i, scarti);

                //Controlla eventuale eliminazione
                ControllaEliminatoAI(giocatore, nGiocatori, indiceGiocatore,
                                   *indiceGiocatore, deck, scarti, log, vettoreSospetto);
            }
            else //Altrimenti
            {
                //Stampa passaggio Dinamite al prossimo giocatore(a video e sul log)
                printf("La dinamite non esplode. Passa a %s!\n",
                       giocatore[ProssimoGiocatore(*indiceGiocatore, *nGiocatori)].nome);
                fprintf(log, "La dinamite non esplode. Passa a %s!\n",
                        giocatore[ProssimoGiocatore(*indiceGiocatore, *nGiocatori)].nome);

                //Trasferimento Dinamite al prossimo giocatore
                Ruba(&(giocatore[ProssimoGiocatore(*indiceGiocatore, *nGiocatori)].inGioco),
                     i, &(giocatore[*indiceGiocatore].inGioco));
            }

            //Decremento indice
            //Necessario a compensare la sparizione della Dinamite
            i--;
        }

            //Se c'è una Prigione
        else if(strcmp(giocatore[*indiceGiocatore].inGioco.carta[i].nome, "Prigione") == 0)
        {
            //Stampa applicazione effetto di Prigione (a video e sul log)
            printf("Si applica l'effetto di Prigione!\n");
            fprintf(log, "Si applica l'effetto di Prigione!\n");

            //Se l'estrazione da esito positivo
            if(EstraiPrigione(deck, CUORI, scarti, log) == true)
            {
                //Stampa avvenuta evasione (a video e sul log)
                printf("%s ha evaso la Prigione!\n\n", giocatore[*indiceGiocatore].nome);
                fprintf(log, "%s ha evaso la Prigione!\n", giocatore[*indiceGiocatore].nome);

                //Scarta la Prigione
                Scarta(&(giocatore[*indiceGiocatore].inGioco), i, scarti);
            }
            else //Altrimenti
            {
                //Stampa imprigionamento giocatore (a video e sul log)
                printf("%s passa il turno in gatta buia!\n\n", giocatore[*indiceGiocatore].nome);
                fprintf(log, "%s passa il turno in gatta buia!\n", giocatore[*indiceGiocatore].nome);

                //Scarta la Prigione
                Scarta(&(giocatore[*indiceGiocatore].inGioco), i, scarti);

                //Set del flag di imprigionamento giocatore a "true"
                *flagPrigione = true;
            }

            //Decremento indice
            //Necessario a compensare la sparizione della Prigione
            i--;
        }

        //Stampa andata a capo (sul log)
        fprintf(log, "\n");
    }
}

/**Funzione di caricamento salvataggio (AI)
 * La funzione carica i valori presenti nel file di salvataggio indicato
 * La funzione restituisce il puntatore al vettore dei giocatori.
 * @param salvataggio: puntatore al file di salvataggio
 * @param giocatore: vettore dei giocatori
 * @param nGiocatori: numero dei giocatori totali
 * @param deck: mazzo di pesca
 * @param scarti: pila degli scarti
 * @param giocatoreCorrente: indice del giocatore corrente
 * @param vettoreSospetto: puntatore al vettore di sospetto dello Sceriffo
 * @return giocatore: puntatore al vettore dei giocatori
 */
Giocatore* CaricaSalvataggioAI(FILE* salvataggio, Giocatore* giocatore, int* nGiocatori, Mazzo* deck, Mazzo* scarti,
                             int* giocatoreCorrente, int** vettoreSospetto)
{
    //Inizializzazione variabile di controllo lettura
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

    //Allocazione dinamica del vettore di sospetto
    *vettoreSospetto = AllocaVettore(*nGiocatori);

    //Leggi i valori del vettore di sospetto
    for(int i = 0; i < *nGiocatori; i++)
    {
        controllo = fread(&(*vettoreSospetto)[i], sizeof(int), 1, salvataggio);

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

/**Procedura di salvataggio partita (AI)
 * La procedura non restituisce nessun valore
 * Salva la partita nel file di percorso "Salvataggi/nomeSalvataggio.sav"
 * @param nomeSalvataggio: stringa contenente il nome del salvataggio
 * @param giocatore:vettore dei giocatori
 * @param nGiocatori: numero dei giocatori totale
 * @param deck: mazzo di pesca
 * @param scarti: pila degli scarti
 * @param giocatoreCorrente: indice del prossimo giocatore
 * @param vettoreSospetto: vettore di sospetto dello Sceriffo
 */
void SalvaPartitaAI(char* nomeSalvataggio, Giocatore* giocatore, int* nGiocatori, Mazzo* deck, Mazzo* scarti,
                  int* giocatoreCorrente, int* vettoreSospetto)
{
    //Inizializzazione puntatore al file di salvataggio
    FILE* fileSalvataggio = NULL;

    //Inizializzazione stringa contenente il percorso completo del file
    char percorso[CHARMAXNOME] = "Salvataggi/Simulazioni/";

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

    //Scrivi il vettore contenente i valori di sospetto
    for(int i = 0; i < *nGiocatori; i++)
    {
        fwrite(&(vettoreSospetto[i]), sizeof(int), 1, fileSalvataggio);
    }

    //Chiusura del puntatore a file
    fclose(fileSalvataggio);
}