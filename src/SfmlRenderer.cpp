#include "SfmlRenderer.hpp"
#include "GameException.hpp"
#include <optional>

namespace {
    constexpr int MAX_WINDOW_SIZE = 8192;
}
//Auteur : Titouan Dupouy
//Constucteur par paramètres
SfmlRenderer::SfmlRenderer(int width, int height, int cellSize) : cellSize(cellSize) {
    if(width <= 0 || height <= 0 || cellSize <= 0 || width > MAX_WINDOW_SIZE / cellSize || height > MAX_WINDOW_SIZE / cellSize) {
        throw GameException("Invalid window size");
    }
    const unsigned int w = width * cellSize;
    const unsigned int h = height * cellSize;
#if SFML_VERSION_MAJOR >= 3
    window.create(sf::VideoMode({w, h}), "Jeu de la vie");
#else
    window.create(sf::VideoMode(w, h), "Jeu de la vie");
#endif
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
#if SFML_VERSION_MAJOR >= 3
    while(const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()){
            window.close();
        }
    }
#else
    sf::Event event;
    while(window.pollEvent(event)) {
        if (event.type == sf::Event::Closed){
            window.close();
        }
    }
#endif
}

namespace {
    // Couleur d'une cellule : vert si vivante, blanc si morte, orange/gris pour les obstacles
    sf::Color colorOf(const Cell& cell){
        if(cell.isObstacle()){
            return cell.isAlive() ? sf::Color(255, 90, 54) : sf::Color(130, 130, 130);
        }
        if(cell.isAlive()){
            return sf::Color(46, 125, 80);
        }
        return sf::Color::White;
    }
}

//Auteur : Titouan Dupouy
//Dessine toutes les cellules de la grille (vivantes, mortes, obstacles), séparées par un trait gris
void SfmlRenderer::render(const Grid& grid) {
    window.clear(sf::Color(220, 224, 232));     // gris clair : visible entre les cases, forme la grille
    const float step = static_cast<float>(cellSize);
    const float side = cellSize > 2 ? step - 1.f : step;
    sf::RectangleShape square(sf::Vector2f(side, side));
    for(int y = 0; y < grid.getHeight(); y++) {
        for(int x = 0; x < grid.getWidth(); x++) {
            square.setFillColor(colorOf(grid.getCell(x,y)));
            square.setPosition(sf::Vector2f(x*step, y*step));
            window.draw(square);
        }
    }
    window.display();
}