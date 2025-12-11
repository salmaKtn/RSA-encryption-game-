#include <stdlib.h>
#include <stdio.h>
#include "LSTPRIMA.h"

void noeudDetruire1(NOEUD1 n){
    elementDetruire1(n->info);
    free(n);
}
NOEUD1 noeudCreer1(ELEMENT1 e){
    NOEUD1 n;
    n=(NOEUD1)malloc(sizeof(structNoeud1));
    if(!n){
        printf("\n espace insuffisante pour creer un noeud \n");
    }
    else{
        elementAffecter1(&n->info,e);
        n->suivant=NULL;
    }
    return n;
}
int listeTaille1(LISTE1 L){
    return L->lg;
}
LISTE1 listeCreer1(){
    LISTE1 L;
    L=(LISTE1)malloc(sizeof(laStruct1));
    if(!L){
        printf("\n espace insuffisante pour la creation de la liste \n");
    }
    else{
        L->lg=0;
        L->tete=NULL;
    }
    return L;
}
int estSaturee1(LISTE1 L){
    NOEUD1 temp;
    int saturee=1;
    temp=(NOEUD1)malloc(sizeof(structNoeud1));
    if(temp!=NULL){
        saturee=0;
        free(temp);
    }
    return saturee;
}
void listeDetruire1(LISTE1 L){
    NOEUD1 p,q;
    q=L->tete;
    for(int i=1;i<=listeTaille1(L);i++){
        p=q;
        q=q->suivant;
        noeudDetruire1(p);
    }
    free(L);
}
int inserer1(LISTE1 L,ELEMENT1 elt,int pos){
    int succee=1;
    NOEUD1 n,p,q;
    if(estSaturee1(L)){
        printf("\n mémoire insuffisante pour ajouter un élément a la liste \n");
        succee=0;
    }
    else{
        if(pos<1 || pos>listeTaille1(L)+1){
            printf("\n position invalide \n");
            succee=0;
        }
        else{

            n=noeudCreer1(elt);
            if(pos==1){
                n->suivant=L->tete;
                L->tete=n;
            }
            else{
                int i;
                q=L->tete;
                for(i=1;i<pos;i++){
                    p=q;
                    q=p->suivant;
                }
                p->suivant=n;
                n->suivant=q;

            }
            L->lg++;
        }
    }
    return succee;
}
int estVide1(LISTE1 L) {
    return (L->lg == 0);
}
int supprimer1 (LISTE1 L, int pos ){
    int i;
    int succee=1;
    NOEUD1 p, q;
    if (estVide1(L)) {
        printf ("\nListe vide\n");
        succee=0;
    }
    else {
        if ((pos < 1) || (pos > L->lg)){
            printf ("\nPosition invalide");
            succee=0;
        }

        else{
            q = L->tete;
            if (pos == 1)
            L->tete=L->tete->suivant;
            else {
                for (i=1; i<pos; i++) {
                    p = q;
                    q = q->suivant;
                }
                p->suivant=q->suivant;
            }
            noeudDetruire1(q);
            (L->lg)--;

        }
    }
    return succee;
}
ELEMENT1 recuperer1(LISTE1 L, int pos) {
    ELEMENT1 elt= elementCreer1();
    int i;
    NOEUD1 p;
    if (estVide1(L))
        printf ("\nListe vide");
    else {
        if ((pos < 1) || (pos > L->lg))
            printf ("\nPosition invalide");
        else {
            p= L->tete;
            for (i=1; i<pos; i++)
                p = p->suivant;
            elementAffecter1(&elt,p->info);
        }

    }
    return(elt);
}
void listeAfficher1(LISTE1 L){
    int i=1;
    NOEUD1 p;
    p= L->tete;
    for(i = 1;i <= L->lg; i++) {
        elementAfficher1(p->info);
        p= p->suivant;
    }
}
LISTE1 listeCopier1(LISTE1 L){
    LISTE1 LR = listeCreer1();
    int i;
    ELEMENT1 elt;
    for(i = 1;i <= L->lg; i++) {
        elt=elementCreer1();
        elementCopier1(&elt, recuperer1(L,i));
        inserer1(LR,elt, i);
    }
    return LR;
}
int listeComparer1(LISTE1 L1,LISTE1 L2 )
{
    int test= 1;
    int i=1;
    if (listeTaille1(L1) != listeTaille1(L2)) test= 0;
    while ((i<=listeTaille1(L1)) && (test)) {
        if(elementComparer1(recuperer1(L1,i),recuperer1(L2,i))!=0)
            test=0;
        i++;
    }
    return test;
}
