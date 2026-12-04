#include <stdio.h>
#include "processus.h"

Processus processus[MAX_PROCESSUS];
int nombreProcessus = 0;

void ajouterProcessus(void) {

    int n;

    if (nombreProcessus >= MAX_PROCESSUS) {
        printf("\nLa liste des processus est pleine !\n");
        return;
    }

    printf("\nCombien de processus voulez-vous ajouter ? ");

    if (scanf("%d", &n) != 1) {
        printf("Saisie invalide.\n");
        return;
    }

    if (n <= 0 || n > MAX_PROCESSUS - nombreProcessus) {
        printf("Nombre invalide.\n");
        return;
    }

    for (int i = 0; i < n; i++) {

        Processus p;

        p.pid = nombreProcessus + 1;

        printf("\n--- Processus P%d ---\n", p.pid);

        printf("Temps de rafale : ");
        if (scanf("%d", &p.rafale) != 1 || p.rafale <= 0) {
            printf("Temps de rafale invalide.\n");
            return;
        }

        printf("Priorite (plus petit nombre = priorite plus elevee) : ");
        if (scanf("%d", &p.priorite) != 1) {
            printf("Priorite invalide.\n");
            return;
        }

        processus[nombreProcessus] = p;
        nombreProcessus++;
    }

    printf("\nProcessus ajoutes avec succes !\n");
}


