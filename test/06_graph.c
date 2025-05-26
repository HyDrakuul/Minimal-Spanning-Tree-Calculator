#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include <vertex.h>
#include <graph.h>

void test_graph_new(){
   fprintf(stderr, "## Test de la fonction graph_new\n");
   //Écriture d'une liste de sommets (graph triangulaire connexe)
   list_edge_t edges0=list_edge_new();
    list_edge_t edges1=list_edge_new();
    list_edge_t edges2=list_edge_new();

    edge_t e0=edge_new(0,1,9);
    edge_t e1=edge_new(1,2,2);
    edge_t e2=edge_new(2,0,3);


    edges0=list_edge_add_first(edges0,e0);
    edges1=list_edge_add_first(edges1,e1);
    edges2=list_edge_add_first(edges2,e2);

    vertex_t * data = calloc(3,sizeof(vertex_t));
    assert(data !=NULL);
    data[0]=vertex_new("Sommet 0", 0,0,0,edges0);
    data[1]=vertex_new("Sommet 1", 1,0,1,edges1);  
    data[2]=vertex_new("Sommet 2",2,1,0,edges2);
   graph_t g;
   
   g=graph_new(3,3, data);
   
   fprintf(stderr, "graph bien crée\n");
   assert(g->numOf_vertices==3);
   assert(g->numOf_edges==3);
   assert(g->data !=NULL);

   graph_delete(g);
   fprintf(stderr, "=> graph_new OK !\n");

}
void test_graph_is_valid(){
   fprintf(stderr, "## Test de la fonction graph_is_valid\n"); 
   list_edge_t edges0=list_edge_new();
   list_edge_t edges1=list_edge_new();
   list_edge_t edges2=list_edge_new();

   list_edge_t edges0_1=list_edge_new();
   list_edge_t edges1_1=list_edge_new();
   list_edge_t edges2_1=list_edge_new();

   list_edge_t edges0_2=list_edge_new();
   list_edge_t edges1_2=list_edge_new();
   list_edge_t edges2_2=list_edge_new();

    edge_t e0=edge_new(0,1,9);
    edge_t e1=edge_new(1,2,2);
    edge_t e2=edge_new(2,0,3);

    edge_t e0_1=edge_new(0,1,9);
    edge_t e1_1=edge_new(1,2,2);
    edge_t e2_1=edge_new(2,0,3);

    edge_t e0_2=edge_new(0,1,9);
    edge_t e1_2=edge_new(1,2,2);
    edge_t e2_2=edge_new(2,0,3);




    edges0=list_edge_add_first(edges0,e0);
    edges1=list_edge_add_first(edges1,e1);
    edges2=list_edge_add_first(edges2,e2);

    edges0_1=list_edge_add_first(edges0_1,e0_1);
    edges1_1=list_edge_add_first(edges1_1,e1_1);
    edges2_1=list_edge_add_first(edges2_1,e2_1);

    edges0_2=list_edge_add_first(edges0_2,e0_2);
    edges1_2=list_edge_add_first(edges1_2,e1_2);
    edges2_2=list_edge_add_first(edges2_2,e2_2);

    


    vertex_t * data = calloc(3,sizeof(vertex_t));
    assert(data !=NULL);
    data[0]=vertex_new("Sommet 0", 0,0,0,edges0);
    data[1]=vertex_new("Sommet 1", 1,0,1,edges1);  
    data[2]=vertex_new("Sommet 2",2,1,0,edges2);
    vertex_t * data1 = calloc(3,sizeof(vertex_t));
    assert(data1 !=NULL);
    data1[0]=vertex_new("Sommet 0", 0,0,0,edges0_1);
    data1[1]=vertex_new("Sommet 1", 1,0,1,edges1_1);  
    data1[2]=vertex_new("Sommet 2",2,1,0,edges2_1);
    vertex_t * data2 = calloc(3,sizeof(vertex_t));
    assert(data2 !=NULL);
    data2[0]=vertex_new("Sommet 0", 0,0,0,edges0_2);
    data2[1]=vertex_new("Sommet 1", 1,0,1,edges1_2);  
    data2[2]=vertex_new("Sommet 2",2,1,0,edges2_2);


   fprintf(stderr, "Un graph dont les champs sont positifs est valide\n");
   graph_t g0= graph_new(3,3, data);
   assert(graph_is_valid(g0)==0);
   fprintf(stderr, "Un graph dont le nombre de sommets est négatif est invalide\n");
   graph_t g1= graph_new(-3,3, data1);
   assert(graph_is_valid(g1)==1);
   fprintf(stderr, "Un graph dont le nombre d'arêtes est négatif est invalide\n");
   graph_t g2= graph_new(3,-3, data2);
   assert(graph_is_valid(g2)==1);
   //fprintf(stderr, "Un graph qui présente une mauvaise liste de sommets est invalide\n");
   //graph_t g3= graph_new(2,2, data);
   //assert(graph_is_valid(g3)==1);
   fprintf(stderr, "=> graph_is_valid OK !\n");
    
   graph_delete(g0);
    for (int i=0; i<3; i++) {
        vertex_delete(data1[i]);
        vertex_delete(data2[i]);
    }
    free(data1);
    free(data2);
}

void test_graph_print(){
    fprintf(stderr, "## Test de la fonction graph_print\n");
    list_edge_t edges0=list_edge_new();
    list_edge_t edges1=list_edge_new();
    list_edge_t edges2=list_edge_new();

    edge_t e0=edge_new(0,1,9);
    edge_t e1=edge_new(1,2,2);
    edge_t e2=edge_new(2,0,3);


    edges0=list_edge_add_first(edges0,e0);
    edges1=list_edge_add_first(edges1,e1);
    edges2=list_edge_add_first(edges2,e2);

    vertex_t * data = calloc(3,sizeof(vertex_t));
    assert(data !=NULL);
    data[0]=vertex_new("Sommet 0", 0,0,0,edges0);
    data[1]=vertex_new("Sommet 1", 1,0,1,edges1);  
    data[2]=vertex_new("Sommet 2",2,1,0,edges2); 
    graph_t g =graph_new(3,3,data);
    fprintf(stderr, "Doit afficher un graph triangulaire connexe\n");
    graph_print(g);
    graph_delete(g);


}
void test_graph_conversion(){
    fprintf(stderr, "## Test de la fonction graph_conversion\n"); 
    
    fprintf(stderr, "Doit renvoyer un graph de 8 sommets et 24 arêtes\n");
    FILE* graph = fopen("graphes/graphe0.txt","r"); 
    assert(graph !=NULL);
    graph_t g=graph_conversion(graph);
    assert(g->numOf_vertices ==8);
    assert(g->numOf_edges ==24);
    fprintf(stderr, "Verifier manuellement les arcs\n");
    graph_print(g);
    fclose(graph);
    graph_delete(g);


}
void test_graph_delete(){
    fprintf(stderr, "## Test de la fonction graph_delete\n");

    vertex_t * data = calloc(3,sizeof(vertex_t));
    assert(data !=NULL);
    
    graph_t g =graph_new(3,3,data);
    
    list_edge_t edges0=list_edge_new();
    list_edge_t edges1=list_edge_new();
    list_edge_t edges2=list_edge_new();

    edge_t e0=edge_new(0,1,9);
    edge_t e1=edge_new(1,2,2);
    edge_t e2=edge_new(2,0,3);


    edges0=list_edge_add_first(edges0,e0);
    edges1=list_edge_add_first(edges1,e1);
    edges2=list_edge_add_first(edges2,e2);

    data[0]=vertex_new("Sommet 0", 0,0,0,edges0);
    data[1]=vertex_new("Sommet 1", 1,0,1,edges1);  
    data[2]=vertex_new("Sommet 2",2,1,0,edges2);
    assert(graph_delete(g)==0);
     

    fprintf(stderr, "=> graph_delete OK !\n"); 

}

int main(){
    


    fprintf(stderr, "## Test de graph.c\n");
    test_graph_new();
    test_graph_is_valid();
    test_graph_print();
    test_graph_conversion();
    test_graph_delete();
    fprintf(stderr, "## Fin du test !\n");
    return EXIT_SUCCESS;


}