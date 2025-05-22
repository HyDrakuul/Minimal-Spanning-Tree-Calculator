#ifndef _HEAP_EDGE_H
#define _HEAP_EDGE_H

#include <stdio.h>
#include <stdlib.h>
#include "edge.h"


//Structure en tas dont la racine est l'arc de valuation la plus faible
typedef
  struct {
    edge_t* data; // tableau d'arcs allou´e dynamiquement
    int max_size;  // Nombre maximal d'éléments
    int number;  // Nombre actuel d'éléments
  } heap_edge_t;


//Création d'un tas de taille maximal max_size
heap_edge_t heap_edge_new(int max_size);

//Retourne 1 si le tas est vide et 0 sinon. 
int heap_edge_is_empty(heap_edge_t tas);

//Ajoute un sommet au tas (respecte la propriété d'ordre partiel)
//Retourne 0 si réussi
// Attention, passage par addresse
int heap_edge_add(edge_t v, heap_edge_t* ptas);

//Retourne la racine du tas (sans la supprimer)
edge_t heap_edge_get_min(heap_edge_t tas);

// Retourne l'indice du plus petit des enfants, ou -1 s'il n'y en a pas (cas où on a une feuille par ex)
int heap_edge_lowest_child(heap_edge_t tas, int indice);

//Supprime la racine du tas (maintient sa propriété d'ordre partiel)
//Retourne 0 si réussi
int heap_edge_remove_min(heap_edge_t* ptas);

//Supprime tous les éléments et libère la mémoire.
void heap_edge_delete(heap_edge_t* ptas);

//Affiche le contenu du tas
void heap_edge_print(heap_edge_t tas) ;


#define HEAP_EDGE_FATHER(i) ( ((i)-1)/2)
#define HEAP_EDGE_LEFTSON(i) ( 2*(i)+1)
#define HEAP_EDGE_RIGHTSON(i) ( 2*((i)+1))


#endif