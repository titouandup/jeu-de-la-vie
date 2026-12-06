#include "Cell.hpp"
#include <utility>

Cell::Cell(std::unique_ptr<CellState>s):state(std::move(s)){}

// état vivant ? 
bool Cell::isAlive() const{
    return state -> isAlive();
}

// état est un obs. ?
bool Cell::isObstacle() const {
    return state-> isObstacle();
}

// prochain état ? (sans l'appliquer)
std::unique_ptr<CellState> Cell::nextState(int aliveNeighbours) const{
        return state -> nextState(aliveNeighbours);
    }

// remplace état actuel, l'ancien est détruit. 
void Cell::setState(std::unique_ptr<CellState> t){
        state = std::move(t);
}