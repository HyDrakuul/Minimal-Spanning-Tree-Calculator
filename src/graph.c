#include <stdio.h>
#include <stdlib.h>

#include "graph.h"

//Création d'un graph
graph_t graph_new(int numOf_vertices,int numOf_egdes,vertex_t* data){
    graph_t g;
    g.numOf_vertices=numOf_vertices;
    g.numOf_egdes=numOf_egdes;
    g.data=data;
    return g;
}

// Retourne "vrai" si le graph g est valide (tous champs > 0) 
// Retourne 0 sinon
int graph_is_valid(graph_t g){
    vertex_t* s=g.data;
    for(int i=0;i<g.numOf_vertices;i++){
        if(vertex_is_valid(s[i])==1){
            return 1;
        }
    }
    return 0;
}

//Affiche le graph g
void graph_print(graph_t g){
    
}

//Chercher le graph g.txt en graph_t
graph_t graph_conversion(File* g){
    
}