#pragma once

#include <render/model.hpp>
#include <render/texture.hpp>
#include <constvars.hpp>

namespace cedis{
    class Player{
        public:
        Player(const char *texPath = "textures/jonusio.png");
        Model getModel() { return playerModel; }

        private:
        Model loadPlayerModel(const char *texPath);
        Model playerModel;

        const float width = TILE_SIZE;
        const float height = TILE_SIZE * 2;
    };
}