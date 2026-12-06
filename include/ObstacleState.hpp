#pragma once 
#include "CellState.hpp"

class ObstacleState : public CellState{
    private:
    bool alive;

    public:

    ObstacleState( bool a);

    bool isAlive() const override;

    bool isObstacle()const override;

    std::unique_ptr<CellState>nextState(int aliveNeighbours) const override; // renvoie obs. identique quelles que soient les voisines

};