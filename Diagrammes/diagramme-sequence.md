# Diagramme de séquence

```mermaid
sequenceDiagram
    actor U as Utilisateur
    participant M as main
    participant F as FileManager
    participant G as Game
    participant Gr as Grid
    participant Ru as ConwayRule
    participant C as Cell
    participant R as Renderer

    U->>M: ./jeu fichier mode nombre [torique]
    M->>Ru: ConwayRule()
    M->>F: load(fichier, toric)
    F->>Gr: Grid(width, height, toric)
    F-->>M: Grid
    M->>G: Game(grid, rule)

    alt mode console
        M->>R: ConsoleRenderer()
        loop jusqu'au nombre d'itérations demandé
            M->>G: step()
            Note over G,C: détail de step() ci-dessous
            M->>G: isStable()
            break grille stable
                G-->>M: true
            end
            M->>F: save(grid, dossier_out, iteration)
            M->>R: render(grid)
        end
    else mode graphique
        M->>R: SfmlRenderer(width, height, cellSize)
        loop tant que la fenêtre est ouverte
            M->>R: handleEvents()
            opt délai écoulé et grille non stable
                M->>G: step()
            end
            M->>R: render(grid)
        end
    end

    M-->>U: fin du programme
```

En cas d'erreur (fichier absent ou invalide, argument incorrect, fenêtre impossible à ouvrir), une exception est levée, `main` l'attrape et affiche le message.

## Détail de `step()`

```mermaid
sequenceDiagram
    participant G as Game
    participant Gr as Grid
    participant Ru as Rule
    participant C as Cell

    loop pour chaque cellule : calcul
        G->>Gr: getCell(x, y).isAlive()
        G->>Gr: countAliveNeighbours(x, y)
        Gr-->>G: nombre de voisines vivantes
        G->>Ru: nextAlive(vivante, voisines)
        Ru-->>G: prochain état
    end

    loop pour chaque cellule : application
        G->>Gr: getCell(x, y)
        Gr-->>G: cell
        G->>C: isObstacle()
        opt pas un obstacle et état différent
            G->>C: setState(nouvel état)
        end
    end
```
