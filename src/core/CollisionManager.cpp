#include "CollisionManager.h"
#include <windows.h>
#include <glut.h>

int CollisionManager::addBox(float minX, float maxX, float minY, float maxY, float minZ, float maxZ) {
    AABB box = { minX, maxX, minY, maxY, minZ, maxZ, true };
    boxes.push_back(box);
    return (int)boxes.size() - 1;
}

void CollisionManager::setBoxActive(int id, bool active) {
    if (id >= 0 && id < (int)boxes.size()) {
        boxes[id].active = active;
    }
}

bool CollisionManager::checkCollision(float x, float y, float z, float radius) const {

    float playerMinY = y - 2.5f;
    float playerMaxY = y + 0.5f;

    for (size_t i = 0; i < boxes.size(); ++i) {
        const AABB& b = boxes[i];
        if (!b.active) continue;

        bool overlapX = (x + radius > b.minX) && (x - radius < b.maxX);
        bool overlapY = (playerMaxY > b.minY) && (playerMinY < b.maxY);
        bool overlapZ = (z + radius > b.minZ) && (z - radius < b.maxZ);

        if (overlapX && overlapY && overlapZ) {
            return true;
        }
    }
    return false;
}

void CollisionManager::drawDebugBoxes() const {
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glColor3f(1.0f, 0.2f, 0.2f);

    for (size_t i = 0; i < boxes.size(); ++i) {
        const AABB& b = boxes[i];
        if (!b.active) continue;
        glPushMatrix();
        glTranslatef((b.minX + b.maxX) * 0.5f, (b.minY + b.maxY) * 0.5f, (b.minZ + b.maxZ) * 0.5f);
        glScalef(b.maxX - b.minX, b.maxY - b.minY, b.maxZ - b.minZ);
        glutWireCube(1.0f);
        glPopMatrix();
    }

    glEnable(GL_LIGHTING);
}