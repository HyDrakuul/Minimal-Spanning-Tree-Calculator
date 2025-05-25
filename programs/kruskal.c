#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "graph.h"
#include "union_find.h"
#include "heap_edge.h"
#include "list_edge.h"

list_edge_t kruskal(graph_t g){
    list_edge_t acm=list_edge_new();
    ufind_t u=new_part(g->numOf_vertices);
    heap_edge_t tas=heap_edge_new(g->numOf_edges);
    int m,n;
    int a,d;
    double c;
    for(int i;i<g->numOf_edges;i++){
        list_edge_t l = g->data[i].edges;
        while (l!=NULL) {
            list_edge_t p = l;
            m=l->val.id_departure;
            n=l->val.id_arrival;
            c=l->val.cost;
            
            d=u[m];
            a=u[n];
            if(a!=d){
                acm=list_edge_add_first(acm,edge_new(m,n,c));
                u[m]=a;
            }
            l = l->next;
        }
    }
    return acm;
}