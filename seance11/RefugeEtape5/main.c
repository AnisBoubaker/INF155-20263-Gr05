#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "animal.h"
#include "refuge.h"

typedef enum JourSemaine {
    DIMANCHE=1,
    LUNDI,
    MARDI,
    MERCREDI=10,
    JEUDI,
    VENDREDI,
    SAMEDI
} JourSemaine;



int main(void) {

    JourSemaine aujourdhui = VENDREDI;
    printf("Aujourd'hui est on est: %d\n", aujourdhui);

    Refuge *mon_refuge = NULL;

    mon_refuge = refuge_ouvrir("../mon_refuge.txt");
    if (mon_refuge == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        exit(EXIT_FAILURE);
    }

    refuge_afficher(mon_refuge);
    //Ajouter d'autres animaux...
    // Animal *a = animal_creer(25, "Jako", "Tarantule");
    // a->date_naiss.jour = 3;
    // a->date_naiss.mois = 3;
    // a->date_naiss.annee = 2026;
    // a->poids = 0.5;
    // a->est_disponible = 1;
    // refuge_ajouter(mon_refuge, a);
    refuge_sauvegarder(mon_refuge, "../mon_refuge.txt");
    refuge_liberer(mon_refuge);
    return 0;
}
