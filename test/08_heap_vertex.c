#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include <edge.h>
#include <list_edge.h>
#include <vertex.h>
#include <heap_vertex.h>

void test_heap_vertex_new(){
    heap_vertex_t tas=heap_vertex_new(12,5);

    fprintf(stderr, "## Test de heap_vertex_new\n");

    fprintf(stderr, "<= Test : un tas de sommet est bien créé\n");

    assert(tas.nb_vertices==5);
    assert(tas.max_size==12);
    assert(tas.number==0);

    fprintf(stderr, "=> Test passé avec succès\n" );
    heap_vertex_delete(&tas);
}

void test_heap_vertex_is_empty(){
    heap_vertex_t tas=heap_vertex_new(12,5);

    fprintf(stderr, "## Test de heap_vertex_is_empty\n");

    assert(heap_vertex_is_empty(tas));

    fprintf(stderr, "=> Test passé avec succès\n" );
    heap_vertex_delete(&tas);
}

void test_heap_vertex_is_inside(){
    heap_vertex_t tas=heap_vertex_new(12,5);
    vertex_t s;
    list_edge_t edges=list_edge_new();
    edge_t e=edge_new(12, 13, 9.8);
    edges=list_edge_add_first(edges,e);
    s=vertex_new("Sommet 0",0,0,0,edges);

    int* cost=calloc(sizeof(int),sizeof(*cost));

    //s.vertex_id=2;

    cost[2]=1;

    heap_vertex_add(s, &tas, cost);

    fprintf(stderr, "## Test de heap_vertex_is_inside\n");

    heap_vertex_print(tas,cost);
    
    assert(heap_vertex_is_inside(tas,0)==1);
    fprintf(stderr, "Le sommet 0 est bien dans le tas\n");

    assert(heap_vertex_is_inside(tas,3)==0);
    fprintf(stderr, "Le sommet 3 n'est pas dans le tas (résultat attendu)\n");

    fprintf(stderr, "=> Test passé avec succès\n" );
    heap_vertex_delete(&tas);
    vertex_delete(s);
    //list_edge_delete(edges);
}

void test_heap_vertex_add(){
    heap_vertex_t tas=heap_vertex_new(12,5);
    vertex_t s;
    list_edge_t edges=list_edge_new();
    edge_t e=edge_new(12, 13, 9.8);
    edges=list_edge_add_first(edges,e);
    s=vertex_new("Sommet 0",0,0,0,edges);

    vertex_t s2;
    list_edge_t edges2=list_edge_new();
    edge_t e2=edge_new(1, 2, 5);
    edges2=list_edge_add_first(edges2,e2);
    s2=vertex_new("Sommet 1",1,2,3,edges2);

    int* cost=calloc(sizeof(int),sizeof(*cost));

    s.vertex_id=2;

    cost[0]=2;
    cost[1]=1;

    fprintf(stderr, "## Test de heap_vertex_add\n");
    assert(heap_vertex_add(s, &tas, cost)==0);
    heap_vertex_print(tas,cost);

    assert(heap_vertex_add(s2, &tas, cost)==0);
    heap_vertex_print(tas,cost);

    fprintf(stderr, "=> Test passé avec succès\n" );
    heap_vertex_delete(&tas);
    vertex_delete(s);
    //list_edge_delete(edges);
}

void test_heap_vertex_get_min(){
    heap_vertex_t tas=heap_vertex_new(12,5);

    vertex_t s1;
    list_edge_t edges1=list_edge_new();
    edge_t e1=edge_new(12, 13, 9.8);
    edges1=list_edge_add_first(edges1,e1);
    s1=vertex_new("Sommet 0",0,0,0,edges1);
    s1.vertex_id=1;

    vertex_t s2;
    list_edge_t edges2=list_edge_new();
    edge_t e2=edge_new(1, 2, 5);
    edges2=list_edge_add_first(edges2,e2);
    s2=vertex_new("Sommet 1",1,2,3,edges2);
    s1.vertex_id=2;


    int* cost=calloc(sizeof(int),sizeof(*cost));
    cost[1]=1;
    cost[2]=2;

    fprintf(stderr, "## Test de heap_vertex_get_min\n");
    heap_vertex_add(s1, &tas, cost);
    heap_vertex_print(tas,cost);

    heap_vertex_add(s2, &tas, cost);
    heap_vertex_print(tas,cost);

    fprintf(stderr, "Le plus petit sommet est:\n" );
    vertex_print(s1);

    vertex_t s_min=heap_vertex_get_min(tas);
    fprintf(stderr, "La racine de tas est:\n" );
    vertex_print(s_min);
    

    fprintf(stderr, "=> Vérifier que les sommets sont bien les mêmes\n" );
    heap_vertex_delete(&tas);
    vertex_delete(s1);
    vertex_delete(s2);
    //list_edge_delete(edges1);
    //list_edge_delete(edges2);
}

void test_heap_vertex_remove_min(){
    heap_vertex_t tas=heap_vertex_new(12,5);

    vertex_t s1;
    list_edge_t edges1=list_edge_new();
    edge_t e1=edge_new(12, 13, 9.8);
    edges1=list_edge_add_first(edges1,e1);
    s1=vertex_new("Sommet 0",0,0,0,edges1);
    s1.vertex_id=1;

    vertex_t s2;
    list_edge_t edges2=list_edge_new();
    edge_t e2=edge_new(1, 2, 5);
    edges2=list_edge_add_first(edges2,e2);
    s2=vertex_new("Sommet 1",1,2,3,edges2);
    s1.vertex_id=2;


    int* cost=calloc(sizeof(int),sizeof(*cost));
    cost[1]=1;
    cost[2]=2;

    fprintf(stderr, "## Test de heap_vertex_remove_min\n");
    heap_vertex_add(s1, &tas, cost);
    heap_vertex_print(tas,cost);

    heap_vertex_add(s2, &tas, cost);
    heap_vertex_print(tas,cost);

    fprintf(stderr, "La racine de tas est:\n" );
    vertex_print(s1);

    heap_vertex_remove_min(&tas,cost);
    heap_vertex_print(tas,cost);

    fprintf(stderr, "=> Vérifier si la racine a bien été supprimé\n" );
    heap_vertex_delete(&tas);
    vertex_delete(s1);
    vertex_delete(s2);
    //list_edge_delete(edges1);
    //list_edge_delete(edges2);
}

void test_heap_vertex_update(){
    heap_vertex_t tas=heap_vertex_new(12,5);

    vertex_t s1;
    list_edge_t edges1=list_edge_new();
    edge_t e1=edge_new(12, 13, 9.8);
    edges1=list_edge_add_first(edges1,e1);
    s1=vertex_new("Sommet 0",0,0,0,edges1);
    s1.vertex_id=1;

    vertex_t s2;
    list_edge_t edges2=list_edge_new();
    edge_t e2=edge_new(1, 2, 5);
    edges2=list_edge_add_first(edges2,e2);
    s2=vertex_new("Sommet 1",1,2,3,edges2);
    s1.vertex_id=2;

    vertex_t s3;
    list_edge_t edges3=list_edge_new();
    edge_t e3=edge_new(3, 4, 7);
    edges3=list_edge_add_first(edges3,e3);
    s3=vertex_new("Sommet 2",2,3,6,edges3);
    s3.vertex_id=3;

    int* cost=calloc(sizeof(int),sizeof(*cost));
    cost[1]=1;
    cost[2]=2;
    cost[3]=3;

    fprintf(stderr, "## Test de heap_vertex_update\n");
    heap_vertex_add(s1, &tas, cost);
    heap_vertex_add(s2, &tas, cost);
    heap_vertex_add(s3, &tas, cost);
    heap_vertex_print(tas,cost);

    fprintf(stderr, "Sommet d'id=1 -> cost=4\n" );
    heap_vertex_update(&tas,1,cost,4);
    heap_vertex_print(tas,cost);

    fprintf(stderr, "Sommet d'id=2 -> cost=5\n" );
    heap_vertex_update(&tas,2,cost,5);
    heap_vertex_print(tas,cost);

    fprintf(stderr, "Sommet d'id=1 -> cost=1\n" );
    heap_vertex_update(&tas,3,cost,1);
    heap_vertex_print(tas,cost);


    fprintf(stderr, "=> Vérifier si le tas a bien été actualisé\n" );
    heap_vertex_delete(&tas);
    vertex_delete(s1);
    vertex_delete(s2);
    vertex_delete(s3);
    //list_edge_delete(edges1);
    //list_edge_delete(edges2);
    //list_edge_delete(edges3);
}


int main(){
    test_heap_vertex_new();
    test_heap_vertex_is_empty();
    test_heap_vertex_add();
    test_heap_vertex_is_inside();
    test_heap_vertex_get_min();
    test_heap_vertex_remove_min();
    test_heap_vertex_update();

    return EXIT_SUCCESS;
}