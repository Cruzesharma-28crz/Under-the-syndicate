#include "render/LegacyRenderer.h"

#if defined(__APPLE__)
#include <OpenGL/gl.h>
#else
#include <GL/gl.h>
#endif

#include <algorithm>
#include <cmath>

namespace uts::render {
namespace {
constexpr float kPi = 3.14159265358979323846f;

void perspective(float fovDegrees, float aspect, float nearPlane, float farPlane) {
    const float top = nearPlane * std::tan(fovDegrees * kPi / 360.0f);
    const float right = top * aspect;
    glFrustum(-right, right, -top, top, nearPlane, farPlane);
}

void lookAt(float ex, float ey, float ez,
            float cx, float cy, float cz) {
    float fx = cx - ex, fy = cy - ey, fz = cz - ez;
    const float fl = std::sqrt(fx * fx + fy * fy + fz * fz);
    if (fl > 0.0001f) { fx /= fl; fy /= fl; fz /= fl; }
    float sx = fy, sy = -fx, sz = 0.0f;
    const float sl = std::sqrt(sx * sx + sy * sy + sz * sz);
    if (sl > 0.0001f) { sx /= sl; sy /= sl; }
    float ux = sy * fz - sz * fy;
    float uy = sz * fx - sx * fz;
    float uz = sx * fy - sy * fx;
    const float matrix[16] = {
        sx, ux, -fx, 0.0f,
        sy, uy, -fy, 0.0f,
        sz, uz, -fz, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };
    glMultMatrixf(matrix);
    glTranslatef(-ex, -ey, -ez);
}

void quad(float ax, float ay, float az, float bx, float by, float bz,
          float cx, float cy, float cz, float dx, float dy, float dz) {
    glBegin(GL_QUADS);
    glVertex3f(ax, ay, az); glVertex3f(bx, by, bz);
    glVertex3f(cx, cy, cz); glVertex3f(dx, dy, dz);
    glEnd();
}
}

bool LegacyRenderer::initialize() {
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glDisable(GL_CULL_FACE);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    const GLfloat ambient[] = {0.40f, 0.42f, 0.48f, 1.0f};
    const GLfloat diffuse[] = {0.88f, 0.84f, 0.76f, 1.0f};
    const GLfloat position[] = {-35.0f, 65.0f, 20.0f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_POSITION, position);
    glEnable(GL_FOG);
    const GLfloat fogColor[] = {0.43f, 0.53f, 0.64f, 1.0f};
    glFogfv(GL_FOG_COLOR, fogColor);
    glFogi(GL_FOG_MODE, GL_LINEAR);
    glFogf(GL_FOG_START, 65.0f);
    glFogf(GL_FOG_END, 180.0f);
    glClearColor(0.43f, 0.53f, 0.64f, 1.0f);
    cityDisplayList_ = glGenLists(1);
    if (cityDisplayList_ != 0) {
        glNewList(cityDisplayList_, GL_COMPILE);
        drawCity();
        glEndList();
    }
    initialized_ = true;
    return true;
}

void LegacyRenderer::shutdown() {
    if (cityDisplayList_ != 0) {
        glDeleteLists(cityDisplayList_, 1);
        cityDisplayList_ = 0;
    }
    initialized_ = false;
}

void LegacyRenderer::resize(int width, int height) {
    width_ = std::max(1, width);
    height_ = std::max(1, height);
    glViewport(0, 0, width_, height_);
}

void LegacyRenderer::drawCube(float x, float y, float z,
                              float sx, float sy, float sz,
                              float r, float g, float b) {
    const float x0 = x - sx * 0.5f, x1 = x + sx * 0.5f;
    const float y0 = y, y1 = y + sy;
    const float z0 = z - sz * 0.5f, z1 = z + sz * 0.5f;
    glColor3f(r, g, b);
    quad(x0,y1,z1, x1,y1,z1, x1,y0,z1, x0,y0,z1);
    quad(x1,y1,z0, x0,y1,z0, x0,y0,z0, x1,y0,z0);
    quad(x0,y1,z0, x0,y1,z1, x0,y0,z1, x0,y0,z0);
    quad(x1,y1,z1, x1,y1,z0, x1,y0,z0, x1,y0,z1);
    quad(x0,y1,z0, x1,y1,z0, x1,y1,z1, x0,y1,z1);
    quad(x0,y0,z1, x1,y0,z1, x1,y0,z0, x0,y0,z0);
}

void LegacyRenderer::drawBuilding(float x, float z, float w, float d,
                                  float h, float r, float g, float b) {
    drawCube(x, 0.0f, z, w, h, d, r, g, b);
    // Repeating window bands keep the city readable without expensive assets.
    glDisable(GL_LIGHTING);
    for (float y = 1.1f; y < h - 0.6f; y += 1.45f) {
        for (float wx = -w * 0.5f + 0.75f; wx < w * 0.5f - 0.35f; wx += 1.35f) {
            const float glow = (static_cast<int>((wx + w + y) * 10.0f) % 4 == 0) ? 0.72f : 0.42f;
            glColor3f(glow, glow * 0.82f, glow * 0.53f);
            glBegin(GL_QUADS);
            glVertex3f(x + wx, y, z + d * 0.5f + 0.012f);
            glVertex3f(x + wx + 0.58f, y, z + d * 0.5f + 0.012f);
            glVertex3f(x + wx + 0.58f, y + 0.72f, z + d * 0.5f + 0.012f);
            glVertex3f(x + wx, y + 0.72f, z + d * 0.5f + 0.012f);
            glEnd();
        }
    }
    glEnable(GL_LIGHTING);
}

void LegacyRenderer::drawTree(float x, float z) {
    drawCube(x, 0.0f, z, 0.32f, 2.0f, 0.32f, 0.28f, 0.18f, 0.10f);
    glDisable(GL_LIGHTING);
    glColor3f(0.12f, 0.34f, 0.19f);
    for (int layer = 0; layer < 3; ++layer) {
        const float y = 1.5f + layer * 0.8f;
        const float radius = 1.35f - layer * 0.28f;
        glBegin(GL_TRIANGLES);
        for (int i = 0; i < 10; ++i) {
            const float a = (2.0f * kPi * i) / 10.0f;
            const float b = (2.0f * kPi * (i + 1)) / 10.0f;
            glVertex3f(x, y + 1.55f, z);
            glVertex3f(x + std::cos(a) * radius, y, z + std::sin(a) * radius);
            glVertex3f(x + std::cos(b) * radius, y, z + std::sin(b) * radius);
        }
        glEnd();
    }
    glEnable(GL_LIGHTING);
}

void LegacyRenderer::drawStreetLight(float x, float z) {
    drawCube(x, 0.0f, z, 0.14f, 6.0f, 0.14f, 0.24f, 0.25f, 0.27f);
    drawCube(x + 0.65f, 5.8f, z, 1.35f, 0.12f, 0.34f, 0.22f, 0.23f, 0.24f);
    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 0.82f, 0.53f);
    glBegin(GL_QUADS);
    glVertex3f(x + 0.12f, 5.72f, z - 0.18f);
    glVertex3f(x + 1.25f, 5.72f, z - 0.18f);
    glVertex3f(x + 1.25f, 5.72f, z + 0.18f);
    glVertex3f(x + 0.12f, 5.72f, z + 0.18f);
    glEnd();
    glEnable(GL_LIGHTING);
}

void LegacyRenderer::drawCar(float x, float z, float yaw, float r, float g, float b) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);
    drawCube(0.0f, 0.25f, 0.0f, 2.0f, 0.62f, 4.0f, r, g, b);
    drawCube(0.0f, 0.87f, -0.12f, 1.55f, 0.72f, 2.05f, 0.18f, 0.22f, 0.25f);
    glDisable(GL_LIGHTING);
    glColor3f(0.92f, 0.83f, 0.58f);
    for (float side : {-1.0f, 1.0f}) {
        glBegin(GL_QUADS);
        glVertex3f(side * 0.73f, 0.92f, 0.94f);
        glVertex3f(side * 0.73f, 0.92f, -0.92f);
        glVertex3f(side * 0.73f, 1.40f, -0.92f);
        glVertex3f(side * 0.73f, 1.40f, 0.94f);
        glEnd();
    }
    glEnable(GL_LIGHTING);
    glPopMatrix();
}

void LegacyRenderer::drawPlayer(float x, float z, float yaw) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);
    drawCube(0.0f, 0.98f, 0.0f, 0.78f, 1.05f, 0.42f, 0.12f, 0.15f, 0.19f);
    drawCube(0.0f, 2.05f, 0.0f, 0.48f, 0.52f, 0.46f, 0.68f, 0.48f, 0.34f);
    drawCube(-0.23f, 0.0f, 0.0f, 0.25f, 1.02f, 0.30f, 0.10f, 0.11f, 0.13f);
    drawCube(0.23f, 0.0f, 0.0f, 0.25f, 1.02f, 0.30f, 0.10f, 0.11f, 0.13f);
    drawCube(-0.53f, 0.95f, 0.0f, 0.22f, 0.95f, 0.25f, 0.62f, 0.43f, 0.31f);
    drawCube(0.53f, 0.95f, 0.0f, 0.22f, 0.95f, 0.25f, 0.62f, 0.43f, 0.31f);
    glPopMatrix();
}

void LegacyRenderer::drawCity() {
    // Broad ground plane and the two roads meeting at a central crossroads.
    drawCube(0.0f, -0.22f, 0.0f, 220.0f, 0.2f, 220.0f, 0.22f, 0.29f, 0.23f);
    drawCube(0.0f, -0.08f, 0.0f, 12.0f, 0.12f, 210.0f, 0.13f, 0.14f, 0.16f);
    drawCube(0.0f, -0.08f, 0.0f, 210.0f, 0.12f, 12.0f, 0.13f, 0.14f, 0.16f);

    glDisable(GL_LIGHTING);
    glColor3f(0.82f, 0.77f, 0.59f);
    glBegin(GL_LINES);
    for (float p = -100.0f; p <= 100.0f; p += 8.0f) {
        glVertex3f(-0.12f, 0.001f, p); glVertex3f(-0.12f, 0.001f, p + 4.0f);
        glVertex3f(0.12f, 0.001f, p); glVertex3f(0.12f, 0.001f, p + 4.0f);
        glVertex3f(p, 0.001f, -0.12f); glVertex3f(p + 4.0f, 0.001f, -0.12f);
        glVertex3f(p, 0.001f, 0.12f); glVertex3f(p + 4.0f, 0.001f, 0.12f);
    }
    glEnd();
    glEnable(GL_LIGHTING);

    // Sidewalk strips and curb edges.
    drawCube(-8.0f, -0.02f, 0.0f, 3.0f, 0.16f, 210.0f, 0.43f, 0.43f, 0.40f);
    drawCube(8.0f, -0.02f, 0.0f, 3.0f, 0.16f, 210.0f, 0.43f, 0.43f, 0.40f);
    drawCube(0.0f, -0.02f, -8.0f, 210.0f, 0.16f, 3.0f, 0.43f, 0.43f, 0.40f);
    drawCube(0.0f, -0.02f, 8.0f, 210.0f, 0.16f, 3.0f, 0.43f, 0.43f, 0.40f);

    const float positions[] = {-37.0f, -22.0f, 22.0f, 39.0f};
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            const float x = positions[i] + ((j % 2) ? 2.0f : -2.0f);
            const float z = positions[j] + ((i % 2) ? -2.0f : 2.0f);
            const float h = 12.0f + static_cast<float>((i * 7 + j * 11) % 5) * 4.2f;
            const float shade = 0.34f + static_cast<float>((i + j) % 3) * 0.055f;
            drawBuilding(x, z, 11.0f, 12.0f, h, shade, shade * 1.04f, shade * 1.12f);
        }
    }

    for (float p : {-16.0f, 16.0f, -48.0f, 48.0f}) {
        drawTree(-9.6f, p); drawTree(9.6f, p);
        drawTree(p, -9.6f); drawTree(p, 9.6f);
        drawStreetLight(-7.2f, p + 4.0f);
        drawStreetLight(7.2f, p - 4.0f);
    }
    drawCar(-3.0f, -17.0f, 0.0f, 0.55f, 0.16f, 0.12f);
    drawCar(3.0f, 19.0f, 180.0f, 0.12f, 0.24f, 0.48f);
    drawCar(-18.0f, 3.0f, 90.0f, 0.48f, 0.42f, 0.18f);
}

void LegacyRenderer::render(float playerX, float playerZ, float playerYaw,
                            float cameraYaw, float cameraPitch) {
    if (!initialized_) return;
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    perspective(65.0f, static_cast<float>(width_) / static_cast<float>(height_), 0.1f, 220.0f);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    const float radians = cameraYaw * kPi / 180.0f;
    const float eyeX = playerX + std::sin(radians) * 8.5f;
    const float eyeZ = playerZ + std::cos(radians) * 8.5f;
    const float eyeY = 5.4f + std::max(-8.0f, cameraPitch) * 0.08f;
    lookAt(eyeX, eyeY, eyeZ, playerX, 1.15f, playerZ);

    drawCity();
    drawPlayer(playerX, playerZ, playerYaw);
}

} // namespace uts::render
