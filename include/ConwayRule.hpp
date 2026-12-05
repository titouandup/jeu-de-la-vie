#pragma once
#include "Rule.hpp"

class ConwayRule : public Rule {
    public : 
        bool nextAlive (bool alive, int aliveNeighbours) const override;
};