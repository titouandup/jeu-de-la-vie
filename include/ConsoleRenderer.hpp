#pragma once
#include "Renderer.hpp"

class ConsoleRenderer : public Renderer {
    public : 
        void render(const Grid& grid) override;
};;