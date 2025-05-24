#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "graph.h"

//Création d'un graph
graph_t graph_new(int numOf_vertices,int numOf_edges,vertex_t* data){
    // Allouer le graph
    graph_t g = calloc(1,sizeof(*g));
    if (!g) {
        fprintf(stderr, "échec d'allocation de mémoire\n");
        return NULL;
    }
    g->numOf_vertices = numOf_vertices;
    g->numOf_edges = numOf_edges;
    // Allouer et copier les sommets
    g->data = calloc(numOf_vertices, sizeof(*g->data));
    if (!g->data) {
        fprintf(stderr,"échec d'allocation de mémoire\n");
        return NULL;
    }
    for (int i = 0; i < numOf_vertices; ++i) {
        g->data[i] = data[i]; // copie structurée
    }
    return g;
}


// Retourne "vrai" si le graph g est valide (tous champs > 0) 
// Retourne 0 sinon
int graph_is_valid(graph_t g){
    if (!g) { //si le graph vaut null
        return 1;
    }
    //Vérification que le nombre d'aretes et de sommets soient positifs
    if(g->numOf_vertices<0 || g->numOf_edges<0){
        return 1;
    }
    vertex_t* s=g->data;
    //Vérification que tous les sommets du graph soit valide
    for(int i=0;i<g->numOf_vertices;i++){
        if(vertex_is_valid(s[i])!=0 ){ // si un code d'erreur est renvoyé
            return 1; //Si un sommet n'est pas valide
        }
    }
    //Vérification que les sommets de départ et d'arrivée du graphe sont bien dans le graphe
    // for (int i=0; i<g->numOf_edges; i++) {
    //     list_edge_t edges = g->data[i].edges; //arcs dans ce sommet
        
    // }
    return 0;
}

//Affiche le graph g
void graph_print(graph_t g){
    //Affichage du nombre de sommets et d'arcs dans le graph g
    printf("Number of vertex:%d ; Number of edges :%d\n",g->numOf_vertices,g->numOf_edges);
    vertex_t* s=g->data;
    for(int i=0;i<g->numOf_vertices;i++){
        //Affichage des sommets du graph g
        printf("[");
        vertex_print(s[i]);
        printf("]\n");
    }
}

//Chercher le graph g.txt en graph_t
graph_t graph_conversion(FILE* g){int numOf_vertices,numOf_edges; 

    int id,id_departure,id_arrival;
    double cost;
    double x, y;
    char name[32];

    if (g == NULL) {
        fprintf(stderr, "Erreur : fichier invalide\n");
        return NULL;
    }
    // Lire nombre de sommets et d’arcs
    fscanf(g, "%d %d\n", &numOf_vertices, &numOf_edges);
    // Allouer la mémoire pour les sommets
    vertex_t * data = calloc(numOf_vertices,sizeof(*data));
    if (!data) {
        fprintf(stderr, "Erreur : allocation mémoire des sommets échouée\n");
        return NULL;
    }
    // Lire jusqu'à la ligne "Sommets du graphe"
    char buffer1[256];
    char buffer2[256];
    char buffer3[256];
    fscanf(g,"%s %s %s\n",buffer1,buffer2,buffer3);
    if (0!=strcmp(buffer1, "Sommets")) {
        fprintf(stderr, "Erreur : Problème de syntaxe fichier\n");
        return NULL;
    }
    // Lire les sommets
    for (int i = 0; i < numOf_vertices; i++) {
        fscanf(g, "%d %lf %lf %s\n", &id, &x, &y, name);
        data[id].vertex_id = id;
        data[id].x = x;
        data[id].y = y;
        data[id].name= name;
        data[id].edges = list_edge_new();
    }
    // Lire jusqu'à la ligne "arc du graphe"
    fgets(buffer1, sizeof(buffer1), g);
    if (!strcmp(buffer1, "arc du graphe : départ arrivée valeur")) {
        fprintf(stderr, "Erreur : Problème de syntaxe fichier\n");
        return NULL;
    }

    // Lire les arcs
    for (int i = 0; i < numOf_edges; i++) {
        fscanf(g, "%d %d %lf", &id_departure, &id_arrival, &cost);
        data[id_departure].edges=list_edge_add_first(data[id_departure].edges,edge_new(id_departure,id_arrival,cost));
        data[id_arrival].edges=list_edge_add_first(data[id_arrival].edges,edge_new(id_arrival,id_departure,cost));
    }
    return graph_new(numOf_vertices,numOf_edges,data);
}

int graph_delete(graph_t g) {
    if (g==NULL){
        return 1;
    }
    // Libérer les listes d'arcs de chaque sommet
    for (int i = 0; i < g->numOf_vertices; ++i) {
        list_edge_t l = g->data[i].edges;
        while (l!=NULL) {
            list_edge_t p = l;
            l = l->next;
            free(p); // Libérer l'arc
        }
    }
    free(g->data);
    free(g);
    return 0;
}