
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "fichiers.h"

static Fichier fichiers[MAX_FICHIERS];

/* Lire une ligne */
static void lireTexte(char texte[], int taille) {
    if (fgets(texte, taille, stdin) != NULL) {
        texte[strcspn(texte, "\n")] = '\0';
    }
}

/* Chercher un fichier par son nom */
static int chercherFichier(char nom[]) {
    for (int i = 0; i < MAX_FICHIERS; i++) {
        if (fichiers[i].utilise &&
            strcmp(fichiers[i].nom, nom) == 0) {
            return i;
        }
    }

    return -1;
}

/* Creer un fichier */
static void creerFichier(void) {
    char nom[MAX_NOM];

    printf("\nNom du fichier : ");
    lireTexte(nom, MAX_NOM);

    if (strlen(nom) == 0) {
        printf("Nom invalide.\n");
        return;
    }

    if (chercherFichier(nom) != -1) {
        printf("Ce fichier existe deja.\n");
        return;
    }

    for (int i = 0; i < MAX_FICHIERS; i++) {
        if (!fichiers[i].utilise) {
            strcpy(fichiers[i].nom, nom);

            printf("Contenu du fichier : ");
            lireTexte(fichiers[i].contenu, MAX_CONTENU);

            fichiers[i].utilise = 1;

            printf("\nFichier cree avec succes.\n");
            return;
        }
    }

    printf("\nEspace de stockage plein.\n");
}

/* Afficher les fichiers */
static void afficherFichiers(void) {
    int trouve = 0;

    printf("\n========== LISTE DES FICHIERS ==========\n");

    for (int i = 0; i < MAX_FICHIERS; i++) {
        if (fichiers[i].utilise) {
            printf("%d. %s\n", i + 1, fichiers[i].nom);
            trouve = 1;
        }
    }

    if (!trouve) {
        printf("Aucun fichier disponible.\n");
    }
}

/* Lire un fichier */
static void lireFichier(void) {
    char nom[MAX_NOM];

    printf("\nNom du fichier a lire : ");
    lireTexte(nom, MAX_NOM);

    int position = chercherFichier(nom);

    if (position == -1) {
        printf("Fichier introuvable.\n");
        return;
    }

    printf("\n========== CONTENU DU FICHIER ==========\n");
    printf("Nom : %s\n", fichiers[position].nom);
    printf("Contenu : %s\n", fichiers[position].contenu);
}

/* Modifier un fichier */
static void modifierFichier(void) {
    char nom[MAX_NOM];

    printf("\nNom du fichier a modifier : ");
    lireTexte(nom, MAX_NOM);

    int position = chercherFichier(nom);

    if (position == -1) {
        printf("Fichier introuvable.\n");
        return;
    }

    printf("Nouveau contenu : ");
    lireTexte(fichiers[position].contenu, MAX_CONTENU);

    printf("\nFichier modifie avec succes.\n");
}

/* Supprimer un fichier */
static void supprimerFichier(void) {
    char nom[MAX_NOM];

    printf("\nNom du fichier a supprimer : ");
    lireTexte(nom, MAX_NOM);

    int position = chercherFichier(nom);

    if (position == -1) {
        printf("Fichier introuvable.\n");
        return;
    }

    fichiers[position].utilise = 0;

    printf("\nFichier supprime avec succes.\n");
}

/* Menu principal des fichiers */
void menuFichiers(void) {
    char saisie[20];
    int choix;

    do {
        printf("\n========== SYSTEME DE FICHIERS ==========\n");
        printf("1. Creer un fichier\n");
        printf("2. Afficher les fichiers\n");
        printf("3. Lire un fichier\n");
        printf("4. Modifier un fichier\n");
        printf("5. Supprimer un fichier\n");
        printf("6. Retour au menu principal\n");

        printf("\nVotre choix : ");
        lireTexte(saisie, sizeof(saisie));

        choix = atoi(saisie);

        switch (choix) {
            case 1:
                creerFichier();
                break;

            case 2:
                afficherFichiers();
                break;

            case 3:
                lireFichier();
                break;

            case 4:
                modifierFichier();
                break;

            case 5:
                supprimerFichier();
                break;

            case 6:
                printf("\nRetour au menu principal...\n");
                break;

            default:
                printf("\nChoix invalide.\n");
        }

    } while (choix != 6);
}
