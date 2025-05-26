#include <stdio.h>
#include <stdlib.h>

#include "heap_vertex.h"

// static void print_emplacement_tab(heap_vertex_t tas) {
//     printf("tableau des emplacements: ");
//     for (int i = 0; i<tas.nb_vertices; i++) {
//         printf("%d ",tas.emplacement_tab[i]);
//     }
//     printf("\n");
// }

heap_vertex_t heap_vertex_new(int max_size,int nb_vertices) {
    heap_vertex_t tas;

    tas.data = calloc(max_size,sizeof(*tas.data)); //on crée une liste de max_size éléments
    if (NULL == tas.data) fprintf(stderr,"allocation error");

    tas.nb_vertices = nb_vertices;
    tas.emplacement_tab = calloc(nb_vertices,sizeof(*tas.emplacement_tab));
    if (NULL == tas.emplacement_tab) fprintf(stderr,"allocation error");
    for (int i = 0; i<nb_vertices; i++) {
        tas.emplacement_tab[i] = -1; //aucun sommet n'est dans le tas
    }

    tas.max_size=max_size;
    tas.number=0; // le tas est vide
    return tas;
}

int heap_vertex_is_empty(heap_vertex_t tas) {
    return tas.number==0;
}

int heap_vertex_is_inside(heap_vertex_t tas, int ver_id) {
    return (tas.emplacement_tab[ver_id] != -1);
}

int heap_vertex_add(vertex_t v, heap_vertex_t * ptas, int* cost) {
    //print_emplacement_tab(*ptas);
    int i,j,isnt_ordered; vertex_t parent,child;
  
    if (ptas->max_size == ptas->number) return 1;

    ptas->number++;

    i = ptas->number-1;
    ptas->data[i] = v;
    ptas->emplacement_tab[v.vertex_id] = i;

    isnt_ordered = 1; //cette variable booléenne aura pour but de savoir quand s'arrêter dans l'échange parent/enfant.
    while (0 != i && isnt_ordered ) {
        j = HEAP_VERTEX_FATHER(i);
        child = ptas->data[i];
        parent = ptas->data[j];

        isnt_ordered = cost[child.vertex_id] < cost[parent.vertex_id]; //la racine est l'elt de plus petit coût
        if (isnt_ordered) {
        ptas->data[j] = child;// on échange
        ptas->emplacement_tab[child.vertex_id] = j;

        ptas->data[i] = parent;
        ptas->emplacement_tab[parent.vertex_id] = i;
        i = j;
        }
    }
    //print_emplacement_tab(*ptas);
    return 0;
}

vertex_t heap_vertex_get_min(heap_vertex_t tas) {
    if (heap_vertex_is_empty(tas)) fprintf(stderr,"erreur, tas vide");
    return tas.data[0];
}

static int heap_vertex_lowest_child(heap_vertex_t tas, int indice, int* cost) {int sl_child; //smallest child

    sl_child = -1;
    if (HEAP_VERTEX_LEFTSON(indice)<tas.number ) sl_child = HEAP_VERTEX_LEFTSON(indice);
    if (HEAP_VERTEX_RIGHTSON(indice)<tas.number) {
        if (cost[tas.data[sl_child].vertex_id]> cost[tas.data[HEAP_VERTEX_RIGHTSON(indice)].vertex_id]) {
        sl_child = HEAP_VERTEX_RIGHTSON(indice);
        }
    }
    return sl_child;

}

int heap_vertex_remove_min(heap_vertex_t* ptas, int* cost) {
    int i,j; vertex_t temp;

    if (heap_vertex_is_empty(*ptas)) return 1;
    
    i = 0;
    ptas->emplacement_tab[ptas->data[0].vertex_id] = -1;   
    ptas->emplacement_tab[ptas->data[ptas->number-1].vertex_id] = 0;
    ptas->data[0] = ptas->data[ptas->number-1];
    ptas->number--;
    j = heap_vertex_lowest_child(*ptas,i,cost);

    while(-1 != j) {
        if (cost[ptas->data[i].vertex_id] > cost[ptas->data[j].vertex_id]) { //si le parent est plus grand on echange
        temp = ptas->data[j];

        ptas->data[j] = ptas->data[i];
        ptas->emplacement_tab[ptas->data[i].vertex_id] = j; //on maj 

        ptas->data[i] = temp; 
        ptas->emplacement_tab[temp.vertex_id] = i;
        i = j;
        j = heap_vertex_lowest_child(*ptas,i,cost);
        } 
        else {
        j=-1;
        }
    }
    return 0;
}

int heap_vertex_update(heap_vertex_t* ptas, int ver_id, int* cost, int newcost) {int i,j,isnt_ordered;vertex_t temp,parent,child;
    // cas où rien n'a changé
    if (cost[ver_id] == newcost) return 0;
    // cas où on augmente la valeur
    if (cost[ver_id] < newcost) {
        cost[ver_id] = newcost;
        i = ptas->emplacement_tab[ver_id];
        j = heap_vertex_lowest_child(*ptas,i,cost);
        while(-1 != j) { //on doit faire redescendre le sommet
        if (cost[ptas->data[i].vertex_id] > cost[ptas->data[j].vertex_id]) { //si le parent est plus grand on echange
        temp = ptas->data[j];

        ptas->data[j] = ptas->data[i];
        ptas->emplacement_tab[ptas->data[i].vertex_id] = j; //on maj 

        ptas->data[i] = temp; 
        ptas->emplacement_tab[temp.vertex_id] = i;
        i = j;
        j = heap_vertex_lowest_child(*ptas,i,cost);
        } 
        else {
        j=-1;
        }
    }
    }
    else {//cas où on diminue la valeur
        cost[ver_id] = newcost;
        i = ptas->emplacement_tab[ver_id];
        isnt_ordered = 1; //cette variable booléenne aura pour but de savoir quand s'arrêter dans l'échange parent/enfant.
        while (0 != i && isnt_ordered ) {
            j = HEAP_VERTEX_FATHER(i);
            child = ptas->data[i];
            parent = ptas->data[j];

            isnt_ordered = cost[child.vertex_id] < cost[parent.vertex_id]; //la racine est l'elt de plus petit coût
            if (isnt_ordered) {
            ptas->data[j] = child;// on échange
            ptas->emplacement_tab[child.vertex_id] = j;

            ptas->data[i] = parent;
            ptas->emplacement_tab[parent.vertex_id] = i;
            i = j;
            }
    }

    }

    return 0;
}

void heap_vertex_delete(heap_vertex_t* ptas) {
    free(ptas->emplacement_tab);
    free(ptas->data);
    //free(ptas);
}

static heap_vertex_t heap_vertex_copy(heap_vertex_t tas) {
    heap_vertex_t newtas = heap_vertex_new(tas.max_size,tas.nb_vertices);
    newtas.number=tas.number;
    for (int i = 0; i<tas.nb_vertices; i++) {
        newtas.data[i] = tas.data[i];
        newtas.emplacement_tab[i] = tas.emplacement_tab[i];
    }
    return newtas;
}

void heap_vertex_print(heap_vertex_t tas,int * cost) {int elts;vertex_t min;
    heap_vertex_t newtas = heap_vertex_copy(tas);
    elts = newtas.number;
    for (int i = 0; i< elts; i++) {
        min = heap_vertex_get_min(newtas);
        printf("coût du sommet :%d\t",cost[min.vertex_id]);
        vertex_print(min);
        heap_vertex_remove_min(&newtas,cost);
    }
    printf("\n");
    heap_vertex_delete(&newtas);
}
