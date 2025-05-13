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