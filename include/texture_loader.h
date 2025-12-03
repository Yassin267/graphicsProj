#ifndef TEXTURE_LOADER_H
#define TEXTURE_LOADER_H

#include <GL/glut.h>
#include <iostream>
#include <map>
#include <cstdio>

class TextureLoader {
private:
    static std::map<std::string, GLuint> textureCache;
    
public:
    // Load PPM file (simple format)
    static GLuint loadPPM(const std::string& filepath) {
        FILE* file = fopen(filepath.c_str(), "rb");
        if (!file) {
            std::cerr << "Error: Could not open " << filepath << std::endl;
            return 0;
        }
        
        char format[3];
        fscanf(file, "%2s", format);
        
        if (format[0] != 'P' || (format[1] != '6' && format[1] != '5')) {
            std::cerr << "Error: Invalid PPM format (expected P6 or P5)" << std::endl;
            fclose(file);
            return 0;
        }
        
        int width = 0, height = 0, maxVal = 0;
        fscanf(file, "%d %d %d", &width, &height, &maxVal);
        fgetc(file); // consume newline
        
        std::cout << "Loading PPM: " << width << "x" << height << std::endl;
        
        unsigned char* data = new unsigned char[width * height * 3];
        size_t bytesRead = fread(data, 1, width * height * 3, file);
        fclose(file);
        
        if (bytesRead != (size_t)(width * height * 3)) {
            std::cerr << "Error: Could not read all texture data" << std::endl;
            delete[] data;
            return 0;
        }
        
        // Create OpenGL texture
        GLuint textureID;
        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);
        
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0,
                     GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        
        delete[] data;
        std::cout << "✓ Loaded texture: " << filepath << std::endl;
        
        return textureID;
    }
    
    // Load JPEG using sips to convert to PPM
    static GLuint loadJPEG(const std::string& filepath) {
        std::string tmpfile = "/tmp/texture_convert.ppm";
        
        // Try with sips (limited format support on macOS)
        std::string cmd = "sips -s format tiff \"" + filepath + "\" --out /tmp/temp.tiff 2>/dev/null && "
                         "tiffutil -convert rgb /tmp/temp.tiff -out " + tmpfile + " 2>/dev/null";
        
        int result = system(cmd.c_str());
        
        if (result == 0) {
            FILE* test = fopen(tmpfile.c_str(), "rb");
            if (test) {
                fclose(test);
                GLuint id = loadPPM(tmpfile);
                system(("rm /tmp/temp.tiff \"" + tmpfile + "\" 2>/dev/null").c_str());
                if (id != 0) return id;
            }
        }
        
        // Fallback: print message and return 0 to use checkerboard
        std::cerr << "Warning: Could not load " << filepath << ", using checkerboard fallback" << std::endl;
        return 0;
    }
    // Simple procedural texture generator (checkerboard pattern)
    static GLuint generateCheckerboard(int width = 512, int height = 512) {
        unsigned char* data = new unsigned char[width * height * 3];
        
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                int index = (y * width + x) * 3;
                int checkerSize = 32;
                bool isWhite = ((x / checkerSize) + (y / checkerSize)) % 2 == 0;
                
                // Gravel-like colors
                if (isWhite) {
                    data[index] = 180;      // R
                    data[index + 1] = 160;  // G
                    data[index + 2] = 140;  // B
                } else {
                    data[index] = 140;      // R
                    data[index + 1] = 120;  // G
                    data[index + 2] = 100;  // B
                }
            }
        }
        
        GLuint textureID;
        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);
        
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0,
                     GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        
        delete[] data;
        std::cout << "Generated checkerboard texture: " << width << "x" << height << std::endl;
        return textureID;
    }
    
    // Bind texture for rendering
    static void bindTexture(GLuint textureID) {
        glBindTexture(GL_TEXTURE_2D, textureID);
    }
    
    // Clear all cached textures
    static void clearCache() {
        for (auto& pair : textureCache) {
            glDeleteTextures(1, &pair.second);
        }
        textureCache.clear();
    }
};

// Initialize static map
std::map<std::string, GLuint> TextureLoader::textureCache;

#endif // TEXTURE_LOADER_H
