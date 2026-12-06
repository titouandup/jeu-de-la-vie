#include "Cell.hpp"
#include <utility>

Cell::Cell(std::unique_ptr<CellState>s):state(std::move(s)){}

bool Cell::isAlive() const{
    return state -> isAlive();
}

bool Cell::isObstacle() const {
    return state-> isObstacle();
}

std::unique_ptr<CellState> Cell::nextState(int aliveNeighbours) const{
        return state -> nextState(aliveNeighbours);
    }

void Cell::setState(std::unique_ptr<CellState> t){
        state = std::move(t);
}