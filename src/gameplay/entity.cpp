#include <constvars.hpp>
#include <render/vbo.hpp>
#include <render/model.hpp>
#include <gameplay/entity.hpp>
#include <vector>

namespace cedis {
    Entity::Entity(const char* texPath){
        loadEntityModel(texPath);
    }
    
    void Entity::Update(GLFWwindow *window, Shader *shader, Camera *camera, double dt){
        entityModel.draw(*shader, *camera, position);
    }

    void Entity::loadEntityModel(const char *texPath){
        int width, height;
        stbi_info(texPath, &width, &height, nullptr);
        float x = float(width) / TILE_SIZE;
        float y = float(height) / TILE_SIZE;

        std::vector<Vertex> vertices = {
            {
                {-x / 2, 0, -y / 2}, {0, 1, 0}, {}, {0, 0}
            }, {
                {-x / 2, 0, y / 2}, {0, 1, 0}, {}, {0, -1}
            }, {
                {x / 2, 0, -y / 2}, {0, 1, 0}, {}, {1, 0}
            }, {
                {x / 2, 0, y / 2}, {0, 1, 0}, {}, {1, -1}
            }
        };

        entityModel.loadTexture(texPath);
        entityModel.loadFromVertices(vertices, 2, 2);
    }
}