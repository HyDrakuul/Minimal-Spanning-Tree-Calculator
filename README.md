

# Architecture du répertoire

## Répertoires : 

  * include : les fichiers .h
  * src : les fichiers .c du projet (sauf ceux avec un main)
  * programs : les fichiers .c contenant les programmes principaux (main) des livrables
  * test : les fichiers .c contenant les programmes principaux (main) de test
  * graphes : les fichiers contenant des graphes. Ne pas envoyer sur le serveur git de gros fichiers graphe (> quelques Mo) !
  * rapport : pour le rapport final et le fichier de suivi
  * ressources : tous autres fichier dont on pourrait avoir besoin
  
## Autres : 
  * Makefile : pour compiler / exécuter les tests automatiques / lancer le debugger. Voir ci dessous. **Il ne devrait aucunement être utile de modifier ce Makefile**
  * Makefile.inc : options de compilation 
  * Makefile.inst : pour configurer Visual Studio Code. Voir ci dessous.
  * répertoire .vs_code et test/env.gdb : fichiers utiles à Visual Studio Code. Ne pas modifier !
  
  
# Programmes principaux
  * programs/acm.c : programme permettant l'éxecution d'un des deux algorithmes (Kruskal ou Prim).

    **=> Pour exécuter, faire la commande:**

    `./programs/acm "nomDuGraphe.txt"(attention au chemin d'accès) 0(kruskal)/1(Prim) [-v] (afficher l'acm, optionnel).`
    
  * programs/gen_graph_file.c : programme principal fourni fonctionnel permettant de générer des fichiers graphes aléatoires.

    **=> Pour exécuter, faire la commande:**
    
    `bin/gen_graph_file graine-aleatoire seuil_distance Nombre_sommet Degre_sommet Nom_fichier`

# Compiler

`make`permet de compiler tous les fichiers .c du répertoire `src` et tous les programmes exécutables des répertoires `programs` et `test`

Les exécutetables de test (du répertoire `test`) seront compilé en "mode debug" : ils pourront être exécutés confortablement dans un debugger.

Les exécutetables "livrables" (du répertoire `programs`) seront compilé sans "mode debug" et avec les options d'optimisation du compilateur : ils pourront être utilisés pour tester les performances de votre code.

**attention : tous les fichiers .c des répertoires `src`, `programs` et `test` seront compilés atomatiquement. Si un de vos fichiers est en cours de développement et empèche la compilation, renommez-le temporairement en .ctmp ou déplacez le ailleurs, par exemple dans ressources/**
 
# Lancer automatiquement les tests dans le Terminal

Les tests (fournis) sont dans le répertoire test. 


La commande :

`$ make tests@check`

exécute tous les tests, jusqu'au premier test qui est en échec.

Les tests sont exécutés dans l'ordre alphabétique des noms des fichiers .c de test.


Pour exécuter un test en particulier, par exemple test/01_edge :

`$ make test/01_edge@check`

Ou plus simplement encore : 
  
`$ test/01_edge`

**Les tests vont de la vérification du focntionnement des strucutures jusqu'à l'observation du renvoi d'acmx corrects sur les trois petits graphes du répertoire graphes/ pour les deux algorithmes.**

**attention: certains tests nécessitent une vérification manuelle (ex: vérification de l'impression correcte d'une structure).**
# Utiliser le debugger dans le Terminal

Votre debugger (gdb ou lldb suivant votre configuration) peut s'utiliser comme d'habitude.

Le Makefile permet toutefois d'améliorer les affichages du debugger.

Pour lancer tous les tests dans le debugger depuis le terminal (sinon, suffit de cliquer dans VScode !), c'est :

`$ make tests@debug`


Pour lancer un test choisi dans le debugger gdb depuis le terminal (sinon, suffit de cliquer dans VScode !), c'est :

`$ make test/01_edge@debug`


# Utiliser valgrind

Pour tester, par exemple, les erreurs d'accès mémoire et fuite mémoire du test  `test/01_edge`, exécuter : 

`$ valgrind test/01_edge`

