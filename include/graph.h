#ifndef _GRAPH_H
#define _GRAPH_H

#include "vertex.h"

// Type graphe : essentiellement un tableau de sommets
// Notez qu’on propose de definir le type graph t comme un type pointeur.
typedef struct {
int numOf_vertices; // nombre de sommets
int numOf_egdes; // nombre d’arcs
vertex_t* data; // tableau des sommets, allou´e dynamiquement
} * graph_t;

//Création d'un graph
graph_t graph_new(int numOf_vertices,int numOf_egdes,vertex_t* data);

// Retourne "vrai" si le graph g est valide (tous champs > 0) 
// Retourne 0 sinon
int graph_is_valid(graph_t g);

//Affiche le graph g
void graph_print(graph_t g);

//Chercher le graph g.txt en graph_t
graph_t graph_conversion(FILE* g);

//Supprime le graph g et libère la mémoire
//Renvoie 0 si la mémoire est bien libéré et 1 sinon
int graph_delete(graph_t g);

#endif