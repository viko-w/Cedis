#include <procedural/noise.hpp>

#include <external/stb_image_write.h>
#include <cmath>
#include <cstdint>
#include <ctime>
#include <glm/ext/scalar_uint_sized.hpp>

namespace cedis {
    int Noise::noiseSeed = 0;

    
    std::vector<std::vector<uint32_t>> Noise::composePerlin(ComposeMethod method, Perlin p1, Perlin p2, uint8_t maxComposeValue){
        std::vector<std::vector<uint32_t>> result = genPerlinNoise(p1);
        std::vector<std::vector<uint32_t>> perlin1 = genPerlinNoise(p2);

        if(maxComposeValue == 0) maxComposeValue = 1;
        float composeValue = maxComposeValue / 255.0f;

        for(int x = 0; x < result.size(); x++){
            for(int y = 0; y < result[x].size(); y++){
                float value;
                if(method == ADDITION) value = result[x][y] + perlin1[x][y] * composeValue;
                else if(method == MULTIPLICATION) value = result[x][y] * perlin1[x][y] * composeValue;
                result[x][y] = value;
            }
        }

        return result;
    }

    std::vector<std::vector<uint32_t>> Noise::genPerlinNoise(Noise::Perlin p){
        if(p.seed == 0) {
            srand(time(0));
            p.seed = rand();
        }

        if(p.relativeOffset){
            p.offset.x *= p.width * 2;
            p.offset.y *= p.height * 2;
        }
        
        noiseSeed = p.seed;

        glm::uint8 *pixels = new glm::uint8[(p.width * 2) * (p.height * 2) * 4];
        std::vector<std::vector<uint32_t>> data;

        for (int x = 0; x < p.width * 2; x++){
            data.push_back({ });
            for (int y = 0; y < p.height * 2; y++){
                int index = (y * p.width * 2 + x) * 4;
                float val = 0;
                float freq = 1;
                float amp = 1;

                for(int i = 0; i < p.octaves; i++){
                    val += perlin((x + p.offset.x) * freq / p.gridSize,
                                  (y + p.offset.y) * freq / p.gridSize) *amp;
                    freq *= 2;
                    amp /= 2;
                }

                val *= p.contrast;

                if(val > 1.0f) val = 1.0f;
                else if (val < -1.0f) val = -1.0f;

                int color = (int)(((val + 1.0f) * 0.5f) * maxColorValue);

                pixels[index] = color;
                pixels[index + 1] = color;
                pixels[index + 2] = color;
                pixels[index + 3] = maxColorValue;

                data[x].push_back(color);
            }
        }

        stbi_write_png("textures/perlin_baseColor.png", p.width * 2, p.height * 2, 4, pixels, 0);
        delete[] pixels;
        return data;
    }

    glm::vec2 Noise::randomGradient(int ix, int iy) {
        uint32_t h = (uint32_t)ix * xMultiplier
                + (uint32_t)iy * yMultiplier
                + (uint32_t)noiseSeed * seedMultiplier;

        h = (h ^ (h >> preMultiplyMixShift)) * avalancheMultiplier;
        h ^= h >> finalMixShift;

        float angle = (h / hashValueRange) * fullRotationRadians;

        glm::vec2 v;
        v.x = cos(angle);
        v.y = sin(angle);

        return v;
    }

    float Noise::dotGridGradient(int ix, int iy, float x, float y){
        glm::vec2 gradient = randomGradient(ix, iy);

        float dx = x - (float)ix;
        float dy = y - (float)iy;

        return (dx * gradient.x + dy * gradient.y);
    }

    float Noise::interpolate(float a0, float a1, float w){
        float t = w * w * w * (w * (w * 6.0f - 15.0f) + 10.0f);
        return a0 + t * (a1 - a0);
    }

    float Noise::perlin(float x, float y){
        // Nearest grid point
        int x0 = (int)floor(x);
        int y0 = (int)floor(y);
        int x1 = x0 + 1;
        int y1 = y0 + 1;

        // Interpolation weights
        float sx = x - (float)x0;
        float sy = y - (float)y0;

        // Compute & interpolate top two corners
        float n0 = dotGridGradient(x0, y0, x, y);
        float n1 = dotGridGradient(x1, y0, x, y);
        float ix0 = interpolate(n0, n1, sx);

        // Compute & interpolate bottom two corners
        n0 = dotGridGradient(x0, y1, x, y);
        n1 = dotGridGradient(x1, y1, x, y);
        float ix1 = interpolate(n0, n1, sx);

        // Interpolate between two previously interpolated values
        float value = interpolate(ix0, ix1, sy);
        return value;
    }

}
