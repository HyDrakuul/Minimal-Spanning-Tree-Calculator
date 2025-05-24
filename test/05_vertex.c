#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include <edge.h>
#include <list_edge.h>
#include <vertex.h>

void test_vertex_new(){
    vertex_t s;
    list_edge_t edges=list_edge_new();
    edge_t e=edge_new(12, 13, 9.8);
    edges=list_edge_add_first(edges,e);

    fprintf(stderr, "## Test de vertex_new\n");

    fprintf(stderr, "<= Test : un sommet est bien créé\n");
    s=vertex_new("Sommet 0",0,0,0,edges);
    assert(strcmp(s.name,"Sommet 0")==0);
    assert(s.vertex_id==0);
    assert(s.x==0);
    assert(s.y==0);
    assert(s.edges==edges);
    fprintf(stderr, "=> Test passé avec succès\n" );
}

void test_vertex_is_valid(){
    vertex_t s1;
    vertex_t s2;
    vertex_t s3;
    vertex_t s4;

    edge_t e1=edge_new(12, 13, 9.8);
    edge_t e2 = edge_new(-12, 13, 9.8);
    edge_t e3 = edge_new(12, -13, 9.8);
    edge_t e4 = edge_new(12, 13, -9.8);

    list_edge_t edges1=list_edge_new();
    list_edge_t edges2=list_edge_new();
    list_edge_t edges3=list_edge_new();
    list_edge_t edges4=list_edge_new();

    edges1=list_edge_add_first(edges1,e1);
    edges2=list_edge_add_first(edges2,e2);
    edges3=list_edge_add_first(edges3,e3);
    edges4=list_edge_add_first(edges4,e4);

    s1=vertex_new("Sommet 0",0,0,0,edges1);
    s2=vertex_new("Sommet 0",0,0,0,edges2);
    s3=vertex_new("Sommet 0",0,0,0,edges3);
    s4=vertex_new("Sommet 0",0,0,0,edges4);

    fprintf(stderr, "## Test de la fonction vertex_is_valid\n");
    
    fprintf(stderr, "<= Test : un arc créé avec des valeur >= 0 est bien valide\n");

    assert( vertex_is_valid(s1)==0 );
    fprintf(stderr, "=> Test passé avec succès\n" );

    fprintf(stderr, "<= Test : un arc créé avec une valeur <0 est bien invalide\n");
    fprintf(stderr, "Un arc créé avec une valeur < 0 est bien considéré invalide\n");
    vertex_print(s2);
    assert( vertex_is_valid(s2)==1 );

    assert( vertex_is_valid(s3)==1 );

    assert( vertex_is_valid(s4)==1 );
    fprintf(stderr, "=> Test passé avec succès\n" );
}

void test_vertex_delete(){
  vertex_t s;

  edge_t e1 = edge_new(0, 1, 1);
  edge_t e2 = edge_new(1, 2, 2);
  edge_t e3 = edge_new(2, 3, 3);
  edge_t e4 = edge_new(3, 4, 2);

  list_edge_t edges=list_edge_new();

  list_edge_add_first(edges,e1);
  list_edge_add_first(edges,e2);
  list_edge_add_first(edges,e3);
  list_edge_add_first(edges,e4);

  s=vertex_new("Sommet 0",0,0,0,edges);

  fprintf(stderr, "## Test de la fonction vertex_delete\n");

  assert(vertex_delete(s)==0);
  
  fprintf(stderr, "=> Test passé avec succès\n" );

}

int main() {
  test_vertex_new();
  test_vertex_is_valid();
  test_vertex_delete();
  
  // On commence par créer un sommet simple, pour tester l'affichage

  // Liste contenant deux arcs
  list_edge_t edges_list;
  edges_list = list_edge_new();
  edge_t edge;

  edge = edge_new(0,1,10); // il faut faire les deux sens
  edges_list = list_edge_add_first(edges_list,edge);
  edge = edge_new(1,0,10);
  edges_list = list_edge_add_first(edges_list,edge);

  edge = edge_new(0,1,2); // il faut faire les deux sens
  edges_list = list_edge_add_first(edges_list,edge);
  edge = edge_new(1,0,10);
  edges_list = list_edge_add_first(edges_list,edge);

  vertex_t vertex;
  vertex = vertex_new("Paris",0,0,0,edges_list);

  printf("On affiche le sommet Paris, qui contient un arc 0->1 valué à 10 :\n");
  vertex_print(vertex);

  fprintf(stderr, "Tests du fichier 04_vertex.c passés avec succès\n");

  return EXIT_SUCCESS;
}