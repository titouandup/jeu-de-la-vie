#include "Game.hpp"

namespace tests {
    bool checkAfter(Game& game, const Grid& expected, int iterations) {
        for (int i = 0; i < iterations; i++) {
            game.step();
        }
        return game.getGrid() == expected;
    }
}