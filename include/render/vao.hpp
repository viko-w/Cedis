#pragma once

#include <render/vbo.hpp>
#include <external/glad.h>

namespace cedis {
    class VAO{
        public:
        GLuint ID;
        VAO();

        void LinkAttrib(VBO& VBO, GLuint layout, GLuint numComponents, GLenum type, GLsizeiptr stride, void* offset);
        void Bind();
        void Unbind();
        void Delete();
    };
}