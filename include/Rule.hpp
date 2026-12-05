#pragma once

class Rule {
    public:
        virtual ~Rule() = default;
        virtual bool nextAlive(bool alive, int aliveNeighbours) const = 0;
};