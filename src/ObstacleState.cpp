#include "ObstacleState.hpp"

// retient si obs. est vivant ou mort.
ObstacleState::ObstacleState(bool a): alive(a){}

// obs. toujours un obs.
bool ObstacleState::isObstacle() const {
    return true;
}

// état obs. fixé à la création. 
bool ObstacleState::isAlive() const{
    return alive;
}

// obs. ne change jamais, reste identique.
std::unique_ptr<CellState> ObstacleState::nextState(int aliveNeighbours) const{
    return std::make_unique<ObstacleState>(alive);
}