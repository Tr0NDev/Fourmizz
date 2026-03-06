#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include "Fonction.h"

int jour = 0; //JOUR DE SIMULATION
int idgen = 0; //ID POUR LES FOURMIES
int idcol = 0; //ID POUR LES COLONNIES
int idoeuf = 0;
int idnoeud = 0;
int idzone = 0;
int idrelation = 0;
bool modemsg = true;
bool debug = false;
bool tempete = false;
int nbcolonie = 1;
int saison = 0; // 0 = printemps, 1 = été, 2 = automne, 3 = hiver
int statnbguerre = 0;
int statnbmortdegat = 0;
int statnbmortvieillesse = 0;
bool jeu = true;
Relation* relations[100] = {NULL}; // tableau des relations

//------------------ SECTION Fonctions utiles ---------------------
int tailleliste(Fourmi* liste) { // compte la taille d'une list de fourmi
    Fourmi* copie = liste;
    int total = 0;
    while (copie) {
        total++;
        copie = copie->next;
    }
    return total;
}


void checksaison() { // regarde si la saison doit changer
    if (jour >= 80 && jour < 172) {
        saison = 0;
    } else if (jour >= 172 && jour < 266) {
        saison = 1;
    } else if (jour >= 266 && jour < 355) {
        saison = 2;
    } else {
        saison = 3;
    }
}


int agemetier(int age) { // défini un métier en fonction de l'age
    if (age < 20) {  // si age < 20 alors nymphe
        return 0;
    }
    int random = rand() % 10;
    if (random < 4) {  // 4 chances sur 10
        return 2; // guerriere
    }
    if (random < 8) {  // 4 chances sur 10
        return 3; // chercheuse
    }
    if (random == 8) {  // 1 chance sur 10
        return 4; // pot de miel
    }
    return 5; // reproducteur (1 chance sur 10)
}

Fourmi* liste_aleatoire(Colonie* colonie){ // Retourne la liste d'un type de fourmi au hasard
    switch (rand()%6)
    {
    case 0:
        return colonie->nymphe;
    case 1:
        return colonie->constructrice;
    case 2:
        return colonie->guerriere;
    case 3:
        return colonie->chercheuse;
    case 4:
        return colonie->potdemiel;
    case 5:
        return colonie->reproducteur;
    }
    return colonie->chercheuse;
}

//------------------ SECTION AFFICHAGE ---------------------
void afficherzone(Zone* zone) { // afficher une zone
    printf("Zone %d : %s \n", zone->id, zone->nom);
    printf("  Danger = %d\n", zone->danger);
    printf("  Nourriturescore = %d\n", zone->nourriturescore);
    printf("  Capmax = %d\n", zone->capmax);
    printf(" liste de fourmis chercheuse : ");
    for (int i = 0; i < zone->capmax; i++) {
        if(zone->chercheuseassignee[i] == -1) {
            printf("-%d", zone->chercheuseassignee[i]);
        }else {
            printf("%d ", zone->chercheuseassignee[i]);
        }
    }
    printf("\n");
}


void afficherlistezone(Zone* liste) { // afficher toutes les zones
    Zone* copie = liste;
    while (copie != NULL) {
        afficherzone(copie);
        copie = copie->next;
    }
}


void afficherfourmi(Fourmi* f) {  // AFFICHER UNE FOURMI
    const char* noms_metiers[] = { "Nymphe", "Constructrice", "Chercheuse", "Guerriere", "Pot de miel", "Reproducteur"};

    printf("Fourmi %d :\n", f->id);
    printf("  Energie : %d\n", f->energie);
    printf("  Vie : %d\n", f->vie);
    printf("  M%ctier : %s\n",130 , noms_metiers[f->type]);
    printf("  Âge : %d\n", f->age);
    printf("  Mort : %d\n", f->agemort);
    printf("  Tier : %d\n", f->tier);
}


void afficherliste(Fourmi* liste) { //AFFICHE toute un liste de fourmi
    Fourmi* copie = liste;
    while (copie) {
        afficherfourmi(copie);
        copie = copie->next;
    }
}


void affichercolonie(Colonie* colonie) {  //afficher les info d'une colonie
    printf("Informations :\n");
    printf("  Nourriture : %d/%d (+%d)\n", colonie->resnourriture, colonie->maxstockage - tailleliste(colonie->potdemiel) * 5, colonie->nbpotdemiel * 5);
    printf("  Nombre de fourmis : %d\n",colonie->nombre);
    printf("  M%ctier :\n    Nymphe : %d\n    Constructrice : %d\n    Guerriere : %d\n    Chercheuse : %d\n    Pot de miel : %d\n    Reproducteur : %d\n",130, colonie->nbnymphe, colonie->nbconstructrice, colonie->nbguerriere, colonie->nbchercheuse, colonie->nbpotdemiel, colonie->nbreproducteur);
}


void affichermonde(Colonie* monde) { //affiche toutes les colonies  ---DEBUG---
    Colonie* copie = monde;
    while (copie) {
        printf("COLONIE : %d\n",copie->id);
        copie = copie->next;
    }
}


void afficherreine(Colonie* colonie) { // affiche la reine
    Reine* reine = colonie->reine;
    if(reine != NULL){
        printf("Reine de la colonie %d :\n", colonie->id);
        printf("  Nombre d'oeufs pondu : %d\n", reine->nboeufpondu);
        printf("  Energie : %d\n",reine->energie);
        printf("  Jauge : %d\n", reine->jauge);
        printf("  Vie : %d\n", reine->vie);
        printf("  Age : %d\n", reine->age);
        printf("  Mort : %d\n", reine->agemort);
    }
    else{
        printf("La colonie n'a actuellement pas de reine\n");
    }
}


void afficherinfo() { // affiche les infos de la game
    switch (saison) {
        case 0:
            printf("Saison : Printemps\n");
        break;
        case 1:
            printf("Saison : %ct%c\n", 144, 130);
        break;
        case 2:
            printf("Saison : Automne\n");
        break;
        case 3:
            printf("Saison : Hiver\n");
        break;
    }
    printf("Nombre de fourmis ayant exist%c : %d\n", 130, idgen);
    printf("Nombre d'oeuf ayant exist%c : %d\n", 130, idoeuf);
    printf("Nombre de mort de vieillesse : %d\n", statnbmortvieillesse);
    printf("Nombre de mort de d%cgats : %d\n", 130, statnbmortdegat);
    printf("Nombre de guerre : %d\n", statnbguerre);
}


void afficherrelation(Colonie* colonie)
{
    printf("Relations pour la colonie %d :\n", colonie->id);

    Relation* rel = relations[colonie->id];
    if (rel == NULL)
    {
        printf("  Aucune relation d%cfinie pour cette colonie.\n", 130);
        return;
    }

    while (rel)
    {
        printf("  Colonie %d : %d (%s)\n", rel->ID, rel->valeur, rel->statut);
        rel = rel->next;
    }
}




//------------------ SECTION ARBRE ---------------------
int compterstockage(Noeud* arbre) { // compte le stockage total d'un arbre en fonction de ses salles de stockage
    if (arbre == NULL) {
        return 0;
    }
    int total = 0;
    if (arbre->typeunion == 2) {
        total += arbre->salle.stockage.maxstockage;
    }
    total += compterstockage(arbre->gauche);
    total += compterstockage(arbre->droit);
    return total;
}


Nurserie* creernurserie() { // creer une nurserie
    Nurserie* nurserie = malloc(sizeof(Nurserie));
    nurserie->nom = "Nurserie";
    nurserie->maxoeuf = 10;
    return nurserie;
}


Chambre* creerchambre() { // creer une chambre
    Chambre* chambre = malloc(sizeof(Chambre));
    chambre->nom = "Chambre";
    chambre->maxhabitant = 5;
    chambre->nbhabitant = 5;  // Valeur par défaut
    return chambre;
}


Stockage* creerstockage() { // creer un stockage
    Stockage* stockage = malloc(sizeof(Stockage));
    stockage->nom = "Chambre";
    stockage->maxstockage = 50;
    return stockage;
}

Champs* creerchamps() {
    Champs* champs = malloc(sizeof(Champs));
    champs->nom = "Champs";
    champs->production = 5 + rand()%6; // min 5 max 10
    champs->datefin = jour + 10 + rand()%6; // dure entre 10 et 15 jours
    return champs;
}


Noeud* creernoeud(int type) { // creer un noeud
    Noeud* nouveau = malloc(sizeof(Noeud));
    if (nouveau == NULL) {
        printf("Erreur d'allocation m%cmoire\n", 130);
        exit(1);
    }

    nouveau->id = idnoeud;
    idnoeud++;
    nouveau->typeunion = type;

    if (type == 0) { // CHAMBRE
        nouveau->salle.chambre = *creerchambre();
    } else if (type == 1){ // NURSERIE
        nouveau->salle.nurserie = *creernurserie();
    }else if (type == 2){  // STOCAKGE
        nouveau->salle.stockage = *creerstockage();
    }else {
        nouveau->salle.champs = *creerchamps();
    }

    nouveau->gauche = NULL;
    nouveau->droit = NULL;
    return nouveau;
}


Noeud* ajouternoeud(Noeud* arbre, int type) { // ajoute un noeud a un arbre (type permet d'ajouter un salle spécifique)
    if (arbre == NULL) {
        return creernoeud(type);
    }
    if (rand() % 2 == 0) {
        arbre->gauche = ajouternoeud(arbre->gauche, type);
    } else {
        arbre->droit = ajouternoeud(arbre->droit, type);
    }
    return arbre;
}


Noeud* creerarbre(Colonie* colonie) { // creer un arbre en fonction des info d'un colonie
    float floatnbchambre = colonie->nombre / 5.0;
    int nbchambre = ceil(floatnbchambre);
    int nbnurserie = colonie->nombre / 20;
    float floatnbstockage = colonie->nombre / 10.0;
    int nbstockage = ceil(floatnbstockage);
    colonie->nbchambre = nbchambre;
    colonie->nbnurserie = nbnurserie;
    colonie->nbstockage = nbstockage;
    colonie->nbchamps = 0;
    Noeud* arbre = NULL;
    for (int i=0;i<nbchambre;i++) {
        arbre = ajouternoeud(arbre, 0);
    }
    for (int i=0;i<nbnurserie;i++) {
        arbre = ajouternoeud(arbre, 1);
    }
    for(int i=0;i<nbstockage;i++) {
        arbre = ajouternoeud(arbre, 2);
    }
    return arbre;
}

bool estfeuille(Noeud* arbre){
    if(arbre == NULL){
        return false;
    }
    return ((arbre->gauche == NULL) && (arbre->droit == NULL));
}

void supprimerfeuilles(Colonie* colonie, Noeud* arbre){ //Supprime toutes les feuilles d'un arbre
    Noeud* temp;
    if(arbre != NULL){
        if(estfeuille(arbre->gauche)){
            switch (arbre->typeunion) {
                case 0:
                    colonie->nbchambre--;
                    break;
                case 1:
                    colonie->nbnurserie--;
                    break;
                case 2:
                    colonie->nbstockage--;
                    break;
                case 3:
                    colonie->nbchamps--;
                    break;
            }
            temp = arbre->gauche;
            arbre->gauche = NULL;
            free(temp);
        }
        if(estfeuille(arbre->droit)){
            switch (arbre->typeunion) {
                case 0:
                    colonie->nbchambre--;
                break;
                case 1:
                    colonie->nbnurserie--;
                break;
                case 2:
                    colonie->nbstockage--;
                break;
                case 3:
                    colonie->nbchamps--;
                break;
            }
            temp = arbre->droit;
            arbre->droit = NULL;
            free(temp);
        }
        supprimerfeuilles(colonie, arbre->droit);
        supprimerfeuilles(colonie, arbre->gauche);
    }
}


void afficherarbre(Noeud* arbre) { // affiche un arbre
    if (arbre != NULL) {
        printf("Salle %d\n", arbre->id);

        if (arbre->typeunion == 0) { // Si c'est une chambre
            printf("  Type : Chambre\n");
            printf("  Nombre d'habitants : %d\n", arbre->salle.chambre.nbhabitant);
        } else if (arbre->typeunion == 1) { // Si c'est une nurserie
            printf("  Type : Nurserie\n");
            printf("  Nombre d'oeufs : %d\n", arbre->salle.nurserie.maxoeuf);
        } else if (arbre->typeunion == 2) { // Si c'est un stockage
            printf("  Type : Stockage\n");
        } else if(arbre->typeunion == 3) {
            printf("  Type : Champs\n");
            printf("  Valeur : %d\n", arbre->salle.champs.production);
        }

        afficherarbre(arbre->gauche);
        afficherarbre(arbre->droit);
    }
}


void supprimerpartiefeuille(Noeud* arbre, int id) {
    if (arbre == NULL) {
        return;
    }
    if (arbre->gauche != NULL && estfeuille(arbre->gauche) && arbre->gauche->id == id) {
        Noeud* temp = arbre->gauche;
        arbre->gauche = temp->gauche != NULL ? temp->gauche : temp->droit;
        free(temp);
        return;
    }
    if (arbre->droit != NULL && estfeuille(arbre->droit) && arbre->droit->id == id) {
        Noeud* temp = arbre->droit;
        arbre->droit = temp->gauche != NULL ? temp->gauche : temp->droit;
        free(temp);
        return;
    }
    supprimerpartiefeuille(arbre->gauche, id);
    supprimerpartiefeuille(arbre->droit, id);
}



//------------------ SECTION OEUFS ---------------------
Oeuf* creeroeuf() { // creer un oeuf
    Oeuf* oeuf = malloc(sizeof(Oeuf));
    oeuf->id = idoeuf;
    idoeuf++;
    oeuf->age = 0;
    oeuf->royal = false;
    oeuf->next = NULL;
    return oeuf;
}

Oeuf* supprimeroeuf(Oeuf* liste) { // enleve un oeuf d'une liste
    if(liste->next == NULL) {
        return NULL;
    }
    return liste->next;
}

Oeuf* ajouteroeuf(Oeuf* liste) { // ajoute un oeuf a une liste
    Oeuf* copie = liste;
    Oeuf* new = creeroeuf();
    if(liste == NULL) {
        return new;
    }
    while(copie->next != NULL) {
        copie = copie->next;
    }
    copie->next = new;
    return liste;
}


int taillelisteoeuf(Oeuf* liste) { // compte la taille d'une liste d'oeuf  --- DEBUG ---
    Oeuf* copie = liste;
    int total = 0;
    while (copie) {
        total++;
        copie = copie->next;
    }
    return total;
}


//------------------ SECTION REINE ---------------------
Reine* creerreine(bool mode) { //MODE TRUE POUR GENERE REINE DEJA AVEC AGE, creer une reine
    Reine* reine = malloc(sizeof(Reine));
    reine->id = idgen;
    idgen++;
    reine->energie = 5;
    reine->vie = 100;
    reine->nboeufpondu = 0;
    reine->jauge = 0;
    if(mode == true) {
        reine->age = rand() % 200;
    }else {
        reine->age = 0;
    }
    reine->agemort = 1000 + rand() % (3000 - 365 + 1); // genere age de la morte entre 1000 et 3000
    return reine;
}

Reine* supprimerreine(Colonie* colonie){ // Tue la Reine et créé un oeuf royal
    if(modemsg){
        printf("La reine est morte...\n");
    }
    colonie->nbreine = 0;
    free(colonie->reine);
    if(colonie->oeuf != NULL){
        if(modemsg){
            printf("Un oeuf royal a %ct%c cr%c%c\n", 130, 130 ,130, 130);
        }
        colonie->oeuf->royal = true;
    }
    return NULL;
}

//------------------ SECTION FOURMI ---------------------
Fourmi* creerfourmi(bool mode) { //MODE TRUE POUR GENERE FOURMI DEJA AVEC METIER, creer une fourmi
    Fourmi* fourmi = malloc(sizeof(Fourmi));
    fourmi->id = idgen;
    idgen++;
    fourmi->energie = 5;
    fourmi->vie = 100;
    if(mode == true) {
        fourmi->age = rand() % 200;
    }else {
        fourmi->age = 0;
    }
    fourmi->type = agemetier(fourmi->age);
    fourmi->agemort = 365 + rand() % (600 - 365 + 1); // genere age de la morte entre 365 et 600
    fourmi->tier = 1 + rand() % 3;
    fourmi->next = NULL;
    return fourmi;
}


Fourmi* ajouteraliste(Fourmi* liste, Fourmi* fourmi) { // pour créer une liste chainée de fourmi
    Fourmi* tete = liste;
    Fourmi* prev = tete;
    if(liste == NULL) {
        return fourmi;
    }
    while(prev->next != NULL) {
        prev = prev->next;
    }
    prev->next = fourmi;
    fourmi->next = NULL;
    return tete;
}


Fourmi* supprimerfourmi(Fourmi* liste, int id) { // FONCTION POUR SUPPRIMER D'UNE LISTE CHAINEE AVEC L'ID D'UNE FOURMIE
    Fourmi* copie = liste;
    if (liste == NULL) {
        return liste;
    }
    if (liste->id == id) {
        if(liste->next != NULL) {
            return liste->next;
        }
        return NULL;
    }
    while (copie->next != NULL) {
        if (copie->next->id == id) {
            copie->next = copie->next->next;
            return liste;
        }
        copie = copie->next;
    }
    return liste;
}

Fourmi* supprimerfourmi_position(Fourmi* liste, int i){ // Fonction pour supprimer la (i+1)-ème fourmi d'une liste
    Fourmi* courant = liste;
    Fourmi* precedent = NULL;

    if (liste == NULL){
        return liste;
    }
    if (i == 0){
        return liste->next;
    }
    while (i >= 1){
        precedent = courant;
        courant = courant->next;
        i--;
    }
    if (courant != NULL){
        precedent->next = courant->next;
    }
    return liste;
}

//----- SECTION RELATION---------

Relation* supprimerrelation(Relation* relation, int id) {
    Relation* copie = relation;
    if (relation == NULL) {
        return relation;
    }
    if (relation->ID == id) {
        if(relation->next != NULL) {
            return relation->next;
        }
        return NULL;
    }
    while (copie->next != NULL) {
        if (copie->next->ID == id) {
            copie->next = copie->next->next;
            return relation;
        }
        copie = copie->next;
    }
    return relation;
}

void supprimerrelationdansmonde(Colonie* monde, int id) {
    Colonie* colonie = monde;
    while(colonie) {
        Relation* relation = *relations;
        while(relation) {
            if(relation->ID == id) {
                relation = supprimerrelation(relation, id);
            }
            relation = relation->next;
        }
        colonie = colonie->next;
    }
}

void creerrelation(int id1, int id2)
{
    if (id1 == id2)
    {
        return; // Pas de relation avec la meme colonie
    }


    Relation* rel1 = relations[id1];
    while (rel1)
    {
        if (rel1->ID == id2)
        {
            return; // Relation existe deja
        }
        rel1 = rel1->next;
    }


    Relation* relation1 = malloc(sizeof(Relation)); // si la relation existe pas on cree une relation de id1 vers id2
    relation1->ID = id2;
    relation1->valeur = 30 + rand()%71; // Génère une valeur aléatoire
    if (relation1->valeur < 20)
    {
        relation1->statut = "ennemi";
    }
    else if (relation1->valeur < 50 && relation1->valeur >= 20)
    {
        relation1->statut = "mauvaise entente";
    }
    else if (relation1->valeur < 80 && relation1->valeur >= 50)
    {
        relation1->statut = "bonne entente";
    }
    else if (relation1->valeur >= 80)
    {
        relation1->statut = "allie";
    }
    relation1->next = relations[id1];
    relations[id1] = relation1;


    Relation* relation2 = malloc(sizeof(Relation)); // on cree une relation identique dans l'autre sens de id2 vers id1
    relation2->ID = id1;
    relation2->valeur = relation1->valeur; // Même valeur
    relation2->statut = relation1->statut; // Même statut
    relation2->next = relations[id2];
    relations[id2] = relation2;
}


char* majstatut(int valeur)
{
    if (valeur < 20)
    {
        return "ennemi";
    } else if (valeur < 50 && valeur >= 20)
    {
        return "mauvaise entente";
    } else if (valeur < 80 && valeur >= 50)
    {
        return "bonne entente";
    } else
    {
        return "allie";
    }
}


void echange(Colonie * colonie1, Colonie * colonie2)
{
    int besoinourriture1 = 0;
    if (colonie1->resnourriture < (colonie1->maxstockage)*0.3)
    {
        besoinourriture1 = 1;
    }
    int besoinconstruction1 = 0;
    if (colonie1->resconstru < (colonie1->maxstockage)*0.2)
    {
        besoinconstruction1 = 1;
    }

    int pretatradenourriture2 = 0;
    if (colonie2->resnourriture > (colonie2->maxstockage)*0.5)
    {
        pretatradenourriture2 = 1;
    }
    int preatradeconstruction2 = 0;
    if (colonie2->resconstru > (colonie2->maxstockage)*0.5)
    {
        preatradeconstruction2 = 1;
    }

    if (besoinourriture1 == 1 && preatradeconstruction2 == 1)
    {

        int nourrituredonnede2 = colonie2->resnourriture * 0.2;
        if (nourrituredonnede2 <= 0)
        {
            nourrituredonnede2 = 1;
        }
        int constructiondonnede1 = colonie1->resconstru * 0.2;
        if (constructiondonnede1 <= 0)
        {
            constructiondonnede1 = 1;
        }
        if (colonie2->resnourriture >= nourrituredonnede2 && colonie1->resconstru >= constructiondonnede1)
        {
            colonie1->resnourriture += nourrituredonnede2;
            colonie2->resnourriture -= nourrituredonnede2;

            colonie2->resconstru += constructiondonnede1;
            colonie1->resconstru -= constructiondonnede1;
        }


        if (modemsg == true)
        {
            printf("%cchange effectu%c! \n - Colonie %d re%coit %d de nourriture \n - Colonie %d re%coit %d de mat%criaux\n",130,130,colonie1->id,135,nourrituredonnede2,colonie2->id,135,constructiondonnede1,130);
        }
    }
    else if (besoinconstruction1 == 1 && pretatradenourriture2 == 1)
    {
        int nourrituredonnede1 = colonie1->resnourriture * 0.2;
        if (nourrituredonnede1 <= 0)
        {
            nourrituredonnede1 = 1;
        }
        int constructiondonnede2 = colonie2->resconstru * 0.2;
        if (constructiondonnede2 <= 0)
        {
            constructiondonnede2 = 1;
        }
        if (colonie1->resnourriture >= nourrituredonnede1 && colonie2->resconstru >= constructiondonnede2)
        {
            colonie1->resconstru += constructiondonnede2;
            colonie2->resconstru -= constructiondonnede2;

            colonie2->resnourriture += nourrituredonnede1;
            colonie1->resnourriture -= nourrituredonnede1;

        }

        if (modemsg == true)
        {
            printf("%cchange effectu%c! \n - Colonie %d re%coit %d de  mat%criaux \n - Colonie %d re%coit %d de nourriture \n",130,130,colonie1->id,135,constructiondonnede2,130,colonie2->id,135,nourrituredonnede1);
        }
    }
    else
    {

    }

}


void synchrorelation(Colonie *monde, int id1, int id2, int nouvellevaleur)
{
    Colonie * colonie1 = trouvercolonie(monde, id1);
    Colonie * colonie2 = trouvercolonie(monde,id2);

    if (colonie1 != NULL && colonie2 != NULL)
    {
        Relation *relation1 = relations[id1];
        while (relation1 != NULL)
        {
            if (relation1->ID == id2)
            {
                relation1->valeur = nouvellevaleur;
                relation1->statut = majstatut(nouvellevaleur);
                break;
            }
            relation1= relation1->next;
        }
        Relation * relation2 =relations[id2];
        while (relation2 != NULL)
        {
            if (relation2->ID == id1)
            {
                relation2->valeur = nouvellevaleur;
                relation2->statut = majstatut(nouvellevaleur);
                break;
            }
            relation2 =relation2->next;
        }
    }
}


void gererrelation(Colonie* monde, Zone* zone) {
    Colonie* colonie = monde;
    while(colonie) {
        Zone* copiezone = zone;
        Relation* relation = relations[colonie->id];
        while(copiezone) {
            int zonenb = compterfourmidanszone(colonie, copiezone);
            while(relation) {
                Colonie* colonie2 = trouvercolonie(monde, relation->ID);
                int zonenb2 = compterfourmidanszone(colonie2, copiezone);
                if(zonenb > zonenb2) {
                    relation->valeur -= rand()%5;
                    int valeur = relation->valeur;
                    synchrorelation(monde, colonie->id,relation->ID, valeur);
                }else if(zonenb < zonenb2) {
                    relation->valeur += rand()%2;
                    int valeur = relation->valeur;
                    synchrorelation(monde, colonie->id,relation->ID, valeur);
                }else {
                    relation->valeur += rand()%2;
                    int valeur = relation->valeur;
                    synchrorelation(monde, colonie->id,relation->ID, valeur);
                }
                if (zonenb == 0 && zonenb2 == 0)
                {
                    relation->valeur -= 2;
                }
                if(relation->valeur > 100) {
                    relation->valeur = 100;
                    int valeur = relation->valeur;
                    synchrorelation(monde, colonie->id,relation->ID, valeur);
                }
                if(relation->valeur < 0) {
                    relation->valeur = 0;
                    int valeur = relation->valeur;
                    synchrorelation(monde, colonie->id,relation->ID, valeur);
                }
                if(relation->valeur < 5) {
                    combat(colonie, colonie2);
                    relation->valeur += 75;
                    int valeur = relation->valeur;
                    synchrorelation(monde, colonie->id,relation->ID, valeur);
                }
                if (relation->valeur >= 80)
                {
                    echange(colonie,colonie2);
                }
                relation->statut = majstatut(relation->valeur);
                relation = relation->next;
            }
            copiezone = copiezone->next;
        }
        colonie = colonie->next;
    }
}




//------------------ SECTION COLONIE ---------------------
Colonie* creercolonie(Colonie* colonie, int nbdepart) {
    //CREER UNE COLONIE
    int nombre;
    if(nbdepart <= 0) {
        printf("Combien de fourmis voulez-vous : ");
        scanf("%d", &nombre);
    }else {
        nombre = nbdepart;
    }
    colonie->id = idcol;
    idcol++;
    colonie->resnourriture = nombre / 2;
    colonie->resconstru = 0;
    colonie->nombre = nombre;
    colonie->nymphe = NULL;colonie->constructrice = NULL;colonie->guerriere = NULL;colonie->chercheuse = NULL;colonie->potdemiel = NULL;colonie->reproducteur = NULL;
    colonie->reine = creerreine(true);
    colonie->oeuf = NULL;
    colonie->nbreine = 1;
    colonie->next = NULL;
    colonie->nbnymphe = 0;
    colonie->nbconstructrice = 0;
    colonie->nbguerriere =0;
    colonie->nbchercheuse = 0;
    colonie->nbpotdemiel = 0;
    colonie->nbreproducteur = 0;
    for(int i=0;i<nombre;i++) {
        Fourmi* fourmi = creerfourmi(true);
        switch (fourmi->type) {
            case 0:
                colonie->nymphe = ajouteraliste(colonie->nymphe, fourmi);
                colonie->nbnymphe++;
                break;
            case 1:
                colonie->constructrice = ajouteraliste(colonie->constructrice, fourmi);
                colonie->nbconstructrice++;
                break;
            case 2:
                colonie->guerriere = ajouteraliste(colonie->guerriere, fourmi);
                colonie->nbguerriere++;
                break;
            case 3:
                colonie->chercheuse = ajouteraliste(colonie->chercheuse, fourmi);
                colonie->nbchercheuse++;
                break;
            case 4:
                colonie->potdemiel = ajouteraliste(colonie->potdemiel, fourmi);
                colonie->nbpotdemiel++;
                break;
            case 5:
                colonie->reproducteur = ajouteraliste(colonie->reproducteur, fourmi);
                colonie->nbreproducteur++;
                break;
        }
    }
    colonie->arbre = creerarbre(colonie);
    colonie->maxstockage = compterstockage(colonie->arbre);
    return colonie;
}


//-------------------------------------------------------------//

Colonie* ajoutercolonie(Colonie* liste, int nbdepart) { // pour créer une liste chainée de colonie
    Colonie* new = malloc(sizeof(Colonie));
    if(nbdepart <= 0) {
        creercolonie(new, -1);
    }else {
        creercolonie(new, nbdepart);
    }
    Colonie* prev = liste;
    if(liste == NULL) {
        return new;
    }
    while(prev->next != NULL) {
        prev = prev->next;
    }
    prev->next = new;
    nbcolonie++;

    Colonie* temp = liste;
    while (temp)
    {
        creerrelation(temp->id, new->id);
        temp = temp->next;
    }

    return liste;
}


Colonie* supprimercolonie(Colonie* monde, int id) { // supprimer une colonie
    Colonie* copie = monde;
    nbcolonie--;
    if(copie->id == id) {
        if (copie->next != NULL) {
            supprimerrelationdansmonde(monde, id);
            return copie->next;
        }
        return NULL;
    }
    while(copie->next != NULL) {
        if(copie->next->id == id) {
            copie->next = copie->next->next;
            supprimerrelationdansmonde(monde, id);
            return monde;
        }
        copie = copie->next;
    }
    supprimerrelationdansmonde(monde, id);
    return monde;
}


Colonie* trouvercolonie(Colonie* liste, int id) { // trouver une colonie dans la liste en fonction de son id
    Colonie* copie = liste;
    while (copie) {
        if (copie->id == id) {
            return copie;
        }
        copie = copie->next;
    }
    return NULL;
}

bool iddanscolonie(Colonie* colonie, int id) {
    Fourmi* liste = colonie->chercheuse;
    while(liste) {
        if(liste->id == id) {
            return true;
        }
        liste = liste->next;
    }
    return false;
}


//------------------ SECTION ZONE ---------------------
void rezetzone(Zone* zone) {
    for (int i = 0; i < zone->capmax; i++) {
        zone->chercheuseassignee[i] = -1;
    }
}


Zone* creerzone() { // creer une nouvelle zone en fonction des infos de la partie entiere
    Zone* zone = malloc(sizeof(Zone));
    char* zones[5] = {"foret", "lac", "volcan", "plaine", "montagne"};
    int lieu = rand() % 5;
    zone->id = idzone++;
    zone->nom = zones[lieu];

    if (lieu == 2) {
        zone->danger = rand() % 5 + 6;
    } else {
        zone->danger = 1 + rand() % 10;
    }

    float nombre = (idgen / idcol) / 5.0;
    int moyenne = ceil(nombre);
    int random = rand() % 3;
    zone->capmax = moyenne + random;
    zone->chercheuseassignee = malloc(zone->capmax*sizeof(int));
    int nourriturescore = rand() % 10 + 1;
    zone->nourriturescore = nourriturescore;
    rezetzone(zone);
    zone->next = NULL;
    return zone;
}

Zone* ajouterzone(Zone* zone) { // ajoute une zone a la partie (donc a la liste chainee zone)
    Zone* copie = zone;
    Zone* new = creerzone();

    if (zone == NULL) {
        return new;
    }

    while (copie->next != NULL) {
        copie = copie->next;
    }
    copie->next = new;
    return zone;
}


Zone* cherchermanger(Colonie* liste, Zone* zone) { /// ATM QUE L'ASSIGNATION;
    Zone* copie = zone;
    Fourmi* suivant = liste->chercheuse;
    int boucle = 0;
    int repere = 0;
    int total = 0;
    int totalconstru = 0;
    while (copie != NULL && repere == 0) {
        int placesOccupees = 0;
        for (int i = 0; i < copie->capmax; i++) {
            if (copie->chercheuseassignee[i] != -1) {
                placesOccupees++;
            }
        }
        if (placesOccupees < copie->capmax) {
            for (int j = 0; j < copie->capmax; j++) {
                if (copie->chercheuseassignee[j] == -1) {
                    boucle = j;
                    copie->chercheuseassignee[boucle] = suivant->id;
                    int collecte = (4 + rand() % copie->nourriturescore) * 0.4 * suivant->tier;
                    int risque = rand() % 100 + 1;

                    if (risque < 3 * copie->danger/8) {  // Rip
                        if (modemsg == true) {
                            printf("Fourmi %d fell from high place dans la zone %d.\n", suivant->id, copie->id);
                        }
                        copie->chercheuseassignee[j] = -1;
                        liste->chercheuse = supprimerfourmi(liste->chercheuse, suivant->id);
                        liste->nbchercheuse--;
                    } else {
                        if(rand()%20 == 1) {
                            liste->resconstru += collecte;
                            totalconstru += collecte;
                        }else {
                            liste->resnourriture += collecte;
                            total += collecte;
                        }
                        if (liste->resnourriture + liste->resconstru > liste->maxstockage) {
                            liste->resnourriture = liste->maxstockage;
                        }
                        if (liste->resconstru + liste->resnourriture > liste->maxstockage) {
                            liste->maxstockage = liste->maxstockage;
                        }
                    }
                    break;
                }
            }
        }
        if (placesOccupees == copie->capmax) {
            copie = copie->next;
        }
        if (suivant->next == NULL) {
            if (rand()%15 == 1) {
                if (modemsg == true) {
                    printf("La fourmi %d a trouv%ce une nouvelle zone\n", suivant->id, 130);
                    printf("Vous avez trouv%c %d nourriture\n", 130, total);
                }
                return ajouterzone(zone);

            }
            repere++;
        }
        suivant = suivant->next;
    }
    if (modemsg == true) {
        if(total != 0 && totalconstru == 0){
            printf("Vous avez trouv%c %d nourriture\n", 130, total);
        }else if(total == 0 && totalconstru != 0) {
            printf("Vous avez trouv%c %d mat%criaux\n", 130, totalconstru, 130);
        }else {
            printf("Vous avez trouv%c %d nourriture et %d mat%criaux\n", 130, total, totalconstru, 130);
        }
    }
    return zone;
}


int compterfourmidanszone(Colonie* colonie, Zone* zone) {
    int total = 0;
    for(int i=0;i<zone->capmax;i++) {
        if(iddanscolonie(colonie, zone->chercheuseassignee[i]) == true) {
            total++;
        }
    }
    return total;
}


//------------------ SECTION DIVERS ---------------------
Fourmi* checkmort(Fourmi* liste, Fourmi* fourmi) { // fonction pour voir si des fourmis doivent mourir
    if (fourmi->agemort <= fourmi->age) { // ON VERIFIE SI ELLE DOIT MOURIR
        if(modemsg == true) {
            printf("Fourmi %d morte de vieillesse\n", fourmi->id);
            statnbmortvieillesse++;
        }
        liste = supprimerfourmi(liste, fourmi->id);
        if(liste == NULL) {// ON TUE LA FOURMI EN FONCTION DE SON ID
            return NULL;
        }
        return liste;
    }if (fourmi->vie <= 0){
        if(modemsg == true) {
            printf("Fourmi %d morte de degats...\n", fourmi->id);
            statnbmortdegat++;
        }
        liste = supprimerfourmi(liste, fourmi->id);
        if(liste == NULL) {// ON TUE LA FOURMI EN FONCTION DE SON ID
            return NULL;
        }
    }
    return liste;
}


void combat(Colonie * colonie1, Colonie * colonie2)
{
    if(modemsg == true) {
        printf("Guerre entre la colonie %d et la colonie %d !\n", colonie1->id, colonie2->id);
        if(colonie1->nbguerriere == 0) {
            printf("La colonie %d gagne car la colonie %d n'a pas de guerrière\n", colonie2->id, colonie1->id);
            return;
        }
        if(colonie2->nbguerriere == 0) {
            printf("La colonie %d gagne car la colonie %d n'a pas de guerrière\n", colonie1->id, colonie2->id);
            return;
        }
    }

    int sommetier1 = 0 ;
    int sommetier2 = 0 ;

    Fourmi* copie1 = colonie1->guerriere;
    Fourmi* copie2 = colonie2->guerriere;
    while (copie1)
    {
        sommetier1 += copie1->tier;
        copie1 = copie1->next;
    }
    while (copie2)
    {
        sommetier2 += copie2->tier;
        copie2 = copie2->next;
    }
    int nbmortperdant = 0;
    int nbmortgagnant = 0;
    Colonie * gagnant = NULL;
    Colonie * perdant = NULL;
    if (sommetier1 > sommetier2)
    {
        gagnant = colonie1;
        perdant = colonie2;
    }
    else if (sommetier1 <= sommetier2)
    {
        gagnant = colonie2;
        perdant = colonie1;
    }

    if(modemsg == true) {
        printf("La colonie %d est plus forte que la colonie %d\n", gagnant->id, perdant->id);
    }
    nbmortperdant = perdant->nbguerriere/4 + rand() % perdant->nbguerriere/2;
    nbmortgagnant = gagnant->nbguerriere/8 + rand()  % gagnant->nbguerriere/4;

    for (int i=0;i<nbmortperdant;i++)
    {
        if(modemsg == true) {
            printf("Fourmi %d de la colonie %d est morte au combat...\n", perdant->guerriere->id,perdant->id);
        }
        statnbmortdegat++;
        supprimerfourmi(perdant->guerriere, perdant->guerriere->id);
        perdant->guerriere = perdant->guerriere->next;
    }
    for (int i=0;i<nbmortgagnant;i++)
    {
        if(modemsg == true) {
            printf("Fourmi %d de la colonie %d est morte au combat...\n", gagnant->guerriere->id,gagnant->id);
        }
        statnbmortdegat++;
        gagnant->guerriere = supprimerfourmi(gagnant->guerriere, gagnant->guerriere->id);
        gagnant->guerriere = gagnant->guerriere->next;
    }

    Fourmi* copiegagnant = gagnant->guerriere;
    Fourmi* copieperdant = perdant->guerriere;

    while (copiegagnant)
    {
        int degatsurgagnat = 5 + rand() % 60;
        copiegagnant->vie -= degatsurgagnat;
        checkmort(copiegagnant, copiegagnant);
        copiegagnant = copiegagnant->next;
    }
    while (copieperdant)
    {
        int degatsurperdant = 10 + rand() % 70;  // ça ça veut dire entre 10 et 70 (on fait un modulo bete quoi)
        copieperdant->vie -= degatsurperdant;
        checkmort(copieperdant, copieperdant);
        copieperdant = copieperdant->next;
    }
    statnbguerre++;
}

int comptervaleurchamps(Colonie* colonie, Noeud* arbre) { // compte le stockage total d'un arbre en fonction de ses salles de stockage
    if (arbre == NULL) {
        return 0;
    }
    int total = 0;
    if (arbre->typeunion == 3) {
        if (arbre->salle.champs.datefin == jour) {
            supprimerpartiefeuille(arbre, arbre->id);
            colonie->nbchamps--;
        }else {
            total += arbre->salle.champs.production;
        }
    }
    total += comptervaleurchamps(colonie, arbre->gauche);
    total += comptervaleurchamps(colonie, arbre->droit);
    return total;
}


//------------------ SECTION EVENT ---------------------
void predateur(Colonie *colonie) // Procédure qui simule une attaque de prédateur selon la sécurité de la colonie (dépend du nombre de guerrière)
{
    int ratio = (colonie->nbguerriere*100)/colonie->nombre; // Pourcentage de guerrière dans la colonie, sécurité maximale lorsque ratio >= 33%

    if (ratio >= 33){ // 5% de chance qu'il y ait une attaque
        if((rand()%20) == 0){
            int nbre_mort = (5*colonie->nombre)/100; // 5% de la colonie meurt
            if(nbre_mort <= 0){
                nbre_mort = 1;
            }
            for(int i = 0 ; i < nbre_mort ; i++){
                Fourmi* type = liste_aleatoire(colonie);
                supprimerfourmi_position(type, (rand())%(tailleliste(type)+1));
            }
            if(modemsg){
                printf("Une araign%ce a attaqu%c la colonie !\n", 130, 130);
                printf("%d fourmis ont ete tue \n", nbre_mort);
            }
        }
    }
    else if ((33 > ratio) && (ratio >= 22)){ // 10% de chance qu'il y ait une attaque
        if((rand()%10) == 0){
            int nbre_mort = (5*colonie->nombre)/100; // 5% de la colonie meurt
            if(nbre_mort <= 0){
                nbre_mort = 1;
            }
            for(int i = 0 ; i < nbre_mort ; i++){
                Fourmi* type = liste_aleatoire(colonie);
                supprimerfourmi_position(type, rand()%(tailleliste(type)+1));
            }
            if(modemsg){
                printf("Une araign%ce a attaqu%c la colonie !\n", 130, 130);
                printf("%d fourmis ont %ct%c tu%c \n", nbre_mort, 130, 130 ,130);
            }
        }
    }
    else if ((22 > ratio) && ratio >= 11){ // 20% de chance qu'il y ait une attaque
        if((rand()%5) == 0){
            int nbre_mort = (10*colonie->nombre)/100; // 10% de la colonie meurt
            if(nbre_mort <= 0){
                nbre_mort = 1;
            }
            for(int i = 0 ; i < nbre_mort ; i++){
                Fourmi* type = liste_aleatoire(colonie);
                supprimerfourmi_position(type, rand()%(tailleliste(type)+1));
            }
            if(modemsg){
                printf("Un araign%ce a attaqu%c la colonie !\n", 130, 130);
                printf("%d fourmis ont %ct%c tu%c \n", nbre_mort, 130, 130, 130);
            }
        }
    }
    else if (11 > ratio){ // 33% de chance qu'il y ait une attaque
        if((rand()%3) == 0){
            int nbre_mort = (10*colonie->nombre)/100; // 10% de la colonie meurt
            if(nbre_mort <= 0){
                nbre_mort = 1;
            }
            for(int i = 0 ; i < nbre_mort ; i++){
                Fourmi* type = liste_aleatoire(colonie);
                supprimerfourmi_position(type, rand()%(tailleliste(type)+1));
            }
            if(modemsg){
                printf("Un araign%ce a attaque la colonie !\n", 130);
                printf("%d fourmis ont %ct%c tu%c \n", nbre_mort, 130, 130, 130);
            }
        }
    }
}

void inondation(Colonie* colonie, Noeud* arbre) {
    if (arbre != NULL && modemsg == true) {
        printf("INONDATION EN COURS : Les salles les plus profondes de la colonie ont %ct%c d%ctruites\n", 130, 130, 130);
        supprimerfeuilles(colonie, arbre);
    }
}

void aleas(Colonie* colonie){ // Evènement aléatoires
    if(rand()%50 == 0 && saison == 3){ // 2% de chance + saison hiver
        inondation(colonie, colonie->arbre);
    }
    if(rand()%200 == 0){ // 0,5% de chance
        tempete = true;
    }
    if(rand()%200 == 0){ // 0,5% de chance
        int vol = (colonie->resnourriture*60)/100;
        if(modemsg){
            printf("La nourriture a %ct%c vol%c ! %d de nourriture a %ct%c perdu\n",130, 130, 130, vol, 130, 130);
        }
        colonie->resnourriture = (colonie->resnourriture*40)/100;
    }
    if(rand()%200 == 0){ // 0,5% de chance
        if(modemsg){
            printf("Un humain s'est amus%c à pi%ctiner des fourmis !\n10 fourmis sont mortes %ccras%ces...", 130, 130, 130, 130);
        }
        for(int i = 0 ; i < 10 ; i++){
            Fourmi* type = liste_aleatoire(colonie);
            supprimerfourmi_position(type, rand()%(tailleliste(type)+1));
        }
    }
    if(rand()%200 == 0){ // 0,5% de chance
        int recrues = (rand()%10)+1; // Nombre de fourmis recrutées jusqu'à 10
        if(modemsg){
            printf("Des fourmis qui se sont %cgar%ces de leur colonie ont %ct%c retrouv%c !\n%d fourmis ont rejoint la colonie !", 130, 130, 130,130 ,130,recrues);
        }
        for(int i = 0 ; i < recrues ; i++){
            Fourmi* fourmi = creerfourmi(true);
            switch (fourmi->type) {
                case 0:
                    colonie->nymphe = ajouteraliste(colonie->nymphe, fourmi);
                    colonie->nbnymphe++;
                    break;
                case 1:
                    colonie->constructrice = ajouteraliste(colonie->constructrice, fourmi);
                    colonie->nbconstructrice++;
                    break;
                case 2:
                    colonie->guerriere = ajouteraliste(colonie->guerriere, fourmi);
                    colonie->nbguerriere++;
                    break;
                case 3:
                    colonie->chercheuse = ajouteraliste(colonie->chercheuse, fourmi);
                    colonie->nbchercheuse++;
                    break;
                case 4:
                    colonie->potdemiel = ajouteraliste(colonie->potdemiel, fourmi);
                    colonie->nbpotdemiel++;
                    break;
                case 5:
                    colonie->reproducteur = ajouteraliste(colonie->reproducteur, fourmi);
                    colonie->nbreproducteur++;
                    break;
            }
        }
    }
}

Zone* changezone(Zone* zone) { // fonction de la honte
    Zone* copiezone = zone;
    if (modemsg == true) {
        switch (saison) {
            case 0:
                printf("C'est desormais le printemps\n");
                break;
            case 1:
                printf("C'est desormais l'%ct%c\n", 130, 130);
                break;
            case 2:
                printf("C'est desormais l'automne\n");
                break;
            case 3:
                printf("C'est desormais l'hiver\n");
                break;
        }
    }
    bool lahonte = false;
    while (copiezone) {
        if (saison == 0) {
            if (strcmp(copiezone->nom, "lac") == 0) {
                copiezone->nourriturescore +=2;
                if (copiezone->nourriturescore > 10) {
                    copiezone->nourriturescore = 10;
                }
            }
            if (strcmp(copiezone->nom, "volcan") == 0) {
                copiezone->danger +=2;
                if (copiezone->danger > 10) {
                    copiezone->danger = 10;
                }
            }
            if (strcmp(copiezone->nom, "montagne") == 0) {
                copiezone->nourriturescore +=1;
                if (copiezone->nourriturescore > 10) {
                    copiezone->nourriturescore = 10;
                }
                copiezone->danger -=2;
                if (copiezone->danger <= 0) {
                    copiezone->danger = 1;
                }
            }
        }
        if (saison == 1) {
            if (strcmp(copiezone->nom, "lac") == 0) {
                if (modemsg == true) {
                    if (lahonte == false){
                        printf("Le lac %d s'est asseche (-2 nourriture)\n", copiezone->id);
                        lahonte = true;
                    }
                }
                copiezone->nourriturescore -=2;
                if (copiezone->nourriturescore <= 0) {
                    copiezone->nourriturescore = 1;
                }
            }
            if (strcmp(copiezone->nom, "volcan") == 0) {
                if (modemsg == true) {
                    if (lahonte == false) {
                        printf("Le volcan %d gronde (+2 danger)\n", copiezone->id);
                        lahonte = true;
                    }
                }
                copiezone->danger +=2;
                if (copiezone->danger > 10) {
                    copiezone->danger = 10;
                }
            }
        }
        if (saison == 2) {
            if (strcmp(copiezone->nom, "lac") == 0) {
                copiezone->nourriturescore +=2;
                if (copiezone->nourriturescore > 10) {
                    copiezone->nourriturescore = 10;
                }
            }
            if (strcmp(copiezone->nom, "volcan") == 0) {
                copiezone->danger -=2;
                if (copiezone->danger <= 0) {
                    copiezone->danger = 1;
                }
            }
            if (strcmp(copiezone->nom, "foret") == 0) {
                if (modemsg == true) {
                    if (lahonte == false) {
                        printf("La foret %d devient orange (+1 danger, -1 nourriture)\n", copiezone->id);
                        lahonte = true;
                    }
                }
                copiezone->nourriturescore -=1;
                if (copiezone->nourriturescore <= 0) {
                    copiezone->nourriturescore = 1;
                }
                copiezone->danger +=1;
                if (copiezone->danger > 10) {
                    copiezone->danger = 10;
                }
            }
        }
        if (saison == 3) {
            if (strcmp(copiezone->nom, "lac") == 0) {
                if (modemsg == true) {
                    if (lahonte == false) {
                        printf("Le lac %d s'est gele (+2 danger)\n", copiezone->id);
                        lahonte = true;
                    }
                }
                copiezone->danger +=2;
                if (copiezone->danger > 10) {
                    copiezone->danger = 10;
                }
            }
            if (strcmp(copiezone->nom, "volcan") == 0) {
                if (modemsg == true) {
                    if (lahonte == false) {
                        printf("Le volcan %d se calme (-2 danger)\n", copiezone->id);
                        lahonte = true;
                    }
                }
                copiezone->danger -=2;
                if (copiezone->danger <= 0) {
                    copiezone->danger = 1;
                }
            }
            if (strcmp(copiezone->nom, "foret") == 0) {
                copiezone->nourriturescore +=1;
                if (copiezone->nourriturescore > 10) {
                    copiezone->nourriturescore = 10;
                }
                copiezone->danger -=1;
                if (copiezone->danger <= 0) {
                    copiezone->danger = 1;
                }
            }
            if (strcmp(copiezone->nom, "montagne") == 0) {
                if (modemsg == true) {
                    if (lahonte == false) {
                        printf("La montagne %d devient un glacier (+2 danger, -1 nourriture)\n", copiezone->id);
                        lahonte = true;
                    }
                }
                copiezone->nourriturescore -=1;
                if (copiezone->nourriturescore <= 0) {
                    copiezone->nourriturescore = 1;
                }
                copiezone->danger +=2;
                if (copiezone->danger > 10) {
                    copiezone->danger = 10;
                }
            }
        }
        copiezone = copiezone->next;
    }
    return zone;
}


Noeud* trouverNoeudParIndex(Noeud *arbre, int index) {
    if (arbre == NULL) {
        return NULL;
    }
    if (index == 0) {
        return arbre;
    }
    index--;
    Noeud *gauche = trouverNoeudParIndex(arbre->gauche, index);
    if (gauche != NULL) {
        return gauche;
    }
    return trouverNoeudParIndex(arbre->droit, index);
}

int compterNoeuds(Noeud *racine) {
    if (racine == NULL) {
        return 0;
    }
    return 1 + compterNoeuds(racine->gauche) + compterNoeuds(racine->droit);
}


Noeud* trouverNoeudAleatoire(Noeud* arbre) {
    if (arbre == NULL) {
        return NULL;
    }
    int totalNoeuds = compterNoeuds(arbre);

    if (totalNoeuds == 0) {
        return NULL;
    }
    int indexAleatoire = rand() % totalNoeuds;

    return trouverNoeudParIndex(arbre, indexAleatoire);
}

//------------------ SECTION TEMPS ---------------------
Fourmi* tempssurfourmi(Fourmi* liste, Colonie* colonie) { // fonction qui fait vivre les fourmis jour par jour une par une en parcourant une liste de fourmi
    Fourmi* tete = liste;
    Fourmi* fourmi = tete;
    while (fourmi) {
        fourmi->age++; // ON AJOUTER 1 JOUR A L'AGE
        fourmi->energie--; // ON ENLEVE LA BOUFFE DU JOUR
        if(fourmi->energie < 0) { //SI ELLE A DEJA PLUS DE BOUFFE ALORS ON PASSE DANS LES NIGATIFS
            fourmi->energie = 0;
        }
        //MANGER
        if (fourmi->energie < 5 && colonie->resnourriture >= 1) { // SI LA FOURMIE A BESOIN DE MANGER ET QU'IL RESTE DE LA BOUFFE
            if(fourmi->energie < 4 && colonie->resnourriture >= colonie->nombre+1) { // CAS SI ELLE A BESOIN DE MANGER 2 FOIS
                fourmi->energie += 2;
                colonie->resnourriture -= 2;
            }else {
                fourmi->energie++;  // ELLE MANGE
                colonie->resnourriture--; // LA RESERVE SE CONSOMME
            }
            if(fourmi->vie < 100) {  // LA FOURMI REGENE SI ELLE A BESOIN
                fourmi->vie += 5;
            }
            if(fourmi->vie > 100) { // ON NE VEUT PAS DE VIE AU DESSUS DE 100
                fourmi->vie = 100;
            }
        }
        //DEGAT
        if (fourmi->energie <= 3) {  // SI LA FOURMIE A TROP FAIM
            if(fourmi->energie == 0) { // SI ELLE A 0 EN BOUFFE ( on évie de 30/0 sinon erreur)
                fourmi->vie -= 30;
            }else { // SINON ON FAIT   - 30/ENERGIE
                fourmi->vie -= 30 / fourmi->energie;
            }
        }
        //VIEILLIR
        if(fourmi->age <= 20) {
            int prec = fourmi->type;
            fourmi->type = agemetier(fourmi->age);
            if (prec != (int)fourmi->type) {
                colonie->nymphe = supprimerfourmi(colonie->nymphe, fourmi->id);
                colonie->nbnymphe--;
                if (fourmi->type == 2) {
                    colonie->guerriere = ajouteraliste(colonie->guerriere, fourmi);
                    colonie->nbguerriere++;
                }else if (fourmi->type == 3) {
                    colonie->chercheuse = ajouteraliste(colonie->chercheuse, fourmi);
                    colonie->nbchercheuse++;
                }else if (fourmi->type == 4) {
                    colonie->potdemiel = ajouteraliste(colonie->potdemiel, fourmi);
                    colonie->nbpotdemiel++;
                }else if (fourmi->type == 5) {
                    colonie->reproducteur = ajouteraliste(colonie->reproducteur, fourmi);
                    colonie->nbreproducteur++;
                }
            }
        }
        //MOURIR
        liste = checkmort(liste, fourmi);
        if(liste == NULL) { // ON TUE LA FOURMI EN FONCTION DE SON ID
            return NULL;
        }
        fourmi = fourmi->next;
    }
    return liste;
}


Oeuf* tempssuroeuf(Colonie* colonie) { // fonction qui fait vivre un oeuf jour par jour en parcourant une liste d'oeuf
    Oeuf* copie = colonie->oeuf;
    while(copie) {
        if(copie->age == 30 && copie->royal == false) {
            if(modemsg == true) {
                printf("Un oeuf a eclot !\n");
            }
            colonie->oeuf = supprimeroeuf(copie);
            Fourmi* fourmi = creerfourmi(false);
            colonie->nymphe = ajouteraliste(colonie->nymphe, fourmi);
            colonie->nbnymphe++;
        }
        if(copie->age == 30 && copie->royal == true) {
            if(modemsg == true) {
                printf("Une nouvelle reine est n%ce, vive la Reine\n", 130);
            }
            colonie->oeuf = supprimeroeuf(copie);
            colonie->reine = creerreine(false);
            colonie->nbreine = 1;
        }
        copie->age++;
        copie = copie->next;
    }
    return colonie->oeuf;
}


Reine* tempssurreine(Colonie* colonie) { // fonction qui fait vivre la reine jour par jour
    Reine* reine = colonie->reine;
    reine->age++;
    reine->energie--;
    if(reine->age > 30) {
        if (reine->jauge <= 0) {
            if(colonie->nbreproducteur > 0) {
                if (modemsg == true) {
                    printf("Le reproducteur %d est mort pour enfanter la reine %d\n", colonie->reproducteur->id, reine->id);
                }
                supprimerfourmi(colonie->reproducteur, colonie->reproducteur->id);
                reine->jauge = 10;
            }
        }
        if(reine->jauge > 0) {
            if (rand()%3 == 1) {
                colonie->oeuf = ajouteroeuf(colonie->oeuf);
                if(modemsg == true) {
                    printf("Un oeuf a ete pondu\n");
                }
                reine->nboeufpondu++;
                reine->jauge--;
            }
        }
    }
    if (reine->energie < 5 && colonie->resnourriture >= 1) { // SI LA FOURMI A BESOIN DE MANGER ET QU'IL RESTE DE LA BOUFFE
        if(reine->energie < 4 && colonie->resnourriture >= colonie->nombre+1) { // CAS SI ELLE A BESOIN DE MANGER 2 FOIS
            reine->energie += 2;
            colonie->resnourriture -= 2;
        }else {
            reine->energie++;  // ELLE MANGE
            colonie->resnourriture--; // LA RESERVE SE CONSOMME
        }
        if(reine->vie < 100) {  // LA FOURMI REGENE SI ELLE A BESOIN
            reine->vie += 5;
        }
        if(reine->vie > 100) { // ON NE VEUT PAS DE VIE AU DESSUS DE 100
            reine->vie = 100;
        }
    }
    if (reine->energie <= 3) {  // SI LA FOURMIE A TROP FAIM
        if(reine->energie == 0) { // SI ELLE A 0 EN BOUFFE ( on évie de 30/0 sinon erreur)
            reine->vie -= 30;
        }else { // SINON ON FAIT   - 30/ENERGIE
            reine->vie -= 30 / reine->energie;
        }
    }
    if(reine->age >= reine->agemort || reine->vie <= 0) {
        return supprimerreine(colonie);
    }
    return reine;
}


void tempssurcolonie(Colonie* colonie) { // fonction qui fait vivre toutes les fourmis d'une colonie et tout ce que est lié
    colonie->maxstockage = compterstockage(colonie->arbre) + tailleliste(colonie->potdemiel) * 5;
    if (colonie->resnourriture == colonie->maxstockage) {
        if (modemsg == true) {
            if(colonie->resconstru >= 25) {
                printf("Nouvelle salle de stockage cr%ce (-25)\n", 130);
                colonie->nbstockage++;
                colonie->resconstru -= 25;
            }
        }
        ajouternoeud(colonie->arbre, 2);
    }
    if(colonie->nombre >= colonie->nbchambre * 5) {
        if (modemsg == true) {
            if(colonie->resconstru >= 15) {
                printf("Nouvelle chambre a %ct%c cr%c%c (-15)\n", 130, 130, 130, 130);
                colonie->nbchambre++;
                colonie->resconstru -= 20;
            }
        }
        ajouternoeud(colonie->arbre, 0);
    }
    if(colonie->resconstru >=  150) {
        if (modemsg == true) {
            printf("Un nouveau champs a %ct%c cr%c%c (-20)\n", 130, 130, 130, 130);
            colonie->nbchamps++;
            colonie->resconstru -= 100;
        }
        ajouternoeud(colonie->arbre, 3);
    }


    if(colonie->nbreine >= 1) {
        colonie->reine = tempssurreine(colonie);
    }else {
        if(modemsg){
            printf("%cColonie sans reine %c\n", 16, 17);
        }
    }
    aleas(colonie);
    predateur(colonie);
    tempssuroeuf(colonie);
    colonie->chercheuse = tempssurfourmi(colonie->chercheuse, colonie);
    colonie->nbchercheuse = tailleliste(colonie->chercheuse);
    colonie->guerriere = tempssurfourmi(colonie->guerriere, colonie);
    colonie->nbguerriere = tailleliste(colonie->guerriere);
    colonie->constructrice = tempssurfourmi(colonie->constructrice, colonie);
    colonie->nbconstructrice = tailleliste(colonie->constructrice);
    colonie->nymphe = tempssurfourmi(colonie->nymphe, colonie);
    colonie->nbnymphe = tailleliste(colonie->nymphe);
    colonie->reproducteur = tempssurfourmi(colonie->reproducteur, colonie);
    colonie->nbreproducteur = tailleliste(colonie->reproducteur);
    colonie->potdemiel = tempssurfourmi(colonie->potdemiel, colonie);
    colonie->nbpotdemiel = tailleliste(colonie->potdemiel);
    colonie->nombre = colonie->nbnymphe + colonie->nbconstructrice + colonie->nbchercheuse + colonie->nbguerriere + colonie->nbpotdemiel + colonie->nbreproducteur;
}


Colonie* tempssurmonde(Colonie* monde, Zone* zone) { // fonction qui fait vivre toutes les colonies et tout ce qui est lié
    jour++;
    Colonie* copie = monde;
    int saisoncopie = saison;
    checksaison();
    if(saisoncopie != saison || jour == 0){
        zone = changezone(zone);
    }

    Zone* zonecopie = zone;
    while (zonecopie != NULL) {
        rezetzone(zonecopie);
        zonecopie = zonecopie->next;
    }
    while (copie != NULL) {
        if(copie->nombre <= 0) { // CHECK SI Y'A PLUS DE FOURMI DANS LA COLONIE
            printf("__-Colonie %d-__\n", copie->id);
            printf("Nourriture : %d/%d | Construction : %d/%d | Population : %d\n", copie->resnourriture, copie->maxstockage, copie->resconstru, copie->maxstockage ,copie->nombre);
            printf("COLONIE %d EXTERMINEE\n", copie->id);
            monde = supprimercolonie(monde, copie->id);
            if(nbcolonie <= 0) {
                printf("----_______----\n");
                jeu = false;
                return monde;
            }
            if(copie->next != NULL) {
                copie = copie->next;
            }else {
                copie = NULL;
            }
        }else {
            if (modemsg == true) {
                printf("__-Colonie %d-__\n", copie->id);
                printf("Nourriture : %d/%d | Construction : %d/%d | Population : %d\n", copie->resnourriture, copie->maxstockage, copie->resconstru, copie->maxstockage ,copie->nombre);
            }
            tempssurcolonie(copie);
            int rapportchamps = comptervaleurchamps(copie, copie->arbre);
            copie->resnourriture += rapportchamps;
            if (modemsg == true) {
                if(copie->nbchamps > 0) {
                    printf("Les champs rapportent %d de nourriture (%d champs)\n", rapportchamps, copie->nbchamps);
                }
            }
            if (copie->nbchercheuse > 0 && tempete == false) {
                zone = cherchermanger(copie, zone); // FONCTION QUI FAIT CHERCHER A BOUFFER
                copie = copie->next;
            }else if(tempete == true) {
                if(modemsg){
                    printf("Il y a une tempete aujourd'hui, les chercheuses ne sont pas parties chasser\n");
                }
                tempete = false;
                copie = copie->next;
            }else{
                if(modemsg){
                    printf("Il n'y a plus de chercheuses dans la colonie\n");
                }
                copie = copie->next;
            }
        }
        if (modemsg == true) {
            printf("----_______----\n");
        }
    }
    gererrelation(monde, zone);
    return monde;
}



//------------------ SECTION CONSOLE ---------------------
void consolecolonie(Colonie* colonie) { // console pour le menu COLONIE
    char input[100];
    printf("___--- Menu de la colonie numero %d ---___\n", colonie->id);
    while(true) {
        printf(">");
        scanf(" %99s", input);
        if (strcmp(input, "quit") == 0) {
            return;
        }else if (strcmp(input, "info") == 0) {
            affichercolonie(colonie);
        }else if (strcmp(input, "nymphe") == 0) {
            printf("Il y a %d nymphe(s) :\n", colonie->nbnymphe);
            afficherliste(colonie->nymphe);
        }else if (strcmp(input, "constructrice") == 0) {
            printf("Il y a %d Constructrice(s) :\n", colonie->nbconstructrice);
            afficherliste(colonie->constructrice);
        }else if (strcmp(input, "guerriere") == 0) {
            printf("Il y a %d Guerrière(s) :\n", colonie->nbguerriere);
            afficherliste(colonie->guerriere);
        }else if (strcmp(input, "chercheuse") == 0) {
            printf("Il y a %d Chercheuse(s) :\n", colonie->nbchercheuse);
            afficherliste(colonie->chercheuse);
        }else if (strcmp(input, "potdemiel") == 0) {
            printf("Il y a %d Pot de miel :\n", colonie->nbpotdemiel);
            afficherliste(colonie->potdemiel);
        }else if (strcmp(input, "reproducteur") == 0) {
            printf("Il y a %d Reproducteur :\n", colonie->nbreproducteur);
            afficherliste(colonie->reproducteur);
        }else if (strcmp(input, "reine") == 0) {
            afficherreine(colonie);
        }else if (strcmp(input, "fourmiliere") == 0) {
            printf("Salles: %d chambre(s), %d nurserie(s), %d stockage(s), %d champs\n",colonie->nbchambre, colonie->nbnurserie, colonie->nbstockage, colonie->nbchamps);
            afficherarbre(colonie->arbre);
        }else if (strcmp(input, "tuerreine") == 0) {
            colonie->reine = supprimerreine(colonie);
        }else if (strcmp(input, "tsunami") == 0){
            inondation(colonie, colonie->arbre);
            printf("La colonie a ete inondee\n");
        }else if (strcmp(input, "tempete") == 0){
            printf("Il y aura une tempete le prochain jour\n");
            tempete = true;
        }else if (strcmp(input, "vol") == 0){
            int vol = (colonie->resnourriture*60)/100;
            printf("La nourriture a %ct%c vol%c ! %d de nourriture a %ct%c perdu\n", 130,130,130,vol,130,130);
            colonie->resnourriture = (colonie->resnourriture*40)/100;
        }else if (strcmp(input, "relation") == 0) {
            afficherrelation(colonie);
        }else if (strcmp(input, "help") == 0) {
            printf("COMMANDES COLONIES :\n  info -> Info sur la colonnie\n  {metier} -> Afficher toutes les fourmis de ce metier\n  fourmiliere -> Afficher la fourmiliere\n  relation -> Afficher les relations avec les autres colonies\n  tsunami -> provoque une inondation \n  tempete -> provoque une tempete  \n  vol -> vol de la nourriture \n  tuerreine -> tue la reine \n  quit -> Quitter le menu colonie\n");
        }else { // ERREUR
            printf("Commande non reconnue, n'oubliez pas de sortir du menu colonie si besoin\n");
        }
    }
}


bool console(Colonie* monde, Zone* zone) { // console global
    bool console = true;
    char input[100];
    int intinput=0;
    while (console) {  // BOUCLE POUR EFFECTUER DES COMMANDES CONSOLES
        printf(">");
        scanf(" %99s", input);
        if (strcmp(input, "quit") == 0) {  // COMMANDE POUR QUITTER LE JEU
            console = false;
            return false;
        }
        if (strcmp(input, "colonie") == 0) { // COMMANDE LISTE POUR AVOIR LESN INFOS D'UNE COLONNIE
            if(nbcolonie == 0 || nbcolonie == 1) {
                printf("gotcha\n");
            }else {
                printf("A quelle colonie voulez vous acceder : ");
                scanf("%d", &intinput);
            }
            Colonie* menucolonie = trouvercolonie(monde, intinput);
            if(menucolonie != NULL) {
                consolecolonie(menucolonie);
                printf("-----_________-----\n");
            }else {
                printf("Colonie introuvable\n");
            }
        }else if (strcmp(input, "msg") == 0)
        {
            if(modemsg == true) {
                modemsg = false;
                printf("Message desactive\n");
            }else {
                modemsg = true;
                printf("Message active\n");
            }
        }else if (strcmp(input, "debug") == 0)
        {
            if(debug == true) {
                debug = false;
                printf("Debug d%csactiv%c\n", 130, 130);
            }else {
                debug = true;
                printf("Debug activ%c\n", 130);
            }
        }else if (strcmp(input, "combat")== 0)
        {
            if (nbcolonie < 2)
            {
                printf("Nombre de colonie insuffisant\n");
            }
            else
            {
                int colofight1;
                int colofight2;
                printf("Choisissez la premiere colonie : ");
                scanf("%d", &colofight1);
                printf("\n Choisissez la deuxieme colonie : ");
                scanf("%d", &colofight2);

                Colonie * colonie1 = trouvercolonie(monde, colofight1);
                if (colonie1 != NULL)
                {
                    Colonie * colonie2 = trouvercolonie(monde, colofight2);
                    if (colonie2 != NULL)
                    {
                        combat(colonie1,colonie2);
                    }
                    else
                    {
                        printf("Colonie introuvable");
                    }
                }
                else
                {
                    printf("Colonie introuvable");
                }
            }
        }else if (strcmp(input, "next") == 0 || strcmp(input, "n") == 0) { // COMMANDE NEXT POUR PASSER AU JOUR SUIVANT
            console = false;
        }else if (strcmp(input, "info") == 0) { // COMMANDE NEXT POUR PASSER AU JOUR SUIVANT
            afficherinfo();
        }else if (strcmp(input, "zone") == 0) { // COMMANDE NEXT POUR AFFICHER LES ZONES
            afficherlistezone(zone);
        }else if (strcmp(input, "skip") == 0 ) { // COMMANDE SKIP PLUSIEURS JOURS
            int jourskip = 0;
            printf("Combien de jour voulez-vous passer : ");
            scanf("%d", &jourskip);
            if (debug == false) {
                modemsg = false;
            }
            for(int i=0;i<jourskip;i++) {
                if (debug == true) {
                    printf("JOUR : %d\n", jour);
                }
                monde = tempssurmonde(monde, zone);
                if(jeu == false) { // ON FAIT TOURNER LE JEU
                    return false;
                }
            }
            modemsg = true;
            console = false;
        } else if (strcmp(input, "help") == 0) { // COMMANDE INFORMATION
            printf("COMMANDES:\n  colonie -> Menu de la colonie\n  next -> Passer au jour suivant\n  skip {n} -> Passer n nombre de jours\n zone -> info sur les zones\n  msg -> Enlever les messages\n  quit -> quitter la simulation\n");
        } else { // ERREUR
            printf("Commande non reconnue\n");
        }
    }
    return true;
}
