#include <string.h>
#include "memoire.h"

/* INITIALISER LES FRAMES */

void initialiserFrames(Frame frames[], int nbFrames)
{
    for (int i = 0; i < nbFrames; i++) {
        frames[i].numeroPage = -1;
        frames[i].occupe = 0;
    }
}

/* CHERCHER UNE PAGE */

static int chercherPage(Frame frames[], int nbFrames, int page)
{
    for (int i = 0; i < nbFrames; i++) {
        if (frames[i].occupe &&
            frames[i].numeroPage == page)
            return i;
    }

    return -1;
}

/* CHERCHER UNE FRAME LIBRE */

static int chercherFrameLibre(Frame frames[], int nbFrames)
{
    for (int i = 0; i < nbFrames; i++) {
        if (!frames[i].occupe)
            return i;
    }

    return -1;
}

/* ENREGISTRER L'ETAT DES FRAMES */

static void enregistrerEtat(ResultatMemoire *r, int indice,
                            Frame frames[])
{
    for (int j = 0; j < r->nbFrames; j++) {
        r->etats[indice][j] = frames[j].occupe?frames[j].numeroPage : -1;
    }
}

/* INITIALISER UN RESULTAT */

static void initialiserResultat(ResultatMemoire *r,
                                int pages[], int n, int nbFrames)
{
    memset(r, 0, sizeof(ResultatMemoire));

    r->n = n;
    r->nbFrames = nbFrames;

    for (int i = 0; i < n; i++)
        r->pages[i] = pages[i];
}
/* ------------------VERIFIER LES PARAMETRES-------------------------- */

static int parametresValides(int pages[], int n, int nbFrames)
{
    if (pages == NULL || n <= 0 || n > MAX_REFERENCES)
        return 0;

    if (nbFrames <= 0 || nbFrames > MAX_FRAMES)
        return 0;

    for (int i = 0; i < n; i++) {
        if (pages[i] < 0)
            return 0;
    }

    return 1;
}



/* ------------------ TRADUCTION LOGIQUE / PHYSIQUE ------------------ */


int traduireAdresse(int adresseLogique, Frame frames[], int nbFrames, ResultatAdresse *r)
{
    if (adresseLogique < 0 || frames == NULL ||
        r == NULL || nbFrames <= 0 || nbFrames > MAX_FRAMES)
        return 0;

    r->numeroPage = adresseLogique / TAILLE_PAGE;
    r->offset = adresseLogique % TAILLE_PAGE;

    int frame = chercherPage(frames, nbFrames, r->numeroPage);

    r->pageFault = 0;

    if (frame == -1) {
        r->pageFault = 1;
        frame = chercherFrameLibre(frames, nbFrames);

        if (frame == -1) {
            r->numeroFrame = -1;
            r->adressePhysique = -1;
            return 1;
        }

        frames[frame].numeroPage = r->numeroPage;
        frames[frame].occupe = 1;
    }

    r->numeroFrame = frame;
    r->adressePhysique = frame * TAILLE_PAGE + r->offset;

    return 1;
}

   

/* ------------------ FIFO ------------------ */

int simulerFIFO(int pages[], int n, int nbFrames,
                ResultatMemoire *r)
{
    if (!parametresValides(pages, n, nbFrames) || r == NULL)
        return 0;

    initialiserResultat(r, pages, n, nbFrames);

    Frame frames[MAX_FRAMES];
    int prochainRemplacement = 0;

    initialiserFrames(frames, nbFrames);

    for (int i = 0; i < n; i++) {
        int page = pages[i];
        int frame = chercherPage(frames, nbFrames, page);

        if (frame != -1) {
            r->hit[i] = 1;
        } else {
            r->hit[i] = 0;
            r->defauts++;

            frame = chercherFrameLibre(frames, nbFrames);

            if (frame == -1) {
                frame = prochainRemplacement;
                prochainRemplacement =
                    (prochainRemplacement + 1) % nbFrames;
            }

            frames[frame].numeroPage = page;
            frames[frame].occupe = 1;
        }

        enregistrerEtat(r, i, frames);
    }

    return 1;
}


/* ------------------ LRU ------------------ */

int simulerLRU(int pages[], int n, int nbFrames, ResultatMemoire *r)
{
    if (!parametresValides(pages, n, nbFrames) || r == NULL)
        return 0;

    initialiserResultat(r, pages, n, nbFrames);

    Frame frames[MAX_FRAMES];
    int dernierUsage[MAX_FRAMES];
    int temps = 0;

    initialiserFrames(frames, nbFrames);

    for (int i = 0; i < nbFrames; i++)
        dernierUsage[i] = -1;

    for (int i = 0; i < n; i++) {
        int page = pages[i];
        int frame = chercherPage(frames, nbFrames, page);

        temps++;

        if (frame != -1) {
            r->hit[i] = 1;
        } else {
            r->hit[i] = 0;
            r->defauts++;

            frame = chercherFrameLibre(frames, nbFrames);

            if (frame == -1) {
                frame = 0;

                for (int j = 1; j < nbFrames; j++) {
                    if (dernierUsage[j] < dernierUsage[frame])
                        frame = j;
                }
            }

            frames[frame].numeroPage = page;
            frames[frame].occupe = 1;
        }

        dernierUsage[frame] = temps;
        enregistrerEtat(r, i, frames);
    }

    return 1;
}

/* ------------------ OPTIMAL ------------------ */

int simulerOptimal(int pages[], int n, int nbFrames,
                   ResultatMemoire *r)
{
    if (!parametresValides(pages, n, nbFrames) || r == NULL)
        return 0;

    initialiserResultat(r, pages, n, nbFrames);

    Frame frames[MAX_FRAMES];
    initialiserFrames(frames, nbFrames);

    for (int i = 0; i < n; i++) {
        int page = pages[i];
        int frame = chercherPage(frames, nbFrames, page);

        if (frame != -1) {
            r->hit[i] = 1;
        } else {
            r->hit[i] = 0;
            r->defauts++;

            frame = chercherFrameLibre(frames, nbFrames);

            if (frame == -1) {
                int prochaineUtilisation[MAX_FRAMES];

                for (int j = 0; j < nbFrames; j++) {
                    prochaineUtilisation[j] = n + 1;

                    for (int k = i + 1; k < n; k++) {
                        if (pages[k] == frames[j].numeroPage) {
                            prochaineUtilisation[j] = k;
                            break;
                        }
                    }
                }

                frame = 0;

                for (int j = 1; j < nbFrames; j++) {
                    if (prochaineUtilisation[j] >
                        prochaineUtilisation[frame])
                        frame = j;
                }
            }

            frames[frame].numeroPage = page;
            frames[frame].occupe = 1;
        }

        enregistrerEtat(r, i, frames);
    }

    return 1;
}



/* ------------------ SIMULATION DU TLB ------------------ */

int simulerTLB(int pages[], int n, ResultatTLB *r)
{
    if (pages == NULL || r == NULL ||
        n <= 0 || n > MAX_REFERENCES)
        return 0;

    memset(r, 0, sizeof(ResultatTLB));

    int tlb[TAILLE_TLB];
    int prochain = 0;

    for (int i = 0; i < TAILLE_TLB; i++)
        tlb[i] = -1;

    r->n = n;

    for (int i = 0; i < n; i++) {
        int trouve = 0;

        if (pages[i] < 0)
            return 0;

        for (int j = 0; j < TAILLE_TLB; j++) {
            if (tlb[j] == pages[i]) {
                trouve = 1;
                break;
            }
        }

        r->hit[i] = trouve;

        if (trouve) {
            r->hits++;
        } else {
            r->misses++;
            tlb[prochain] = pages[i];
            prochain = (prochain + 1) % TAILLE_TLB;111
            
        }
    }

    return 1;
}

/* ------------------ CALCUL DE L'EAT ------------------ */
double calculerEAT(double tauxHit, double tempsTLB,
                   double tempsMemoire)
{
    if (tauxHit < 0 || tauxHit > 100 ||
        tempsTLB < 0 || tempsMemoire < 0)
        return -1;

    return (tauxHit / 100.0) * (tempsTLB + tempsMemoire)
         + ((100.0 - tauxHit) / 100.0)
         * (tempsTLB + 2.0 * tempsMemoire);
}