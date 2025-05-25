#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include <heap_edge.h>



void test_heap_edge_new(){
    fprintf(stderr, "## Test de la fonction heap_edge_new\n");
    int ms = 10;
    
    heap_edge_t heap= heap_edge_new(ms);
    assert(heap.max_size == 10);
    assert(heap.number ==0 );
    assert(heap.data !=NULL );
    heap_edge_delete(&heap);

    fprintf(stderr, "=> heap_edge_new OK !\n");


}
void test_heap_edge_add(){
    fprintf(stderr, "## Test de la fonction heap_edge_add\n");
    int ms = 2; 
    
    heap_edge_t heap= heap_edge_new(ms);
    heap_edge_t *pheap =&heap;
    edge_t e0=edge_new(0,1,1);
    
    assert(heap_edge_add(e0,pheap)==0);
    edge_t e1=edge_new(1,2,3);
    heap_edge_add(e1,pheap);
    edge_t e2=edge_new(1,3,4);

    assert(heap_edge_add(e2,pheap)==1);

    heap_edge_delete(pheap);
    fprintf(stderr, "=> heap_edge_add OK !\n");

}
void test_heap_edge_is_empty(){
    fprintf(stderr, "## Test de la fonction heap_edge_is_empty\n");
    int ms = 10;
    heap_edge_t heap= heap_edge_new(ms);
    heap_edge_t *pheap =&heap;
    assert(heap_edge_is_empty(heap)==1);
    edge_t e0=edge_new(0,1,1);
    edge_t e1=edge_new(1,2,3);
    edge_t e2=edge_new(0,4,3);
    heap_edge_add(e0,pheap);
    heap_edge_add(e1,pheap);
    heap_edge_add(e2,pheap);
    assert(heap_edge_is_empty(heap)==0);
    heap_edge_delete(pheap);
    fprintf(stderr, "=> heap_edge_is_empty OK !\n");

}

void test_heap_edge_get_min(){
    fprintf(stderr, "## Test de la fonction heap_edge_get_min\n");
    int ms =10;
    heap_edge_t heap= heap_edge_new(ms);
    heap_edge_t *pheap =&heap;
    
    edge_t e0=edge_new(0,1,1);
    edge_t e1=edge_new(1,2,1);
    edge_t e2=edge_new(0,4,3);
    heap_edge_add(e0,pheap);
    heap_edge_add(e1,pheap);
    heap_edge_add(e2,pheap);
    edge_t min= heap_edge_get_min(heap);
    assert(min.cost == 1);
    heap_edge_delete(pheap);
    fprintf(stderr, "=> heap_edge_get_min OK !\n");

}

void test_heap_edge_delete(){
    fprintf(stderr, "## Test de la fonction heap_edge_delete\n");
    int ms =10;
    heap_edge_t heap= heap_edge_new(ms);
    heap_edge_t *pheap =&heap;
    
    edge_t e0=edge_new(0,1,1);
    edge_t e1=edge_new(1,2,1);
    edge_t e2=edge_new(0,4,3);
    heap_edge_add(e0,pheap);
    heap_edge_add(e1,pheap);
    heap_edge_add(e2,pheap);
    
    heap_edge_delete(pheap);

    fprintf(stderr, "=> heap_edge_delete OK !\n");

}

void test_heap_edge_print(){
    fprintf(stderr, "## Test de la fonction heap_edge_print\n");
    int ms =10;
    heap_edge_t heap= heap_edge_new(ms);
    heap_edge_t *pheap =&heap;
    
    edge_t e0=edge_new(0,1,1);
    fprintf(stderr, "Arête 1: (0,1,1)\n");
    edge_t e1=edge_new(1,2,1);
    fprintf(stderr, "Arête 2: (1,2,1)\n");
    edge_t e2=edge_new(0,4,3);
    fprintf(stderr, "Arête 3: (0,4,3)\n");
   
    heap_edge_add(e0,pheap);
    heap_edge_add(e1,pheap);
    heap_edge_add(e2,pheap);
    
    fprintf(stderr, "Doit retourner un tas correct:\n");
    heap_edge_print(heap);
    heap_edge_delete(pheap);


}

int main(){
    fprintf(stderr, "## Début du test de heap_edge:\n");
    test_heap_edge_new();
    test_heap_edge_add();
    test_heap_edge_get_min();
    
    test_heap_edge_print();
    test_heap_edge_delete();
    fprintf(stderr, "Fin du test !\n");
    return EXIT_SUCCESS;
}