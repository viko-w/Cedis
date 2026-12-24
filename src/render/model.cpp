#include <core/vectors.hpp>
#include <core/filestream.hpp>
#include <render/model.hpp>
#include <render/mesh.hpp>
#include <render/shader.hpp>
#include <render/texture.hpp>
#include <render/vbo.hpp>
#include <cstring>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/ext/vector_float4.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <external/glad.h>
#include <stdexcept>
#include <string>
#include <vector>

namespace cedis {
    Model::Model(){

    }

    void Model::draw(Shader &shader, Camera &camera, glm::vec3 position){
        for(unsigned int i = 0; i < meshes.size(); i++){
            meshes[i].Mesh::draw(shader, camera, matricesMeshes[i], position);
        }
    }

    void Model::loadFromFile(const char *file){
        std::string text = getFileContents(file);
        JSON = json::parse(text);

        Model::file = file;
        data = getData();

        traverseNode(0);
    }

    void Model::loadFromVertices(std::vector<Vertex> vertices, int width, int height){
        std::vector<GLuint> indices;

        auto index = [height](int x, int y){
            return static_cast<GLuint>(x * height + y);
        };

        for(int x = 0; x < width -1; x++){
            for(int y = 0; y < height -1; y++){
                GLuint a = index(x, y);
                GLuint b = index(x + 1, y);
                GLuint c = index(x + 1, y + 1);
                GLuint d = index(x, y + 1);

                indices.insert(indices.end(), {a, b, c, a, c, d});
            }
        }

        meshes.emplace_back(vertices, indices, loadedTex);
        matricesMeshes.emplace_back(1.0f);
    }

    void Model::loadTexture(const char *textureFile, uintvec2 imageSize, uintvec2 imageOffset){
        std::vector<Texture> textures;
        
        Texture texture = Texture(textureFile, "diffuse", loadedTex.size(), imageSize, imageOffset);
        textures.push_back(texture);
        loadedTex.push_back(texture);
        loadedTexName.push_back(textureFile);
    
    }

    void Model::loadMesh(unsigned int indMesh){
        unsigned int posAccInd = JSON["meshes"][indMesh]["primitives"][0]["attributes"]["POSITION"];
        unsigned int normalAccInd = JSON["meshes"][indMesh]["primitives"][0]["attributes"]["NORMAL"];
        unsigned int texAccInd = JSON["meshes"][indMesh]["primitives"][0]["attributes"]["TEXCOORD_0"];
        unsigned int indAccInd = JSON["meshes"][indMesh]["primitives"][0]["indices"];

        std::vector<float> posVec = getFloats(JSON["accessors"][posAccInd]);
        std::vector<glm::vec3> position = groupFloatsVec3(posVec);
        std::vector<float> normalVec = getFloats(JSON["accessors"][normalAccInd]);
        std::vector<glm::vec3> normals = groupFloatsVec3(normalVec);
        std::vector<float> texVec = getFloats(JSON["accessors"][texAccInd]);
        std::vector<glm::vec2> texUVs = groupFloatsVec2(texVec);

        std::vector<Vertex> vertices = assembleVertices(position, normals, texUVs);
        std::vector<GLuint> indices = getIndices(JSON["accessors"][indAccInd]);
        std::vector<Texture> textures = getTextures();

        meshes.push_back(Mesh(vertices, indices, textures));
    }

    void Model::traverseNode(unsigned int nextNode, glm::mat4 matrix){
        json node = JSON["nodes"][nextNode];

        glm::vec3 translation = glm::vec3(0.0f, 0.0f, 0.0f);
        if(node.find("translation") != node.end()){
            float transValues[3];
            for (unsigned int i = 0; i < node["translation"].size(); i++){
                transValues[i] = (node["translation"][i]);
            }
            translation = glm::make_vec3(transValues);
        }

        glm::quat rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
        if(node.find("rotation") != node.end()){
            float rotValues[4] = {
                node["rotation"][3],
                node["rotation"][0],
                node["rotation"][1],
                node["rotation"][2]
            };
            rotation = glm::make_quat(rotValues);
        }

        glm::vec3 scale = glm::vec3(1.0f, 1.0f, 1.0f);
        if(node.find("scale") != node.end()){
            float scaleValues[3];
            for(unsigned int i = 0; i < node["scale"].size(); i++){
                scaleValues[i] = (node["scale"][i]);
            }
            scale = glm::make_vec3(scaleValues);
        }

        glm::mat4 matNode = glm::mat4(1.0f);
        if(node.find("matrix") != node.end()){
            float matValues[16];
            for(unsigned int i = 0; i < node["matrix"].size(); i++){
                matValues[i] = (node["matrix"][i]);
            }
            matNode = glm::make_mat4(matValues);
        }

        glm::mat4 trans = glm::mat4(1.0f);
        glm::mat4 rot = glm::mat4(1.0f);
        glm::mat4 sca = glm::mat4(1.0f);

        trans = glm::translate(trans, translation);
        rot = glm::mat4_cast(rotation);
        sca = glm::scale(sca, scale);

        glm::mat4 matNextNode = matrix * matNode * trans * rot * sca;

        if(node.find("mesh") != node.end()){
            translationsMeshes.push_back(translation);
            rotationsMeshes.push_back(rotation);
            scalesMeshes.push_back(scale);
            matricesMeshes.push_back(matNextNode);

            loadMesh(node["mesh"]);
        }

        if (node.find("children") != node.end()){
            for(unsigned int i = 0; i < node["children"].size(); i++){
                traverseNode(node["children"][i], matNextNode);
            }
        }
    }

    std::vector<unsigned char> Model::getData(){
        std::string bytesText;
        std::string uri  = JSON["buffers"][0]["uri"];

        std::string fileStr = std::string(file);
        std::string fileDirectory = fileStr.substr(0, fileStr.find_last_of('/') + 1);

        bytesText = getFileContents((fileDirectory + uri).c_str());

        std::vector<unsigned char> data(bytesText.begin(), bytesText.end());

        return data;
    }

    std::vector<float> Model::getFloats(json accessor){
        std::vector<float> floatVec;

        unsigned int bufferViewInd = accessor.value("bufferView", 1);
        unsigned int count = accessor["count"];
        unsigned int accByteOffset = accessor.value("byteOffset", 0);
        std::string type = accessor["type"];

        json bufferView = JSON["bufferViews"][bufferViewInd];
        unsigned int byteOffset = bufferView["byteOffset"];

        unsigned int numPerVert;
        if(type == "SCALAR") numPerVert = 1;
        else if(type == "VEC2") numPerVert = 2;
        else if(type == "VEC3") numPerVert = 3;
        else if(type == "VEC4") numPerVert = 4;
        else throw std::invalid_argument("Type is invalid (Not SCALAR, VEC2, VEC3, or VEC4)");

        unsigned int beginningOfData = byteOffset + accByteOffset;
        unsigned int lenghtOfData = count * 4 * numPerVert;
        for(unsigned int i = beginningOfData; i < beginningOfData + lenghtOfData; i){
            unsigned char bytes[] = { data[i++], data[i++], data[i++], data[i++] };
            float value;
            std::memcpy(&value, bytes, sizeof(float));
            floatVec.push_back(value);
        }

        return floatVec;
    }

    std::vector<GLuint> Model::getIndices(json accessor){
        std::vector<GLuint> indices;

        unsigned int buffViewInd = accessor.value("bufferView", 0);
        unsigned int count = accessor["count"];
        unsigned int accByteOffset = accessor.value("byteOffset", 0);
        unsigned int componentType = accessor["componentType"];

        json bufferView = JSON["bufferViews"][buffViewInd];
        unsigned int byteOffset = bufferView["byteOffset"];

        unsigned int beginningOfData = byteOffset + accByteOffset;
        if(componentType == 5125){
            for (unsigned int i = beginningOfData; i < byteOffset + accByteOffset + count * 4; i){
                unsigned char bytes[] = { data[i++], data[i++], data[i++], data[i++] };
                unsigned int value;
                std::memcpy(&value, bytes, sizeof(unsigned int));
                indices.push_back((GLuint)value);
            }
        }
        else if(componentType == 5123){
            for(unsigned int i = beginningOfData; i < beginningOfData + count * 2; i += 2){
                unsigned short value;
                std::memcpy(&value, &data[i], sizeof(value));
                indices.push_back((GLuint)value);
            }
        }
        else if(componentType == 5122){
            for(unsigned int i = beginningOfData; i < byteOffset + accByteOffset + count * 2; i){
                unsigned char bytes[] = { data[i++], data[i++], data[i++], data[i++] };
                short value;
                std::memcpy(&value, bytes, sizeof(short));
                indices.push_back((GLuint)value);
            }
        }

        return indices;
    }

    std::vector<Texture> Model::getTextures(){
        std::vector<Texture> textures;
        std::string fileStr = std::string(file);
        std::string fileDirectory = fileStr.substr(0, fileStr.find_last_of('/') + 1);

        for(unsigned int i = 0; i < JSON["images"].size(); i++){
            std::string texPath = JSON["images"][i]["uri"];

            bool skip = false;
            for(unsigned int j = 0; j < loadedTexName.size(); j++){
                if(loadedTexName[j] == texPath){
                    textures.push_back(loadedTex[j]);
                    skip = true;
                    break;
                }
            }

            if(!skip){
                if(texPath.find("baseColor") != std::string::npos){
                    Texture diffuse = Texture((fileDirectory + texPath).c_str(), "diffuse", loadedTex.size());
                    textures.push_back(diffuse);
                    loadedTex.push_back(diffuse);
                    loadedTexName.push_back(texPath);
                }
                else if(texPath.find("metallicRoughness") != std::string::npos){
                    Texture specular = Texture((fileDirectory + texPath).c_str(), "specular", loadedTex.size());
                    textures.push_back(specular);
                    loadedTex.push_back(specular);
                    loadedTexName.push_back(texPath);
                }
            }
        }
        return textures;
    }

    std::vector<Vertex> Model::assembleVertices(std::vector<glm::vec3> positions, std::vector<glm::vec3> normals, std::vector<glm::vec2> texUVs){
        std::vector<Vertex> vertices;
        for(int i = 0; i < positions.size(); i++){
            vertices.push_back(Vertex{
                positions[i], normals[i],
                glm::vec3(1.0f, 1.0f, 1.0f),
                texUVs[i]
            });
        }
        return vertices;
    }

    std::vector<glm::vec2> Model::groupFloatsVec2(std::vector<float> floatVec){
        std::vector<glm::vec2> vectors;
        for(int i = 0; i < floatVec.size(); i){
            vectors.push_back(glm::vec2(floatVec[i++], floatVec[i++]));
        }
        return vectors;
    }
    std::vector<glm::vec3> Model::groupFloatsVec3(std::vector<float> floatVec){
        std::vector<glm::vec3> vectors;
        for(int i = 0; i < floatVec.size(); i){
            vectors.push_back(glm::vec3(floatVec[i++], floatVec[i++], floatVec[i++]));
        }
        return vectors;
    }
    std::vector<glm::vec4> Model::groupFloatsVec4(std::vector<float> floatVec){
        std::vector<glm::vec4> vectors;
        for(int i = 0; i < floatVec.size(); i){
            vectors.push_back(glm::vec4(floatVec[i++], floatVec[i++], floatVec[i++], floatVec[i++]));
        }
        return vectors;
    }
}
