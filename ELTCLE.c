#include <stdio.h>
#include <stdlib.h>
#include "ELTPRIM.h"

#define ELEMENT_VIDE NULL

ELEMENT elementCreer() {
    ELEMENT e = (ELEMENT)malloc(sizeof(CLE));
    if (e != NULL) {
        e->a=0;
        e->b=0;
    }
    return e;
}

void elementDetruire(ELEMENT elt) {
    free(elt);
}

void elementLire(ELEMENT *elt) {
char x;
printf(" \n1:") ;
scanf("%d", &((*elt)->a));
 //PROBLEME ICIII
printf(" \n2:") ;
scanf("%d", &((*elt)->b));

x=getchar();
}

void elementAfficher(ELEMENT elt) {
printf("(%i,%i)",elt->a,elt->b);
}

void elementAffecter(ELEMENT *e1, ELEMENT e2) {
    *e1=e2; // Copie de la chaîne de la phrase
}


void elementCopier(ELEMENT *e1, ELEMENT e2) {
memccpy(*e1,e2,sizeof(CLE));
}


int elementComparer(ELEMENT e1, ELEMENT e2)
{
    if((e1->a==e2->a) && (e1->b==e2->b))
        return 1;
else
    return 0; }
