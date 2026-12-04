#include "DeadState.hpp"
#include "AliveState.hpp"

bool DeadState::isAlive() const{
    return false;
};

std::unique_ptr<CellState> DeadState::nextState(int aliveNeighbours) const{
    if (aliveNeighbours == 0 || aliveNeighbours == 1 || aliveNeighbours == 2 ||  aliveNeighbours == 4 || aliveNeighbours == 5 || aliveNeighbours == 6 || aliveNeighbours == 7 || aliveNeighbours == 8){
        return std::make_unique<DeadState>();
    }
    else {
        return std::make_unique<AliveState>();
    }
}
