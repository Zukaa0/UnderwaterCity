#pragma once
#include <windows.h>
#include <glut.h>
#include <vector>
#include "CollisionManager.h"

struct Bubble {
    float x, y, z;
    float radius;
    float speed;
    float phase;
};

class Terrain {
private:
    GLuint sandTex;
    GLuint roadTex;

    GLuint terrainList;   // Display List للأرضية والشوارع
    GLuint rocksList;     // Display List للصخور البنفسجية المحيطة
    GLUquadric* quadric;

    std::vector<Bubble> bubbles;
    float elapsedTime;

    // دوال بناء داخلية
    void buildTerrainList();
    void buildRocksList();
    void drawWaterSkyDome() const;
    void drawFlowerCloud(float cx, float cy, float cz, float scale, float rotY) const;
    void drawSunbeams() const;
    void drawRoadSegment(float x1, float x2, float z1, float z2, int stepsX, int stepsZ) const;

public:
    Terrain();
    ~Terrain();

    // حساب ارتفاع الأرضية عند أي نقطة
    static float getHeight(float x, float z);

    void init(CollisionManager& collision);
    void update(float dt);

    // رسم الأجسام المعتمة أولاً القبة، التضاريس، الشوارع، الصخور
    void drawOpaque() const;

    // رسم الأجسام الشفافة في النهاية الفقاعات
    void drawTransparent() const;
};