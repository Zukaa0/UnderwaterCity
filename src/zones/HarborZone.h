#pragma once
#include "../core/CollisionManager.h"
#include "../core/Camera.h"

// حدود المنطقة: X من 10 إلى 95 | Z من 10 إلى 95 (الحوض العميق: X>38, Z>32 ينزل إلى Y=-9)
// الأزرار المخصصة: W/A/S/D لقيادة الغواصة (في وضع الكاميرا 3) | T (كشاف المنارة)
class HarborZone {
public:
    void init(CollisionManager& collision);
    void update(float dt, Camera& camera);
    void drawOpaque() const;
    void drawTransparent() const;
    void onKeyDown(unsigned char key);
};