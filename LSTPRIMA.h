#ifndef LSTPRIMA_H_INCLUDED
#define LSTPRIMA_H_INCLUDED

#include "ELTPRIMA.h"
#include "LSTSDDA.h"

LISTE1 listeCreer1(void);
void listeDetruire1(LISTE1);
int estVide1(LISTE1);
int estSaturee1(LISTE1);
int listeTaille1(LISTE1);
ELEMENT1 recuperer1(LISTE1, int);
int inserer1(LISTE1, ELEMENT1,int);
int supprimer1(LISTE1, int);
void listeAfficher1(LISTE1);
LISTE1 listeCopier1(LISTE1);
int listeComparer1(LISTE1, LISTE1);

#endif // LSTPRIMA_H_INCLUDED
