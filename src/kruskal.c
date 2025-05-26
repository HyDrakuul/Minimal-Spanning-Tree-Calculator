#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "graph.h"
#include "union_find.h"
#include "heap_edge.h"
#include "list_edge.h"

list_edge_t kruskal(graph_t g){list_edge_t l;
    list_edge_t acm=list_edge_new();
    ufind_t u=new_part(g->numOf_vertices);
    heap_edge_t tas=heap_edge_new(g->numOf_edges);
    for (int i = 0; i < g->numOf_vertices; i++) {
        l = g->data[i].edges;
        while (l != NULL) {
            edge_t e = l->val;
            heap_edge_add(e, &tas);
            l = l->next;
        }
    }
    while (!heap_edge_is_empty(tas)) {
        edge_t e = heap_edge_get_min(tas);
        if(heap_edge_remove_min(&tas)!=0){
            fprintf(stderr, "Echec de suppression du min\n");
        }

        int u_root = representant(e.id_departure,u);
        int v_root = representant(e.id_arrival,u);

        if (u_root != v_root) {
            acm = list_edge_add_first(acm, e);
            fusion(u,e.id_departure,e.id_arrival);    
        }
    }
    ufind_delete(u);
    heap_edge_delete(&tas);
    return acm;
}