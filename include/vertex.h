#ifndef _VERTEX_H
#define _VERTEX_H

#include "list_edge.h"

// Type sommet : propri´et´es du sommet + liste des arcs sortant du sommet
typedef struct {
char* name; // nom donn´e au sommet
int vertex_id; // nombre associé au sommet
double x,y; // coordonn´ees latitude et longitude du sommet
list_edge_t edges; // liste des arcs qui partent de ce sommet
} vertex_t;

// Création d'un sommet
vertex_t vertex_new(char *name,int vertex_id,double x,double y, list_edge_t edges);

//Afficher le sommet s
void vertex_print(vertex_t s);

// Retourne "vrai" si le sommet s est valide (tous champs > 0 de chaque arc) 
// Retourne 0 sinon
int vertex_is_valid(vertex_t s);

//Supprime le sommet s et libère la mémoire
int vertex_delete(vertex_t s);

#endif