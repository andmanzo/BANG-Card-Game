//
// Created by Andrea Manzo on 07/02/23.
//

#include "Utility Stampa.h"

/**Procedura che stampa lo stato corrente dei giocatori
 * La procedura non restituisce nessun valore
 * Vengono stampati tutti i giocatori con le rispettive statistiche che tutti hanno diritto a vedere
 * @param giocatore: vettore dei giocatori
 * @param nGiocatori: numero totale dei giocatori
 */
void StampaStatoGiocatori(Giocatore* giocatore, int nGiocatori)
{
    //Inizializzazione stringa di appoggio per stampa ruolo
    char ruoloStampa[CHARMAXNOME];

    //Stampa nomi
    for(int i = 0; i < nGiocatori; i++)
    {
        printf("| %d %17s |", i + 1, giocatore[i].nome);
    }

    printf("\n");

    //Stampa punti vita dei giocatori
    for(int i = 0; i < nGiocatori; i++)
    {
        if(giocatore[i].puntiVita > 0)
        {
            printf("| %8d Pallottole |", giocatore[i].puntiVita);
        }
        else
        {
            printf("| %19s |", "Morto!");
        }

    }

    printf("\n");

    //Stampa gittata dei giocatori
    for(int i = 0; i < nGiocatori; i++)
    {
        if(giocatore[i].puntiVita > 0)
        {
            printf("| %9s%s%d |", " ", "Gittata: ", giocatore[i].gittata);
        }
        else
        {
            printf("|%21s|", " ");
        }
    }

    printf("\n");

    //Stampa ruolo dei giocatori
    for(int i = 0; i < nGiocatori; i++)
    {
        if(giocatore[i].ruolo == SCERIFFO || giocatore[i].puntiVita == 0)
        {
            switch(giocatore[i].ruolo)
            {
                case SCERIFFO:
                    strcpy(ruoloStampa, "Sceriffo");
                    break;
                case VICESCERIFFO:
                    strcpy(ruoloStampa, "Vice-Sceriffo");
                    break;
                case FUORILEGGE:
                    strcpy(ruoloStampa, "Fuorilegge");
                    break;
                case RINNEGATO:
                    strcpy(ruoloStampa, "Rinnegato");
                    break;
                default:
                    printf("Errore inaspettato. Chiusura programma...");
                    exit(-1);
            }

            printf("| %19s |", ruoloStampa);
        }
        else
        {
            printf("| %19s |", "Ruolo nascosto");
        }
    }

    printf("\n");

    //Stampa carte in gioco dei giocatori
    for(int i = 0; i < nGiocatori; i++)
    {
        if(giocatore[i].puntiVita > 0)
        {
            printf("| %19s |", "Carte in gioco:");
        }
        else
        {
            printf("|%21s|", " ");
        }

    }

    printf("\n");

    for(int i = 0; i <= maxCarteInGioco(giocatore, nGiocatori); i++)
    {
        for(int j = 0; j < nGiocatori; j++)
        {
            if(giocatore[j].puntiVita > 0)
            {
                if(i == 0 && giocatore[j].inGioco.numeroCarte == 0)
                {
                    printf("| %19s |", "Nessuna");
                }
                else if((giocatore[j].inGioco.numeroCarte - 1) < i)
                {
                    printf("|%21s|", " ");
                }
                else
                {
                    printf("| %19s |", giocatore[j].inGioco.carta[i].nome);
                }
            }
            else
            {
                printf("|%21s|", " ");
            }
        }

        printf("\n");

    }
}

/**Procedura che stampa lo stato corrente dei giocatori (AI)
 * La procedura non restituisce nessun valore
 * Vengono stampati tutti i giocatori con le rispettive statistiche che tutti hanno diritto a vedere
 * @param giocatore: vettore dei giocatori
 * @param nGiocatori: numero totale dei giocatori
 */
void StampaStatoGiocatoriAI(Giocatore* giocatore, int nGiocatori, int* vettoreSospetto)
{
    //Inizializzazione stringa di appoggio per stampa ruolo
    char ruoloStampa[CHARMAXNOME];

    //Stampa andata a capo a video
    printf("\n");

    //Stampa nomi
    for(int i = 0; i < nGiocatori; i++)
    {
        printf("| %d %17s |", i + 1, giocatore[i].nome);
    }

    printf("\n");

    //Stampa punti vita dei giocatori
    for(int i = 0; i < nGiocatori; i++)
    {
        if(giocatore[i].puntiVita > 0)
        {
            printf("| %8d Pallottole |", giocatore[i].puntiVita);
        }
        else
        {
            printf("| %19s |", "Morto!");
        }

    }

    printf("\n");

    //Stampa gittata dei giocatori
    for(int i = 0; i < nGiocatori; i++)
    {
        if(giocatore[i].puntiVita > 0)
        {
            printf("| %9s%s%d |", " ", "Gittata: ", giocatore[i].gittata);
        }
        else
        {
            printf("|%21s|", " ");
        }
    }

    printf("\n");

    //Stampa ruolo dei giocatori
    for(int i = 0; i < nGiocatori; i++)
    {
        switch(giocatore[i].ruolo)
        {
            case SCERIFFO:
                strcpy(ruoloStampa, "Sceriffo");
                break;
            case VICESCERIFFO:
                strcpy(ruoloStampa, "Vice-Sceriffo");
                break;
            case FUORILEGGE:
                strcpy(ruoloStampa, "Fuorilegge");
                break;
            case RINNEGATO:
                strcpy(ruoloStampa, "Rinnegato");
                break;
            default:
                printf("Errore inaspettato. Chiusura programma...");
                exit(-1);
            }

            printf("| %19s |", ruoloStampa);
    }

    printf("\n");

    //Stampa carte in gioco dei giocatori
    for(int i = 0; i < nGiocatori; i++)
    {
        if(giocatore[i].puntiVita > 0)
        {
            printf("| %19s |", "Carte in gioco:");
        }
        else
        {
            printf("|%21s|", " ");
        }

    }

    printf("\n");

    for(int i = 0; i <= maxCarteInGioco(giocatore, nGiocatori); i++)
    {
        for(int j = 0; j < nGiocatori; j++)
        {
            if(giocatore[j].puntiVita > 0)
            {
                if(i == 0 && giocatore[j].inGioco.numeroCarte == 0)
                {
                    printf("| %19s |", "Nessuna");
                }
                else if((giocatore[j].inGioco.numeroCarte - 1) < i)
                {
                    printf("|%21s|", " ");
                }
                else
                {
                    printf("| %19s |", giocatore[j].inGioco.carta[i].nome);
                }
            }
            else
            {
                printf("|%21s|", " ");
            }
        }

        printf("\n");
    }

    //Stampa valore di sospetto dei giocatori
    for(int i = 0; i < nGiocatori; i++)
    {
        if(giocatore[i].puntiVita == 0 || giocatore[i].ruolo == SCERIFFO)
        {
            printf("|%21s|", " ");
        }
        else
        {
            printf("| %7s%s%2d |", " ", "Sospetto: ", vettoreSospetto[i]);
        }
    }

    printf("\n");
}

/**Procedura di stampa stato del giocatore
 * La procedura non restituisce nessun valore
 * La procedura stampa le informazioni necessarie all'utente per giocare il suo turno
 * @param giocatore: vettore dei giocatori
 * @param indice: indice del giocatore corrente
 */
void StampaStatoGiocatore(Giocatore* giocatore, int indice)
{
    //Stampa nome
    printf("\n\n%d): %s, ", indice + 1, giocatore[indice].nome);

    //Stampa ruolo
    switch(giocatore[indice].ruolo)
    {
        case 0:
            printf("Sceriffo");
            break;
        case 1:
            printf("Vice-Sceriffo");
            break;
        case 2:
            printf("Fuorilegge");
            break;
        case 3:
            printf("Rinnegato");
            break;
        default:
            printf("Errore inaspettato");
            break;

    }

    //Stampa punti vita
    printf(" (%d Pallottole)", giocatore[indice].puntiVita);

    //Stampa carte in mano
    printf("\nCarte in mano: %d", giocatore[indice].mano.numeroCarte);

    for(int j = 0; j < giocatore[indice].mano.numeroCarte; j++)
    {
        printf("\n%s, ", giocatore[indice].mano.carta[j].nome);

        switch (giocatore[indice].mano.carta[j].tipo)
        {
            case ISTANTANEA:
                printf("Istantanea");
                break;
            case ISTANTANEA_SPECIAL:
                printf("Istantanea Special");
                break;
            case ARMA:
                printf("Arma");
                break;
            case EFFETTO:
                printf("Effetto");
                break;
            default:
                printf("Errore inaspettato, chiusura programma...");
                exit(-1);
        }
    }
}

/**Procedura di stampa menù
 * La procedura stampa il menù contenente le azioni effettuabili in gioco
 * La procedura non restituisce nessun valore
 */
void stampaMenu()
{
    printf("\n\nScegli la tua mossa:\n"
           "(1) Gioca una carta\n"
           "(2) Passa il turno\n"
           "(3) Chiudi il gioco\n\n");
}

/**Procedura che stampa le distanza dagli altri giocatori
 * La procedura non restituisce valori
 * Stampa le distanze tra il giocatore "indice" e tutti gli altri
 * @param giocatore: vettore dei giocatori
 * @param nGiocatori: numero dei giocatori
 * @param nGiocatoriVivi: numero dei giocatori vivi
 * @param indice: indice del giocatore che sta giocando il turno corrente
 */
void stampaDistanze(Giocatore* giocatore, int nGiocatori, int nGiocatoriVivi, int indice)
{
    //Inizializzazione vettore contenente le distanze
    int* vettoreDistanze = NULL;

    //Assegnazione distanze calcolate dalla funzione apposita
    vettoreDistanze = calcolaDistanze(giocatore, nGiocatoriVivi, indice);

    //Stampa riga di separazione
    for(int i = 0; i < nGiocatori; i++)
    {
        printf("|%21s|", " ");
    }

    printf("\n");

    //Stampa distanze
    for(int i = 0; i < nGiocatoriVivi; i++)
    {
        if(vettoreDistanze[i] == 0)
        {
            printf("|%21s|", "Tu");
        }
        else
        {
            printf("|%20s%d|","Distanza: ", vettoreDistanze[i]);
        }
    }

    //Stampa barre vuote dei giocatori morti
    for(int i = (nGiocatori - (nGiocatori - nGiocatoriVivi)); i < nGiocatori; i++)
    {
        printf("|%21s|", " ");
    }

    //Liberamento della memoria allocata dinamicamente
    free(vettoreDistanze);
}

/**Procedura che stampa le distanza dagli altri giocatori (AI)
 * La procedura non restituisce valori
 * Stampa le distanze tra il giocatore "indice" e tutti gli altri
 * @param giocatore: vettore dei giocatori
 * @param nGiocatori: numero dei giocatori
 * @param nGiocatoriVivi: numero dei giocatori vivi
 * @param indice: indice del giocatore che sta giocando il turno corrente
 */
void stampaDistanzeAI(Giocatore* giocatore, int nGiocatori, int nGiocatoriVivi, int indice)
{
    //Inizializzazione vettore contenente le distanze
    int* vettoreDistanze = NULL;

    //Assegnazione distanze calcolate dalla funzione apposita
    vettoreDistanze = calcolaDistanze(giocatore, nGiocatoriVivi, indice);

    //Stampa riga di separazione
    for(int i = 0; i < nGiocatori; i++)
    {
        printf("|%21s|", " ");
    }

    printf("\n");

    //Stampa distanze
    for(int i = 0; i < nGiocatoriVivi; i++)
    {
        if(vettoreDistanze[i] == 0)
        {
            printf("| %19s |", "Bot attuale");
        }
        else
        {
            printf("| %18s%d |","Distanza: ", vettoreDistanze[i]);
        }
    }

    //Stampa barre vuote dei giocatori morti
    for(int i = (nGiocatori - (nGiocatori - nGiocatoriVivi)); i < nGiocatori; i++)
    {
        printf("|%21s|", " ");
    }

    //Liberamento della memoria allocata dinamicamente
    free(vettoreDistanze);
}


/**Procedura di stampa logo del gioco
 * La procedura non restituisce nessun valore
 * Stampa a video il logo del gioco
 */
void StampaLogo()
{
    printf("Benvenuto su\n"
           "\n"
           "\n"
           "          ██▓▄▄▄▄▄▄\n"
           "          █      ▀▀▀██▄   ████▓▄▄▄▄▄▄\n"
           "         █▌            █  █          ████▀▀▀████▄▄▄▄▄▄▄▄▄ \n"
           "         ▓▌           ▐█ ▓▌          ███       ▓█▌      █▄▓█▀▀▀█████▄▄      \n"
           "         █             █▐█           ███       ██▌      ██           █ ███████\n"
           "         ██    ▓▓▄    █▌ █           ██▌       ██      ██▌          ▓▌ █▌   ██\n"
           "          █    ▓█▌    ▓▒ █▌   ▓    ▓▓██▄▄      █▌      ██           █  █    █▌\n"
           "         █▌    █▀     █  █   ██    █  ▐█▒      █▌    ███▌    ▄▄     █ █▌    █\n"
           "        ▐█         ▄▓█  ▓▌  ▐██    █   █   ▌   █     █▐█    ███    ▓▌ █     █\n"
           "         █    ▄▄    ██ ██   ▀▀▀    █  █▌  ▐█   █    █▌ █    ███    █  █    ▓▌\n"
           "        █▌    ██     █▐█           █  █    █   ▌   ▐█ █▌    █▀▀▀▀█████▌    █\n"
           "      ██▀     █▌    ██▓▌   ██▓     █  █   ██▌       █ █    █▌      ███▌   █▌\n"
           "      █            ▐██     ███     █ █▌  ▐██▌      █▌ █    █       █ █▌   █\n"
           "      █             █▌     ██      ▓█      █▌     ▐█ █▌    ██▌   ▓▓█ █▌  █\n"
           "     █▌            ▓█      █       ▓▌      █▌     █  █     ▀▀    █   ██ ██\n"
           "     █           ▄███      █       █      ██▌     █  ▌          ██  ▄████\n"
           "     ▀█████▓▓▓▓██▀ ▓▌      ▌      ▓▌     ▐██▌     █ █▌          █▌ ██   ▓█\n"
           "                   ▀▀▀▀▀▀█████▓▓▄▄▓▒▄▄    ██▌     █ ██          █  █▒   █▌\n"
           "                                     ▀▀▀▀▀▀ ▀██████   █▓▄       █  █   ▐█\n"
           "                                                       ▀▀▀▀▀▀▀██▌  █▄▄▄▓█\n"
           "    \n"
           "");
}
