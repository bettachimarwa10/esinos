#ifndef ORDONNANCEUR_H
#define ORDONNANCEUR_H

#define MAX_PROCESSUS 20

typedef struct {
    int pid, arrivee, rafale, priorite;
} Processus;

void FCFS(Processus p[], int n);
void SJF(Processus p[], int n);
void RR(Processus p[], int n, int quantum);
void PRIORITE(Processus p[], int n);

#endif