#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "ELTPRIMA.h"
#define ELEMENT1_VIDE NULL

ELEMENT1 elementCreer1() {
    ELEMENT1 e = (ELEMENT1)malloc(sizeof(phrase));
    if (e != NULL) {
        e->ph[0] = '\0';
    }
    return e;
}

void elementDetruire1(ELEMENT1 elt) {
    free(elt);
}

void elementLire1(ELEMENT1 *elt) {
    printf("Entrez une phrase : ");
    fgets((*elt)->ph, sizeof((*elt)->ph), stdin); // Lecture de la phrase depuis l'entrée standard
    // Supprimer le caractère de nouvelle ligne de la fin de la phrase si nécess
}

void elementAfficher1(ELEMENT1 elt) {
    printf("%s\n", elt->ph);
    sleep(0.9);
}

void elementAffecter1(ELEMENT1 *e1, ELEMENT1 e2) {
    *e1=e2; // Copie de la chaîne de la phrase
}

void elementCopier1(ELEMENT1 *e1, ELEMENT1 e2) {
    elementAffecter1(e1, e2); // Dans ce cas, la copie est identique à l'affectation
}

int elementComparer1(ELEMENT1 e1, ELEMENT1 e2) {
    return strcmp(e1->ph, e2->ph); // Comparaison de deux chaînes de caractères
}
