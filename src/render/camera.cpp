#include <render/camera.hpp>
#include <external/glad.h>
#include <GLFW/glfw3.h>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/quaternion_geometric.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/trigonometric.hpp>

namespace cedis {
    Camera::Camera(int width, int height, glm::vec3 position){
        Camera::width = width;
        Camera::height = height;
        Position = position;
    }

    void Camera::updateMatrix(float FOVdeg, float nearPlane, float farPlane){
        glm::mat4 view = glm::mat4(1.0f);
        glm::mat4 projection = glm::mat4(1.0f);

        view = glm::lookAt(Position, Position + Orientation, Up);
        projection = glm::perspective(glm::radians(FOVdeg), static_cast<float>(width) / height, nearPlane, farPlane);
        
        cameraMatrix = projection * view;
    }

    void Camera::Matrix(Shader &shader, const char *uniform){
        glUniformMatrix4fv(glGetUniformLocation(
            shader.ID, uniform), 1, GL_FALSE,glm::value_ptr(cameraMatrix));
    }

    void Camera::Inputs(GLFWwindow *window, double dt){
        float deltaSpeed = speed * dt;

        // Change speed
        if(glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS){
            deltaSpeed = speed * dt * 2;
        }
        else if(glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_RELEASE){
            deltaSpeed = speed * dt;
        }

        // WASD controls
        if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
            Position += deltaSpeed * Orientation;
        }
        if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
            Position += deltaSpeed * -glm::normalize(glm::cross(Orientation, Up));
        }
        if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
            Position += deltaSpeed * -Orientation;
        }
        if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){
            Position += deltaSpeed * glm::normalize(glm::cross(Orientation, Up));
        }

        // Up/Down
        if(glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS){
            Position += deltaSpeed * Up;
        }
        if(glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS){
            Position += deltaSpeed * -Up;
        }

        // Mouse controls
        if(glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS && firstClick){
            firstClick = false;
            lockMouse = !lockMouse;
            glfwGetCursorPos(window, &lastMouseX, &lastMouseY);
        }
        else if(glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE){
            firstClick = true;
        }

        if(lockMouse){
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

            double mouseX;
            double mouseY;
            glfwGetCursorPos(window, &mouseX, &mouseY);

            float rotX = sensitiviy * static_cast<float>(mouseY - lastMouseY) / height;
            float rotY = sensitiviy * static_cast<float>(mouseX - lastMouseX) / height;
            lastMouseX = mouseX;
            lastMouseY = mouseY;

            glm::vec3 newOrientation = glm::rotate(
                Orientation, glm::radians(-rotX), glm::normalize(glm::cross(Orientation, Up)));

            if (!((glm::angle(newOrientation, Up)) <= glm::radians(5.0f)
                    or
                (glm::angle(newOrientation, -Up) <= glm::radians(5.0f)))){
                    Orientation = newOrientation;
            }

            Orientation = glm::rotate(Orientation, glm::radians(-rotY), Up);
        }
        else if(!lockMouse) glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    }
}
