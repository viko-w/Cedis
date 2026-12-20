#pragma once

#include <core/vectors.hpp>
#include <render/shader.hpp>
#include <external/glad.h>
#include <external/stb_image.h>
#include <sys/types.h>

namespace cedis {
    class Texture{
        public:
        GLuint ID;
        const char* type;
        GLuint unit;
        Texture(const char* image, const char* texType, GLuint slot, uintvec2 imageSize = {0,0}, uintvec2 imageOffset = {0,0});

        void texUnit(Shader *shader, const char* uniform, GLuint unit);
        void Bind();
        void Unbind();
        void Delete();

        private:
        bool assertSizeValid(uintvec2 &imageSize, int width, int height);
        bool assertOffsetValid(uintvec2 &imageOffset, int width, int height);
        
        uintvec2 offset;
        uintvec2 size;
    };
}