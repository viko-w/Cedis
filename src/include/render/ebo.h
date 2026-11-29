#pragma once

#include_next <external/glad.h>
#include_next <vector>

namespace cedis {
    class EBO{
        public:
        GLuint ID;
        EBO(std::vector<GLuint> &indices);

        void Bind();
        void Unbind();
        void Delete();
    };
}