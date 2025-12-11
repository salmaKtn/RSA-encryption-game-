#ifndef LSTCHR_H_INCLUDED
#define LSTCHR_H_INCLUDED
#include "ELTPRIMA.h"
typedef struct structNoeud1{

ELEMENT1 info;
struct structNoeud1 * suivant;
} structNoeud1, * NOEUD1;

typedef struct {
NOEUD1 tete;
int lg;
} laStruct1,*LISTE1;



#endif // LSTCHR_H_INCLUDED
