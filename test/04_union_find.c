#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include <union_find.h>



int main() {
    int taille = 6;
    ufind_t repr;

    fprintf(stderr, "## Test des fonctions basiques du module union_find\n");

    fprintf(stderr, "<= Création d'une partition de singletons \n");
    repr = new_part(taille);
    assert(NULL != repr);
    fprintf(stderr, "=> Création OK :\n");

    // on doit avoir {{0};{1};{2};{3};{4};{5}}
    fprintf(stderr, "=> Affichage de la partition {{0};{1};{2};{3};{4};{5}} :\n");
    ufind_print(repr,taille);
    printf("\n");

    // on doit avoir {{0};{1;4};{2};{3};{5}}
    fprintf(stderr, "<= Fusion des ensembles 1 et 4\n");
    assert(fusion(repr,1,4) == 0);
    assert( representant(1,repr) == representant(4,repr)); //ils doivent avoir les mêmes représentants
    assert( representant(1,repr) != representant(2,repr)); // pas de raison que tout l'ensemble ait le même représentant
    fprintf(stderr, "=> Fusion OK :\n");
    printf("\n");

    // on doit avoir {{0};{1;4;2};{3};{5}}
    fprintf(stderr, "<= Fusion des ensembles 1 et 2\n");
    assert(fusion(repr,1,2) == 0);
    assert( representant(1,repr) == representant(4,repr)); //ils doivent avoir les mêmes représentants
    assert( representant(1,repr) == representant(2,repr));
    fprintf(stderr, "=> Fusion OK :\n");
    printf("\n");
    ufind_print(repr,taille);

    // on doit avoir {{0};{1;4;2};{3;5}}
    fprintf(stderr, "<= Fusion des ensembles 3 et 5\n");
    assert(fusion(repr,5,3) == 0);
    assert( representant(3,repr) == representant(5,repr)); //ils doivent avoir les mêmes représentants
    assert( representant(3,repr) != representant(2,repr)); // pas de raison que tout l'ensemble ait le même représentant
    fprintf(stderr, "=> Fusion OK :\n");
    printf("\n");

    // on doit avoir {{0};{1;4;2;3;5}} 
    fprintf(stderr, "<= Fusion des ensembles 3 et 2\n");
    assert(fusion(repr,3,2) == 0);
    assert( representant(3,repr) == representant(2,repr)); //ils doivent avoir les mêmes représentants
    assert( representant(1,repr) == representant(5,repr));
    assert( representant(1,repr) != representant(0,repr));
    fprintf(stderr, "=> Fusion OK :\n");
    printf("\n");

    fprintf(stderr, "=> Affichage de la partition finale {{0};{1;4;2;3;5}} :\n");
    ufind_print(repr,taille);
    printf("\n");

    assert(ufind_delete(repr)==0);
    assert(NULL != repr);
    fprintf(stderr, "Tests du fichier union_find.c passés avec succès\n");

    return EXIT_SUCCESS;
    
}