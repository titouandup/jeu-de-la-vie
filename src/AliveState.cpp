#include "AliveState.hpp"
#include "DeadState.hpp"

bool AliveState::isAlive() const{
    return true;
}

std::unique_ptr<CellState> AliveState::nextState(int aliveNeighbours) const{
    if ( aliveNeighbours == 3){
        return std::make_unique<AliveState>();
    }
    else {
        return std::make_unique<DeadState>();
    }
}