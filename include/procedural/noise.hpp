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
    };
}
