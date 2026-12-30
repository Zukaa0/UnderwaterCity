#pragma once
#include "../core/CollisionManager.h"

// حدود المنطقة: X من -95 إلى -10 | Z من -95 إلى -10 | الأرضية عند Y = 0
// الأزرار المخصصة: O (باب بيت الأناناس) | L (مصباح داخلي)
class NeighborhoodZone {
public:
    void init(CollisionManager& collision);
    void update(float dt);
    void drawOpaque() const;
    void drawTransparent() const;
    void onKeyDown(unsigned char key);
};