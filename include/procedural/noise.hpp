#include <cstdint>
#include <vector>
#include <glm/ext/vector_float2.hpp>

namespace cedis {
    enum ComposeMethod{
        ADDITION,
        MULTIPLICATION
    };

    class Noise{
        public:
        struct Perlin{
            int seed  = 0;
            int width = 80;
            int height = 80;
            int gridSize = 600;
            uint8_t octaves = 6;
            float contrast = 1.2f;
            glm::vec2 offset = {0, 0};
            bool relativeOffset = false;
        };
        
        static std::vector<std::vector<uint32_t>> genPerlinNoise(Perlin perlin);
        static std::vector<std::vector<uint32_t>> composePerlin(ComposeMethod method, Perlin p1, Perlin p2, uint8_t maxComposeValue = 255);

        static int getSeed() { return noiseSeed;}

        private:
        static int noiseSeed;
        static float perlin(float x, float y);
        static float dotGridGradient(int ix, int iy, float x, float y);
        static glm::vec2 randomGradient(int ix, int iy);
        static float interpolate(float a0, float a1, float w);


        static constexpr uint8_t maxColorValue = 255;

        // Hash constants. Changing values changes noise
        static constexpr uint32_t xMultiplier = 374761393u;
        static constexpr uint32_t yMultiplier = 668265263u;
        static constexpr uint32_t seedMultiplier = 1442695041u;
        static constexpr uint32_t avalancheMultiplier = 1274126177u;

        static constexpr uint8_t preMultiplyMixShift = 13;
        static constexpr uint8_t finalMixShift = 16;

        static constexpr float hashValueRange = 4294967296.0f;          // 2^32
        static constexpr float fullRotationRadians = 6.28318530718f;    // 2π


    };
}
