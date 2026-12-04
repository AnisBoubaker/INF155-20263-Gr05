//
// Created by Anis Boubaker on 2026-11-27.
//

#include "refuge.h"

#define TAILLE_INCREMENT 10

//Constructeur
Refuge* refuge_creer(int capacite_initiale) {
    Refuge* refuge = NULL;

    refuge = (Refuge*)malloc(sizeof(Refuge));
    if (refuge == NULL) {
        return NULL;
    }
    refuge->animaux = (Animal**)malloc(sizeof(Animal*)*capacite_initiale);
    if (refuge->animaux == NULL) {
        free(refuge);
        return NULL;
    }
    refuge->capacite = capacite_initiale;
    refuge->nb_animaux = 0;
    return refuge;
}

void refuge_liberer(Refuge* refuge) {
    if (refuge==NULL) {
        return;
    }
    free(refuge->animaux);
    free(refuge);
}

void refuge_afficher(const Refuge* refuge) {
    printf("Nombre d'animaux: %d / %d\n", refuge->nb_animaux, refuge->capacite);
    printf("-- Liste des animaux --\n");
    for (int i=0; i<refuge->nb_animaux; i++) {
        animal_afficher(refuge->animaux[i]);
    }
}
/**
 * Ajoute l'animal au tableau des animaux et incrémente le nombre d'animaux.
 * Doit d'abord vérifier que la capacité le permet. Si non, on doit agrandir de 10
 * la taille du tableau d'animaux.
 * La fonction retourne Vrai si l'ajout a fonctionné, faux sinon.
 */
int refuge_ajouter(Refuge *refuge, const Animal *animal) {
    if (refuge==NULL || animal==NULL) {
        return 0;
    }
    if (refuge->nb_animaux == refuge->capacite) { //Agrandir
        Animal** adr_tmp = NULL;
        adr_tmp =  (Animal**)realloc(refuge->animaux, (refuge->capacite+TAILLE_INCREMENT)*(sizeof(Animal*)));
        if (adr_tmp == NULL) {
            return 0;
        }
        refuge->animaux = adr_tmp;
        refuge->capacite += TAILLE_INCREMENT;
    }

    refuge->animaux[ refuge->nb_animaux ] = animal;
    refuge->nb_animaux++;
    return 1;
}

int refuge_sauvegarder(const Refuge* refuge, const char *nom_fichier) {
    if (refuge==NULL || nom_fichier==NULL) {
        return 0;
    }
    FILE* fichier = fopen(nom_fichier, "w");
    if (fichier == NULL) {
        return 0;
    }
    fprintf(fichier, "%d\n", refuge->nb_animaux);
    for (int i=0; i<refuge->nb_animaux; i++) {
        if ( ! animal_sauvegarder( refuge->animaux[i], fichier ) ) {
            fclose(fichier);
            return 0;
        }
    }
    fclose(fichier);
    return 1;
}

Refuge* refuge_ouvrir(const char* nom_fichier) {
    if (nom_fichier == NULL) {
        return NULL;
    }
    FILE* fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        return NULL;
    }
    int nb_animaux = 0;
    if ( fscanf(fichier, "%d", &nb_animaux) != 1) {
        fclose(fichier);
        return NULL;
    }
    Refuge * refuge = refuge_creer(nb_animaux);
    if (refuge == NULL) {
        fclose(fichier);
        return NULL;
    }
    for (int i=0; i<nb_animaux; i++) {
        Animal *animal_lu = animal_ouvrir(fichier);
        if (animal_lu == NULL) {
            fclose(fichier);
            refuge_liberer(refuge);
            return NULL;
        }
        if (! refuge_ajouter(refuge, animal_lu) ) {
            fclose(fichier);
            refuge_liberer(refuge);
            return NULL;
        }
    }
    fclose(fichier);
    return refuge;
}






