# Diagramme de classes

```mermaid
classDiagram
    %% ===== Cellules (pattern State) =====
    class Cell {
        -unique_ptr~CellState~ state
        +Cell(unique_ptr~CellState~ s)
        +isAlive() bool
        +isObstacle() bool
        +nextState(int aliveNeighbours) unique_ptr~CellState~
        +setState(unique_ptr~CellState~ t) void
    }

    class CellState {
        <<abstract>>
        +isAlive()* bool
        +isObstacle() bool
        +nextState(int aliveNeighbours)* unique_ptr~CellState~
        +~CellState()
    }

    class AliveState {
        +isAlive() bool
        +nextState(int aliveNeighbours) unique_ptr~CellState~
    }

    class DeadState {
        +isAlive() bool
        +nextState(int aliveNeighbours) unique_ptr~CellState~
    }

    class ObstacleState {
        -bool alive
        +ObstacleState(bool a)
        +isAlive() bool
        +isObstacle() bool
        +nextState(int aliveNeighbours) unique_ptr~CellState~
    }

    %% ===== Plateau, règles et moteur =====
    class Grid {
        -int width
        -int height
        +int MAX_SIZE$
        -bool toric
        -vector~vector~Cell~~ cells
        +Grid(int width, int height, bool toric)
        +getCell(int x, int y) Cell&
        +getCell(int x, int y) const Cell&
        +countAliveNeighbours(int x, int y) int
        +getWidth() int
        +getHeight() int
        +operator==(const Grid& other) bool
        +randomize(double density, unsigned seed) void
    }

    class Rule {
        <<interface>>
        +nextAlive(bool alive, int aliveNeighbours)* bool
        +~Rule()
    }

    class ConwayRule {
        +nextAlive(bool alive, int aliveNeighbours) bool
    }

    class Game {
        -Grid grid
        -const Rule& rule
        -int iteration
        -bool stable
        +Game(Grid grid, const Rule& rule)
        +step() void
        +isStable() bool
        +getGrid() const Grid&
        +getIteration() int
    }

    %% ===== Fichiers =====
    class FileManager {
        +load(const string& path, bool toric)$ Grid
        +save(const Grid& grid, const string& folder, int iteration)$ void
    }

    %% ===== Exceptions =====
    class GameException {
        +GameException(const string& message)
    }

    %% ===== Affichage =====
    class Renderer {
        <<interface>>
        +render(const Grid& grid)* void
        +~Renderer()
    }

    class ConsoleRenderer {
        +render(const Grid& grid) void
    }

    class SfmlRenderer {
        -sf::RenderWindow window
        -int cellSize
        +SfmlRenderer(int width, int height, int cellSize)
        +render(const Grid& grid) void
        +isOpen() bool
        +handleEvents() void
    }

    %% ===== Relations =====
    Cell "1" *-- "1" CellState : composition
    CellState <|-- AliveState
    CellState <|-- DeadState
    CellState <|-- ObstacleState

    Grid "1" *-- "many" Cell : composition
    Game "1" *-- "1" Grid : composition
    Game "many" o-- "1" Rule : agrégation
    Rule <|.. ConwayRule
    Game ..> AliveState : crée
    Game ..> DeadState : crée
    Grid ..> DeadState : crée
    Grid ..> AliveState : crée

    runtime_error <|-- GameException
    Grid ..> GameException : lève
    FileManager ..> GameException : lève
    SfmlRenderer ..> GameException : lève
    FileManager ..> Grid : crée / sauvegarde
    FileManager ..> AliveState : crée
    FileManager ..> ObstacleState : crée

    Renderer <|.. ConsoleRenderer
    Renderer <|.. SfmlRenderer
    Renderer ..> Grid : affiche
```
