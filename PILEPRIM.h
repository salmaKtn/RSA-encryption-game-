#ifndef PILEPRIM_H_INCLUDED
#define PILEPRIM_H_INCLUDED
#include "ELTPRIM.h"
#include "PILESDD.h"


PILE PileCreer(void);
void PileDetruire(PILE);
int EstVide(PILE);
int EstSaturee(PILE);
int PileTaille(PILE);
ELEMENT Sommet(PILE);
int Empiler(PILE, ELEMENT);
ELEMENT Depiler(PILE);
void PileAfficher(PILE);
PILE PileCopier(PILE);
int PileComparer(PILE, PILE);



#endif // PILEPRIM_H_INCLUDED
