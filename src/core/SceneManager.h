#pragma once
#include "CollisionManager.h"
#include "Camera.h"
#include "../zones/NeighborhoodZone.h"
#include "../zones/KrustyKrabZone.h"
#include "../zones/AmusementCoralZone.h"
#include "../zones/HarborZone.h"
#include "../zones/RocketPad.h"
#include "../zones/SoundManager.h"
#include "../zones/ModelManager.h"

class SceneManager {
private:
    NeighborhoodZone neighborhood;
    KrustyKrabZone krustyKrab;
    AmusementCoralZone amusementCoral;
    HarborZone harbor;
    RocketPad rocketPad;
    SoundManager soundManager;
    ModelManager modelManager;

    void drawRectBorder(float minX, float maxX, float minZ, float maxZ, float r, float g, float b) const;

public:
    void init(CollisionManager& collision);
    void update(float dt, Camera& camera);
    void drawOpaque() const;
    void drawTransparent() const;
    void drawZoneGuides() const; // إطارات حدود المناطق للتجربة زر G
    void onKeyDown(unsigned char key);
    void cleanup();
};