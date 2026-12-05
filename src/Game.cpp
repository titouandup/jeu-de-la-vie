#include "Game.hpp"
#include <utility>

// Auteur Titouan Dupouy
// Constructeur par paramètres
Game::Game(Grid grid, const Rule& rule) : grid(std::move(grid)), rule(rule), iteration(0), stable(false) {}