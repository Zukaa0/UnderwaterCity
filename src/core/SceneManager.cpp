#include "SceneManager.h"
#include <windows.h>
#include <glut.h>

void SceneManager::init(CollisionManager& collision) {
    neighborhood.init(collision);
    krustyKrab.init(collision);
    amusementCoral.init(collision);
    harbor.init(collision);
    rocketPad.init(collision);
    modelManager.init(collision);
    soundManager.init();
}

void SceneManager::update(float dt, Camera& camera) {
    neighborhood.update(dt);
    krustyKrab.update(dt);
    amusementCoral.update(dt);
    harbor.update(dt, camera);
    rocketPad.update(dt);
    modelManager.update(dt);
    soundManager.update(camera.getX(), camera.getY(), camera.getZ());
}

void SceneManager::drawOpaque() const {
    neighborhood.drawOpaque();
    krustyKrab.drawOpaque();
    amusementCoral.drawOpaque();
    harbor.drawOpaque();
    rocketPad.drawOpaque();
    modelManager.drawOpaque();
}

void SceneManager::drawTransparent() const {
    neighborhood.drawTransparent();
    krustyKrab.drawTransparent();
    amusementCoral.drawTransparent();
    harbor.drawTransparent();
    rocketPad.drawTransparent();
}

void SceneManager::drawRectBorder(float minX, float maxX, float minZ, float maxZ, float r, float g, float b) const {
    const float y = 0.25f;
    glColor3f(r, g, b);
    glBegin(GL_LINE_LOOP);
    glVertex3f(minX, y, minZ);
    glVertex3f(maxX, y, minZ);
    glVertex3f(maxX, y, maxZ);
    glVertex3f(minX, y, maxZ);
    glEnd();
}

void SceneManager::drawZoneGuides() const {
    glPushAttrib(GL_ENABLE_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glLineWidth(3.0f);

    drawRectBorder(-95.0f, -10.0f, -95.0f, -10.0f, 1.0f, 0.85f, 0.1f); // حي المنازل (أصفر)
    drawRectBorder(-95.0f, -10.0f, 10.0f, 95.0f, 1.0f, 0.25f, 0.2f); // سلطع برغر (أحمر)
    drawRectBorder(10.0f, 95.0f, -95.0f, -10.0f, 0.85f, 0.3f, 1.0f); // الألعاب والمرجان (بنفسجي)
    drawRectBorder(10.0f, 95.0f, 10.0f, 95.0f, 0.1f, 0.9f, 0.45f); // الميناء (أخضر)
    drawRectBorder(-20.0f, 20.0f, -130.0f, -98.0f, 1.0f, 1.0f, 1.0f); // منصة الصاروخ (أبيض)

    glPopAttrib();
}

void SceneManager::onKeyDown(unsigned char key) {
    neighborhood.onKeyDown(key);
    krustyKrab.onKeyDown(key);
    amusementCoral.onKeyDown(key);
    harbor.onKeyDown(key);
    rocketPad.onKeyDown(key);
    soundManager.onKeyDown(key);
}

void SceneManager::cleanup() {
    soundManager.cleanup();
}