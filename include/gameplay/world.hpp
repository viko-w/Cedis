#pragma once

#include <constvars.hpp>
#include <core/vectors.hpp>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <render/model.hpp>
#include <render/texture.hpp>
#include <vector>


namespace cedis {
    struct TileSettings{
        bool isCollision;
    };

    class Tile{
        public:
        Tile(const char* texPath);

        Model *getModel() { return &tileModel; }
        glm::vec2 getPosition() {return position; }

        private:
        void loadTileModel(const char* texPath);

        uintvec2 texSize = {TILE_SIZE, TILE_SIZE}; // Set default; individual tiles might eventually be bigger
        uintvec2 texOffset = {0, 0};
        Model tileModel;
        glm::vec2 position; // Use vec2 here because World decides depth coords
                            // Tile position is relative to tilemap postion
        TileSettings settings;
    };

    enum MapID{
        Default
    };

    struct Tilemap{
        MapID mapID;
        std::vector<Tile> tilemap;
        glm::vec2 mapPosition;  // Use vec2 because World decides depth coords
                                // Tilemap position is relative to world position
    };

    class World{
        public:
        World();

        glm::vec3 getPosition() {return position; }

        std::vector<Tilemap> g_loadedMaps;

        private:
        glm::vec3 position;
    };
}