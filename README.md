# Jeu de la vie

Projet de programmation orientée objet (CPI A2) : le jeu de la vie de Conway en C++17, avec un mode console et un mode graphique (SFML).

Réalisé en binôme par Titouan Dupouy et Odwin Vandendriessche.

## Prérequis

- `g++` compatible C++17
- `make`
- SFML 3 (`libsfml-dev`)

## Compilation et tests

```bash
make          # construit le programme « jeu »
make test     # construit et lance les tests unitaires
make clean    # supprime les fichiers générés
```

## Utilisation

```bash
./jeu <fichier> console <iterations> [torique]
./jeu <fichier> graphique <delai_ms> [torique]
```

- **console** : calcule au plus `iterations` générations, les affiche (`0`/`1` pour les cellules, `o`/`O` pour un obstacle mort/vivant) et les enregistre dans le dossier `<nom_du_fichier>_out/`, un fichier par itération. Le calcul s'arrête dès que la grille ne change plus.
- **graphique** : ouvre une fenêtre et calcule une génération toutes les `delai_ms` millisecondes. Cellule vivante en blanc, obstacle mort en gris, obstacle vivant en orange.
- **torique** : les bords opposés de la grille se rejoignent.

## Format du fichier d'entrée

La première ligne donne la hauteur puis la largeur, suivies de la grille :

| Valeur | Cellule |
|---|---|
| `0` | morte |
| `1` | vivante |
| `2` | obstacle mort |
| `3` | obstacle vivant |

Un obstacle n'évolue jamais, et un obstacle vivant compte comme voisin vivant pour les cellules autour. Les fichiers écrits dans `<nom_du_fichier>_out/` suivent le même format.

```
5 5
0 0 0 0 0
0 0 0 0 0
0 1 1 1 0
0 0 0 0 0
0 0 0 0 0
```

## Règles

- Une cellule morte avec exactement 3 voisines vivantes naît.
- Une cellule vivante avec 2 ou 3 voisines vivantes survit.
- Dans les autres cas, la cellule est morte.
- Un obstacle, vivant ou mort, n'évolue jamais.

## Architecture

| Classe | Rôle |
|---|---|
| `Cell` | cellule, qui possède son état |
| `CellState`, `AliveState`, `DeadState`, `ObstacleState` | états d'une cellule |
| `Grid` | plateau et comptage des voisines |
| `Rule`, `ConwayRule` | règle de calcul, indépendante du moteur |
| `Game` | calcul des générations et détection de la stabilité |
| `FileManager` | lecture et écriture des grilles |
| `Renderer`, `ConsoleRenderer`, `SfmlRenderer` | affichage, séparé de la logique |
| `GameException` | erreurs du jeu |

## Structure

- `include/` : déclarations (`.hpp`)
- `src/` : définitions (`.cpp`)
- `tests/` : tests unitaires
- `Diagrammes/` : diagrammes UML

## Diagrammes

- [Diagramme de classes](Diagrammes/diagramme-classes.md)
- [Diagramme de séquence](Diagrammes/diagramme-sequence.md)
- [Diagramme d'activité](Diagrammes/diagramme-activite.md)

## Limites actuelles

- Seule une grille identique d'une génération à la suivante est considérée comme stable (les oscillateurs ne sont pas détectés).
- Si la grille d'entrée est déjà stable, le mode console ne produit aucun fichier.
- Le dossier de sortie n'est pas vidé avant une nouvelle exécution.
