# Puissance 5 Infini

**Puissance 5 Infini** est un jeu en ligne de commande développé en C. Conçu comme une extension du grand classique *Puissance 4*, ce jeu pousse le concept à l'extrême en brisant toutes les barrières physiques du plateau de jeu traditionnel.

---

## 🎮 Concept du Jeu

Le but est simple : être le premier à **aligner 5 jetons** de sa couleur (horizontalement, verticalement ou en diagonale). 

Cependant, deux règles majeures viennent bouleverser la donne :
* **Colonnes infinies :** Vous pouvez jouer sur n'importe quelle colonne, qu'il s'agisse d'un entier positif ou négatif. Le plateau s'agrandit dynamiquement en mémoire.
* **Hauteur infinie :** La hauteur des colonnes n'est pas bornée. Vous pouvez empiler autant de jetons que vous le souhaitez. La gravité reste active : le jeton tombe jusqu'à rencontrer un autre jeton ou le bas de la grille.

> ⚠️ **Le twist "Mémoire" :** Pour pimenter la partie, la fenêtre d'affichage du terminal reste fixée sur les colonnes de `-5` à `4` et les lignes de `0` à `10`. Si vous jouez en dehors, les jetons sont bien placés, mais il faudra faire appel à votre mémoire pour vous en souvenir !

---

## 🛠️ Fonctionnalités du Code

Le projet est entièrement codé en C et repose sur une gestion dynamique de la grille :
* **Allocation Dynamique (`malloc` / `free`) :** Le plateau s'adapte en temps réel grâce aux fonctions `resize_col` et `resize_ligne` lorsque les joueurs sortent des dimensions initiales.
* **Vérification Automatique :** Les conditions de victoire sont vérifiées en scannant uniquement les 4 axes (horizontal, vertical, diagonales) à partir des coordonnées exactes du dernier jeton joué pour détecter un alignement de 5 jetons identiques.
* **Gestion propre de la mémoire :** Toutes les structures de données (pseudos des joueurs, tableaux dynamiques) sont proprement libérées à la fin de la partie pour éviter les fuites de mémoire.

---

## 🚀 Comment lancer le jeu ?


Ouvrez votre terminal dans le dossier contenant le fichier `puissance_5.c` et compilez-le avec la commande suivante :
```bash
gcc puissance_5.c -o puissance_5
./puissance_5
```
