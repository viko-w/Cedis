#pragma once

#include <glm/ext/matrix_clip_space.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#define GLFW_INCLUDE_NONE

#include <GLFW/glfw3.h>
#undef GL_INVALID_INDEX
#undef GL_TIMEOUT_IGNORED
#include <external/glad.h>
#include <glm/ext/vector_float3.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/vector_angle.hpp>

#include <render/shader.hpp>
#include <core/vectors.hpp>

namespace cedis {
    class Camera{
        public:
        Camera(int width, int height, glm::vec3 position);
        void Update(intvec2 windowSize, glm::vec3 playerPosition);

        void Matrix(Shader &shader, const char *uniform);
        void updateMatrix();

        glm::vec3 Position;
        glm::vec3 Orientation = glm::vec3(0.0f, 0.0f, -1.0f);
        glm::vec3 Up = glm::vec3(0.0f, 1.0f, 0.0f);
        glm::mat4 cameraMatrix = glm::mat4(1.0f);

        int width;
        int height;

        private:
        const float halfHeight = 4.0f;
    };
}
