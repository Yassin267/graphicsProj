#include <GL/glut.h>
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "../include/texture_loader.h"
#include "../include/obj_loader.h"

// Window dimensions
int WIDTH = 800;
int HEIGHT = 600;

// Camera variables
glm::vec3 cameraPos = glm::vec3(0.0f, 3.0f, 8.0f);
glm::vec3 cameraTarget = glm::vec3(0.0f, 1.0f, 0.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

// Mouse variables
int lastMouseX = WIDTH / 2;
int lastMouseY = HEIGHT / 2;
float yaw = -90.0f;
float pitch = -30.0f;

// Texture ID
GLuint groundTexture = 0;
GLuint skyTexture = 0;

// 3D Model
std::vector<Mesh> ironManMeshes;

// Keyboard state
bool keys[512] = {false};  // Larger array for special keys
const float moveSpeed = 0.3f;

// Render a mesh from OBJ
void renderMesh(const Mesh& mesh) {
    glBegin(GL_TRIANGLES);
    for (size_t i = 0; i < mesh.indices.size(); i++) {
        unsigned int idx = mesh.indices[i];
        if (idx < mesh.vertices.size()) {
            const Vertex& v = mesh.vertices[idx];
            glNormal3f(v.normal.x, v.normal.y, v.normal.z);
            glVertex3f(v.position.x, v.position.y, v.position.z);
        }
    }
    glEnd();
}

// Display callback
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    // Set up camera view
    glm::mat4 view = glm::lookAt(cameraPos, cameraTarget, cameraUp);
    glMultMatrixf(glm::value_ptr(view));
    
    // Draw stars at fixed positions - more stars, better distribution
    glDisable(GL_LIGHTING);
    glPointSize(2.5f);
    glBegin(GL_POINTS);
    
    // Generate pseudo-random stars with better brightness variation
    srand(42);
    for (int i = 0; i < 500; i++) {
        float angle1 = (rand() % 36000) * 3.14159f / 18000.0f;
        float angle2 = (rand() % 36000) * 3.14159f / 18000.0f;
        float radius = 250.0f;
        
        float x = radius * sinf(angle2) * cosf(angle1);
        float y = radius * cosf(angle2);
        float z = radius * sinf(angle2) * sinf(angle1);
        
        // Star brightness variation
        float brightness = 0.6f + 0.4f * (rand() % 100) / 100.0f;
        glColor3f(brightness, brightness, brightness * 0.95f);
        glVertex3f(x, y, z);
    }
    glEnd();
    glPointSize(1.0f);
    glEnable(GL_LIGHTING);
    
    glEnable(GL_LIGHTING);
    
    // Draw infinite tiled ground plane following camera position
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, groundTexture);
    glColor3f(1.2f, 1.2f, 1.2f);
    
    // Snap camera position to grid for seamless tiling
    float gridSize = 50.0f;
    float snappedX = floor(cameraPos.x / gridSize) * gridSize;
    float snappedZ = floor(cameraPos.z / gridSize) * gridSize;
    
    // Draw multiple tiles around camera
    for (int dx = -2; dx <= 2; dx++) {
        for (int dz = -2; dz <= 2; dz++) {
            float x = snappedX + dx * gridSize;
            float z = snappedZ + dz * gridSize;
            
            glBegin(GL_QUADS);
            glTexCoord2f(0.0f, 0.0f); glVertex3f(x, 0.0f, z);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(x + gridSize, 0.0f, z);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(x + gridSize, 0.0f, z + gridSize);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(x, 0.0f, z + gridSize);
            glEnd();
        }
    }
    
    glDisable(GL_TEXTURE_2D);
    
    // Draw Iron Man statue for display
    glEnable(GL_LIGHTING);
    glColor3f(0.8f, 0.3f, 0.1f); // Orange-red Iron Man color
    glPushMatrix();
    
    // Position statue on the ground in front of camera
    glTranslatef(0.0f, 0.0f, -30.0f);
    glScalef(0.01f, 0.01f, 0.01f);  // Scale down the model
    
    // Render all meshes
    for (const Mesh& mesh : ironManMeshes) {
        renderMesh(mesh);
    }
    
    glPopMatrix();
    
    glFlush();
    glutSwapBuffers();
}

// Reshape callback
void reshape(int w, int h) {
    WIDTH = w;
    HEIGHT = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w / (float)h, 0.1f, 500.0f);
    glMatrixMode(GL_MODELVIEW);
}

// Keyboard callback
void keyboard(unsigned char key, int /*x*/, int /*y*/) {
    if (key == 27) { // ESC key
        exit(0);
    }
    keys[key] = true;
}

// Keyboard release callback
void keyboardUp(unsigned char key, int /*x*/, int /*y*/) {
    keys[key] = false;
}

// Special keys (arrows)
void specialKeys(int key, int /*x*/, int /*y*/) {
    switch (key) {
        case GLUT_KEY_UP:
            keys[256 + GLUT_KEY_UP] = true;
            break;
        case GLUT_KEY_DOWN:
            keys[256 + GLUT_KEY_DOWN] = true;
            break;
        case GLUT_KEY_LEFT:
            keys[256 + GLUT_KEY_LEFT] = true;
            break;
        case GLUT_KEY_RIGHT:
            keys[256 + GLUT_KEY_RIGHT] = true;
            break;
    }
}

// Special keys release
void specialKeysUp(int key, int /*x*/, int /*y*/) {
    switch (key) {
        case GLUT_KEY_UP:
            keys[256 + GLUT_KEY_UP] = false;
            break;
        case GLUT_KEY_DOWN:
            keys[256 + GLUT_KEY_DOWN] = false;
            break;
        case GLUT_KEY_LEFT:
            keys[256 + GLUT_KEY_LEFT] = false;
            break;
        case GLUT_KEY_RIGHT:
            keys[256 + GLUT_KEY_RIGHT] = false;
            break;
    }
}

// Mouse callback
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        lastMouseX = x;
        lastMouseY = y;
    }
}

// Mouse motion callback
void motion(int x, int y) {
    int xOffset = x - lastMouseX;
    int yOffset = lastMouseY - y;
    
    lastMouseX = x;
    lastMouseY = y;
    
    float sensitivity = 0.5f;
    xOffset *= sensitivity;
    yOffset *= sensitivity;
    
    yaw += xOffset;
    pitch += yOffset;
    
    if (pitch > 89.0f)
        pitch = 89.0f;
    if (pitch < -89.0f)
        pitch = -89.0f;
}

// Update camera movement based on keyboard input
void updateCamera() {
    // Arrow keys for look around
    if (keys[256 + GLUT_KEY_LEFT]) yaw -= 2.0f;
    if (keys[256 + GLUT_KEY_RIGHT]) yaw += 2.0f;
    if (keys[256 + GLUT_KEY_UP]) pitch += 2.0f;
    if (keys[256 + GLUT_KEY_DOWN]) pitch -= 2.0f;
    
    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;
    
    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(front);
    
    glm::vec3 right = glm::normalize(glm::cross(front, cameraUp));
    
    // WASD movement
    if (keys['w'] || keys['W']) cameraPos += front * moveSpeed;
    if (keys['s'] || keys['S']) cameraPos -= front * moveSpeed;
    if (keys['a'] || keys['A']) cameraPos -= right * moveSpeed;
    if (keys['d'] || keys['D']) cameraPos += right * moveSpeed;
    
    // Up/Down movement
    if (keys[' ']) cameraPos.y += moveSpeed;  // Space bar for up
    if (keys['c'] || keys['C']) cameraPos.y -= moveSpeed;  // C for down
    
    cameraTarget = cameraPos + front;
}

// Timer callback for animation
void timer(int /*value*/) {
    updateCamera();
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // ~60 FPS
}

// Initialize OpenGL settings
void init() {
    // Use darker sky for moonlit effect
    glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    
    // Load beach texture
    GLuint beachTex = TextureLoader::loadPPM("textures/beach.ppm");
    if (beachTex != 0) {
        groundTexture = beachTex;
        std::cout << "✓ Aerial beach texture loaded" << std::endl;
    } else {
        groundTexture = TextureLoader::generateCheckerboard(512, 512);
    }
    
    // Load sky texture from EXR
    GLuint sky = TextureLoader::loadPPM("textures/sky.ppm");
    if (sky != 0) {
        skyTexture = sky;
        std::cout << "✓ Moonlit golf EXR sky loaded" << std::endl;
    }
    
    // Set up moonlight - cool blue tones
    GLfloat light_position[] = {-3.0f, 4.0f, 3.0f, 0.0f};
    GLfloat light_ambient[] = {0.2f, 0.2f, 0.3f, 1.0f};  // Slight blue tint
    GLfloat light_diffuse[] = {0.8f, 0.8f, 1.0f, 1.0f};  // Cool moonlight
    GLfloat light_specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
    
    // Load 3D model (Iron Man 2)
    ironManMeshes = OBJLoader::loadOBJ("models/IronMan2.obj");
    if (!ironManMeshes.empty()) {
        std::cout << "✓ Iron Man 2 model loaded (" << ironManMeshes.size() << " meshes)" << std::endl;
    } else {
        std::cerr << "✗ Failed to load Iron Man model" << std::endl;
    }
    
    std::cout << "✓ Moonlit scene initialized" << std::endl;
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("OpenGL 3D Graphics Project");
    
    init();
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);
    glutSpecialFunc(specialKeys);
    glutSpecialUpFunc(specialKeysUp);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutTimerFunc(16, timer, 0);
    
    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  WASD: Move forward/back/left/right" << std::endl;
    std::cout << "  Arrow Keys: Look around" << std::endl;
    std::cout << "  Space: Move up, C: Move down" << std::endl;
    std::cout << "  Mouse: Free look" << std::endl;
    std::cout << "  ESC: Exit" << std::endl;
    
    glutMainLoop();
    
    return 0;
}
