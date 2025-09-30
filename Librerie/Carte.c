//
// Created by Andrea Manzo on 11/02/23.
//

#include "Carte.h"

/**Procedura di applicazione effetti carte
 * La procedura non restituisce nessun valore
 * Applica l'effetto della carta giocata
 * @param indiceCarta: indice della carta giocata
 * @param giocatore: vettore dei giocatori
 * @param indiceGiocatore: indice del giocatore che ha giocato la carta
 * @param deck: mazzo di pesca
 * @param scarti: pila degli scarti
 * @param nGiocatori: numero dei giocatori vivi
 * @param bangEsauriti: flag di esaurimento "Bang!" giocabili
 * @param log: puntatore al file log della partita
 */
void GiocaCarta(int indiceCarta, Giocatore* giocatore, int* indiceGiocatore, Mazzo* deck, Mazzo* scarti,
                int* nGiocatori, _Bool* bangEsauriti, FILE* log)
{
    //Inizializzazione variabile contenente il bersaglio
    int bersaglio;

    //Inizializzazione variabile contenente la scelta del giocatore
    char scelta = '\0';

    //Inizializzazione variabile contenente l'indice della carta scelta
    int cartascelta;

    //Inizializzazione variabile contenente la vita del giocatore prima di giocare la "Birra"
    int vitaPreBirra = giocatore[*indiceGiocatore].puntiVita;

    //Stampa della carta giocata (a video e sul log)
    printf("\n%s ha giocato %s.\n\n",
           giocatore[*indiceGiocatore].nome,
           giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome);
    fprintf(log, "%s ha giocato %s.\n",
           giocatore[*indiceGiocatore].nome,
           giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome);

    //Se è stata giocata una carta "ARMA"
    if(giocatore[*indiceGiocatore].mano.carta[indiceCarta].tipo == ARMA)
    {
        //Scarta l'arma già in gioco
        ScartaArma(giocatore, *indiceGiocatore, scarti);

        //Assegna la nuova gittata al giocatore
        AssegnaGittata(giocatore, *indiceGiocatore,
                       giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome);

        //Stampa della nuova arma equipaggiata (a video e sul log)
        printf("%s ha equipaggiato %s.\n\n",
               giocatore[*indiceGiocatore].nome,
               giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome);
        fprintf(log, "%s ha equipaggiato %s.\n",
               giocatore[*indiceGiocatore].nome,
               giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome);

        //Messa in gioco dell'arma equipaggiata
        MettiInGioco(giocatore, *indiceGiocatore, indiceCarta);
    }

    //Se è stata giocata una carta "EFFETTO" che non sia "Prigione"
    else if(giocatore[*indiceGiocatore].mano.carta[indiceCarta].tipo == EFFETTO &&
            strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "Prigione") != 0)
    {
        //Se la carta giocata è già in gioco
        if((scanMustang(&giocatore[*indiceGiocatore].inGioco) == true &&
            strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "Mustang") == 0) ||
           (scanMirino(&giocatore[*indiceGiocatore].inGioco) == true &&
            strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "Mirino") == 0) ||
           (scanBarile(&giocatore[*indiceGiocatore].inGioco) == true &&
            strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "Barile") == 0) ||
           (scanDinamite(&giocatore[*indiceGiocatore].inGioco) == true &&
            strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "Dinamite") == 0))
        {
            //Stampa impossibilità di giocare la carta desiderata (a video e sul log)
            printf("Non puoi avere due carte con lo stesso nome in gioco.\n\n");
            fprintf(log, "%s non può avere due carte con lo stesso nome in gioco.\n",
                    giocatore[*indiceGiocatore].nome);
        }
        else
        {
            //Messa in gioco della carta giocata
            MettiInGioco(giocatore, *indiceGiocatore, indiceCarta);
        }
    }

    //Se è stata giocata la carta "WellsFargo"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "WellsFargo") == 0)
    {
        //Stampa avvenuto pescaggio (sul log)
        fprintf(log, "%s pesca tre carte.\n", giocatore[*indiceGiocatore].nome);

        //Applicazione effetto (pescare 3 carte)
        Pesca(giocatore, *indiceGiocatore, deck, PESCAWELLSFARGO, scarti);

        //Scarto della carta giocata
        Scarta(&(giocatore[*indiceGiocatore].mano), indiceCarta, scarti);
    }

    //Se è stata giocata la carta "Diligenza"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "Diligenza") == 0)
    {
        //Stampa avvenuto pescaggio (sul log)
        fprintf(log, "%s pesca due carte.\n", giocatore[*indiceGiocatore].nome);

        //Applicazione effetto (pescare 2 carte)
        Pesca(giocatore, *indiceGiocatore, deck, PESCADILIGENZA, scarti);

        //Scarto della carta giocata
        Scarta(&(giocatore[*indiceGiocatore].mano), indiceCarta, scarti);
    }

    //Se è stata giocata la carta "CatBalou"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "CatBalou") == 0)
    {
        //Scelta del bersaglio su cui giocarla
        bersaglio = ScegliBersaglio(giocatore, *indiceGiocatore, *nGiocatori, *nGiocatori);

        //Se non è possibile bersagliare nessuno
        if(bersaglio == NESSUNBERSAGLIO)
        {
            //Stampa impossibilità di giocare la carta (a video e sul log)
            printf("I giocatori sono troppo lontani!\n\n");
            fprintf(log, "I giocatori sono troppo lontani!\n");
        }
        else //Altrimenti
        {
            //Stampa bersaglio scelto (a video e sul log)
            printf("\n%s ha scelto come bersaglio %s!\n\n", giocatore[*indiceGiocatore].nome,
                   giocatore[bersaglio].nome);
            fprintf(log, "%s ha scelto come bersaglio %s!\n", giocatore[*indiceGiocatore].nome,
                    giocatore[bersaglio].nome);

            //Se il giocatore non ha carte da scartare
            if(giocatore[bersaglio].mano.numeroCarte == 0 &&
               giocatore[bersaglio].inGioco.numeroCarte == 0)
            {
                //Stampa impossibilità di giocare la carta (a video e sul log)
                printf("\n%s non possiede carte da scartare!\n", giocatore[bersaglio].nome);
                fprintf(log, "%s non possiede carte da scartare!\n", giocatore[bersaglio].nome);
            }
            else //Altrimenti
            {
                //Stampa menù di scelta
                printf("\n%s, scegli da dove scartare una carta: \n"
                       "1) Mano\n"
                       "2) Carte in gioco\n", giocatore[bersaglio].nome);

                do
                {
                    //Acquisizione valore in input
                    printf("-->");
                    scanf(" %c", &scelta);

                    //Controllo correttezza input
                    if(scelta != '1' && scelta != '2')
                    {
                        printf("Scelta non valida. Scegli di nuovo...\n");
                    }
                    else
                    {
                        //Controllo presenza di carte nella mano del bersaglio
                        if(scelta == '1' && giocatore[bersaglio].mano.numeroCarte == 0)
                        {
                            printf("La tua mano risulta vuota. Scegli di nuovo...\n");
                        }

                        //Controllo presenza di carte nelle carte in gioco del bersaglio
                        if(scelta == '2' && giocatore[bersaglio].inGioco.numeroCarte == 0)
                        {
                            printf("Non hai carte in gioco. Scegli di nuovo...\n");
                        }
                    }
                }while((scelta != '1' && scelta != '2') ||
                       ((scelta == '1' && giocatore[bersaglio].mano.numeroCarte == 0) ||
                        (scelta == '2' && giocatore[bersaglio].inGioco.numeroCarte == 0)));

                //Se è stata scelta la mano
                if(scelta == '1')
                {
                    //Il bersaglio sceglie la carta
                    cartascelta = SceltaCarta(&(giocatore[bersaglio].mano));

                    //Stampa avvenuto scarto (a video e sul log)
                    printf("%s ha scartato %s dalla sua mano.\n\n", giocatore[bersaglio].nome,
                           giocatore[bersaglio].mano.carta[cartascelta].nome);
                    fprintf(log, "%s ha scartato %s dalla sua mano.\n", giocatore[bersaglio].nome,
                            giocatore[bersaglio].mano.carta[cartascelta].nome);

                    //Scarto carta scelta
                    Scarta(&(giocatore[bersaglio].mano), cartascelta, scarti);
                }
                else if(scelta == '2') //Se sono state scelte le carte in gioco
                {
                    //Il bersaglio sceglie la carta
                    cartascelta = SceltaCarta(&(giocatore[bersaglio].inGioco));

                    //Stampa avvenuto scarto (a video e sul log)
                    printf("%s ha scartato %s dalle sue carte in gioco.\n\n", giocatore[bersaglio].nome,
                           giocatore[bersaglio].inGioco.carta[cartascelta].nome);
                    fprintf(log, "%s ha scartato %s dalle sue carte in gioco.\n", giocatore[bersaglio].nome,
                            giocatore[bersaglio].inGioco.carta[cartascelta].nome);

                    //Scarto carta scelta
                    Scarta(&(giocatore[bersaglio].inGioco), cartascelta, scarti);
                }

                //Scarto carta giocata
                Scarta(&(giocatore[*indiceGiocatore].mano), indiceCarta, scarti);
            }
        }
    }

    //Se è stata giocata la carta "Saloon"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "Saloon") == 0)
    {
        //Applicazione effetto (ogni giocatore recupera un punto vita)
        for(int i = 0; i < *nGiocatori; i++)
        {
            RecuperaVita(giocatore, i, log);
        }

        printf("\n");

        //Scarto carta giocata
        Scarta(&(giocatore[*indiceGiocatore].mano), indiceCarta, scarti);
    }

    //Se è stata giocata la carta "Panico!"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "Panico!") == 0)
    {
        //Scelta del bersaglio
        bersaglio = ScegliBersaglio(giocatore, *indiceGiocatore, *nGiocatori, 1);

        //Se non è possibile bersagliare nessuno
        if(bersaglio == NESSUNBERSAGLIO)
        {
            //Stampa impossibilità di giocare la carta (a video e sul log)
            printf("I giocatori sono troppo lontani!\n\n");
            fprintf(log, "I giocatori sono troppo lontani!\n");
        }
        else //Altrimenti
        {
            //Stampa bersaglio scelto (a video e sul log)
            printf("\n%s ha scelto come bersaglio %s!\n\n", giocatore[*indiceGiocatore].nome,
                   giocatore[bersaglio].nome);
            fprintf(log, "%s ha scelto come bersaglio %s!\n", giocatore[*indiceGiocatore].nome,
                    giocatore[bersaglio].nome);

            //Controllo presenza di carte da rubare
            if(giocatore[bersaglio].mano.numeroCarte == 0 &&
               giocatore[bersaglio].inGioco.numeroCarte == 0)
            {
                //Stampa impossibilità di giocare la carta
                printf("\n%s non possiede carte da rubare!\n", giocatore[bersaglio].nome);
                fprintf(log, "%s non possiede carte da rubare!\n", giocatore[bersaglio].nome);
            }
            else //Altrimenti
            {
                //Stampa menù di scelta
                printf("\nScegli da dove rubare una carta a %s: \n"
                       "1) Mano\n"
                       "2) Carte in gioco\n", giocatore[bersaglio].nome);

                do
                {
                    //Acquisizione valore in input
                    printf("-->");
                    scanf(" %c", &scelta);

                    //Controllo correttezza dell'input
                    if(scelta != '1' && scelta != '2')
                    {
                        printf("Scelta non valida. Scegli di nuovo...\n");
                    }
                    else
                    {
                        //Controllo presenza di carte nella mano del bersaglio
                        if(scelta == '1' && giocatore[bersaglio].mano.numeroCarte == 0)
                        {
                            printf("La mano di %s risulta vuota. Scegli di nuovo...\n", giocatore[bersaglio].nome);
                        }

                        //Controllo presenza di carte nelle carte in gioco del bersaglio
                        if(scelta == '2' && giocatore[bersaglio].inGioco.numeroCarte == 0)
                        {
                            printf("%s non ha carte in gioco. Scegli di nuovo...\n", giocatore[bersaglio].nome);
                        }
                    }
                }while((scelta != '1' && scelta != '2') ||
                       ((scelta == '1' && giocatore[bersaglio].mano.numeroCarte == 0) ||
                        (scelta == '2' && giocatore[bersaglio].inGioco.numeroCarte == 0)));

                //Se è stata scelta la mano
                if(scelta == '1')
                {
                    //Scarta la carta giocata
                    Scarta(&(giocatore[*indiceGiocatore].mano), indiceCarta, scarti);

                    //Assegnazione valore casuale all'indice della carta da rubare
                    cartascelta = valoreCasuale(0, giocatore[bersaglio].mano.numeroCarte - 1);

                    //Stampa avvenuto furto della carta (a video e sul log)
                    printf("%s ha rubato una carta dalla mano di %s!\n\n",
                           giocatore[*indiceGiocatore].nome,
                           giocatore[bersaglio].nome);
                    fprintf(log, "%s ha rubato una carta dalla mano di %s!\n\n",
                            giocatore[*indiceGiocatore].nome,
                            giocatore[bersaglio].nome);

                    //Furto carta
                    Ruba(&(giocatore[*indiceGiocatore].mano),
                         cartascelta, &(giocatore[bersaglio].mano));
                }
                else if(scelta == '2') //Se sono state scelte le carte in gioco
                {
                    //Scarta la carta giocata
                    Scarta(&(giocatore[*indiceGiocatore].mano), indiceCarta, scarti);

                    //Scegli una carta fra le carte in gioco del bersaglio
                    cartascelta = SceltaCarta(&(giocatore[bersaglio].inGioco));

                    //Stampa avvenuto furto della carta (a video e sul log)
                    printf("%s ha rubato %s dalle carte in gioco di %s!\n\n",
                           giocatore[*indiceGiocatore].nome,
                           giocatore[bersaglio].inGioco.carta[cartascelta].nome,
                           giocatore[bersaglio].nome);
                    fprintf(log, "%s ha rubato %s dalle carte in gioco di %s!\n",
                            giocatore[*indiceGiocatore].nome,
                            giocatore[bersaglio].inGioco.carta[cartascelta].nome,
                            giocatore[bersaglio].nome);

                    //Furto carta
                    Ruba(&(giocatore[*indiceGiocatore].mano),
                         cartascelta, &(giocatore[bersaglio].inGioco));
                }
            }
        }
    }

    //Se è stata giocata la carta "Bang!"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "Bang!") == 0)
    {
        //Controllo possibilità di giocare "Bang!"
        if(*bangEsauriti == true &&
           scanVolcanic(&(giocatore[*indiceGiocatore].inGioco)) == false)
        {
            //Stampa impossibilità di giocare la carta
            printf("%s ha esaurito i Bang! giocabili nel suo turno.\n",
                   giocatore[*indiceGiocatore].nome);
            fprintf(log, "%s ha esaurito i Bang! giocabili nel suo turno.\n",
                   giocatore[*indiceGiocatore].nome);
        }
        else if(*bangEsauriti == false ||
                scanVolcanic(&(giocatore[*indiceGiocatore].inGioco)) == true)
        {
            //Scelta del bersaglio
            bersaglio = ScegliBersaglio(giocatore, *indiceGiocatore,
                                        *nGiocatori, giocatore[*indiceGiocatore].gittata);

            //Se non è possibile bersagliare nessuno
            if(bersaglio == NESSUNBERSAGLIO)
            {
                //Stampa impossibilità di giocare la carta (a video e sul log)
                printf("I giocatori sono troppo lontani!\n\n");
                fprintf(log, "I giocatori sono troppo lontani!\n");
            }
            else
            {
                //Stampa bersaglio scelto (a video e sul log)
                printf("\n%s ha scelto come bersaglio %s!\n\n", giocatore[*indiceGiocatore].nome,
                       giocatore[bersaglio].nome);
                fprintf(log, "%s ha scelto come bersaglio %s!\n", giocatore[*indiceGiocatore].nome,
                        giocatore[bersaglio].nome);

                //Scarta la carta giocata
                Scarta(&(giocatore[*indiceGiocatore].mano), indiceCarta, scarti);

                //Spara
                Bang(giocatore, *indiceGiocatore, bersaglio, deck, scarti, log);

                //Controllo eliminazione
                ControllaEliminato(giocatore, nGiocatori, indiceGiocatore,
                                   bersaglio, deck, scarti, log);

                //Se il giocatore non possiede una "Volcanic"
                if(scanVolcanic(&(giocatore[*indiceGiocatore].inGioco)) == false)
                {
                    //Imposta il flag di esaurimento "Bang!" giocabili a "true"
                    *bangEsauriti = true;
                }
            }
        }
    }

    //Se è stata giocata la carta "Birra"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "Birra") == 0)
    {
        //Applicazione effetto di "Birra" (recupero di un punto vita)
        RecuperaVita(giocatore, *indiceGiocatore, log);

        //Se il punto vita è stato effettivamente aggiunto
        if(vitaPreBirra != giocatore[*indiceGiocatore].puntiVita)
        {
            //Scarta la carta giocata
            Scarta(&(giocatore[*indiceGiocatore].mano), indiceCarta, scarti);
        }
    }

    //Se è stata giocata la carta "Gatling"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "Gatling") == 0)
    {
        //Scarta la carta giocata
        Scarta(&(giocatore[*indiceGiocatore].mano), indiceCarta, scarti);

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
            ControllaEliminato(giocatore, nGiocatori, indiceGiocatore,
                               i, deck, scarti, log);
        }
    }

    //Se è stata giocata la carta "Prigione"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "Prigione") == 0)
    {
        //Scelta bersaglio
        bersaglio = ScegliBersaglio(giocatore, *indiceGiocatore, *nGiocatori, *nGiocatori);

        //Se non è possibile bersagliare nessuno
        if(bersaglio == NESSUNBERSAGLIO)
        {
            //Stampa impossibilità di giocare la carta (a video e sul log)
            printf("I giocatori sono troppo lontani!\n\n");
            fprintf(log, "I giocatori sono troppo lontani!\n");
        }
        else //Altrimenti
        {
            //Se il giocatore bersagliato è uno Sceriffo
            if(giocatore[bersaglio].ruolo == SCERIFFO)
            {
                //Stampa impossibilità di giocare la carta (a video e sul log)
                printf("Non puoi giocare Prigione contro lo Sceriffo.\n");
                fprintf(log, "%s non può giocare la prigione contro lo Sceriffo.\n",
                        giocatore[*indiceGiocatore].nome);
            }
            else if(scanPrigione(&(giocatore[bersaglio].inGioco)) == true) //Se il bersaglio è già in prigione
            {
                //Stampa impossibilità di giocare la carta (a video e sul log)
                printf("Non puoi giocare Prigione contro un giocatore arrestato.\n");
                fprintf(log, "%s non può giocare la prigione contro un giocatore arrestato.\n",
                        giocatore[*indiceGiocatore].nome);
            }
            else //Altrimenti
            {
                //Metti la Prigione nelle carte in gioco del bersaglio
                Ruba(&(giocatore[bersaglio].inGioco), indiceCarta,
                     &(giocatore[*indiceGiocatore].mano));

                //Stampa avvenuta messa in Prigione del bersaglio
                printf("%s ha messo in Prigione %s!\n", giocatore[*indiceGiocatore].nome,
                       giocatore[bersaglio].nome);
                fprintf(log, "%s ha messo in Prigione %s!\n", giocatore[*indiceGiocatore].nome,
                        giocatore[bersaglio].nome);
            }
        }
    }

    //Se è stata giocata la carta "Emporio"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "Emporio") == 0)
    {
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

        do
        {
            //Scelta carta da pescare
            printf("%s, scegli una carta da prendere dall'Emporio.\n", giocatore[indice].nome);

            indiceCartaVoluta = SceltaCarta(&(pilaEmporio));

            //Stampa carta presa (su log)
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
        Scarta(&(giocatore[*indiceGiocatore].mano), indiceCarta, scarti);

        //Liberamento della memoria allocata dinamicamente
        free(pilaEmporio.carta);
    }

    //Se è stata giocata la carta "Indiani"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "Indiani") == 0)
    {
        //Inizializzazione indice di scorrimento del vettore
        int indice = ProssimoGiocatore(*indiceGiocatore, *nGiocatori);

        //Inizializzazione variabile di controllo morte giocatori
        int giocatoriVivi = *nGiocatori;

        //Scarto della carta giocata
        Scarta(&(giocatore[*indiceGiocatore].mano), indiceCarta, scarti);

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
                ControllaEliminato(giocatore, nGiocatori, indiceGiocatore,
                                   indice, deck, scarti, log);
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

    //Se è stata giocata la carta "Duello"
    else if(strcmp(giocatore[*indiceGiocatore].mano.carta[indiceCarta].nome, "Duello") == 0)
    {
        //Scelta del bersaglio
        bersaglio = ScegliBersaglio(giocatore, *indiceGiocatore, *nGiocatori, *nGiocatori);

        //Se non è possibile bersagliare nessuno
        if(bersaglio == NESSUNBERSAGLIO)
        {
            //Stampa impossibilità di giocare la carta (a video e sul log)
            printf("I giocatori sono troppo lontani!\n\n");
            fprintf(log, "I giocatori sono troppo lontani!\n");
        }
        else //Altrimenti
        {
            //Scarta la carta giocata
            Scarta(&(giocatore[*indiceGiocatore].mano), indiceCarta, scarti);

            //Stampa bersaglio scelto (a video e sul log)
            printf("%s ha scelto come bersaglio %s!\n",
                   giocatore[*indiceGiocatore].nome, giocatore[bersaglio].nome);
            fprintf(log, "%s ha scelto come bersaglio %s!\n",
                    giocatore[*indiceGiocatore].nome, giocatore[bersaglio].nome);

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
                        ControllaEliminato(giocatore, nGiocatori, indiceGiocatore,
                                           *(indiceGiocatore), deck, scarti, log);
                    }
                    else if(indice == bersaglio)
                    {
                        ControllaEliminato(giocatore, nGiocatori, indiceGiocatore,
                                           bersaglio, deck, scarti, log);
                    }

                    //Assegnazione valore "true" al flag di fine Duello
                    flagFineDuello = true;
                }
            }while(flagFineDuello == false); //Finché il Duello non finisce
        }
    }

    //Stampa andata a capo (sul log)
    fprintf(log, "\n");
}

/**Procedura di applicazione effetti in gioco
 * La procedura non restituisce nessun valore
 * Applica gli effetti delle carte in gioco del giocatore di indice "indiceGiocatore"
 * @param giocatore: vettore dei giocatori
 * @param indiceGiocatore: indice del giocatore di cui controllare le carte in gioco
 * @param nGiocatori: numero dei giocatori vivi
 * @param deck: mazzo di pesca
 * @param scarti: pila degli scarti
 * @param flagPrigione: puntatore alla flag di imprigionamento
 * @param log: puntatore al file log della partita
 */
void ApplicaEffettiInGioco(Giocatore* giocatore, int* indiceGiocatore, int* nGiocatori,
                           Mazzo* deck, Mazzo* scarti, _Bool* flagPrigione, FILE* log)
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
                ControllaEliminato(giocatore, nGiocatori, indiceGiocatore,
                                   *indiceGiocatore, deck, scarti, log);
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

/**Procedura di sparo
 * La procedura non restituisce nessun valore
 * Implementa la dinamica della carta "Bang!"
 * con le eventuali interazioni di "Mancato", "Birra" e "Barile"
 * @param giocatore: vettore dei giocatori
 * @param indiceGiocatore: indice del giocatore che ha giocato il "Bang!"
 * @param indiceBersaglio: indice del bersaglio
 * @param deck: mazzo di pesca
 * @param scarti: pila degli scarti
 * @param log: puntatore al file log della partita
 */
void Bang(Giocatore* giocatore, int indiceGiocatore, int indiceBersaglio,
          Mazzo* deck, Mazzo* scarti, FILE* log)
{
    //Inizializzazione indice del "Mancato"
    int indiceMancato = scanMancato(&(giocatore[indiceBersaglio].mano));

    //Inizializzazione indice della "Birra"
    int indiceBirra = scanBirra(&(giocatore[indiceBersaglio].mano));

    //Inizializzazione variabile indicante la presenza di "Barile" nelle carte in gioco del bersaglio
    _Bool flagBarile = scanBarile(&(giocatore[indiceBersaglio].inGioco));

    //Se c'è un barile fra le carte in gioco del bersaglio
    if(flagBarile == true)
    {
        //Se l'estrazione da esito positivo
        if(EstraiBarile(deck, CUORI, scarti, log) == true)
        {
            //Stampa avvenuta difesa con "Barile" (a video e sul log)
            printf("%s ha trovato riparo dietro al Barile!\n\n", giocatore[indiceBersaglio].nome);
            fprintf(log, "%s ha trovato riparo dietro al Barile!\n", giocatore[indiceBersaglio].nome);
        }
        else if(indiceMancato > -1) //Altrimenti, se il bersaglio ha un "Mancato" in mano
        {
            //Stampa avvenuta difesa con "Mancato" (a video e sul log)
            printf("%s ha giocato Mancato: non subisce danno!\n\n",
                   giocatore[indiceBersaglio].nome);
            fprintf(log, "%s ha giocato Mancato: non subisce danno!\n",
                   giocatore[indiceBersaglio].nome);

            //Scarto del "Mancato" utilizzato
            Scarta(&(giocatore[indiceBersaglio].mano), indiceMancato, scarti);
        }
        else if(indiceBirra > -1 && giocatore[indiceBersaglio].puntiVita == 1) //Altrimenti, se il bersaglio ha
        {                                                                      //una "Birra" e un solo punto vita
            //Stampa avvenuto salvataggio in extremis con "Birra" (a video e sul log)
            printf("%s ha giocato Birra per salvarsi in extremis!\n\n",
                   giocatore[indiceBersaglio].nome);
            fprintf(log, "%s ha giocato Birra per salvarsi in extremis!\n",
                   giocatore[indiceBersaglio].nome);

            //Scarto della "Birra" utilizzata
            Scarta(&(giocatore[indiceBersaglio].mano), indiceBirra, scarti);
        }
        else //Altrimenti
        {
            //Danneggia il bersaglio
            Danneggia(giocatore, indiceBersaglio);

            //Se il bersaglio è ancora vivo
            if(giocatore[indiceBersaglio].puntiVita > 0)
            {
                //Stampa avvenuto sparo (a video e sul log)
                printf("%s ha sparato %s!\n\n",
                       giocatore[indiceGiocatore].nome, giocatore[indiceBersaglio].nome);
                fprintf(log, "%s ha sparato %s!\n",
                       giocatore[indiceGiocatore].nome, giocatore[indiceBersaglio].nome);
            }
            else //Altrimenti, se è morto
            {
                //Stampa avvenuto sparo e uccisione (a video e sul log)
                printf("%s ha sparato %s, il proiettile lo ha ucciso!\n\n",
                       giocatore[indiceGiocatore].nome, giocatore[indiceBersaglio].nome);
                fprintf(log, "%s ha sparato %s, il proiettile lo ha ucciso!\n",
                       giocatore[indiceGiocatore].nome, giocatore[indiceBersaglio].nome);
            }
        }
    }
    else if(indiceMancato > -1) //Se il bersaglio non ha un Barile, ma un "Mancato"
    {
        //Stampa avvenuta difesa con "Mancato" (a video e sul log)
        printf("%s ha giocato Mancato: non subisce danno!\n\n",
               giocatore[indiceBersaglio].nome);
        fprintf(log, "%s ha giocato Mancato: non subisce danno!\n",
               giocatore[indiceBersaglio].nome);

        //Scarto del "Mancato" utilizzato
        Scarta(&(giocatore[indiceBersaglio].mano), indiceMancato, scarti);
    }
    else if(indiceBirra > -1 && giocatore[indiceBersaglio].puntiVita == 1) //Altrimenti, se il bersaglio ha
    {                                                                      //una "Birra" e un solo punto vita
        //Stampa avvenuto salvataggio in extremis con "Birra" (a video e sul log)
        printf("%s ha giocato Birra per salvarsi in extremis!\n\n",
               giocatore[indiceBersaglio].nome);
        fprintf(log, "%s ha giocato Birra per salvarsi in extremis!\n",
               giocatore[indiceBersaglio].nome);

        //Scarto della "Birra" utilizzata
        Scarta(&(giocatore[indiceBersaglio].mano), indiceBirra, scarti);
    }
    else //Altrimenti
    {
        //Danneggia il bersaglio
        Danneggia(giocatore, indiceBersaglio);

        //Se il bersaglio è ancora vivo
        if(giocatore[indiceBersaglio].puntiVita > 0)
        {
            //Stampa avvenuto sparo (a video e sul log)
            printf("%s ha sparato %s!\n\n",
                   giocatore[indiceGiocatore].nome, giocatore[indiceBersaglio].nome);
            fprintf(log, "%s ha sparato %s!\n",
                   giocatore[indiceGiocatore].nome, giocatore[indiceBersaglio].nome);
        }
        else //Altrimenti, se è morto
        {
            //Stampa avvenuto sparo e uccisione (a video e sul log)
            printf("%s ha sparato %s, il proiettile lo ha ucciso!\n\n",
                   giocatore[indiceGiocatore].nome, giocatore[indiceBersaglio].nome);
            fprintf(log, "%s ha sparato %s, il proiettile lo ha ucciso!\n",
                   giocatore[indiceGiocatore].nome, giocatore[indiceBersaglio].nome);
        }
    }
}