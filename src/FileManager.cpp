#include "FileManager.hpp"
#include "AliveState.hpp"
#include "GameException.hpp"
#include <fstream>
#include <memory>

namespace {
    constexpr int MAX_SIZE = 1000;
}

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