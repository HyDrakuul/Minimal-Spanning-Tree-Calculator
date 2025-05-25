#include <stdio.h>
#include <stdlib.h>

#include "heap_edge.h"


heap_edge_t heap_edge_new(int max_size) {
    heap_edge_t tas;

    tas.data = calloc(max_size,sizeof(*tas.data)); //on crée une liste de max_size éléments
    if (NULL == tas.data) fprintf(stderr,"allocation error");

    tas.max_size=max_size;
    tas.number=0; // le tas est vide
    return tas;
}

int heap_edge_is_empty(heap_edge_t tas) {
    return tas.number==0;
}

int heap_edge_add(edge_t v, heap_edge_t * ptas) {
    int i,j,isnt_ordered; edge_t parent,child;
  
    if (ptas->max_size == ptas->number) return 1;

    ptas->number++;

    i = ptas->number-1;
    ptas->data[i] = v;
    isnt_ordered = 1; //cette variable booléenne aura pour but de savoir quand s'arrêter dans l'échange parent/enfant.
    while (0 != i && isnt_ordered ) {
        j = HEAP_EDGE_FATHER(i);
        child = ptas->data[i];
        parent = ptas->data[j];
        isnt_ordered = child.cost < parent.cost; //la racine est l'elt de plus petit coût
        if (isnt_ordered) {
        ptas->data[j] = child;// on échange
        ptas->data[i] = parent;
        i = j;
        }
    }
    return 0;
}

edge_t heap_edge_get_min(heap_edge_t tas) {
    if (heap_edge_is_empty(tas)) fprintf(stderr,"erreur, tas vide");
    return tas.data[0];
}

static int heap_edge_lowest_child(heap_edge_t tas, int indice) {int sl_child; //smallest child
  

    sl_child = -1;
    if (HEAP_EDGE_LEFTSON(indice)<tas.number ) sl_child = HEAP_EDGE_LEFTSON(indice);
    if (HEAP_EDGE_RIGHTSON(indice)<tas.number) {
        if (tas.data[sl_child].cost > tas.data[HEAP_EDGE_RIGHTSON(indice)].cost) {
        sl_child = HEAP_EDGE_RIGHTSON(indice);
        }
    }
    return sl_child;

}

int heap_edge_remove_min(heap_edge_t* ptas) {
    int i,j; edge_t temp;

    if (heap_edge_is_empty(*ptas)) return 1;
    
    i = 0;
    ptas->data[0] = ptas->data[ptas->number-1];
    ptas->number--;
    j = heap_edge_lowest_child(*ptas,i);

    while(-1 != j) {
        if (ptas->data[i].cost > ptas->data[j].cost) { //si le parent est plus grand on echange
        temp = ptas->data[j];
        ptas->data[j] = ptas->data[i];
        ptas->data[i] = temp; 
        i = j;
        j = heap_edge_lowest_child(*ptas,i);
        } 
        else {
        j=-1;
        }
    }
    return 0;
}

void heap_edge_delete(heap_edge_t* ptas) {
    free(ptas->data);
}

static heap_edge_t heap_vertex_copy(heap_edge_t tas) {
    heap_edge_t newtas = heap_edge_new(tas.max_size);
    newtas.number=tas.number;
    for (int i = 0; i<tas.number; i++) {
        newtas.data[i] = tas.data[i];
    }
    return newtas;
}

void heap_edge_print(heap_edge_t tas) {int elts;
    heap_edge_t newtas = heap_vertex_copy(tas);
    elts = newtas.number;
    for (int i = 0; i< elts; i++) {
        edge_print(heap_edge_get_min(newtas));
        heap_edge_remove_min(&newtas);
    }
    printf("\n");
    heap_edge_delete(&newtas);
}
