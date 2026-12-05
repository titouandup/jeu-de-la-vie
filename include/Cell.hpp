#pragma once
#include <memory>
#include "CellState.hpp"

class Cell{
    private: 
    std::unique_ptr<CellState>state;

    public: 
    Cell(std::unique_ptr<CellState>s);
    std::unique_ptr<CellState> nextState(int aliveNeighbours) const;
    bool isAlive() const;
    void setState(std::unique_ptr<CellState> t);
    bool isObstacle() const;
    };
