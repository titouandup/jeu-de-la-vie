#include "ObstacleState.hpp"

ObstacleState::ObstacleState(bool a): alive(a){}

bool ObstacleState::isObstacle() const {
    return true;
}

bool ObstacleState::isAlive() const{
    return alive;
}

std::unique_ptr<CellState> ObstacleState::nextState(int aliveNeighbours) const{
    return std::make_unique<ObstacleState>(alive);
}