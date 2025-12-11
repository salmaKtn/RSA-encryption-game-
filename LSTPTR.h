#ifndef LSTPTR_H_INCLUDED
#define LSTPTR_H_INCLUDED
#include "ELTPRIM.h"
typedef struct structNoeud {

ELEMENT info;
struct structNoeud * suivant;
} structNoeud, * NOEUD;

typedef struct {
NOEUD tete;
int lg;
} laStruct,*LISTE;



#endif // LSTPTR_H_INCLUDED
