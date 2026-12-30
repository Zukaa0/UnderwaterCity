#pragma once
#include "../core/CollisionManager.h"

// حدود المنطقة: X من -20 إلى 20 | Z من -130 إلى -98 | الأرضية عند Y = 0
// الأزرار المخصصة: R (إطلاق أو إعادة ضبط الصاروخ - مسار Sine Wave)
class RocketPad {
public:
    void init(CollisionManager& collision);
    void update(float dt);
    void drawOpaque() const;
    void drawTransparent() const;
    void onKeyDown(unsigned char key);
};