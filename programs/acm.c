#include <stdio.h>
#include <stdlib.h>
#include <prim.h>
#include <kruskal.h>
#include <assert.h>
#include <string.h>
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

int main(int argc, char * argv[]) {
  //int i;
  
  int algo = atoi(argv[2]);
  //printf("Hello world !\n");
  //printf("Number of arguments passed to the program : %d\n", argc);
  //printf("Arguments :\n");
  //printf("\t%s\n", argv[i]);
  FILE* graph = fopen(argv[1],"r");
  graph_t g=graph_conversion(graph);
  fclose(graph);

  if(algo== 1){
    int depart;
    printf("Prim selectionné, entrez l'indice de départ:\n");
    scanf("%d", &depart);
    
    list_edge_t acm_prim =Prim(depart,g);
    if(strcmp(argv[3],"-v")==0){
      printf("Voici l'acm:\n");
      list_edge_print(acm_prim);
      
    }
    printf("Le coût de l'acm est: %lf\n", calcul_cout_acm(acm_prim) );
    list_edge_delete(acm_prim);
    graph_delete(g);
    }
  if(algo== 0){
    list_edge_t acm_kruskal = kruskal(g);
    
    printf("Kruskal selectionné, le coût de l'acm est: %lf\n", calcul_cout_acm(acm_kruskal));
    if(strcmp(argv[3],"-v")==0){
      printf("Voici l'acm:\n");
      list_edge_print(acm_kruskal);
      
    }
    list_edge_delete(acm_kruskal);
    graph_delete(g);
    
  }
  
  
  //printf("My tailor is rich. Bye!\n");

  return EXIT_SUCCESS;
}