#pragma once
#include "CellState.hpp"

//Etat d'une cellule vivante 
class AliveState : public CellState{
    public: 
    bool isAlive() const override;
    std::unique_ptr<CellState> nextState(int aliveNeighbours) const override; // regle de Conway (2/3 voisines vivantes sinon mort)
};