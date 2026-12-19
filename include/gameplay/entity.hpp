#pragma once

#include <glm/ext/vector_float3.hpp>
#include <constvars.hpp>
#include <render/camera.hpp>
#include <render/shader.hpp>
#include <render/model.hpp>
#include <vector>


namespace cedis {
    class Entity{
        public:
        Entity(const char* texPath);
        virtual void Update(GLFWwindow *window, Shader *shader, Camera *camera, double dt);

        Model *getModel() { return &entityModel; }
        glm::vec3 getPosition() { return position; }

        protected:
        void loadEntityModel(const char* texPath);
        Model entityModel;
        glm::vec3 position;
    };

    extern std::vector<Entity*> g_entities;
}