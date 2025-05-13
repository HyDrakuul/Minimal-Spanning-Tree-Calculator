#ifndef _HEAP_VERTEX_H
#define _HEAP_VERTEX_H

#include "vertex.h"

typedef
  struct {
    vertex_t* data; // tableau des sommets, allou´e dynamiquement
    int max_size;  // Nombre maximal d'éléments
    int number;  // Nombre actuel d'éléments
  } heap_vertex_t;

//Création d'un tas de taill maximal max_size
heap_vertex_t heap_vertex_new(int max_size);

//Retourne 1 si le tas est vide et 0 sinon. 
int heap_vertex_is_empty(heap_vertex_t tas);

//Ajoute un sommet au tas (respecte la propriété d'ordre partiel)
//Retourne 1 si réussi et 0 sinon
int heap_vertex_add(vertex_t v, heap_vertex_t* ptas);

//Retourne la racine du tas (sans la supprimer)
vertex_t heap_vertex_get_min(heap_vertex_t tas);

//Supprime la racine du tas (maintient sa propriété d'ordre partiel)
//Retourne 1 si réussi et 0 sinon
int heap_vertex_remove_min(heap_vertex_t* ptas);

//Supprime tous les éléments et libère la mémoire.
void heap_vertex_delete(heap_vertex_t* ptas);

//Initialise un tas avec le tableau tab
heap_vertex_t heap_vertex_init(vertex_t* tab, int m) ;

//Retourne 1 si le tas respecte bien la propriété d'ordre partiel et 0 sinon
int heap_vertex_is_valid(heap_vertex_t tas) ;

//Affiche le contenu du tas
void heap_vertex_print(heap_vertex_t tas) ;


#define HEAP_VERTEX_FATHER(i) ( ((i)-1)/2)
#define HEAP_VERTEX_LEFTSON(i) ( 2*(i)+1)
#define HEAP_VERTEX_RIGHTSON(i) ( 2*((i)+1))


#endif