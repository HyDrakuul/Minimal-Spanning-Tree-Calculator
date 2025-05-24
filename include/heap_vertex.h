#ifndef _HEAP_VERTEX_H
#define _HEAP_VERTEX_H

#include "vertex.h"

typedef
  struct {
    vertex_t* data; // tableau des sommets, allou´e dynamiquement
    int * emplacement_tab; //tableau de position des sommets dans le tas, emplacement[i] contient l'indice dans le tas où est le sommet de vertex_id = i, -1 s'il est absent
    int nb_vertices; //nombre de sommets
    int max_size;  // Nombre maximal d'éléments
    int number;  // Nombre actuel d'éléments
  } heap_vertex_t;

//Création d'un tas de taill maximal max_size
heap_vertex_t heap_vertex_new(int max_size,int nb_vertices);

//Retourne 1 si le tas est vide et 0 sinon. 
int heap_vertex_is_empty(heap_vertex_t tas);

//vérifie si le sommet d'indice ver_id est bien dans le tas
// 1 si c'est le cas et 0 sinon
int heap_vertex_is_inside(heap_vertex_t tas,int ver_id);

// Idée optimisation :
// Fonction qui a pour but de doubler la taille du tas
// Renvoie 0 si réussi
// int heap_vertex_double_size(heap_vertex_t* ptas);
// Nécessite implem avec liste chaînée pour éviter de tout recopier

//Ajoute un sommet au tas (respecte la propriété d'ordre partiel)
//Retourne 0 si réussi
int heap_vertex_add(vertex_t v, heap_vertex_t* ptas, int* cost);

//Retourne la racine du tas (sans la supprimer)
vertex_t heap_vertex_get_min(heap_vertex_t tas);

//Renvoie l'indice de l'enfant de plus faible coût
int heap_vertex_lowest_child(heap_vertex_t tas, int indice, int* cost);

//Supprime la racine du tas (maintient sa propriété d'ordre partiel)
//Retourne 0 si réussi
int heap_vertex_remove_min(heap_vertex_t* ptas,int* cost);

//Met à jour l'emplacement d'un élément dans le tas
// ind : 
int heap_vertex_update(heap_vertex_t* ptas, int ver_id, int* cost, int newcost);


//Supprime tous les éléments et libère la mémoire.
void heap_vertex_delete(heap_vertex_t* ptas);

//Affiche le contenu du tas (dans l'ordre)
void heap_vertex_print(heap_vertex_t tas) ;


#define HEAP_VERTEX_FATHER(i) ( ((i)-1)/2)
#define HEAP_VERTEX_LEFTSON(i) ( 2*(i)+1)
#define HEAP_VERTEX_RIGHTSON(i) ( 2*((i)+1))


#endif