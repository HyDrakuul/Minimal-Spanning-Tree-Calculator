Algo Prim:
-acm : graph
-Atteint : tableau avec tab[sommet]=1 si sommet atteint et 0 sinon (initialiser vide)
-Count : tableau (initialiser avec que des -1 pour représenter l’infini)
-Previous : tableau (avec -1 si inconnu et initialiser avec que des -1)
-Atraiter : tas avec les sommets à traiter trier dans l’ordre décroissant de leurs couts (initialiser vide et éviter d’avoir des doublons)

Un sommet s est dans Atraiter si cout[s] != -1 et Atteint[s]=0

Algo Kruskal:
-sorted_edges : tableau construit à partir d’un tas (arêtes par ordre de cout croissant)
-repr : tableau des représentants de chaque composantes connexes (initialisé avec repr[i]=i)

Pour construire sorted_edges, nous allons d’abord construire un tas que nous allons tout de suite détruire et stocker dans une liste pour avec les arêtes trier dans l’ordre croissant des couts. Cette opération est en O(nlogn).

Pour fusionner les composantes connexes a et d, il faut faire repr[d]=repr[a].

# Résumé du choix des structures :

n représente ici la taille du graphe

## Algorithme Prim
- `atteint` : Tableau de **taille n**
- `cout` : Tableau de **taille n** 
- `atraiter` : Tas ordonné contenant les sommets à traiter, avec le **parent** étant le sommet de **plus petit coût**.
- `previous_edge` : Tableau de **taille n***
- `acm` : structure `graph_t`

## Algorithme Kruskal
- `temp_heap` : Tas ordonné contenant les arcs, triés selon leur valuation. Sert uniquement à faire un tri rapide au début de l'algorithme
- `sorted_edges` : liste des arcs triés, **de taille n**
- `acm` : structure `graph_t`
- `repr` : structure `ufind_t`