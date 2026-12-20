#include <core/vectors.hpp>
#include <GL/gl.h>
#include <render/texture.hpp>
#include <external/glad.h>
#include <stdexcept>

namespace cedis {
    Texture::Texture(const char* image, const char* texType, GLuint slot, uintvec2 imageSize, uintvec2 imageOffset){
        type = texType;

        int widthImg, heightImg, numColCh;
        stbi_set_flip_vertically_on_load(true);
        unsigned char* bytes = stbi_load(image, &widthImg, &heightImg, &numColCh, 0);

        assertOffsetValid(imageOffset, widthImg, heightImg);
        offset = imageOffset;

        assertSizeValid(imageSize, widthImg, heightImg);
        size = imageSize;
        
        glGenTextures(1, &ID);

        glActiveTexture(GL_TEXTURE0 + slot);
        unit = slot;
        glBindTexture(GL_TEXTURE_2D, ID);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        glPixelStorei(GL_UNPACK_ROW_LENGTH, widthImg);
        if(offset.x > 0) glPixelStorei(GL_UNPACK_SKIP_PIXELS, offset.x);
        if(offset.y > 0) glPixelStorei(GL_UNPACK_SKIP_ROWS, offset.y);
        
        if(numColCh == 4){
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
                size.x, size.y, 0, GL_RGBA, GL_UNSIGNED_BYTE, bytes);
        }
        else if(numColCh == 3){
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
                size.x, size.y, 0, GL_RGB, GL_UNSIGNED_BYTE, bytes);
        }
        else if(numColCh == 1){
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
                size.x, size.y, 0, GL_RED, GL_UNSIGNED_BYTE, bytes);
        }
        else
            throw std::invalid_argument("Automatic texture type recognition failed");

        glGenerateMipmap(GL_TEXTURE_2D);

        // Avoid leaking unpack state into later texture loads
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
        glPixelStorei(GL_UNPACK_SKIP_PIXELS, 0);
        glPixelStorei(GL_UNPACK_SKIP_ROWS, 0);

        stbi_image_free(bytes);
        glBindTexture(GL_TEXTURE_2D, 0);

    }

    bool Texture::assertSizeValid(uintvec2 &imageSize, int width, int height){
        bool sizeValid = true;

        if(imageSize.x > width - offset.x || imageSize.x <= 0){
            imageSize.x = width - offset.x;
            sizeValid = false;
        }
        if(imageSize.y > height - offset.y || imageSize.y <= 0){
            imageSize.y = height - offset.y;
            sizeValid = false;
        }

        return sizeValid;
    }

    bool Texture::assertOffsetValid(uintvec2 &imageOffset, int width, int height){
        bool offsetValid = true;

        if(imageOffset.x >= width){
            imageOffset.x = 0;
            offsetValid = false;
        }
        if(imageOffset.y >= height){
            imageOffset.y = 0;
            offsetValid = false;
        }

        return offsetValid;
    }

    void Texture::texUnit(Shader *shader, const char *uniform, GLuint unit){
        GLuint location = glGetUniformLocation(shader->ID, uniform);
        shader->Activate();
        glUniform1i(location, unit);
    }
    void Texture::Bind(){
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_2D, ID);
    }
    void Texture::Unbind(){
        glBindTexture(GL_TEXTURE_2D, 0);
    }
    void Texture::Delete(){
        glDeleteTextures(1, &ID);
    }
}
