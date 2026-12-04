#pragma once
#include "Grid.hpp"

class Renderer {
    public :
        virtual ~Renderer() = default;
        virtual void render(const Grid& grid) = 0;
};