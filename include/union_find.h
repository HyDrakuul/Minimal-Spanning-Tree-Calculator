#ifndef _UNION_FIND_H
#define _UNION_FIND_H
// La structure Union-find permet de gérer la notion de composantes connexes à l'aide d'un tableau contenant les parents des éléments
// création d'une nouvelle partition, il s'agit d'un tableau d'entiers tel que parent[i]=i 
typedef int* ufind_t;  
ufind_t new_part(int taille);
//recherche du représentant, on part de l'indice j pour remonter jusqu'à l'indice i tq parent[i]=i
int representant(int j, ufind_t partition);

//fusion de deux ensembles dont les reprénsentants sont i et j, ainsi, le représentant de l'ensemble i devient celui de j et de tout les éléments qui y sont contenus

int fusion(ufind_t partition ,int i, int j);
// afficher la partition en precisant pour chaque élément quel est sont parent
void afficher_ufind(ufind_t partition);
// liberer la mémoire
void supprimer_ufind(ufind_t partition);
#endif
