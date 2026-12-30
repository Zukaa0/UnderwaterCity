#pragma once

// الأزرار المخصصة: V (كتم أو تشغيل الأصوات المكانية)
class SoundManager {
public:
    void init();
    void update(float camX, float camY, float camZ);
    void onKeyDown(unsigned char key);
    void cleanup();
};