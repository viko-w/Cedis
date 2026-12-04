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
        glm::mat4 projection;

        float aspect = static_cast<float>(width) / height;
        float halfHeight = 4.0f;
        float halfWidth = halfHeight * aspect;
        projection = glm::ortho(-halfWidth, halfWidth,
                                -halfHeight, halfHeight,
                                -3000.0f, 3000.0f);

        view = glm::lookAt(Position, Position + Orientation, Up);
        //projection = glm::perspective(glm::radians(FOVdeg), static_cast<float>(width) / height, nearPlane, farPlane);
        
        cameraMatrix = projection * view;
    }

    void Camera::Matrix(Shader &shader, const char *uniform){
        glUniformMatrix4fv(glGetUniformLocation(
            shader.ID, uniform), 1, GL_FALSE,glm::value_ptr(cameraMatrix));
    }
}
