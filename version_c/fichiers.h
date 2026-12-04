
#ifndef FICHIERS_H
#define FICHIERS_H

#define MAX_FICHIERS 20
#define MAX_NOM 50
#define MAX_CONTENU 500

typedef struct {
    char nom[MAX_NOM];
    char contenu[MAX_CONTENU];
    int utilise;
} Fichier;

void menuFichiers(void);

#endif
