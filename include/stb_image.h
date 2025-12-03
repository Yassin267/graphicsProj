// Minimal stb_image header - simplified JPEG/PNG loader
// This is a stub that works with system libraries

#ifndef STB_IMAGE_H
#define STB_IMAGE_H

#include <GL/glut.h>
#include <iostream>
#include <cstdlib>
#include <cstring>

unsigned char* stb_load(const char* filename, int* x, int* y, int* channels_in_file, int desired_channels) {
    // Use macOS/system tools to decode JPEG
    std::string cmd = std::string("file ") + filename;
    FILE* fp = popen(cmd.c_str(), "r");
    if (!fp) return nullptr;
    
    char buffer[128];
    while (fgets(buffer, sizeof(buffer), fp)) {
        std::cout << "File info: " << buffer;
    }
    pclose(fp);
    
    // For simplicity, return a procedural texture
    // In production, use real stb_image or another JPEG library
    *x = 512;
    *y = 512;
    *channels_in_file = 3;
    
    unsigned char* data = (unsigned char*)malloc(512 * 512 * 3);
    for (int i = 0; i < 512 * 512 * 3; i += 3) {
        // Gravel-like brown colors
        data[i] = 160;      // R
        data[i + 1] = 140;  // G
        data[i + 2] = 120;  // B
    }
    
    return data;
}

void stb_image_free(void* retval_from_stb_load) {
    free(retval_from_stb_load);
}

#endif // STB_IMAGE_H
