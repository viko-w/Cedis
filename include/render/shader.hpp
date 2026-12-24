#pragma once

#include <external/glad.h>
#include <string>

namespace cedis {

    class Shader{
        public:
        GLuint ID;
        Shader(const char* vertFile, const char* fragFile);

        void Activate();
        void Delete();

        void checkCompileErrors(unsigned int shader, const char *type);
    };
}