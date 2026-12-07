#include "FileManager.hpp"
#include "AliveState.hpp"
#include "ObstacleState.hpp"
#include "GameException.hpp"
#include <fstream>
#include <memory>
#include <filesystem>
#include <system_error>

namespace {
    constexpr int MAX_SIZE = 1000;
    constexpr int OBSTACLE_DEAD = 2;    // obstacle mort : n'évolue pas, jamais vivant
    constexpr int OBSTACLE_ALIVE = 3;   // obstacle vivant : n'évolue pas, compte comme voisin

    // Code écrit dans le fichier pour une cellule (même format que celui lu par load)
    int cellValue(const Cell& cell){
        if(cell.isObstacle()){
            return cell.isAlive() ? OBSTACLE_ALIVE : OBSTACLE_DEAD;
        }
        return cell.isAlive() ? 1 : 0;
    }
}

// Auteur : Titouan Dupouy
//  Fonction qui vérifie l'existence du fichier, sa taille puis crée une grille
//  Valeurs des cellules : 0 morte, 1 vivante, 2 obstacle mort, 3 obstacle vivant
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
            if(!(file>>value)||(value < 0)||(value > OBSTACLE_ALIVE)){
                throw GameException("Invalid or missing cell in file : " + path);
            }
            if(value == 1){                 // la grille est déjà remplie de cellules mortes
                grid.getCell(x, y) = Cell(std::make_unique<AliveState>());
            } else if(value == OBSTACLE_DEAD || value == OBSTACLE_ALIVE){
                grid.getCell(x, y) = Cell(std::make_unique<ObstacleState>(value == OBSTACLE_ALIVE));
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
// Fonction qui enregistre dans un fichier une grille, au même format que load (0, 1, 2, 3)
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
            file << cellValue(grid.getCell(x, y)) << (x + 1 < grid.getWidth() ? ' ' : '\n');
        }
    }
    file.close();
    if(!file){
        throw GameException("Cannot write file : " + path.string());
    }
}