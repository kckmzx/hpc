# Mini-projet : Laplace

## Partie 1.3

### Question 1

La taille de ces deux matrices doit être de `WIDTH_WITH_BORDERS x HEIGHT_WITH_BORDERS`, définit tel quel `WIDTH_WITH_BORDERS + 2` et `HEIGHT_WITH_BORDERS + 2`, pour prendre en compte les bords fixes (+1 à gauche et +1 à droite pour la largeur, +1 en haut et +1 en bas pour la hauteur).

### Question 2

Pour les bords, on initialise à `INITIAL_TEMPERATURE_BORDER`, et pour les points intérieurs à `INITIAL_TEMPERATURE`.

### Question 4

La condition d'arrêt est que la différence maximale entre les températures actuelles et précédentes soit inférieure à `TOLERANCE`. On s'arrête donc lorsqu'on a atteint la convergence, c'est-à-dire lorsque les températures ne changent plus significativement d'une itération à l'autre.
