#ifndef PROCESSUS_H
#define PROCESSUS_H

#define MAX_PROCESSUS 10

typedef struct {
    int pid;
    int rafale;
    int priorite;
} Processus;

extern Processus processus[MAX_PROCESSUS];
extern int nombreProcessus;

void ajouterProcessus(void);
 
#endif 