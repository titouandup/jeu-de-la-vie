#pragma once
#include "Grid.hpp"
#include "Rule.hpp"

class Game {
    private : 
        Grid grid;
        const Rule& rule;
        int iteration;
        bool stable;

    public :
        Game(Grid grid, const Rule& rule);
        void step();
        bool isStable() const;
        const Grid& getGrid() const;
        int getIteration() const;
};