
#include <stdio.h>
#include <stdlib.h>
#include "fichiers.h"
#include <string.h>

#include "processus.h"
#include "ordonnanceur.h"
#include "memoire.h"

/* =========================================
   VARIABLES DE LA MEMOIRE
========================================= */

static Frame ram[MAX_FRAMES];
static int nbFramesActuel = 3;

/* =========================================
   OUTILS DE SAISIE
========================================= */

static int lireEntier(const char *message, int *valeur)
{
    printf("%s", message);

    if (scanf("%d", valeur) != 1) {
        printf("\nSaisie invalide.\n");

        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }

        return 0;
    }

    return 1;
}

/* =========================================
   AFFICHER LES PROCESSUS
========================================= */

static void afficherProcessus(Processus p[], int n)
{
    printf("\n========== LISTE DES PROCESSUS ==========\n");

    if (n <= 0) {
        printf("Aucun processus disponible.\n");
        return;
    }

    printf("\nPID\tDuree\tPriorite\n");

    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\n",
               p[i].pid,
               p[i].rafale,
               p[i].priorite);
    }
}

/* =========================================
   AFFICHER LE DIAGRAMME DE GANTT
========================================= */

static void afficherGantt(Segment segments[], int nbSegments)
{
    if (nbSegments <= 0) {
        printf("\nAucun segment a afficher.\n");
        return;
    }

    int largeur[nbSegments];

    for (int i = 0; i < nbSegments; i++) {
        char texte[30];

        snprintf(texte, sizeof(texte), " P%d ",
                 segments[i].pid);

        largeur[i] = (int)strlen(texte);

        if (largeur[i] < 5)
            largeur[i] = 5;
    }

    printf("\n========== DIAGRAMME DE GANTT ==========\n\n");

    /* Bordure superieure */
    for (int i = 0; i < nbSegments; i++) {
        printf("+");

        for (int j = 0; j < largeur[i]; j++)
            printf("-");
    }

    printf("+\n");

    /* Noms des processus */
    for (int i = 0; i < nbSegments; i++) {
        int espace = largeur[i] - 3;

        printf("| P%d", segments[i].pid);

        for (int j = 0; j < espace; j++)
            printf(" ");
    }

    printf("|\n");

    /* Bordure inferieure */
    for (int i = 0; i < nbSegments; i++) {
        printf("+");

        for (int j = 0; j < largeur[i]; j++)
            printf("-");
    }

    printf("+\n");

    /* Temps */
    printf("%d", segments[0].debut);

    for (int i = 0; i < nbSegments; i++) {
        for (int j = 0; j < largeur[i] - 1; j++)
            printf(" ");

        printf("%d", segments[i].fin);
    }

    printf("\n");
}

/* =========================================
   AFFICHER LES RESULTATS D'ORDONNANCEMENT
========================================= */

static void afficherResultats(Processus p[], int n, Resultat *r)
{
    if (n <= 0)
        return;

    double totalAttente = 0;
    double totalSejour = 0;

    printf("\n========== RESULTATS ==========\n");

    printf("\nPID\tFin\tAttente\tSejour\n");

    for (int i = 0; i < n; i++) {
        int attente = r->fin[i] - p[i].rafale;
        int sejour = r->fin[i];

        if (attente < 0)
            attente = 0;

        printf("P%d\t%d\t%d\t%d\n",
               p[i].pid,
               r->fin[i],
               attente,
               sejour);

        totalAttente += attente;
        totalSejour += sejour;
    }

    printf("\nTemps moyen d'attente : %.2f\n",
           totalAttente / n);

    printf("Temps moyen de sejour : %.2f\n",
           totalSejour / n);
}
/* =========================================
   EXECUTER UN ALGORITHME
========================================= */

static void afficherExecution(
    int succes,
    Processus p[],
    int n,
    Resultat *r)
{
    if (!succes) {
        printf("\nErreur pendant le calcul.\n");
        return;
    }

    afficherGantt(r->segments, r->nbSegments);
    afficherResultats(p, n, r);

    libererResultat(r);
}

/* =========================================
   MENU GESTION DES PROCESSUS
========================================= */

void menuProcessus(void)
{
    int choix;

    do {
        printf("\n========== GESTION DES PROCESSUS ==========\n");
        printf("1. Ajouter des processus\n");
        printf("2. Algorithme FCFS\n");
        printf("3. Algorithme SJF\n");
        printf("4. Algorithme Round Robin\n");
        printf("5. Algorithme Priority\n");
        printf("6. Retour au menu principal\n");

        if (!lireEntier("\nVotre choix : ", &choix))
            continue;

        switch (choix) {

            case 1:
                ajouterProcessus();
                break;

            case 2: {
                Resultat r = {0};

                afficherExecution(
                    FCFS(processus, nombreProcessus, &r),
                    processus, nombreProcessus, &r
                );
                break;
            }

            case 3: {
                Resultat r = {0};

                afficherExecution(
                    SJF(processus, nombreProcessus, &r),
                    processus, nombreProcessus, &r
                );
                break;
            }

            case 4: {
                int quantum;

                if (nombreProcessus == 0) {
                    printf("\nAjoutez d'abord des processus.\n");
                    break;
                }

                if (!lireEntier("\nEntrez le quantum : ", &quantum))
                    break;

                if (quantum <= 0) {
                    printf("\nQuantum invalide.\n");
                    break;
                }

                Resultat r = {0};

                afficherExecution(
                    RR(processus, nombreProcessus, quantum, &r),
                    processus, nombreProcessus, &r
                );
                break;
            }

            case 5: {
                Resultat r = {0};

                afficherExecution(
                    PRIORITE(processus, nombreProcessus, &r),
                    processus, nombreProcessus, &r
                );
                break;
            }
            case 8:
                printf("\nRetour au menu principal...\n");
                break;

            default:
                printf("\nChoix invalide.\n");
        }

    } while (choix != 8);
}

/* =========================================
   CONFIGURER LA MEMOIRE
========================================= */

static void configurerMemoire(void)
{
    int choix;

    printf("\n========== CONFIGURER LA MEMOIRE ==========\n");
    printf("1. 3 frames\n");
    printf("2. 5 frames\n");
    printf("3. 10 frames\n");

    if (!lireEntier("\nVotre choix : ", &choix))
        return;

    switch (choix) {
        case 1:
            nbFramesActuel = 3;
            break;

        case 2:
            nbFramesActuel = 5;
            break;

        case 3:
            nbFramesActuel = 10;
            break;

        default:
            printf("\nChoix invalide.\n");
            return;
    }

    initialiserFrames(ram, nbFramesActuel);

    printf("\nMemoire configuree avec %d frames.\n",
           nbFramesActuel);
}

/* =========================================
   AFFICHER L'ETAT DE LA RAM
========================================= */

static void afficherRAM(void)
{
    printf("\n========== ETAT DE LA RAM ==========\n");

    for (int i = 0; i < nbFramesActuel; i++) {
        printf("Frame %d : ", i);

        if (ram[i].occupe)
            printf("Page %d\n", ram[i].numeroPage);
        else
            printf("Libre\n");
    }
}

/* =========================================
   TRADUIRE UNE ADRESSE LOGIQUE
========================================= */

static void afficherTraduction(void)
{
    int adresse;
    ResultatAdresse r;

    if (!lireEntier("\nEntrez l'adresse logique : ", &adresse))
        return;

    if (!traduireAdresse(adresse, ram, nbFramesActuel, &r)) {
        printf("\nErreur de traduction.\n");
        return;
    }

    printf("\n========== TRADUCTION D'ADRESSE ==========\n");

    printf("Adresse logique : %d\n", adresse);
    printf("Numero de page : %d\n", r.numeroPage);
    printf("Offset : %d\n", r.offset);

    if (r.pageFault)
        printf("Defaut de page : OUI\n");
    else
        printf("Defaut de page : NON\n");

    if (r.numeroFrame == -1) {
        printf("Aucune frame libre disponible.\n");
    } else {
        printf("Numero de frame : %d\n", r.numeroFrame);
        printf("Adresse physique : %d\n", r.adressePhysique);
    }
}

/* =========================================
   SAISIR LES REFERENCES DE PAGES
========================================= */

static int saisirReferences(int pages[], int *n)
{
    if (!lireEntier("\nNombre de references : ", n))
        return 0;

    if (*n <= 0 || *n > MAX_REFERENCES) {
        printf("\nNombre de references invalide.\n");
        return 0;
    }

    for (int i = 0; i < *n; i++) {
        char message[80];

        snprintf(message, sizeof(message),
                 "Page %d : ", i + 1);

        if (!lireEntier(message, &pages[i]))
            return 0;

        if (pages[i] < 0) {
            printf("\nNumero de page invalide.\n");
            return 0;
        }
    }

    return 1;
}

/* =========================================
   AFFICHER LE RESULTAT FIFO / LRU / OPTIMAL
========================================= */

static void afficherResultatMemoire(ResultatMemoire *r)
{
    printf("\n========== SIMULATION DES PAGES ==========\n");

    printf("\nReference :\t");

    for (int i = 0; i < r->n; i++)
        printf("%d\t", r->pages[i]);

    printf("\nResultat :\t");

    for (int i = 0; i < r->n; i++) {
        if (r->hit[i])
            printf("Hit\t");
        else
            printf("Defaut\t");
    }

    printf("\n");

    for (int j = 0; j < r->nbFrames; j++) {
        printf("Frame %d :\t", j);

        for (int i = 0; i < r->n; i++) {
            if (r->etats[i][j] == -1)
                printf("-\t");
            else
                printf("%d\t", r->etats[i][j]);
        }

        printf("\n");
    }

    printf("\nNombre total de defauts de page : %d\n",
           r->defauts);

    printf("Nombre total de hits : %d\n",
           r->n - r->defauts);
}

/* =========================================
   EXECUTER FIFO / LRU / OPTIMAL
========================================= */

static void executerSimulation(int algorithme)
{
    int pages[MAX_REFERENCES];
    int n;

    if (!saisirReferences(pages, &n))
        return;

    ResultatMemoire r;

    int succes = 0;

    switch (algorithme) {
        case 1:
            succes = simulerFIFO(pages, n, nbFramesActuel, &r);
            break;

        case 2:
            succes = simulerLRU(pages, n, nbFramesActuel, &r);
            break;

        case 3:
            succes = simulerOptimal(pages, n, nbFramesActuel, &r);
            break;
    }

    if (!succes) {
        printf("\nErreur pendant la simulation.\n");
        return;
    }

    afficherResultatMemoire(&r);
}

/* =========================================
   AFFICHER LE TLB
========================================= */

static void afficherTLB(void)
{
    int pages[MAX_REFERENCES];
    int n;

    if (!saisirReferences(pages, &n))
        return;

    ResultatTLB r;

    if (!simulerTLB(pages, n, &r)) {
        printf("\nErreur pendant la simulation du TLB.\n");
        return;
    }

    printf("\n========== ETAT DU TLB ==========\n");

    printf("\nReference :\t");

    for (int i = 0; i < r.n; i++)
        printf("%d\t", pages[i]);

    printf("\nResultat :\t");

    for (int i = 0; i < r.n; i++)
        printf("%s\t", r.hit[i] ? "Hit" : "Miss");

    printf("\n");

    printf("\nNombre de hits : %d\n", r.hits);
    printf("Nombre de misses : %d\n", r.misses);

    printf("Taux de hit : %.2f %%\n",
           (double)r.hits / r.n * 100.0);
}

/* =========================================
   CALCULER EAT
========================================= */

static void afficherEAT(void)
{
    double tauxHit;
    double tempsTLB;
    double tempsMemoire;

    printf("\n========== CALCUL DE L'EAT ==========\n");

    printf("Entrez le taux de hit (en %%) : ");

    if (scanf("%lf", &tauxHit) != 1) {
        printf("\nSaisie invalide.\n");
        return;
    }

    printf("Temps d'acces TLB : ");

    if (scanf("%lf", &tempsTLB) != 1) {
        printf("\nSaisie invalide.\n");
        return;
    }

    printf("Temps d'acces memoire : ");

    if (scanf("%lf", &tempsMemoire) != 1) {
        printf("\nSaisie invalide.\n");
        return;
    }

    double resultat = calculerEAT(
        tauxHit, tempsTLB, tempsMemoire
    );

    if (resultat < 0) {
        printf("\nParametres invalides.\n");
        return;
    }

    printf("\nTemps d'acces effectif (EAT) : %.2f\n",
           resultat);
}

/* =========================================
   MENU GESTION DE LA MEMOIRE
========================================= */

void menuMemoire(void)
{
    int choix;

    do {
        printf("\n========================================\n");
        printf("        GESTION DE LA MEMOIRE\n\n");

        printf("1. Configurer la memoire\n");
        printf("2. Afficher l'etat de la RAM\n");
        printf("3. Traduire une adresse logique\n");
        printf("4. Simuler FIFO\n");
        printf("5. Simuler LRU\n");
        printf("6. Simuler Optimal\n");
        printf("7. Afficher le TLB\n");
        printf("8. Calculer EAT\n");
        printf("9. Retour au menu principal\n");

        if (!lireEntier("\nVotre choix : ", &choix))
            continue;

        switch (choix) {
            case 1:
                configurerMemoire();
                break;

            case 2:
                afficherRAM();
                break;

            case 3:
                afficherTraduction();
                break;

            case 4:
                executerSimulation(1);
                break;

            case 5:
                executerSimulation(2);
                break;

            case 6:
                executerSimulation(3);
                break;

            case 7:
                afficherTLB();
                break;

            case 8:
                afficherEAT();
                break;

            case 9                printf("\nRetour au menu principal...\n");
                break;

            default:
                printf("\nChoix invalide.\n");
        }

    } while (choix != 9);
}

/* =========================================
   MENU SYSTEME DE FICHIERS
========================================= 

/* =========================================
   PROGRAMME PRINCIPAL
========================================= */

int main(void)
{
    int choix;

    initialiserFrames(ram, nbFramesActuel);

    do {
        printf("\n========================================\n");
        printf("             ESINOS - MINI OS\n");
        printf("========================================\n");

        printf("1. Gestion des processus\n");
        printf("2. Gestion de la memoire\n");
        printf("3. Systeme de fichiers (Bonus)\n");
        printf("4. Quitter\n");

        if (!lireEntier("\nVotre choix : ", &choix))
            continue;

        switch (choix) {
            case 1:
                menuProcessus();
                break;

            case 2:
                menuMemoire();
                break;

            case 3:
                menuFichiers();
                break;

            case 4:
                printf("\nFermeture de ESINOS. Au revoir !\n");
                break;

            default:
                printf("\nChoix invalide.\n");
        }

    } while (choix != 4);

    return 0;
}
