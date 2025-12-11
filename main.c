/**************************************** LIBRARIES & FILES ***************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>
#include <unistd.h>
#include<windows.h>
#include<conio.h>
#include<mmsystem.h>
#define MAX 300
#include "ELTPRIM.h"
#include "LSTPRIM.h"
#include "PILEPRIM.h"
#include "ELTPRIMA.h"
#include "LSTPRIMA.h"

/********************************EXTRACTION DES PHRASES *********************************************************************************/

LISTE1 lireFichierTXT(char *nomFichier, int nombreLignes) {
    FILE *fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        printf("Impossible d'ouvrir le fichier %s\n", nomFichier);
        exit(EXIT_FAILURE);
    }

    LISTE1 originale = listeCreer1();
    char ligne[longmax];
    int lignesLues = 0;

    while (lignesLues < nombreLignes && fgets(ligne, longmax, fichier) != NULL) {

        ligne[strcspn(ligne, "\n")] = '\0';

        ELEMENT1 nouvelElement = elementCreer1();

        strcpy(nouvelElement->ph, ligne);

        inserer1(originale, nouvelElement, listeTaille1(originale) + 1);

        lignesLues++;
    }

    fclose(fichier);
    return originale;
}
/***************************************** USED METHODS ********************************************************************************/
int pgcd(int a, int b) {
    int temp;
    while (b != 0) {
        temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

bool estPremier(int n) {
    if (n <= 1) {
        return false;
    }
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

int genererNombrePremier_e(int min, int max, int phi_n) {

    int nombre;
    do {
        nombre = rand() % (max - min + 1) + min;
    } while (!estPremier(nombre) || pgcd(nombre, phi_n) != 1 || nombre >= phi_n || nombre <= 1);
    return nombre;
}



// Fonction pour générer des nombres premiers aléatoires
int genererNombrePremierAleatoire() {
    int nombre;
    do {
        nombre = rand() % 100+17;
    } while (!estPremier(nombre));
    return nombre;
}


// Fonction pour former les clés selon l'algorithme RSA
void formerCles(int tableauPremiers[], int tailleTableau, int *d, int *n, int *e, int *phi_n) {

    // Choisir le premier nombre premier aléatoirement
    int index1 = rand() % tailleTableau;
    int p = tableauPremiers[index1];

    // Choisir un second nombre premier distinct aléatoirement
    int index2;
    do {
        index2 = rand() % tailleTableau;
    } while (tableauPremiers[index2] == p && p*tableauPremiers[index2]>255 );

    int q = tableauPremiers[index2];
    *n = p * q;
    *phi_n = (p - 1) * (q - 1);
    *e = genererNombrePremierAleatoire();
    while (*e < 2 || *e > 50|| pgcd(*e, *phi_n) != 1) {
        *e = genererNombrePremierAleatoire();
    }

    // Calculer d tel que d * e ≡ 1 (mod φ(n))
    *d = 0;
    for (*d = 2; *d < *phi_n; (*d)++) {//WHILE
        if ((*e * *d) % *phi_n == 1) {
            break; // Trouver d tel que d * e ≡ 1 (mod φ(n))
        }
    }
}

ELEMENT1 convertirEnASCII(ELEMENT1 element) {
    char ascii[400]; // Tableau pour stocker la traduction en code ASCII

    // Parcourir la chaîne caractère par caractère et stocker les codes ASCII
    strcpy(ascii, "");
    for (int i = 0; i < strlen(element->ph); i++) {
        sprintf(ascii + strlen(ascii), "%d ", (int)element->ph[i]);
    }

    // Créer un nouvel élément pour stocker la traduction en code ASCII
    ELEMENT1 asciiElement = (ELEMENT1)malloc(sizeof(phrase));
    if (asciiElement == NULL) {
        fprintf(stderr, "Erreur d'allocation de mémoire\n");
        exit(EXIT_FAILURE);
    }

    strcpy(asciiElement->ph, ascii);

    return asciiElement;
}


void remplirTabASCII(int tabASCII[], int *taille, ELEMENT1 element) {
    int index = 0;

    char *ptr = strtok(element->ph, " ");
    while (ptr != NULL) {
        tabASCII[index++] = atoi(ptr);
        ptr = strtok(NULL, " ");
    }

    *taille = index+1;
}


// Fonction pour calculer la puissance modulo (M^e mod n)
int puissanceModulo(int M_C, int e_d, int n) {
    int resultat = 1;
    for (int i = 0; i < e_d; i++) {
        resultat = (resultat * M_C) % n;
    }
    return resultat;
}

void chiffrer(int tab[], int taille, int e, int n) {
    // Chiffrement de chaque élément du tableau
    for (int i = 0; i < taille; i++) {
         tab[i]= puissanceModulo(tab[i],e,n);
        }

}
void dechiffrer(int tab[],int taille , int d,int n)
 // dehiffrement de chaque élément du tableau
{
     for (int i = 0; i < taille; i++) {
         tab[i]= puissanceModulo(tab[i],d,n);
        }

}


void asciiAcara(int tableau[], int taille,ELEMENT1 element) {
    int i;
    for (i = 0; i < taille; i++) {
        element->ph[i] = (char)tableau[i];
       // printf("\n element %i=%c\n",i,element->ph[i]);
    }
    element->ph[taille] = '\0'; // Ajouter le caractère de fin de chaîne
}


void entierAcara(int tableau[], int taille, ELEMENT1 e) {
    int i, j = 0;
    for (i = 0; i < taille; i++) {
        int num = tableau[i];
        while (num > 0) {
            e->ph[j++] = (num % 10) + '0';// Convertir le chiffre en caractère ASCII
            num /= 10;
        }
        // Inverser les chiffres stockés pour obtenir l'ordre correct:les chiffres sont stockés de droite à gauche
        // Cependant nous voulons que les chiffres soient affichés de gauche à droite
        int k;
        for (k = 0; k < j / 2; k++) {
            char temp = e->ph[k];
            e->ph[k] = e->ph[j - k - 1];
            e->ph[j - k - 1] = temp;
        }
    }
    e->ph[j] = '\0'; // Ajouter le caractère de fin de chaîne

}




/*************************************************** MAIN *************************************************************************************/

int main() {

    char code[20];
    int k;
    sleep(1);
    printf("                                      CIA CLASSIFIED FILE\n");
    sleep(2);
    printf("mission:");
    sleep(1.5);
    printf("SECRETS DECODED\n");
    sleep(1.5);
    printf("time period:");
    sleep(1.5);
    printf("1939-1945\n");
    sleep(1.5);
    printf("agent:");
    sleep(1.5);
    printf("RIHAB BOUSLEMA\n");
    sleep(1);
    printf("to continue enter passcode :\n\n                                       ");
    scanf("%s",code);

    k=3;
    while ((strcmp(code,"Enigma1941")) && (k>0))
       {
           printf(" wrong ,you have %i more attempts left:\n ",k);
           k--;
        scanf("%s", code);

       }
       if (k==0)
       {
          printf("                                            ");
          flashColor("ACCESS DENIED","red");
          printf("\n\n");
        return 0;
       }

       else
        {
        system("cls");
        printf("\n                                            ");
        flashColor("ACCESS GRANTED!","green");
        printf("\n");
        sleep(1);
        system("cls");
        sleep(1);

    }





    sleep(1);
    int X;
    printf("\nenter number of lines to decrypt (up to 50):");
    scanf("%i",&X);
    while (X<1 || 50<X){
    printf("\ninvalid number\nenter number of lines: ");
    scanf("%i",&X);
    }

    LISTE1 original = lireFichierTXT("a chiffrer.txt", X);

// Initialiser le générateur de nombres aléatoires avec une graine basée sur le temps actuel
    srand(time(NULL));
    int tableauPremiers[MAX];
    int tailleTableau = 0;
     while (tailleTableau < MAX) {
        tableauPremiers[tailleTableau++] = genererNombrePremierAleatoire();
    }
    int n, d, e, phi_n,i;
    PILE PRIV=PileCreer();
    PILE PUB=PileCreer();
    ELEMENT cle_pr;
    ELEMENT cle_pu;
    for (i=1;i<=X;i++)

    {

        formerCles(tableauPremiers, tailleTableau, &d, &n, &e, &phi_n);
        cle_pr=elementCreer();
        cle_pu=elementCreer();
        cle_pr->a=d;
        cle_pr->b=n;
        cle_pu->a=e;
        cle_pu->b=n;
        Empiler(PRIV,cle_pr);
        Empiler(PUB,cle_pu);
    }



    LISTE1 listeASCII=listeCreer1();
    ELEMENT1 ascii ;
    int j;
    for(j=1;j<=listeTaille1(original);j++)
    {
        ascii=elementCreer1();
        ascii=convertirEnASCII(recuperer1(original, j));
        inserer1(listeASCII,ascii,j);
    }


int tabASCII[100];
int taille;
LISTE1 crypted=listeCreer1();
LISTE1 decrypted=listeCreer1();
ELEMENT1 C;
ELEMENT1 D;

for (i=1;i<=listeTaille1(original);i++)
{
    taille=0;
    C=elementCreer1();
    D=elementCreer1();
    remplirTabASCII(tabASCII,&taille,recuperer1(listeASCII,i));
    chiffrer(tabASCII,taille-1,Sommet(PUB)->a,Sommet(PUB)->b);
    entierAcara(tabASCII,taille-1,C);
    inserer1(crypted,C,i);
    dechiffrer(tabASCII,taille-1,Sommet(PRIV)->a,Sommet(PRIV)->b);
    asciiAcara(tabASCII,taille-1,D);
    inserer1(decrypted,D,i);
    sleep(1);
    printf("\n\n                                            LINE %i\nCRYPTED:\n",i);
    elementAfficher1(recuperer1(crypted,i));
    sleep(1);
    printf("\nDECRYPTED:\n");
    elementAfficher1(recuperer1(decrypted,i));
    Depiler(PUB);
    Depiler(PRIV);
}
sleep(2);
printf("\n\n                                               END");
sleep(1);
printf(" OF ");
sleep(1);
printf("OPERATION");
sleep(1);
printf(".");
sleep(1);
printf(".");
sleep(1);
printf(".");
system("cls");
printf("\n\n                                                  SHUTTING DOWN IN\n\n");
sleep(1);
printf("                                                           3\n\n\n");
sleep(1);
printf("                                                           2\n\n\n");
sleep(1);
printf("                                                           1\n\n\n\n");
sleep(1);
system("cls");

/*********************************************** PARTIE AFFICHAGE *************************************************************************/
/*
printf("\n\n Tableau des nombres premiers :\n");
for (int i = 0; i < MAX; i++)
    printf("%d ", tableauPremiers[i]);



printf("liste originale des phrases :\n");
listeAfficher1(original);
printf("\n\n");

printf("listeASCII :\n");
listeAfficher1(listeASCII);
printf("\n\n");


printf("pile privé :\n");
PileAfficher(PRIV);
printf("\n\n");

printf("pile publique :\n");
PileAfficher(PUB);
printf("\n\n");

printf("\nCRYPTED LINES  =\n");
sleep(1);
listeAfficher1(crypted);
sleep(2);
//system("cls");
printf("\n\nDECRYPTED LINES =\n");
sleep(1);
listeAfficher1(decrypted);




*/
/********************************************** LIBERATION DE MEMOIRE *************************************************************/
    listeDetruire1(original);
    listeDetruire1(crypted);
    listeDetruire1(decrypted);
    listeDetruire1(listeASCII);
    PileDetruire(PUB);
    PileDetruire(PRIV);
    free(tabASCII);
    free(tableauPremiers);
    return 0;
}





