#pragma once 
#include "CellState.hpp"

class DeadState : public CellState{
    public: 
    bool isAlive() const override;
    std::unique_ptr<CellState> nextState(int aliveNeighbours) const override;

};