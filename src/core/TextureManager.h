#pragma once
#include <windows.h>
#include <glut.h>
#include <string>
#include <map>

class TextureManager {
private:
    static std::map<std::string, GLuint> cache;

public:
    // تحميل صورة (JPG / PNG / BMP) مرة واحدة وإعادة رقمها في كرت الشاشة
    // يعيد 0 إذا لم يجد الملف دون تعليق البرنامج
    static GLuint loadTexture(const std::string& path, bool repeat = true);

    // تنظيف الذاكرة عند إغلاق البرنامج
    static void clearAll();
};