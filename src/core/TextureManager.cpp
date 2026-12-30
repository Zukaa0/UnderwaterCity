#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include "TextureManager.h"
#include <iostream>

std::map<std::string, GLuint> TextureManager::cache;

GLuint TextureManager::loadTexture(const std::string& path, bool repeat) {
    // إذا كانت الصورة محمّلة مسبقاً، نعيد رقمها فوراً بدون إعادة قراءتها من القرص
    auto it = cache.find(path);
    if (it != cache.end()) {
        return it->second;
    }

    // قلب الصورة عمودياً لأن نقطة (0,0) في OpenGL بالأسفل اليسار
    stbi_set_flip_vertically_on_load(true);

    int width, height, channels;
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 0);
    if (!data) {
        std::cout << "[TextureManager] Warning: Could not load '" << path
            << "' (using fallback color).\n";
        cache[path] = 0;
        return 0;
    }

    GLenum format = GL_RGB;
    if (channels == 4) format = GL_RGBA;
    else if (channels == 1) format = GL_LUMINANCE;

    GLuint texID = 0;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);

    // تكرار الصورة أو تثبيت حوافها
    GLint wrapMode = repeat ? GL_REPEAT : GL_CLAMP;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapMode);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapMode);

    // تنعيم الصورة عن قرب وعن بعد باستخدام Mipmaps لمنع التشويش على الرمل البعيد
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    gluBuild2DMipmaps(GL_TEXTURE_2D, format, width, height, format, GL_UNSIGNED_BYTE, data);

    stbi_image_free(data);
    cache[path] = texID;
    return texID;
}

void TextureManager::clearAll() {
    for (auto& pair : cache) {
        if (pair.second != 0) {
            glDeleteTextures(1, &pair.second);
        }
    }
    cache.clear();
}