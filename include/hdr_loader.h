#ifndef HDR_LOADER_H
#define HDR_LOADER_H

#include <GL/glut.h>
#include <iostream>
#include <fstream>
#include <cstring>
#include <vector>

struct HDRImage {
    std::vector<float> data;
    int width;
    int height;
    
    HDRImage() : width(0), height(0) {}
};

class HDRLoader {
public:
    // Load Radiance HDR file format
    static HDRImage loadHDR(const std::string& filepath) {
        HDRImage image;
        std::ifstream file(filepath, std::ios::binary);
        
        if (!file.is_open()) {
            std::cerr << "Error: Could not open HDR file: " << filepath << std::endl;
            return image;
        }
        
        // Read header
        char header[256];
        file.getline(header, 256);
        
        // Check magic number
        if (std::string(header) != "#?RADIANCE") {
            std::cerr << "Error: Not a valid Radiance HDR file" << std::endl;
            return image;
        }
        
        // Skip to resolution line
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty() || line[0] == '#') continue;
            if (line.find("FORMAT") != std::string::npos) continue;
            if (line.find("-Y") != std::string::npos) {
                // Parse resolution: -Y height +X width
                sscanf(line.c_str(), "-Y %d +X %d", &image.height, &image.width);
                break;
            }
        }
        
        if (image.width <= 0 || image.height <= 0) {
            std::cerr << "Error: Could not parse HDR resolution" << std::endl;
            return image;
        }
        
        std::cout << "Loading HDR: " << image.width << "x" << image.height << std::endl;
        
        // Read pixel data (RGBE format)
        image.data.resize(image.width * image.height * 3);
        
        for (int y = 0; y < image.height; y++) {
            for (int x = 0; x < image.width; x++) {
                unsigned char rgbe[4];
                file.read((char*)rgbe, 4);
                
                int idx = (y * image.width + x) * 3;
                
                // Convert RGBE to RGB
                float scale = powf(2.0f, (int)rgbe[3] - 128) / 255.0f;
                image.data[idx] = rgbe[0] * scale;
                image.data[idx + 1] = rgbe[1] * scale;
                image.data[idx + 2] = rgbe[2] * scale;
            }
        }
        
        file.close();
        std::cout << "✓ Loaded HDR: " << filepath << std::endl;
        return image;
    }
    
    // Create OpenGL cubemap from HDR (simplified - uses 2D projection)
    static GLuint createSkyTexture(const HDRImage& hdrImage) {
        if (hdrImage.width <= 0 || hdrImage.height <= 0) {
            std::cerr << "Error: Invalid HDR image" << std::endl;
            return 0;
        }
        
        // Convert float HDR to 8-bit for OpenGL
        unsigned char* texture = new unsigned char[hdrImage.width * hdrImage.height * 3];
        
        for (int i = 0; i < hdrImage.width * hdrImage.height * 3; i++) {
            float val = hdrImage.data[i];
            // Tone mapping: simple exposure
            val = 1.0f - expf(-val * 2.0f);  // Exponential tone mapping
            texture[i] = (unsigned char)(glm::clamp(val, 0.0f, 1.0f) * 255.0f);
        }
        
        GLuint textureID;
        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);
        
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, hdrImage.width, hdrImage.height, 0,
                     GL_RGB, GL_UNSIGNED_BYTE, texture);
        glGenerateMipmap(GL_TEXTURE_2D);
        
        delete[] texture;
        return textureID;
    }
};

#endif // HDR_LOADER_H
