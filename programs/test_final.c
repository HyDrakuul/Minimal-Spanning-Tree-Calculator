#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "graph.h"
#include "union_find.h"
#include "heap_edge.h"
#include "list_edge.h"
#include "heap_vertex.h"
#include "kruskal.h"
#include "prim.h"

// Ce fichier est destiné a accueillir 
// la fonction main du programme principal final acm

// Dans sa version fournie, il se contente 
// de réécrire dans le Terminal les arguments passés au programme
// sur la ligne de commande

double calcul_cout_acm(list_edge_t acm){
  double somme=0;
  list_edge_t p=acm;
  while(NULL!=p){
    somme+=p->val.cost;
    p=p->next;
  }
  return somme;
}

int main() {
  int i;
  FILE* graph0 = fopen("graphes/graphe0.txt","r");
  FILE* graph1 = fopen("graphes/graphe1.txt","r");
  FILE* graph2 = fopen("graphes/graphe2.txt","r");

  graph_t g0=graph_conversion(graph0);
  graph_t g1=graph_conversion(graph1);
  graph_t g2=graph_conversion(graph2);

  printf("Calculs de l'ACM des graphiques 0,1,2 avec l'algorithm Prim et Kruskal\n");

  list_edge_t acm0_list_prim=Prim(0,g0);
  list_edge_t acm1_list_prim=Prim(0,g1);
  list_edge_t acm2_list_prim=Prim(0,g2);

  list_edge_t acm0_list_kruskal=kruskal(g0);
  list_edge_t acm1_list_kruskal=kruskal(g1);
  list_edge_t acm2_list_kruskal=kruskal(g2);

  double acm0_prim=calcul_cout_acm(acm0_list_prim);
  double acm1_prim=calcul_cout_acm(acm1_list_prim);
  double acm2_prim=calcul_cout_acm(acm2_list_prim);

  double acm0_kruskal=calcul_cout_acm(acm0_list_kruskal);
  double acm1_kruskal=calcul_cout_acm(acm1_list_kruskal);
  double acm2_kruskal=calcul_cout_acm(acm2_list_kruskal);

  fprintf(stderr, "=>Calculs des ACM réussis\n");

  fprintf(stderr, "## Vérification que les résultats de Prim et Kruskal soient les mêmes\n");

  printf("L'ACM de graphe0.txt vaut :%lf avec Prim et vaut :%lf avec Kruskal\n",acm0_prim,acm0_kruskal);
  printf("L'ACM de graphe1.txt vaut :%lf avec Prim et vaut :%lf avec Kruskal\n",acm1_prim,acm1_kruskal);
  printf("L'ACM de graphe2.txt vaut :%lf avec Prim et vaut :%lf avec Kruskal\n",acm2_prim,acm2_kruskal);

  fprintf(stderr, "## Vérification que les résultats des algos soient égaux aux calculs fait à la main\n");

  printf("La valeur attendue vaut 37 et l'ACM par les algorithmes de graphe0.txt vaut :%lf\n",acm0_prim);
  printf("La valeur attendue vaut 72 et l'ACM par les algorithmes de graphe1.txt vaut :%lf\n",acm1_prim);
  printf("La valeur attendue vaut 20 et l'ACM par les algorithmes de graphe2.txt vaut :%lf\n",acm2_prim);

  return EXIT_SUCCESS;
}
