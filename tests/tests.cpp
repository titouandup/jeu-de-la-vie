#include "Game.hpp"
#include "AliveState.hpp"
#include "Game.hpp"
#include <memory>
#include <utility>
#include <vector>
#include "ObstacleState.hpp"
#include <string>
#include <iostream>
#include "ConwayRule.hpp"
#include "GameException.hpp"
#include <cmath>

namespace tests {
    //Auteur : Titouan Dupouy
    //Avance le jeu en changeant le nombre d'itérations puis compare la grille produite avec la grille attendue
    bool checkAfter(Game& game, const Grid& expected, int iterations) {
        for (int i = 0; i < iterations; i++) {
            game.step();
        }
        return game.getGrid() == expected;
    }

    //Auteur Titouan Dupouy
    //Consstruit une grille dont seules les cellules listées sont vivantes
    Grid makeGrid(int width, int height, bool toric, const std::vector<std::pair<int,int>>& alive){
        Grid grid(width, height, toric);
        for (const auto& [x, y] : alive){
            grid.getCell(x,y) = Cell(std::make_unique<AliveState>());
        }
        return grid;
    }

    // Vrai si randomize lève une GameException pour cette densité
    bool randomizeRejects(double density){
        Grid grid(3, 3, false);
        try {
            grid.randomize(density, 1);
        } catch (const GameException&) {
            return true;
        }
        return false;
    }

    // Remplace la cellule (x, y) par un obstacle, vivant ou mort.
    // Grid::operator== compare aussi les obstacles : les grilles attendues doivent donc les contenir
    void setObstacle(Grid& grid, int x, int y, bool alive){
        grid.getCell(x, y) = Cell(std::make_unique<ObstacleState>(alive));
    }
}

// Auteur : Titouan Dupouy
// Lance tous les cas de test et renvoie 1 si au moins un échoue
int main() {
    using tests::checkAfter;
    using tests::makeGrid;
    using tests::setObstacle;
    using tests::randomizeRejects;
    const ConwayRule rule;

    const std::vector<std::pair<int, int>> horizontal = {{1, 2}, {2, 2}, {3, 2}};
    const std::vector<std::pair<int, int>> vertical = {{2, 1}, {2, 2}, {2, 3}};
    const std::vector<std::pair<int, int>> square = {{1, 1}, {2, 1}, {1, 2}, {2, 2}};

    Game blinkerOnce(makeGrid(5, 5, false, horizontal), rule);
    Game blinkerTwice(makeGrid(5, 5, false, horizontal), rule);
    Game block(makeGrid(4, 4, false, square), rule);
    Game glider(makeGrid(6, 6, true, {{4, 3}, {5, 4}, {3, 5}, {4, 5}, {5, 5}}), rule);

    Grid withDeadObstacle = makeGrid(5, 5, false, horizontal);
    setObstacle(withDeadObstacle, 2, 1, false);
    Game deadObstacle(std::move(withDeadObstacle), rule);

    Grid withAliveObstacle = makeGrid(3, 3, false, {});
    setObstacle(withAliveObstacle, 1, 1, true);

    Grid expectedDeadObstacle = makeGrid(5, 5, false, {{2, 2}, {2, 3}});
    setObstacle(expectedDeadObstacle, 2, 1, false);

    Grid expectedAliveObstacle = makeGrid(3, 3, false, {});
    setObstacle(expectedAliveObstacle, 1, 1, true);

    Grid aliveObstacleGrid = makeGrid(3, 3, false, {});
    setObstacle(aliveObstacleGrid, 1, 1, true);
    Grid deadObstacleGrid = makeGrid(3, 3, false, {});
    setObstacle(deadObstacleGrid, 1, 1, false);
    Grid sameDeadObstacleGrid = makeGrid(3, 3, false, {});
    setObstacle(sameDeadObstacleGrid, 1, 1, false);

    Grid randomEmpty = makeGrid(4, 4, false, {});
    randomEmpty.randomize(0.0, 7);
    std::vector<std::pair<int, int>> everyCell;
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            everyCell.push_back({x, y});
        }
    }
    Grid randomFull = makeGrid(4, 4, false, {});
    setObstacle(randomFull, 1, 1, false);
    randomFull.randomize(1.0, 7);
    Grid expectedFull = makeGrid(4, 4, false, everyCell);
    setObstacle(expectedFull, 1, 1, false);
    Grid randomA = makeGrid(10, 10, false, {});
    randomA.randomize(0.5, 42);
    Grid randomB = makeGrid(10, 10, false, {});
    randomB.randomize(0.5, 42);

    // l'obstacle vivant en (1,1) est la 3e voisine vivante de (1,0) : cette case doit naître
    Grid withNeighbourObstacle = makeGrid(3, 3, false, {{0, 0}, {2, 0}});
    setObstacle(withNeighbourObstacle, 1, 1, true);
    Game obstacleAsNeighbour(std::move(withNeighbourObstacle), rule);
    Grid expectedNeighbourObstacle = makeGrid(3, 3, false, {{1, 0}});
    setObstacle(expectedNeighbourObstacle, 1, 1, true);
    Game aliveObstacle(std::move(withAliveObstacle), rule);

    const std::vector<std::pair<std::string, bool>> results = {
        {"clignotant, 1 iteration", checkAfter(blinkerOnce, makeGrid(5, 5, false, vertical), 1)},
        {"clignotant, 2 iterations", checkAfter(blinkerTwice, makeGrid(5, 5, false, horizontal), 2)},
        {"bloc stable", checkAfter(block, makeGrid(4, 4, false, square), 3) && block.isStable()},
        {"planeur sur grille torique", checkAfter(glider, makeGrid(6, 6, true, {{5, 4}, {0, 5}, {4, 0}, {5, 0}, {0, 0}}), 4)},
        {"obstacle mort", checkAfter(deadObstacle, expectedDeadObstacle, 1)},
        {"obstacle vivant", checkAfter(aliveObstacle, expectedAliveObstacle, 3)},
        {"== distingue obstacle vivant et cellule vivante", !(aliveObstacleGrid == makeGrid(3, 3, false, {{1, 1}}))},
        {"== distingue obstacle mort et cellule morte", !(deadObstacleGrid == makeGrid(3, 3, false, {}))},
        {"== égales avec le même obstacle vivant", aliveObstacleGrid == expectedAliveObstacle},
        {"== égales avec le même obstacle mort", deadObstacleGrid == sameDeadObstacleGrid},
        {"randomize densité 0 : grille vide", randomEmpty == makeGrid(4, 4, false, {})},
        {"randomize densité 1 : tout vivant sauf l'obstacle", randomFull == expectedFull},
        {"randomize : même graine, même grille", randomA == randomB},
        {"randomize refuse une densité invalide", randomizeRejects(-0.1) && randomizeRejects(1.1) && randomizeRejects(std::nan(""))},
        {"obstacle vivant compte comme voisin", checkAfter(obstacleAsNeighbour, expectedNeighbourObstacle, 1)},
    };

    int failures = 0;
    for (const auto& [name, passed] : results) {
        std::cout << (passed ? "[OK]    " : "[ECHEC] ") << name << "\n";
        if (!passed) {
            ++failures;
        }
    }
    return failures == 0 ? 0 : 1;
}