#include "ConsoleRenderer.hpp"
#include "FileManager.hpp"
#include "Game.hpp"
#include "GameException.hpp"
#include "SfmlRenderer.hpp"
#include <SFML/System.hpp>
#include <algorithm>
#include <sstream>
#include <string>

namespace{
    //Auteur Titouan Dupouy
    //COnvertit un argument en entier sitrctement positif, sinon lance une erreur GameException
    int parsePositive(const std::string& text) {
        std::istringstream stream(text);
        int value = 0;
        if (!(stream >> value) || !stream.eof() || value <= 0) {
            throw GameException("Invalid number : " + text);
        }
        return value;
    }

    //Auteur Titouan Dupouy
    //Mode console, enregistre et affiche chaque itération jusqu'à arriver au nombre max ou que la grille soit stable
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


    constexpr int WINDOW_TARGET = 800;
    constexpr int MAX_CELL_SIZE = 20;
    constexpr int FRAME_PAUSE_MS = 10;

    //Auteur : Titouan Dupouy
    //Mode Graphique, une itération chaque delayMs. Une fois que la grille est stable la fenêtre est ouverte et le résultat apparait
    void runGraphic(Game& game, int delayMs) {
        const int width = game.getGrid().getWidth();
        const int height = game.getGrid().getHeight();
        const int cellSize = std::clamp(WINDOW_TARGET / std::max(width, height), 1, MAX_CELL_SIZE);
        SfmlRenderer renderer(width, height, cellSize);
        sf::Clock clock;
        while(renderer.isOpen()){
            renderer.handleEvents();
            if(!renderer.isOpen()){
                break;
            }
            if(!game.isStable() && clock.getElapsedTime().asMilliseconds() >= delayMs) {
                game.step();
                clock.restart();
            }
            renderer.render(game.getGrid());
            sf::sleep(sf::milliseconds(FRAME_PAUSE_MS));
        }
    }
}
