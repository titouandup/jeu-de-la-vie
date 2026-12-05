#include "Game.hpp"
#include "AliveState.hpp"
#include "Game.hpp"
#include <memory>
#include <utility>
#include <vector>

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