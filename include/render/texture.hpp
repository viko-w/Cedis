#pragma once

#include <render/shader.hpp>
#include <external/glad.h>
#include <external/stb_image.h>

namespace cedis {
    class Texture{
        public:
        GLuint ID;
        const char* type;
        GLuint unit;
        Texture(const char* image, const char* texType, GLuint slot);

        void texUnit(Shader *shader, const char* uniform, GLuint unit);
        void Bind();
        void Unbind();
        void Delete();
    };
}