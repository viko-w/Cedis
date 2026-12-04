#include <GL/gl.h>
#include <glm/ext/quaternion_geometric.hpp>
#include <render/render.hpp>

#include <render/model.hpp>
#include <render/shader.hpp>
#include <render/vbo.hpp>
#include <gameplay/player.hpp>

#include <external/glad.h>
#include <external/stb_image_write.h>

#include <cstring>
#include <GLFW/glfw3.h>
#include <cstddef>
#include <cstdlib>
#include <ctime>
#include <glm/ext/scalar_uint_sized.hpp>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <string>
#include <vector>



namespace cedis{
    const unsigned int width = 1280;
    const unsigned int height = 720;
    constexpr float nearPlane = 0.001f;
    constexpr float farPlane = 3000.0f;

    Render::Render() {  }


    int Render::initWindow(const char* vertFile, const char* fragFile){

        // Init library
        if(!glfwInit()){
            return -1;
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        m_window = glfwCreateWindow(width, height, "Spooky Amdus Window", NULL, NULL);
        if(!m_window){
            glfwTerminate();
            return -1;
        }

        glfwMakeContextCurrent(m_window);

        gladLoadGL((GLADloadfunc) glfwGetProcAddress);
        glViewport(0, 0, width, height);


        Shader shaderProgram(vertFile, fragFile);


        glm::vec4 lightColor = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);

        glm::vec3 lightPos = glm::vec3(0.5f, 0.5f, 0.5f);
        glm::mat4 lightModel = glm::mat4(1.0f);
        lightModel = glm::translate(lightModel, lightPos);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


        shaderProgram.Activate();


        glUniform4f(glGetUniformLocation(shaderProgram.ID, "lightColor"),
            lightColor.x, lightColor.y, lightColor.z, lightColor.w);
        glUniform3f(glGetUniformLocation(shaderProgram.ID, "lightPos"),
            lightPos.x, lightPos.y, lightPos.z);
        glUniform1f(glGetUniformLocation(shaderProgram.ID, "nearPlane"), nearPlane);
        glUniform1f(glGetUniformLocation(shaderProgram.ID, "farPlane"), farPlane);


        glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(m_window);


        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
        glDisable(GL_CULL_FACE);
        glFrontFace(GL_CCW);

        Camera camera(width, height, glm::vec3(0.0f, 100.0f, 0.0f));
        camera.Orientation = glm::normalize(glm::vec3(0.0f, -1.0f, 0.0f));
        camera.Up = glm::normalize(glm::vec3(0, 0, -1));

        Player player;

        // Disable VSync
        glfwSwapInterval(0);

        Render::loop(&shaderProgram, &camera, &player);

        glDeleteTextures(1, &texture);
        shaderProgram.Delete();

        glfwDestroyWindow(m_window);

        glfwTerminate();
        return 0;
    }

    int Render::loop(Shader *shaderProgram, Camera *camera, Player *player){
        while(!glfwWindowShouldClose(m_window)){
            int windowWidth, windowHeight, framebufferWidth, framebufferHeight;
            glfwGetWindowSize(m_window, &windowWidth, &windowHeight);
            glfwGetFramebufferSize(m_window, &framebufferWidth, &framebufferHeight);
            if (windowWidth == 0 || windowHeight == 0 || framebufferWidth == 0 || framebufferHeight == 0) {
                glfwPollEvents();
                continue;
            }
            glViewport(0, 0, framebufferWidth, framebufferHeight);
            camera->width = windowWidth;
            camera->height = windowHeight;

            crntTime = glfwGetTime();
            timeDiff = crntTime - prevTime;
            counter++;
            if(timeDiff >= 1.0 / 30.0){
                std::string FPS = std::to_string((1.0 / timeDiff) * counter);
                std::string ms = std::to_string((timeDiff  / counter) * 1000);
                std::string newTitle = "Spooky Amdus Window — "+FPS+"fps — "+ms+"ms";
                glfwSetWindowTitle(m_window, newTitle.c_str());
                prevTime = crntTime;
                counter = 0;
            }

            // Calc deltatime
            dt = crntTime - deltaPrevTime;
            deltaPrevTime = crntTime;
            
            // Render
            glClearColor(0.85f, 0.85f, 0.90f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

            player->Input(m_window, dt);
            camera->Position = player->getPosition() + glm::vec3(0, 10, 0);
            camera->updateMatrix(45.0f, nearPlane, farPlane);
            player->getModel()->draw(*shaderProgram, *camera, player->getPosition());
            
            
            // Swap front and back buffers
            glfwSwapBuffers(m_window);

            // Poll for processed events
            glfwPollEvents();
        }
        return 0;
    }

    int Render::createVertexObjects(GLuint *VAO, GLuint *VBO, GLuint *EBO, std::span<const GLfloat> vertices, std::span<const GLuint> indices){
        
        glGenVertexArrays(1, &*VAO); // Must be generated before VBO
        glGenBuffers(1, &*VBO);
        glGenBuffers(1, &*EBO);

        glBindVertexArray(*VAO);
        glBindBuffer(GL_ARRAY_BUFFER, *VBO);

        glBufferData(GL_ARRAY_BUFFER, vertices.size_bytes(), vertices.data(), GL_STATIC_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, *EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size_bytes(), indices.data(), GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

        return 0;
    }

    Model Render::genLandscape(int seed){
        int mWidth, mHeight;
        int tWidth = 800;
        int tHeight = 800;

        Noise::Perlin p1{ seed, tWidth, tHeight};
        Noise::Perlin p2 = {Noise::getSeed() + 1, tWidth, tHeight};
        p2.contrast = 2;
        std::vector<std::vector<uint32_t>> pixels = Noise::composePerlin(ADDITION, p1, p2, 2);
        std::vector<Vertex> vertices;

        for(int i = 0; i < pixels.size(); i++){
            for(int j = 0; j < pixels[i].size(); j++){
                Vertex vertex{
                    {static_cast<float>(i) - tWidth / 2.0f, pixels[i][j], -(static_cast<float>(j) - tHeight / 2.0f)},
                    {0.0f, 1.0f, 0.0f},
                    {0.15f, 0.65f, 0.20f},
                    {static_cast<float>(i) / (pixels.size() - 1),
                    1.0f - static_cast<float>(j) / (pixels[i].size()- 1)}
                };
                vertices.push_back(vertex);
            }
        }

        mWidth = pixels.size();
        mHeight = pixels[0].size();


        Model model;
        model.loadTexture("textures/perlin_baseColor.png");
        model.loadFromVertices(vertices, mWidth, mHeight);
        //model->loadFromFile("models/perlin.gltf");
        return model;
    }
    
}
