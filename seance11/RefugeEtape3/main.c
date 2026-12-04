#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "animal.h"
#include "refuge.h"


int main(void) {

    Animal *a1 = animal_creer(10, "Max", "Chien");
    //Verifier si a1 est NULL...
    a1->date_naiss.jour = 30;
    a1->date_naiss.mois = 2;
    a1->date_naiss.annee = 2020;
    a1->poids = 25;
    a1->est_disponible = 1;

    Animal *a2 = animal_creer(15, "Minou", "Chat");
    a2->date_naiss.jour = 1;
    a2->date_naiss.mois = 10;
    a2->date_naiss.annee = 2025;
    a2->poids = 5;
    a2->est_disponible = 0;

    Refuge *mon_refuge = refuge_creer(1);

    refuge_ajouter(mon_refuge, a1);
    refuge_ajouter(mon_refuge, a2);

    refuge_afficher(mon_refuge);

    refuge_sauvegarder(mon_refuge, "../mon_refuge.txt");
    refuge_liberer(mon_refuge);
    return 0;
}
