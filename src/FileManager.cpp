#include "FileManager.hpp"
#include "AliveState.hpp"
#include "GameException.hpp"
#include <fstream>
#include <memory>
#include <filesystem>
#include <system_error>

namespace {
    constexpr int MAX_SIZE = 1000;
}

// Auteur : Titouan Dupouy
//  Fonction qui vérifie l'existence du fichier, sa taille puis crée une grille
Grid FileManager::load(const std::string& path, bool toric){
    std::ifstream file(path);
    if(!file) {
        throw GameException("Cannot open file: " + path);
    }
    int height = 0;
    int width = 0;
    if (!(file >> height >> width) || (height <= 0) || (height > MAX_SIZE) || (width <= 0) || (width>MAX_SIZE)){
        throw GameException("Invalid size in file: " + path);
    }
    Grid grid(width, height, toric);
    for(int y = 0; y < height ; y++){
        for(int x = 0; x < width ; x++){
            int value = 0;
            if(!(file>>value)||((value != 0)&& (value != 1))){
                throw GameException("Invalid or missing cell in file : " + path);
            }
            if(value == 1){                 // la grille est déjà remplie de cellules mortes
                grid.getCell(x, y) = Cell(std::make_unique<AliveState>());
            }
        }
    }
    file >> std::ws;
    if(!file.eof()){
        throw GameException("Too much data in files : " + path);
    }
    return grid;
}

// Auteur : Titouan Dupouy
// Fonction qui enregistre dans un fichier une grille
void FileManager::save(const Grid& grid, const std::string& folder, int iteration) {
    std::error_code error;
    std::filesystem::create_directories(folder, error);
    if(error){
        throw GameException("Cannot create folder : " + folder);
    }
    const auto path = std::filesystem::path(folder) / ("iteration_" + std::to_string(iteration) + ".txt");
    std::ofstream file(path);
    if(!file){
        throw GameException("Cannot create file : " + path.string());
    }
    file << grid.getHeight() << " " << grid.getWidth() << "\n";
    for (int y = 0; y < grid.getHeight(); y++){
        for (int x = 0; x < grid.getWidth(); x++){
            file << grid.getCell(x, y).isAlive() << (x + 1 < grid.getWidth() ? ' ' : '\n');
    
        }
    }
    file.close();
    if(!file){
        throw GameException("Cannot write file : " + path.string());
    }
}