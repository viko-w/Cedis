#include <render/camera.hpp>
#include <render/shader.hpp>
#include <GLFW/glfw3.h>
#include <render/model.hpp>
#include <render/vbo.hpp>
#include <render/texture.hpp>
#include <gameplay/player.hpp>

#include <vector>

namespace cedis {
    Player::Player(const char *texPath){
        playerModel = loadPlayerModel(texPath);

        position = {0, 0, 0};
    }

    void Player::Update(GLFWwindow *window, Shader *shader, Camera *camera, double dt){
        Input(window, dt);
        getModel()->draw(*shader, *camera, getPosition());
    }

    Model Player::loadPlayerModel(const char *texPath){
        std::vector<Vertex> vertices = {
            {
                {-width / 2, 0, -height / 2},
                {0, 1, 0},
                {},
                {0, 0}
            }, {
                {-width / 2, 0, height / 2},
                {0, 1, 0},
                {},
                {0, -1}
            }, {
                {width / 2, 0, -height / 2},
                {0, 1, 0},
                {},
                {1, 0}
            }, {
                {width / 2, 0, height / 2},
                {0, 1, 0},
                {},
                {1, -1}
            }
        };

        Model model;
        model.loadTexture(texPath);
        model.loadFromVertices(vertices, 2, 2);

        return model;
    }

    void Player::Input(GLFWwindow *window, double dt){
        float deltaSpeed = speed * dt;

        // ——— WASD controls ———
        if(glfwGetKey(window, GLFW_KEY_W)){
            position.z -= deltaSpeed;
        }
        if(glfwGetKey(window, GLFW_KEY_S)){
            position.z += deltaSpeed;
        }
        if(glfwGetKey(window, GLFW_KEY_A)){
            position.x -= deltaSpeed;
        }
        if(glfwGetKey(window, GLFW_KEY_D)){
            position.x += deltaSpeed;
        }

        
    }
}