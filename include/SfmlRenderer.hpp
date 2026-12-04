#pragma once
#include <SFML/Graphics.hpp>
#include "Renderer.hpp"

class SfmlRenderer : public Renderer {
    private :
        sf::RenderWindow window;
        int cellSize;
    public :
        SfmlRenderer(int width, int height, int sellSize);
        void render(const Grid& grid) override;
        bool isOpen() const;
        void handleEvents();
};