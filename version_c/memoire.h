#ifndef MEMOIRE_H
#define MEMOIRE_H

/* =========================================
   CONSTANTES
========================================= */

#define MAX_FRAMES 10
#define MAX_REFERENCES 100
#define TAILLE_PAGE 100
#define TAILLE_TLB 4

/* =========================================
   STRUCTURE FRAME
========================================= */

typedef struct {
    int numeroPage;
    int occupe;
} Frame;

/* =========================================
   RESULTAT DES ALGORITHMES DE REMPLACEMENT
========================================= */

typedef struct {
    int pages[MAX_REFERENCES];
    int etats[MAX_REFERENCES][MAX_FRAMES];
    int hit[MAX_REFERENCES];
    int defauts;
    int n;
    int nbFrames;
} ResultatMemoire;

/* =========================================
   RESULTAT DE TRADUCTION D'ADRESSE
========================================= */

typedef struct {
    int numeroPage;
    int offset;
    int numeroFrame;
    int adressePhysique;
    int pageFault;
} ResultatAdresse;

/* =========================================
   RESULTAT DU TLB
========================================= */

typedef struct {
    int hit[MAX_REFERENCES];
    int hits;
    int misses;
    int n;
} ResultatTLB;

/* =========================================
   FONCTIONS DE GESTION MEMOIRE
========================================= */

void initialiserFrames(Frame frames[], int nbFrames);

int traduireAdresse(int adresseLogique,Frame frames[],int nbFrames,ResultatAdresse *r);

int simulerFIFO(int pages[], int n, int nbFrames,ResultatMemoire *r);

int simulerLRU(int pages[], int n, int nbFrames,ResultatMemoire *r);

int simulerOptimal(int pages[], int n, int nbFrames,ResultatMemoire *r);

int simulerTLB(int pages[], int n, ResultatTLB *r);

double calculerEAT(double tauxHit,double tempsTLB,double tempsMemoire);

#endif
