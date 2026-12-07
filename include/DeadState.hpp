#pragma once 
#include "CellState.hpp"

//Etat d'une cellule morte 
class DeadState : public CellState{
    public: 
    bool isAlive() const override;
    std::unique_ptr<CellState> nextState(int aliveNeighbours) const override; // devient vivante SSI 3 voisines vivantes 

};