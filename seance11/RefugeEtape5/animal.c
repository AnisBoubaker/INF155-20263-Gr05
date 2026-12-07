//
// Created by Anis Boubaker on 2026-11-27.
//

#include "animal.h"

//Prototypes des fonctions privées
static double** allouer_tableau_nourriture(int nb_lignes, int nb_colonnes);
static void liberer_tableau_nourriture(double **tab, int nb_lignes) ;


//Constructeur: creer un animal en allouant tout l'esopace nécessaire
//et (option) mettant la valeurs par défaut ou initiales de champs
Animal* animal_creer(int id, const char* nom, const char* espece) {
    Animal* animal = NULL;

    animal = (Animal*)malloc(sizeof(Animal));
    if (animal == NULL) {
        return NULL;
    }

    animal->nom = (char*)malloc(sizeof(char)*(strlen(nom)+1));
    if (animal->nom == NULL) {
        free(animal);
        return NULL;
    }
    animal->id = id;
    strcpy(animal->nom, nom);
    strcpy(animal->espece, espece);
    animal->poids = 0;
    animal->date_naiss.jour = 0;
    animal->date_naiss.mois = 0;
    animal->date_naiss.annee = 0;
    animal->est_disponible = 0;

    animal->nourriture = allouer_tableau_nourriture(12,31);
    if (animal->nourriture == NULL) {
        animal_liberer(animal);
        return NULL;
    }

    return animal;
}

//Fonction destructeur
void animal_liberer(Animal* animal) {
    if (animal==NULL) {
        return ;
    }
    free(animal->nom);
    liberer_tableau_nourriture(animal->nourriture, 12);
    free(animal);
}

void animal_afficher(const Animal* animal) {
    printf("[%d] %s (%s), Ne le: %d/%d/%d, Poids: %.2lf, ",
        animal->id,
        animal->nom,
        animal->espece,
        animal->date_naiss.jour,
        animal->date_naiss.mois,
        animal->date_naiss.annee,
        animal->poids);
    switch (animal->est_disponible) {
        case NON_DISPO: printf("Non disponible"); break;
        case DISPO: printf("Disponible"); break;
        case DISPO_URGENCE: printf("Disponible en urgence"); break;
        case DISPO_2SEM: printf("Disponible sous 2 semaines"); break;
        default: printf("Disponibilite inconnue.");
    }
    printf("\n");
}

int animal_sauvegarder(const Animal* animal, FILE* fichier) {
    if (animal==NULL || fichier==NULL) {
        return 0;
    }
    fprintf(fichier, "%d,%s,%s,%d/%d/%d,%.2lf,%d\n",
        animal->id,
        animal->nom,
        animal->espece,
        animal->date_naiss.jour,
        animal->date_naiss.mois,
        animal->date_naiss.annee,
        animal->poids,
        animal->est_disponible
        );
    return 1;
}

Animal* animal_ouvrir(FILE* fichier) {
    if (fichier == NULL) {
        return NULL;
    }
    int id, dispo;
    char nom[2000], espece[2000];
    Date date_naiss;
    double poids;
    int nb_lectures = fscanf(fichier, "%d,%[^,],%[^,],%d/%d/%d,%lf,%d",
        &id, nom, espece, &date_naiss.jour, &date_naiss.mois, &date_naiss.annee,
        &poids, &dispo
        );
    if (nb_lectures != 8 ) {
        return NULL;
    }
    Animal* animal_lu = animal_creer(id, nom, espece);
    if (animal_lu==NULL) {
        return NULL;
    }
    animal_lu->date_naiss = date_naiss;
    animal_lu->poids = poids;
    animal_lu->est_disponible = dispo;

    return animal_lu;
}

static double** allouer_tableau_nourriture(int nb_lignes, int nb_colonnes) {
    double** tab2d = NULL;
    tab2d = (double**)malloc(nb_lignes*sizeof(double*));
    if (tab2d == NULL) {
        return NULL;
    }
    for (int i=0; i<nb_lignes; i++) {
        //tab2d[i] = (double*)malloc(nb_colonnes*sizeof(double));
        tab2d[i] = (double*)calloc(nb_colonnes, sizeof(double));
        if (tab2d[i] == NULL) {
            for (int j=0; j<i; j++) {
                free(tab2d[j]);
            }
            free(tab2d);
            return NULL;
        }
    }
    return tab2d;
}

static void liberer_tableau_nourriture(double **tab, int nb_lignes) {
    for (int i=0; i<nb_lignes; i++) {
        free(tab[i]);
    }
    free(tab);
}






