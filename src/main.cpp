#include "ConsoleRenderer.hpp"
#include "FileManager.hpp"
#include "Game.hpp"
#include <string>


//Auteur Titouan Dupouy
//Mode console, enregistre et affiche chaque itération jusqu'à arriver au nombre max ou que la grille soit stable
namespace{
    void runConsole(Game& game, const std::string& folder, int maxIterations){
        ConsoleRenderer renderer;
        while(game.getIteration() < maxIterations) {
            game.step();
            if(game.isStable()) {
                break;
            }
            FileManager::save(game.getGrid(), folder, game.getIteration());
            renderer.render(game.getGrid());
        }
    }
}
