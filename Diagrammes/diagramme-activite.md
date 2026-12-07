# Diagramme d'activité

```mermaid
flowchart TD
    A([Début]) --> B[Lire les arguments : fichier ou aleatoire:HxL, mode, nombre, torique]
    B --> B1{Arguments valides ?}
    B1 -- Non --> E[Afficher l'aide ou une erreur] --> Z([Fin])
    B1 -- Oui --> S{Source ?}
    S -- Fichier --> C[Charger le fichier d'entrée]
    C --> D{Fichier valide ?}
    D -- Non --> E
    D -- Oui --> F{Mode ?}
    S -- aleatoire:HxL --> R[Créer une grille vide de H lignes et L colonnes]
    R --> R1{Dimensions valides ?}
    R1 -- Non --> E
    R1 -- Oui --> R2[Rendre chaque cellule vivante avec 25 % de chances]
    R2 --> F

    F -- Console --> G0{Nombre d'itérations atteint ?}
    G0 -- Oui --> Z
    G0 -- Non --> G[Calculer l'itération suivante]
    G --> I{Grille stable ?}
    I -- Oui --> Z
    I -- Non --> H[Enregistrer la grille dans le dossier _out]
    H --> H1[Afficher la grille dans la console]
    H1 --> G0

    F -- Graphique --> J[Ouvrir la fenêtre SFML]
    J --> K[Gérer les événements]
    K --> L{Fenêtre fermée ?}
    L -- Oui --> Z
    L -- Non --> M{Délai écoulé et grille non stable ?}
    M -- Oui --> M1[Calculer l'itération suivante]
    M -- Non --> N[Afficher la grille]
    M1 --> N
    N --> O[Courte pause]
    O --> K
```

## Calcul d'une itération (détail)

```mermaid
flowchart TD
    A([step]) --> B[Pour chaque cellule : compter les voisines vivantes]
    B --> C[Demander à la règle le prochain état et le mémoriser]
    C --> S[Considérer la grille comme stable]
    S --> P[Parcourir à nouveau les cellules]
    P --> D{Obstacle ou état inchangé ?}
    D -- Oui --> M{Dernière cellule ?}
    D -- Non --> E[Changer l'état de la cellule]
    E --> F[La grille n'est plus stable]
    F --> M
    M -- Non --> P
    M -- Oui --> N[Augmenter le numéro d'itération]
    N --> O([Fin])
```

## Règle de Conway (`ConwayRule`)

```mermaid
flowchart TD
    A([nextAlive]) --> B{3 voisines vivantes ?}
    B -- Oui --> V([Vivante])
    B -- Non --> C{Vivante avec 2 voisines ?}
    C -- Oui --> V
    C -- Non --> D([Morte])
```
