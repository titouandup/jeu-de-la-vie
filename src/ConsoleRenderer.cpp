#include "ConsoleRenderer.hpp"
#include <iostream>

namespace {
    // Caractère affiché pour une cellule : 0/1 pour une cellule normale, o/O pour un obstacle
    // (minuscule = mort, majuscule = vivant). Volontairement distinct du codage 2/3 du fichier :
    // l'affichage est fait pour l'œil et ne doit pas dépendre du format de FileManager.
    char symbol(const Cell& cell){
        if(cell.isObstacle()){
            return cell.isAlive() ? 'O' : 'o';
        }
        return cell.isAlive() ? '#' : '.';
    }
}
// Auteur : Titouan Dupouy
// affiche dans la consoles
void ConsoleRenderer::render(const Grid& grid){
    for(int y = 0; y < grid.getHeight(); y++){
        for(int x = 0; x < grid.getWidth(); x++){
            std::cout << symbol(grid.getCell(x,y));
        }
        std::cout << "\n";
    }
    std::cout << std::endl;
}
