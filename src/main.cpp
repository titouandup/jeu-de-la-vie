#include "ConsoleRenderer.hpp"
#include "FileManager.hpp"
#include "Game.hpp"
#include "GameException.hpp"
#include "SfmlRenderer.hpp"
#include <SFML/System.hpp>
#include <algorithm>
#include <sstream>
#include <string>
#include "ConwayRule.hpp"
#include <filesystem>
#include <iostream>
#include <random>
#include <utility>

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

    const std::string RANDOM_PREFIX = "aleatoire:";

    // Auteur : Titouan Dupouy
    // Vrai si l'argument demande une grille aléatoire plutôt qu'un fichier
    bool isRandomSpec(const std::string& text) {
        return text.rfind(RANDOM_PREFIX, 0) == 0;
    }

    // Auteur : Titouan Dupouy
    // Lit "aleatoire:<hauteur>x<largeur>" et renvoie {hauteur, largeur}, sinon lance une GameException.
    // Suppose que isRandomSpec(text) est vrai. La taille est limitée pour éviter une allocation énorme.
    std::pair<int, int> parseRandomSpec(const std::string& text) {
        const std::string dimensions = text.substr(RANDOM_PREFIX.size());
        const auto separator = dimensions.find('x');
        if (separator == std::string::npos) {
            throw GameException("Invalid random grid (expected aleatoire:<height>x<width>) : " + text);
        }
        const int height = parsePositive(dimensions.substr(0, separator));
        const int width = parsePositive(dimensions.substr(separator + 1));
        if (height > Grid::MAX_SIZE || width > Grid::MAX_SIZE) {
            throw GameException("Random grid too large : " + text);
        }
        return {height, width};
    }

    constexpr double RANDOM_DENSITY = 0.25;
    const std::string RANDOM_FOLDER = "aleatoire_out";

    // Auteur : Titouan Dupouy
    // Construit la grille de départ : aléatoire si l'argument est "aleatoire:<h>x<l>", sinon lue dans le fichier
    Grid makeStartGrid(const std::string& source, bool toric) {
        if (!isRandomSpec(source)) {
            return FileManager::load(source, toric);
        }
        const auto [height, width] = parseRandomSpec(source);
        Grid grid(width, height, toric);
        grid.randomize(RANDOM_DENSITY, std::random_device{}());
        return grid;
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
    constexpr int MAX_CELL_SIZE = 100;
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

int main(int argc, char* argv[]) {
    if (argc < 4 || argc > 5 || (argc == 5 && std::string(argv[4]) != "torique")){
        std::cerr << "Usage : " << argv[0] << " <fichier|aleatoire:HxL> console <iterations> [torique]\n"
                  << "        " << argv[0] << " <fichier|aleatoire:HxL> graphique <delai_ms> [torique]\n"
                  << "Exemple : " << argv[0] << " aleatoire:30x40 graphique 100 torique\n";
        return 1;
    }
    const std::string inputPath = argv[1];
    const std::string mode = argv[2];
    const bool toric = argc == 5;
    try{
        if(mode != "console" && mode != "graphique") {
            throw GameException("Unknown mode : " + mode);
        }
        const int number = parsePositive(argv[3]);
        ConwayRule rule;
        Game game(makeStartGrid(inputPath, toric), rule);
        if(mode == "console") {
            const auto folder = isRandomSpec(inputPath)
                ? RANDOM_FOLDER
                : std::filesystem::path(inputPath).replace_extension().string() + "_out";
            runConsole(game, folder, number);
        } else {
            runGraphic(game, number);
        }
    } catch (const std::exception& error) {
        std::cerr << "Erreur : " << error.what() << "\n";
        return 1;
    }
    return 0;
}