#include <gameplay/entity.hpp>
#include <render/camera.hpp>
#include <render/shader.hpp>
#include <GLFW/glfw3.h>
#include <render/model.hpp>
#include <render/vbo.hpp>
#include <render/texture.hpp>
#include <gameplay/player.hpp>

namespace cedis {
    Player::Player(const char *texPath)
        : Entity(texPath){
            loadEntityModel(texPath);
            position = {0, 0, 0};
    }

    void Player::Update(GLFWwindow *window, Shader *shader, Camera *camera, double dt){
        Input(window, dt);
        getModel()->draw(*shader, *camera, getPosition());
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