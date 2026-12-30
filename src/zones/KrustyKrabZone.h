#pragma once
#include "../core/CollisionManager.h"

// حدود المنطقة: X من -95 إلى -10 | Z من 10 إلى 95 | الأرضية عند Y = 0
// الأزرار المخصصة: P (أبواب المطعم) | K (إضاءة داخلية)
class KrustyKrabZone {
public:
    void init(CollisionManager& collision);
    void update(float dt);
    void drawOpaque() const;
    void drawTransparent() const;
    void onKeyDown(unsigned char key);
};