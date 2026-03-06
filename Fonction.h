#ifndef FONCTION_H
#define FONCTION_H
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

extern int jour;
extern int idgen;
extern int idcol;
extern int idoeuf;
extern int idnoeud;
extern int idzone;
extern int idrelation;
extern bool msg;
extern bool modemsg;
extern bool debug;
extern bool tempete;
extern int nbcolonie;
extern int saison;
extern int statnbguerre;
extern int statnbmortdegat;
extern int statnbmortvieillesse;
extern bool jeu;



enum typefourmi { //METIER DES FOURMIS
    Nymphe, // 0
    Constructrice, // 1
    Guerriere, // 2
    Chercheuse, // 3
    Potdemiel, // 4
    Reproducteur // 5
};



typedef struct Fourmi {   // STRUCTURE FOURMI
    int id; // id de la fourmi
    int energie; // energie (max 5)
    int vie; // vie de la fourmi sur 100
    enum typefourmi type; // métier de la fourmi
    int age; // age de la fourmi (+1 a chaque jour)
    int agemort; // mort de la fourmie (de vieillesse)
    int tier;
    struct Fourmi* next; // next pour la liste chainée
} Fourmi;


typedef struct Oeuf { // Structure pour les oeufs
    int id;
    int age; // age de l'oeuf avec éclosion a un age précis
    bool royal; //si l'oeuf contient une future reine ou non
    struct Oeuf* next; // list chainée d'eouf
} Oeuf;


typedef struct Reine {
    int id; // id de la fourmi
    int energie; // energie (max 5)
    int vie; // vie de la fourmi sur 100
    int age; // age de la fourmi (+1 a chaque jour)
    int agemort; // mort de la fourmie (de vieillesse)
    int nboeufpondu;
    int jauge; // jauge pour reproducteur
} Reine;

// ---------- pour les arbres ----------
typedef struct Chambre {
    char* nom;
    int maxhabitant;
    int nbhabitant; // nb d'hbitant actuel
} Chambre;


typedef struct Stockage {
    char* nom;
    int maxstockage; // stockage max
} Stockage;

typedef struct Nurserie {
    char* nom;
    int maxoeuf;
} Nurserie;


typedef struct Champs {
    char* nom;
    int production;
    int datefin;
} Champs;

union Salles {
    Chambre chambre;
    Nurserie nurserie;
    Stockage stockage;
    Champs champs;
};


typedef struct Noeud {
    int id;
    union Salles salle;
    int typeunion; //0 = chambre, 1 = nurserie, 2 = stockage, 3 = champs
    struct Noeud* gauche;
    struct Noeud* droit;
} Noeud;


typedef struct Colonie { // STRUCTURE COLONIE
    int id; //id de la colonnie (on en aura peut etre besoin)
    int resnourriture; // reserve de nourriture
    int resconstru;
    int maxstockage; // reserver max de la nouritture
    int nombre;  // nombre de fourmi dans la colonnie
    Fourmi* nymphe; // liste chainée
    int nbnymphe; // nombre d'nymphe
    Fourmi* constructrice; // liste chainée
    int nbconstructrice;
    Fourmi* guerriere; // liste chainée
    int nbguerriere;
    Fourmi* chercheuse; // liste chainée
    int nbchercheuse;
    Fourmi* potdemiel; // liste chainée
    int nbpotdemiel;
    Fourmi* reproducteur; // liste chainée
    int nbreproducteur;
    Reine* reine; // liste chainée
    int nbreine;
    Oeuf* oeuf;
    Noeud* arbre; // arbre
    int nbnurserie; // nombre de chaque piece
    int nbchambre;
    int nbstockage;
    int nbchamps;
    struct Colonie* next;
} Colonie;


typedef struct zone{
    char* nom; //nom de la zone
    int danger; // son score de danger
    int id;
    int nourriturescore; // son score de nourriture
    int capmax; // sa capacite max
    int* chercheuseassignee;
    struct zone* next; // liste chainée
} Zone;


//--------- SECTION RELATION -------
typedef struct Relation
{
    int ID;// id de la colonie visee
    int valeur;// score de la relation
    char* statut;// ennemi, mauvaise entente, bonne entente, allié
    struct Relation * next;

}Relation;


typedef struct Presence
{
    int colonieID;
    int nombrefourmis;
    struct Presence * next;
}Presence;



int tailleliste(Fourmi* liste);
void checksaison();
int agemetier(int age);
Fourmi* liste_aleatoire(Colonie* colonie);
void afficherzone(Zone* zone);
void afficherlistezone(Zone* liste);
void afficherfourmi(Fourmi* f);
void afficherliste(Fourmi* liste);
void affichercolonie(Colonie* colonie);
void affichermonde(Colonie* monde);
void afficherreine(Colonie* colonie);
void afficherinfo();
void afficherrelation(Colonie* colonie);
int compterstockage(Noeud* arbre);
int comptervaleurchamps(Colonie* colonie, Noeud* arbre);
Nurserie* creernurserie();
Chambre* creerchambre();
Stockage* creerstockage();
Champs* creerchamps();
Noeud* creernoeud(int type);
Noeud* ajouternoeud(Noeud* arbre, int type);
Noeud* creerarbre(Colonie* colonie);
bool estfeuille(Noeud* arbre);
void supprimerfeuilles(Colonie* colonie, Noeud* arbre);
void afficherarbre(Noeud* arbre);
Oeuf* creeroeuf();
Oeuf* supprimeroeuf(Oeuf* liste);
Oeuf* ajouteroeuf(Oeuf* liste);
int taillelisteoeuf(Oeuf* liste);
Reine* creerreine(bool mode);
Reine* supprimerreine(Colonie* colonie);
Fourmi* creerfourmi(bool mode);
Fourmi* ajouteraliste(Fourmi* liste, Fourmi* fourmi);
Fourmi* supprimerfourmi(Fourmi* liste, int id);
Fourmi* supprimerfourmi_position(Fourmi* liste, int i);
Colonie* creercolonie(Colonie* colonie, int nbdepart);
void creerrelation(int id1, int id2);
Colonie* ajoutercolonie(Colonie* liste, int nbdepart);
Colonie* supprimercolonie(Colonie* monde, int id);
Colonie* trouvercolonie(Colonie* liste, int id);
void rezetzone(Zone* zone);
Zone* creerzone();
Zone* ajouterzone(Zone* zone);
Zone* cherchermanger(Colonie* liste, Zone* zone);
Fourmi* checkmort(Fourmi* liste, Fourmi* fourmi);
void combat(Colonie* colonie1, Colonie* colonie2);
void predateur(Colonie* colonie);
void inondation(Colonie* colonie, Noeud* arbre);
void aleas(Colonie* colonie);
Zone* changezone(Zone* zone);
Noeud* trouverNoeudParIndex(Noeud* arbre, int index);
int compterNoeuds(Noeud* racine);
Noeud* trouverNoeudAleatoire(Noeud* arbre);
Fourmi* tempssurfourmi(Fourmi* liste, Colonie* colonie);
Oeuf* tempssuroeuf(Colonie* colonie);
Reine* tempssurreine(Colonie* colonie);
void tempssurcolonie(Colonie* colonie);
Colonie* tempssurmonde(Colonie* monde, Zone* zone);
void consolecolonie(Colonie* colonie);
bool console(Colonie* monde, Zone* zone);
Presence* checkpresence(Colonie * colonie, Zone * zone);
void interactionfourmi(Colonie*colonie, Zone* zone, Presence * presence);
bool iddanscolonie(Colonie* colonie, int id);
int compterfourmidanszone(Colonie* colonie, Zone* zone);
void gererrelation(Colonie* monde, Zone* zone);
Relation* supprimerrelation(Relation* relation, int id);
void supprimerrelationdansmonde(Colonie* monde, int id);
void echange(Colonie * colonie1, Colonie * colonie2);
char* majstatut(int valeur);
void synchrorelation(Colonie *monde, int id1, int id2, int nouvellevaleur);


#endif