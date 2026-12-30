#pragma once
#include "CollisionManager.h"

enum CameraMode {
    CAM_FREE_ROAM = 1,
    CAM_ORBIT = 2,
    CAM_DRIVER_SEAT = 3
};

class Camera {
private:
    CameraMode mode;

    // متغيرات وضع التجول الحر (Free Roam)
    float x, y, z;
    float yaw, pitch;       // زوايا النظر بالدرجات
    float moveSpeed;
    float mouseSensitivity;

    // متغيرات وضع الدوران المداري (Orbit)
    float orbitTargetX, orbitTargetY, orbitTargetZ;
    float orbitRadius;
    float orbitYaw, orbitPitch;

    // متغيرات وضع السائق (Driver's Seat) - يحدّثها الشخص  من الغواصة
    float driverX, driverY, driverZ;
    float driverYaw;

    // تتبع حالة الأزرار والماوس
    bool keys[256];
    bool isDragging;
    int lastMouseX, lastMouseY;

public:
    Camera();

    void setMode(CameraMode newMode);
    CameraMode getMode() const { return mode; }

    // دوال الإدخال
    void onKeyDown(unsigned char key);
    void onKeyUp(unsigned char key);
    void onSpecialKey(int key);
    void onMouseButton(int button, int state, int mx, int my);
    void onMouseMotion(int mx, int my);

    // تحديث الحركة وفحص التصادم في كل إطار
    void update(float dt, const CollisionManager& collision);

    // تطبيق gluLookAt في بداية الرسم
    void applyView() const;

    // دالة يستدعيها الشخص لربط الكاميرا بمقعد الغواصة
    void setDriverPose(float vx, float vy, float vz, float vYaw);

    // لإرسال موقع الكاميرا لمدير الصوت المكاني  
    float getX() const;
    float getY() const;
    float getZ() const;
};