#include <stdio.h>
#include <stdlib.h>
#include "union_find.h"

ufind_t new_part(int taille){
    ufind_t partition=calloc( taille, sizeof(int));
    if(partition==NULL){
        return NULL;
    }
    for (int i=0; i<taille; i++){
        partition[i]=i;
    }
    return partition;

}

int representant(int j, ufind_t partition){
    int i =j;
    while(partition[i] != i){
        i = partition[i];
    }
    return i; 
}

int fusion(ufind_t partition ,int i, int j){
    if(partition==NULL){
        return 1;
    }
    int repr_j =representant(j,partition);
    int repr_i =representant(i,partition);
    partition[repr_j]=repr_i;
    return 0;
}

int print_ufind(ufind_t partition, int taille){
    if(partition== NULL){
        return 1;
    }
    for(int i=0;i<taille;i++){
        printf("| [élément: %d, parent:%d] |\n",i,partition[i]);
       
    }
    return 0;
}
int delete_ufind(ufind_t partition){
    if(partition==NULL){
        return 1;
    }
    free(partition);
    return 0;


}