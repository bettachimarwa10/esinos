#include <stdlib.h>
#include "ordonnanceur.h"

/* =========================================
   AJOUTER UN SEGMENT AU DIAGRAMME
========================================= */

static int ajouterSegment(Resultat *r, int pid, int debut, int fin)
{
    if (r->nbSegments > 0 &&
        r->segments[r->nbSegments - 1].pid == pid &&
        r->segments[r->nbSegments - 1].fin == debut) {

        r->segments[r->nbSegments - 1].fin = fin;
        return 1;
    }

    Segment *temp = realloc(
        r->segments,
        (r->nbSegments + 1) * sizeof(Segment)
    );

    if (temp == NULL) return 0;

    r->segments = temp;
    r->segments[r->nbSegments].pid = pid;
    r->segments[r->nbSegments].debut = debut;
    r->segments[r->nbSegments].fin = fin;

    r->nbSegments++;

    return 1;
}
/* librer le resultat apres utilistaion */

  void libererResultat(Resultat *r)
{
    free(r->segments);
    r->segments = NULL;
    r->nbSegments = 0;
}
/* initialiser les donnes avant chaque algorithmes */

static void initialiser(Resultat *r)
{
    libererResultat(r);

    for (int i = 0; i < MAX_PROCESSUS; i++)
        r->fin[i] = 0;
}

/* =========================================
   1. FCFS     Ordre de saisie
========================================= */

int FCFS(Processus p[], int n, Resultat *r)
{
    if (n <= 0 || n > MAX_PROCESSUS)
        return 0;

    initialiser(r);
    int temps = 0;

    for (int i = 0; i < n; i++) {

        if (!ajouterSegment(r, p[i].pid, temps,
                            temps + p[i].rafale)) {
            libererResultat(r);
            return 0;
        }

        temps += p[i].rafale;
        r->fin[i] = temps;
    }

    return 1;
}

/* =========================================
   2. SJF (NON PREEMPTIF)
========================================= */

int SJF(Processus p[], int n, Resultat *r)
{
    if (n <= 0 || n > MAX_PROCESSUS)
        return 0;

    initialiser(r);

    Processus copie[MAX_PROCESSUS];
    int indices[MAX_PROCESSUS];

    // Copier les processus
    for (int i = 0; i < n; i++) {
        copie[i] = p[i];
        indices[i] = i;
    }

    // Tri par rafale croissante
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {

            if (copie[j].rafale < copie[i].rafale) {
                Processus temp = copie[i];
                copie[i] = copie[j];
                copie[j] = temp;

                int tempIndice = indices[i];
                indices[i] = indices[j];
                indices[j] = tempIndice;
            } }    }

    int temps = 0;

    // Execution des processus
    for (int i = 0; i < n; i++) {

        if (!ajouterSegment(r, copie[i].pid,
                            temps, temps + copie[i].rafale)) {
            libererResultat(r);
            return 0;
        }

        temps += copie[i].rafale;
        r->fin[indices[i]] = temps;
    }

    return 1;
}
/* =========================================
   3. ROUND ROBIN
========================================= */

int RR(Processus p[], int n, int quantum, Resultat *r)
{
    if (n <= 0 || n > MAX_PROCESSUS || quantum <= 0)
        return 0;

    initialiser(r);

    int restant[MAX_PROCESSUS];
    int file[MAX_PROCESSUS + 1];

    int debutFile = 0, finFile = 0, tailleFile = 0;
    int temps = 0;

    // Initialiser les processus et la file
    for (int i = 0; i < n; i++) {
        restant[i] = p[i].rafale;
        file[finFile] = i;
        finFile = (finFile + 1) % (MAX_PROCESSUS + 1);
        tailleFile++;
    }

    // Execution Round Robin
    while (tailleFile > 0) {

        int indice = file[debutFile];
        debutFile = (debutFile + 1) % (MAX_PROCESSUS + 1);
        tailleFile--;

        int duree = (restant[indice] < quantum)
                    ? restant[indice] : quantum;

        if (!ajouterSegment(r, p[indice].pid, temps, temps + duree)) {
            libererResultat(r);
            return 0;
        }

        temps += duree;
        restant[indice] -= duree;

        if (restant[indice] > 0) {
            file[finFile] = indice;
            finFile = (finFile + 1) % (MAX_PROCESSUS + 1);
            tailleFile++;
        } else {
            r->fin[indice] = temps;
        }
    }return 1;}

/* =========================================
   4. PRIORITY NON PREEMPTIF
========================================= */

int PRIORITE(Processus p[], int n, Resultat *r)
{
    if (n <= 0 || n > MAX_PROCESSUS)
        return 0;

    initialiser(r);

    Processus copie[MAX_PROCESSUS];
    int indices[MAX_PROCESSUS];

    // Copier les processus
    for (int i = 0; i < n; i++) {
        copie[i] = p[i];
        indices[i] = i;
    }

    // Tri par priorite croissante
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {

            if (copie[j].priorite < copie[i].priorite) {
                Processus temp = copie[i];
                copie[i] = copie[j];
                copie[j] = temp;

                int tempIndice = indices[i];
                indices[i] = indices[j];
                indices[j] = tempIndice;
            }
        }
    }

    int temps = 0;

    // Execution des processus
    for (int i = 0; i < n; i++) {

        if (!ajouterSegment(r, copie[i].pid,
                            temps, temps + copie[i].rafale)) {
            libererResultat(r);
            return 0;
        }

        temps += copie[i].rafale;
        r->fin[indices[i]] = temps;
    }

    return 1;
}
