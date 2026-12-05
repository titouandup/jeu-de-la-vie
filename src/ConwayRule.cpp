#include "ConwayRule.hpp"

// Auteur : Titouan Dupouy
// Retourne s'il doit être en vie selon la règle de conway
bool ConwayRule::nextAlive (bool alive, int aliveNeighbours) const {
    return aliveNeighbours == 3 || (alive && aliveNeighbours == 2);
}