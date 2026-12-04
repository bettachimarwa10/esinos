
#ifndef ORDONNANCEUR_H
#define ORDONNANCEUR_H

#include "processus.h"

/* =========================================
   STRUCTURE DU DIAGRAMME DE GANTT
========================================= */

typedef struct {
    int pid;
    int debut;
    int fin;
} Segment;

typedef struct {
    Segment *segments;
    int nbSegments;
    int fin[MAX_PROCESSUS];
} Resultat;

int FCFS(Processus p[], int n, Resultat *r);
int SJF(Processus p[], int n, Resultat *r);
int RR(Processus p[], int n, int quantum, Resultat *r);
int PRIORITE(Processus p[], int n, Resultat *r);

void libererResultat(Resultat *r);

#endif
