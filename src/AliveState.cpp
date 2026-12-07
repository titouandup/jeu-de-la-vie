#include "AliveState.hpp"
#include "DeadState.hpp"

// cellule vivante est toujours vivante 
bool AliveState::isAlive() const{
    return true;
}

// Regle de survie : reste vivante SSI 2/3 voisines, sinon mort. 
std::unique_ptr<CellState> AliveState::nextState(int aliveNeighbours) const{
    if ( aliveNeighbours == 3){
        return std::make_unique<AliveState>();
    }
    else {
        return std::make_unique<DeadState>();
    }
}