#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include "Fonction.h"




//------------------ SECTION MAIN ---------------------
int main() {
    int nb;
    printf("Combien de colonie voulez-vous : ");
    scanf("%d", &nb);
    Colonie* monde = malloc(sizeof(Colonie));  // colonie de base
    creercolonie(monde, -1);
    Zone* zone = creerzone();
    int nombrezone = (nb)*2;
    for (int i=0;i<nb-1;i++) {
        ajoutercolonie(monde, -1);
    }
    if(nb == 1 || nb == 0) {
        nombrezone = 3;
    }
    for (int i=0;i<nombrezone-2;i++) { // Deux zones par colonie
        ajouterzone(zone);
    }
    srand(time(NULL)); // PAS TOUCHER (pour le random)

    while (jeu) {  // CYCLE DES JOURS DE SIMULATION
        printf("___--- Jour %d ---___\n", jour);
        monde = tempssurmonde(monde, zone);
        if(jeu != false) { // ON FAIT TOURNER LE JEU
            printf("---__Fin Jour %d__---\n", jour-1);
            if(console(monde, zone) == false) {
                jeu = false;
            }
        }
    }
    printf("FIN DU JEUUUUU\n");
    return 0;
}
