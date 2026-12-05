#include "SfmlRenderer.hpp"
#include "GameException.hpp"

namespace {
    constexpr int MAX_WINDOW_SIZE = 8192;
}
//Auteur : Titouan Dupouy
//Constucteur par paramètres
SfmlRenderer::SfmlRenderer(int width, int height, int cellSize) : cellSize(cellSize) {
    if(width <= 0 || height <= 0 || cellSize <= 0 || width > MAX_WINDOW_SIZE / cellSize || height > MAX_WINDOW_SIZE / cellSize) {
        throw GameException("Invalid window size");
    }
    const sf::Vector2u size(width * cellSize, height * cellSize);
    window.create(sf::VideoMode(size), "Jeu de la vie");
    if(!window.isOpen()){
        throw GameException("Cannot open window");
    }
}

//Auteur : Titouan Dupouy
//Renvoie l'état d'ouverture
bool SfmlRenderer::isOpen() const {
    return window.isOpen();
}


//Auteur : Titouan Dupouy
//Ferme la fenêtre quand on clique sur la croix
void SfmlRenderer::handleEvents() {
    while(const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()){
            window.close();
        }
    }
}