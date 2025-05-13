#ifndef _VERTEX_H
#define _VERTEX_H

#include "list_edge.h"

// Type sommet : propri´et´es du sommet + liste des arcs sortant du sommet
typedef struct {
char* name; // nom donn´e au sommet
double x,y; // coordonn´ees latitude et longitude du sommet
list_edge_t edges; // liste des arcs qui partent de ce sommet
} vertex_t;