#include <constvars.hpp>
#include <render/vbo.hpp>
#include <gameplay/world.hpp>
#include <vector>

namespace cedis {
    Tile::Tile(const char* texPath){

    }

    void Tile::loadTileModel(const char *texPath){
        float x = float(texSize.x) / TILE_SIZE;
        float y = float(texSize.y) / TILE_SIZE;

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

        tileModel.loadTexture(texPath, texSize, texOffset);
        tileModel.loadFromVertices(vertices, 2, 2);
    }
}