#include "ConsoleRenderer.hpp"
#include <iostream>

void ConsoleRenderer::render(const Grid& grid){
    for(int y = 0; y < grid.getHeight(); y++){
        for(int x = 0; x < grid.getWidth(); x++){
            std::cout << (grid.getCell(x,y).isAlive() ? 1 : 0); //alternative plus visuelle # et .
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}