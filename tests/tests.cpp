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
}

// Auteur : Titouan Dupouy
// Lance tous les cas de test et renvoie 1 si au moins un échoue
int main() {
    using tests::checkAfter;
    using tests::makeGrid;
    const ConwayRule rule;

    const std::vector<std::pair<int, int>> horizontal = {{1, 2}, {2, 2}, {3, 2}};
    const std::vector<std::pair<int, int>> vertical = {{2, 1}, {2, 2}, {2, 3}};
    const std::vector<std::pair<int, int>> square = {{1, 1}, {2, 1}, {1, 2}, {2, 2}};

    Game blinkerOnce(makeGrid(5, 5, false, horizontal), rule);
    Game blinkerTwice(makeGrid(5, 5, false, horizontal), rule);
    Game block(makeGrid(4, 4, false, square), rule);
    Game glider(makeGrid(6, 6, true, {{4, 3}, {5, 4}, {3, 5}, {4, 5}, {5, 5}}), rule);

    Grid withDeadObstacle = makeGrid(5, 5, false, horizontal);
    withDeadObstacle.getCell(2, 1) = Cell(std::make_unique<ObstacleState>(false));
    Game deadObstacle(std::move(withDeadObstacle), rule);

    Grid withAliveObstacle = makeGrid(3, 3, false, {});
    withAliveObstacle.getCell(1, 1) = Cell(std::make_unique<ObstacleState>(true));
    Game aliveObstacle(std::move(withAliveObstacle), rule);

    const std::vector<std::pair<std::string, bool>> results = {
        {"clignotant, 1 iteration", checkAfter(blinkerOnce, makeGrid(5, 5, false, vertical), 1)},
        {"clignotant, 2 iterations", checkAfter(blinkerTwice, makeGrid(5, 5, false, horizontal), 2)},
        {"bloc stable", checkAfter(block, makeGrid(4, 4, false, square), 3) && block.isStable()},
        {"planeur sur grille torique", checkAfter(glider, makeGrid(6, 6, true, {{5, 4}, {0, 5}, {4, 0}, {5, 0}, {0, 0}}), 4)},
        {"obstacle mort", checkAfter(deadObstacle, makeGrid(5, 5, false, {{2, 2}, {2, 3}}), 1)},
        {"obstacle vivant", checkAfter(aliveObstacle, makeGrid(3, 3, false, {{1, 1}}), 3)},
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