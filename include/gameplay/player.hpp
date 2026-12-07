#pragma once

#include <render/camera.hpp>
#include <render/shader.hpp>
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

        void Update(GLFWwindow *window, Shader *shader, Camera *camera, double dt);

        private:
        Model loadPlayerModel(const char *texPath);
        Model playerModel;

        void Input(GLFWwindow *window, double dt);

        glm::vec3 position;

        const float width = TILE_SIZE;
        const float height = TILE_SIZE * 2;

        const float speed = 100.0f;
    };
}