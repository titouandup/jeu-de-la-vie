#pragma once
#include <string>
#include "Grid.hpp"

class FileManager {
    public :
        // Construit une grille depuis un fichier. Lève GameException si le fichier est illisible ou invalide.
        static Grid load(const std::string& path, bool toric);
        // Écrit la grille de l'itération donnée dans folder (créé au besoin). Lève GameException en cas d'échec.
        static void save(const Grid& grid, const std::string& folder, int iteration);
};