#pragma once
#include <vector>

struct AABB {
    float minX, maxX;
    float minY, maxY;
    float minZ, maxZ;
    bool active;
};

class CollisionManager {
private:
    std::vector<AABB> boxes;

public:

    int addBox(float minX, float maxX, float minY, float maxY, float minZ, float maxZ);

    void setBoxActive(int id, bool active);

    bool checkCollision(float x, float y, float z, float radius = 1.2f) const;

    void drawDebugBoxes() const;
};