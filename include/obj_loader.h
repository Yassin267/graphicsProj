#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <glm/glm.hpp>

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoord;
};

struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::string materialName;
};

class OBJLoader {
public:
    static std::vector<Mesh> loadOBJ(const std::string& filepath) {
        std::vector<Mesh> meshes;
        std::vector<glm::vec3> positions;
        std::vector<glm::vec3> normals;
        std::vector<glm::vec2> texCoords;
        
        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Error: Could not open OBJ file: " << filepath << std::endl;
            return meshes;
        }
        
        Mesh currentMesh;
        std::string line;
        
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::string type;
            iss >> type;
            
            if (type == "v") {
                float x, y, z;
                iss >> x >> y >> z;
                positions.push_back(glm::vec3(x, y, z));
            }
            else if (type == "vn") {
                float x, y, z;
                iss >> x >> y >> z;
                normals.push_back(glm::normalize(glm::vec3(x, y, z)));
            }
            else if (type == "vt") {
                float u, v;
                iss >> u >> v;
                texCoords.push_back(glm::vec2(u, v));
            }
            else if (type == "f") {
                std::string vertex;
                while (iss >> vertex) {
                    Vertex v;
                    int posIdx = 0, texIdx = 0, normIdx = 0;
                    
                    // Parse vertex indices (v/vt/vn format)
                    size_t slash1 = vertex.find('/');
                    if (slash1 != std::string::npos) {
                        posIdx = std::stoi(vertex.substr(0, slash1)) - 1;
                        size_t slash2 = vertex.find('/', slash1 + 1);
                        if (slash2 != std::string::npos) {
                            if (slash2 > slash1 + 1) {
                                texIdx = std::stoi(vertex.substr(slash1 + 1, slash2 - slash1 - 1)) - 1;
                            }
                            normIdx = std::stoi(vertex.substr(slash2 + 1)) - 1;
                        }
                    } else {
                        posIdx = std::stoi(vertex) - 1;
                    }
                    
                    v.position = positions[posIdx];
                    v.normal = normIdx < normals.size() ? normals[normIdx] : glm::vec3(0, 0, 1);
                    v.texCoord = texIdx < texCoords.size() ? texCoords[texIdx] : glm::vec2(0, 0);
                    
                    currentMesh.vertices.push_back(v);
                    currentMesh.indices.push_back(currentMesh.vertices.size() - 1);
                }
            }
            else if (type == "usemtl") {
                if (!currentMesh.vertices.empty()) {
                    meshes.push_back(currentMesh);
                    currentMesh.vertices.clear();
                    currentMesh.indices.clear();
                }
                iss >> currentMesh.materialName;
            }
        }
        
        if (!currentMesh.vertices.empty()) {
            meshes.push_back(currentMesh);
        }
        
        file.close();
        std::cout << "Loaded OBJ: " << filepath << " (" << meshes.size() << " meshes)" << std::endl;
        return meshes;
    }
};

#endif // OBJ_LOADER_H
