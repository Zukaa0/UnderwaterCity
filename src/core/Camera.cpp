#include "Camera.h"
#include <windows.h>
#include <glut.h>
#include <cmath>
#include <cstring>

static const float DEG2RAD = 3.14159265f / 180.0f;

Camera::Camera() {
    mode = CAM_FREE_ROAM;

    // بداية اللاعب على الشارع الرئيسي ينظر نحو المدينة
    x = 0.0f; y = 4.0f; z = 35.0f;
    yaw = 0.0f; pitch = -5.0f;
    moveSpeed = 28.0f;
    mouseSensitivity = 0.25f;

    // إعدادات Orbit لاستعراض المدينة كاملة من الأعلى
    orbitTargetX = 0.0f; orbitTargetY = 4.0f; orbitTargetZ = 0.0f;
    orbitRadius = 95.0f;
    orbitYaw = 35.0f;
    orbitPitch = 30.0f;

    // موقع مبدئي لوضع السائق داخل منطقة الميناء حتى يربطه الشخص بالغواصة
    driverX = 45.0f; driverY = 3.5f; driverZ = 45.0f;
    driverYaw = -90.0f;

    memset(keys, 0, sizeof(keys));
    isDragging = false;
    lastMouseX = 0; lastMouseY = 0;
}

void Camera::setMode(CameraMode newMode) {
    mode = newMode;
}

void Camera::onKeyDown(unsigned char key) {
    keys[key] = true;
    if (key == '1') setMode(CAM_FREE_ROAM);
    if (key == '2') setMode(CAM_ORBIT);
    if (key == '3') setMode(CAM_DRIVER_SEAT);
}

void Camera::onKeyUp(unsigned char key) {
    keys[key] = false;
}

void Camera::onSpecialKey(int key) {
    float step = 4.0f;
    if (mode == CAM_FREE_ROAM) {
        if (key == GLUT_KEY_LEFT)  yaw -= step;
        if (key == GLUT_KEY_RIGHT) yaw += step;
        if (key == GLUT_KEY_UP)    pitch += step;
        if (key == GLUT_KEY_DOWN)  pitch -= step;
        if (pitch > 80.0f)  pitch = 80.0f;
        if (pitch < -80.0f) pitch = -80.0f;
    }
    else if (mode == CAM_ORBIT) {
        if (key == GLUT_KEY_LEFT)  orbitYaw -= step;
        if (key == GLUT_KEY_RIGHT) orbitYaw += step;
        if (key == GLUT_KEY_UP)    orbitPitch += step;
        if (key == GLUT_KEY_DOWN)  orbitPitch -= step;
        if (orbitPitch > 80.0f) orbitPitch = 80.0f;
        if (orbitPitch < 8.0f)  orbitPitch = 8.0f;
    }
}

void Camera::onMouseButton(int button, int state, int mx, int my) {
    if (button == GLUT_LEFT_BUTTON) {
        isDragging = (state == GLUT_DOWN);
        lastMouseX = mx;
        lastMouseY = my;
    }
}

void Camera::onMouseMotion(int mx, int my) {
    if (!isDragging) return;
    int dx = mx - lastMouseX;
    int dy = my - lastMouseY;
    lastMouseX = mx;
    lastMouseY = my;

    if (mode == CAM_FREE_ROAM) {
        yaw += dx * mouseSensitivity;
        pitch -= dy * mouseSensitivity;
        if (pitch > 80.0f)  pitch = 80.0f;
        if (pitch < -80.0f) pitch = -80.0f;
    }
    else if (mode == CAM_ORBIT) {
        orbitYaw += dx * mouseSensitivity * 1.5f;
        orbitPitch += dy * mouseSensitivity * 1.5f;
        if (orbitPitch > 80.0f) orbitPitch = 80.0f;
        if (orbitPitch < 8.0f)  orbitPitch = 8.0f;
    }
}

void Camera::update(float dt, const CollisionManager& collision) {
    if (mode == CAM_FREE_ROAM) {
        float radYaw = yaw * DEG2RAD;
        float forwardX = sinf(radYaw);
        float forwardZ = -cosf(radYaw);
        float rightX = cosf(radYaw);
        float rightZ = sinf(radYaw);

        float moveX = 0.0f, moveY = 0.0f, moveZ = 0.0f;
        if (keys['w'] || keys['W']) { moveX += forwardX; moveZ += forwardZ; }
        if (keys['s'] || keys['S']) { moveX -= forwardX; moveZ -= forwardZ; }
        if (keys['d'] || keys['D']) { moveX += rightX;   moveZ += rightZ; }
        if (keys['a'] || keys['A']) { moveX -= rightX;   moveZ -= rightZ; }
        // السباحة للأعلى والأسفل تحت الماء
        if (keys['q'] || keys['Q'] || keys[' ']) moveY += 1.0f;
        if (keys['e'] || keys['E'])              moveY -= 1.0f;

        float dist = moveSpeed * dt;
        float nextX = x + moveX * dist;
        float nextY = y + moveY * dist;
        float nextZ = z + moveZ * dist;

        // حدود العالم الكلية لمنع الخروج خارج الخريطة
        if (nextX < -135.0f) nextX = -135.0f;
        if (nextX > 135.0f) nextX = 135.0f;
        if (nextZ < -135.0f) nextZ = -135.0f;
        if (nextZ > 135.0f) nextZ = 135.0f;
        if (nextY < 2.8f) nextY = 2.8f; // فوق الأرضية الرملية مباشرة
        if (nextY > 65.0f) nextY = 65.0f; // تحت سطح الماء

        // التصادم المنفصل لكل محور (Sliding Collision) حتى ينزلق اللاعب على الجدار ولا يعلق
        if (!collision.checkCollision(nextX, y, z)) x = nextX;
        if (!collision.checkCollision(x, nextY, z)) y = nextY;
        if (!collision.checkCollision(x, y, nextZ)) z = nextZ;
    }
    else if (mode == CAM_ORBIT) {
        // تقريب وتبعيد في وضع Orbit
        float zoomSpeed = 50.0f * dt;
        if (keys['w'] || keys['W'] || keys['+'] || keys['=']) orbitRadius -= zoomSpeed;
        if (keys['s'] || keys['S'] || keys['-'])              orbitRadius += zoomSpeed;
        if (keys['a'] || keys['A']) orbitYaw -= 45.0f * dt;
        if (keys['d'] || keys['D']) orbitYaw += 45.0f * dt;

        if (orbitRadius < 20.0f)  orbitRadius = 20.0f;
        if (orbitRadius > 180.0f) orbitRadius = 180.0f;
    }
}

void Camera::applyView() const {
    if (mode == CAM_FREE_ROAM) {
        float radYaw = yaw * DEG2RAD;
        float radPitch = pitch * DEG2RAD;
        float dirX = cosf(radPitch) * sinf(radYaw);
        float dirY = sinf(radPitch);
        float dirZ = -cosf(radPitch) * cosf(radYaw);

        gluLookAt(x, y, z, x + dirX, y + dirY, z + dirZ, 0.0f, 1.0f, 0.0f);
    }
    else if (mode == CAM_ORBIT) {
        float radYaw = orbitYaw * DEG2RAD;
        float radPitch = orbitPitch * DEG2RAD;
        float eyeX = orbitTargetX + orbitRadius * cosf(radPitch) * sinf(radYaw);
        float eyeY = orbitTargetY + orbitRadius * sinf(radPitch);
        float eyeZ = orbitTargetZ + orbitRadius * cosf(radPitch) * cosf(radYaw);

        gluLookAt(eyeX, eyeY, eyeZ, orbitTargetX, orbitTargetY, orbitTargetZ, 0.0f, 1.0f, 0.0f);
    }
    else if (mode == CAM_DRIVER_SEAT) {
        float radYaw = driverYaw * DEG2RAD;
        float dirX = sinf(radYaw);
        float dirZ = -cosf(radYaw);

        gluLookAt(driverX, driverY, driverZ,
            driverX + dirX * 10.0f, driverY - 0.5f, driverZ + dirZ * 10.0f,
            0.0f, 1.0f, 0.0f);
    }
}

void Camera::setDriverPose(float vx, float vy, float vz, float vYaw) {
    driverX = vx; driverY = vy; driverZ = vz; driverYaw = vYaw;
}

float Camera::getX() const { return (mode == CAM_DRIVER_SEAT) ? driverX : x; }
float Camera::getY() const { return (mode == CAM_DRIVER_SEAT) ? driverY : y; }
float Camera::getZ() const { return (mode == CAM_DRIVER_SEAT) ? driverZ : z; }