#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int nb_lignes = 3;
    int nb_colonnes = 4;

    int **tab;
    tab = (int**)malloc(nb_lignes * sizeof(int*));
    if (tab == NULL) {
        exit(EXIT_FAILURE);
    }
    for (int i=0; i<nb_lignes; i++) {
        tab[i] = (int*)malloc(nb_colonnes*sizeof(int));
        if (tab[i] == NULL) {
            for (int j=0; j<i; j++) {
                free(tab[j]);
            }
            free(tab);
            exit(EXIT_FAILURE);
        }
    }

    for (int i=0; i<nb_lignes; i++) {
        for (int j=0; j<nb_colonnes; j++) {
            tab[i][j] = i*25+j;
        }
    }

    for (int i=0; i<nb_lignes; i++) {
        for (int j=0; j<nb_colonnes; j++) {
            printf("%-15d", tab[i][j]);
        }
        printf("\n");
    }

    return 0;
}
