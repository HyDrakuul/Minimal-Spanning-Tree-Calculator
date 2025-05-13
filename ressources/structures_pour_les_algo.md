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
- `Atteint` : Tableau de **taille n**
- `Coût` : Tableau de **taille n**
- `Atraiter` : Tas ordonné contenant les sommets à traiter, avec le **parent** étant le sommet de **plus petit coût**.

## Algorithme Kruskal