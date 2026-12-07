#include "Grid.hpp"
#include "GameException.hpp"
#include "DeadState.hpp"
#include "AliveState.hpp"
#include <random>
#include <memory>

// Crée une grille de width x height cellules mortes. toric : les bords se rejoignent.
// Lève GameException si une dimension est <= 0.
Grid::Grid(int width, int height, bool toric)
    : width(width), height(height), toric(toric)
{
    if (width <= 0 || height <= 0) {
        throw GameException("Invalid grid size");
    }
    cells.resize(height);                       // height lignes vides
    for (auto& row : cells) {
        row.reserve(width);                     // une seule allocation par ligne
        for (int x = 0; x < width; x++) {
            row.emplace_back(std::make_unique<DeadState>());   // chaque cellule possède son état
        }
    }
}

// Renvoie la cellule en (x, y), en lecture seule. Lève GameException hors de la grille.
const Cell& Grid::getCell(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw GameException("Cell out of grid");
    }
    return cells[y][x];
}

// Même chose, mais la cellule renvoyée est modifiable.
Cell& Grid::getCell(int x, int y) {
    // On délègue à la version const pour ne pas dupliquer le test de bornes.
    // Le const_cast est sûr : *this n'est pas const dans cette méthode.
    const Grid& self = *this;
    return const_cast<Cell&>(self.getCell(x, y));
}

// Nombre de colonnes de la grille.
int Grid::getWidth() const {
    return width;
}

// Nombre de lignes de la grille.
int Grid::getHeight() const {
    return height;
}

// Compte les voisines vivantes (sur 8) de la cellule (x, y). Les obstacles vivants comptent.
// Mode torique : les bords se rejoignent. Sinon, les cases hors grille ne comptent pas.
// Lève GameException si (x, y) est hors de la grille.
int Grid::countAliveNeighbours(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw GameException("Cell out of grid");
    }
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) {
                continue;                       // on ne compte pas la cellule elle-même
            }
            int nx = x + dx;
            int ny = y + dy;
            if (toric) {
                nx = (nx + width) % width;      // le bord gauche rejoint le bord droit
                ny = (ny + height) % height;
            } else if (nx < 0 || nx >= width || ny < 0 || ny >= height) {
                continue;                       // hors grille : pas de voisin
            }
            if (getCell(nx, ny).isAlive()) {
                count++;
            }
        }
    }
    return count;
}

// Deux grilles sont égales si elles ont les mêmes dimensions, le même mode torique
// et, case par case, le même état vivant/mort et la même nature obstacle ou non.
bool Grid::operator==(const Grid& other) const {
    if (width != other.width || height != other.height || toric != other.toric) {
        return false;                           // dimensions ou mode différents : grilles différentes
    }
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (cells[y][x].isAlive() != other.cells[y][x].isAlive()
                || cells[y][x].isObstacle() != other.cells[y][x].isObstacle()) {
                return false;                   // une seule case différente (état ou obstacle) suffit
            }
        }
    }
    return true;
}

// Rend vivante chaque cellule (hors obstacles) avec la probabilité density : 0 = aucune, 1 = toutes.
// Les cellules déjà vivantes le restent. La même graine redonne toujours la même grille.
void Grid::randomize(double density, unsigned seed) {
    if (!(density >= 0.0 && density <= 1.0)) {
        throw GameException("Invalid density");
    }
    std::mt19937 generator(seed);
    std::bernoulli_distribution alive(density);
    for (auto& row : cells) {
        for (auto& cell : row) {
            if (!cell.isObstacle() && alive(generator)) {
                cell.setState(std::make_unique<AliveState>());
            }
        }
    }
}
