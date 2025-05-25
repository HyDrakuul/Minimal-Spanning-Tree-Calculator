#include <stdio.h>
#include <stdlib.h>

#include <assert.h>
#include <string.h>

#include <graph.h>
#include <edge.h>
#include <list_edge.h>
#include <vertex.h>
#include <heap_vertex.h>

list_edge_t Prim(int depart, graph_t graph){
    int n = graph->numOf_vertices;
    int* atteint=calloc(n, sizeof(int));
    int* cout=calloc(n,sizeof(int));
    heap_vertex_t atraiter= heap_vertex_new(n,n);
    edge_t* previous_edge= calloc(n,sizeof(edge_t));
    //intitialisation du coût de chaque sommet à +inf
    //initialisation des peres de chaque sommet à inconnu
    for(int i=0;i<n;i++){
        cout[i]=-1;
        previous_edge[i]=edge_new(-1,-1,-1);
    }
    cout[depart]=0;

    heap_vertex_add(graph->data[depart], &atraiter, cout[depart] );

    heap_vertex_update(&atraiter,depart,-1, cout[depart] );

    
    while(heap_vertex_is_empty(atraiter) != 1){
    
        vertex_t u = heap_vertex_get_min(atraiter);
        int u_id= u.vertex_id;
        heap_vertex_remove_min(&atraiter,cout);
        atteint[u_id]=1;
        list_edge_t arcs_u = u.edges;
        while(arcs_u != NULL){ 
            edge_t current_edge = arcs_u->val;
            int v_id = (current_edge).id_arrival;
            vertex_t v= graph->data[v_id];
            if(atteint[v_id]==0 && (cout[v_id]==-1 || (current_edge).cost<cout[v_id])){

                cout[v_id]=(current_edge).cost;
                previous_edge[v_id]= current_edge;
                heap_vertex_add(v,&atraiter,cout[v_id]);

                int ancien_cout =cout[v_id];
                cout[v_id]=(current_edge).cost;
                previous_edge[v_id]= current_edge;
                heap_vertex_update(&atraiter,v_id,ancien_cout,cout[v_id]);
                

            }
            arcs_u=arcs_u->next; 
        }
            
    }
    list_edge_t acm = list_edge_new();
    for(int u =0;u<n; u++){
        if(previous_edge[u].id_arrival != -1 &&  previous_edge[u].id_departure != -1 && previous_edge[u].cost !=-1){
            list_edge_add_first(acm, previous_edge[u]);
        }

    }

    free(atteint);
    free(cout);
    heap_vertex_delete(&atraiter);
    free(previous_edge);


    return acm;
        
    }


