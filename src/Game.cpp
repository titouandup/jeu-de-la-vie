#include "AliveState.hpp"
#include "DeadState.hpp"
#include "Game.hpp"
#include <memory>
#include <vector>
#include <utility>

// Auteur : Titouan Dupouy
// Constructeur par paramètres
Game::Game(Grid grid, const Rule& rule) : grid(std::move(grid)), rule(rule), iteration(0), stable(false) {}

// Auteur : TItouan Dupouy
// Fonction qui calcule l'itération suivant, toutes les nouvelles valeurs sont calculées avec la règle avant de modifier la grille.
// Les obstacles ne changent pas, et stable reste vrai si aucune cellule n'a changé
void Game::step() {
    std::vector<std::vector<bool>> next(grid.getHeight(), std::vector<bool>(grid.getWidth()));
    for(int y =0; y < grid.getHeight(); y++){
        for(int x = 0; x< grid.getWidth(); x++){
            next[y][x] = rule.nextAlive(grid.getCell(x,y).isAlive(), grid.countAliveNeighbours(x,y));
        }
    }

    stable = true;
    for (int y = 0; y < grid.getHeight(); y++) {
        for (int x = 0; x < grid.getWidth(); x++) {
            Cell& cell = grid.getCell(x, y);
            if(cell.isObstacle() || cell.isAlive() == next[y][x]) {
                continue;
            }
            if (next[y][x]){
                cell.setState(std::make_unique<AliveState>());
            } else {
                cell.setState(std::make_unique<DeadState>());
            }
            stable = false;
        }
    }
    iteration++;
}

//Auteur : TItouan Dupouy
//envoie le niveau de stabilité
bool Game::isStable() const {
    return stable;
}

//Auteur : TItouan Dupouy
//Retourne la grille
const Grid& Game:: getGrid() const {
    return grid;
}

//Auteur : Titouan Dupouy
//Retourne l'itération
int Game::getIteration() const {
    return iteration;
}