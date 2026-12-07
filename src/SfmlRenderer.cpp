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

namespace {
    // Couleur d'une cellule, ou std::nullopt si rien à dessiner (cellule morte : fond blanc)
    std::optional<sf::Color> colorOf(const Cell& cell){
        if(cell.isObstacle()){
            return cell.isAlive() ? sf::Color(255, 90, 54) : sf::Color(130, 130, 130);
        }
        if(cell.isAlive()){
            return sf::Color(46, 125, 80);
        }
        return std::nullopt;
    }
}

//Auteur : Titouan Dupouy
//Dessine les cellules vivantes et les obstacles de la grille
void SfmlRenderer::render(const Grid& grid) {
    window.clear(sf::Color::White);
    const float step = static_cast<float>(cellSize);
    const float side = cellSize > 2 ? step - 1.f : step;
    sf::RectangleShape square({side,side});
    for(int y = 0; y < grid.getHeight(); y++) {
        for(int x = 0; x < grid.getWidth(); x++) {
            const auto color = colorOf(grid.getCell(x,y));
            if(color){
                square.setFillColor(*color);
                square.setPosition({x*step, y*step});
                window.draw(square);
            }
        } 
    }
    window.display();
}