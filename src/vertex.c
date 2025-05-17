#include <stdio.h>
#include <stdlib.h>

#include "vertex.h"

// Création d'un sommet
vertex_t vertex_new(char *name,int vertex_id,double x,double y, list_edge_t edges){
    vertex_t s;
    s.name=name;
    s.vertex_id=vertex_id;
    s.x=x;
    s.y=y;
    s.edges=edges;
    return s;
}

//Afficher le sommet s
void vertex_print(vertex_t s){
    printf("Name:%c ; Number:%d ; Coordinates:%lf,%lf\n",*s.name,s.vertex_id,s.x,s.y);
    list_edge_print(s.edges);
}

// Retourne "vrai" si le sommet s est valide (tous champs > 0 de chaque arc) 
// Retourne 0 sinon
int vertex_is_valid(vertex_t s){
    list_edge_t p=s.edges;
    while(p!=NULL){
        if(edge_is_valid(p->val)==0){
            return 0;
        }
        p=p->next;
    }
    return 1;
}

//Supprime le sommet s et libère la mémoire
int vertex_delete(vertex_t s){
    list_edge_t p = s.edges;
    while ( ! list_edge_is_empty(p) ) {
    p = list_edge_del_first(p);
    }
    if(list_edge_is_empty(p)){
        return 0;
    }
    else{
        return 1;
    }
}