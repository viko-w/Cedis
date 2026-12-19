#pragma once

#include <gameplay/entity.hpp>
#include <render/camera.hpp>
#include <render/shader.hpp>
#include <glm/ext/vector_float3.hpp>
#include <render/model.hpp>
#include <render/texture.hpp>
#include <constvars.hpp>

namespace cedis{
    class Player : public Entity{
        public:
        Player(const char *texPath = "textures/jonusio.png");

        void Update(GLFWwindow *window, Shader *shader, Camera *camera, double dt);

        private:
        void Input(GLFWwindow *window, double dt);

        const float width = 1;
        const float height = 2;

        const float speed = 100.0f;
    };
}