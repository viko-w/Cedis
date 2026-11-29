#pragma once

#include <glm/ext/vector_float3.hpp>
#include <render/model.hpp>
#include <render/texture.hpp>
#include <constvars.hpp>

namespace cedis{
    class Player{
        public:
        Player(const char *texPath = "textures/jonusio.png");
        Model *getModel() { return &playerModel; }
        glm::vec3 getPosition() { return position; }

        void Input(GLFWwindow *window, double dt);

        private:
        Model loadPlayerModel(const char *texPath);
        Model playerModel;

        glm::vec3 position;

        const float width = TILE_SIZE;
        const float height = TILE_SIZE * 2;

        const float speed = 100.0f;
    };
}