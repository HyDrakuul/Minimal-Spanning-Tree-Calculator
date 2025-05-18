#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include <edge.h>
#include <list_edge.h>
#include <vertex.h>

int main() {
  
  // On commence par créer un sommet simple, pour tester l'affichage

  // Liste contenant deux arcs
  list_edge_t edges_list;
  edges_list = list_edge_new();
  edge_t edge;

  edge = edge_new(0,1,10); // il faut faire les deux sens
  list_edge_add_first(edges_list,edge);
  edge = edge_new(1,0,10);
  list_edge_add_first(edges_list,edge);

  edge = edge_new(0,1,2); // il faut faire les deux sens
  list_edge_add_first(edges_list,edge);
  edge = edge_new(1,0,10);
  list_edge_add_first(edges_list,edge);

  vertex_t vertex;
  vertex = vertex_new("Paris",0,0,0,edges_list);

  printf("On affiche le sommet Paris, qui contient un arc 0->1 valué à 10 :\n");
  vertex_print(vertex);

  fprintf(stderr, "Tests du fichier 04_vertex.c passés avec succès\n");

  return EXIT_SUCCESS;
}