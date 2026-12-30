#pragma once
#include "../core/CollisionManager.h"

// لتحميل وتوزيع الإكسسوارات الصغيرة (.3ds) مثل الأسماك والبراميل
class ModelManager {
public:
    void init(CollisionManager& collision);
    void update(float dt);
    void drawOpaque() const;
};