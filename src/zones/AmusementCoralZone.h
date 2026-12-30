#pragma once
#include "../core/CollisionManager.h"

// حدود المنطقة: X من 10 إلى 95 | Z من -95 إلى -10 | الأرضية عند Y = 0
// الأزرار المخصصة: M (تشغيل/إيقاف الألعاب)
class AmusementCoralZone {
public:
    void init(CollisionManager& collision);
    void update(float dt);
    void drawOpaque() const;
    void drawTransparent() const;
    void onKeyDown(unsigned char key);
};