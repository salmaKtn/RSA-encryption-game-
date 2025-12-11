#include <stdlib.h>
#include <stdio.h>
#include "PILEPRIM.h"

PILE PileCreer(void)
{
return listeCreer();

}

void PileDetruire(PILE P){
listeDetruire(P);

}

void PileAfficher(PILE P) {
listeAfficher(P);
}

int PileTaille(PILE P) {
return (listeTaille(P));
}

int Empiler (PILE P, ELEMENT e) {
return inserer(P, e, PileTaille(P)+1);
}

ELEMENT Depiler (PILE P ) {
ELEMENT elt;
int x;
elt = recuperer(P, PileTaille(P));
x= supprimer(P, PileTaille(P));
return elt;
}

ELEMENT Sommet(PILE P) {

return recuperer(P, PileTaille(P));
}

PILE PileCopier(PILE P){
return listeCopier(P);
}

int PileComparer (PILE P1, PILE P2 )
{
return listeComparer(P1, P2);
}

int EstVide(PILE p)
{
    return estVide(p);
}

int EstSaturee(PILE P)
{
    return estSaturee(P);
}
