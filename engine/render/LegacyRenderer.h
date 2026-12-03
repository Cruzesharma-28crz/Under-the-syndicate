#pragma once

namespace uts::render {

// OpenGL 2.1 compatibility renderer for legacy integrated graphics.
// The renderer deliberately avoids modern shader/VAO requirements.
class LegacyRenderer {
public:
    bool initialize();
    void shutdown();
    void resize(int width, int height);
    void render(float playerX, float playerZ, float playerYaw,
                float cameraYaw, float cameraPitch);
private:
    bool initialized_ = false;
    unsigned int cityDisplayList_ = 0;
    int width_ = 960;
    int height_ = 540;
    void drawCity();
    void drawBuilding(float x, float z, float width, float depth,
                      float height, float r, float g, float b);
    void drawTree(float x, float z);
    void drawStreetLight(float x, float z);
    void drawCar(float x, float z, float yaw, float r, float g, float b);
    void drawPlayer(float x, float z, float yaw);
    void drawCube(float x, float y, float z,
                  float sx, float sy, float sz,
                  float r, float g, float b);
};

} // namespace uts::render
