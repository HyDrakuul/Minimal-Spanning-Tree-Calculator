#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "graph.h"

//Création d'un graph
graph_t graph_new(int numOf_vertices,int numOf_edges,vertex_t* data){
    // Allouer le graph
    graph_t g = calloc(1,sizeof(graph_t));
    if (!g) {
        fprintf(stderr, "échec d'allocation de mémoire\n");
        return NULL;
    }
    g->numOf_vertices = numOf_vertices;
    g->numOf_edges = numOf_edges;
    // Allouer et copier les sommets
    g->data = malloc(numOf_vertices * sizeof(vertex_t));
    if (!g->data) {
        fprintf(stderr,"échec d'allocation de mémoire\n");
        free(g);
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
graph_t graph_conversion(FILE* g){
    if (g == NULL) {
        fprintf(stderr, "Erreur : fichier invalide\n");
        return NULL;
    }
    graph_t graph = malloc(sizeof(graph_t));
    if (!graph) {
        fprintf(stderr, "Erreur : allocation mémoire du graphe échouée\n");
        return NULL;
    }
    // Lire nombre de sommets et d’arcs
    fscanf(g, "%d %d", &graph->numOf_vertices, &graph->numOf_edges);
    // Allouer la mémoire pour les sommets
    graph->data = malloc(graph->numOf_vertices * sizeof(vertex_t));
    if (!graph->data) {
        fprintf(stderr, "Erreur : allocation mémoire des sommets échouée\n");
        free(graph);
        return NULL;
    }
    // Lire jusqu'à la ligne "Sommets du graphe"
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), g)) {
        if (strstr(buffer, "Sommets du graphe")) {
            break;
        }
    }
    // Lire les sommets
    for (int i = 0; i < graph->numOf_vertices; i++) {
        int id;
        float x, y;
        char name[32];
        fscanf(g, "%d %f %f %s", &id, &x, &y, name);
        graph->data[i].vertex_id = id;
        graph->data[i].x = x;
        graph->data[i].y = y;
        strncpy(graph->data[i].name, name, 32);
    }
    // Lire jusqu'à la ligne "arc du graphe"
    while (fgets(buffer, sizeof(buffer), g)) {
        if (strstr(buffer, "arc du graphe")) {
            break;
        }
    }
    return graph;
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