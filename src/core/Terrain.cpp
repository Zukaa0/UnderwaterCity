#include "Terrain.h"
#include "TextureManager.h"
#include <cmath>
#include <cstdlib>

static const float PI = 3.14159265f;

Terrain::Terrain() {
    sandTex = 0;
    roadTex = 0;
    terrainList = 0;
    rocksList = 0;
    quadric = nullptr;
    elapsedTime = 0.0f;
}

Terrain::~Terrain() {
    if (terrainList) glDeleteLists(terrainList, 1);
    if (rocksList)   glDeleteLists(rocksList, 1);
    if (quadric)     gluDeleteQuadric(quadric);
}

float Terrain::getHeight(float x, float z) {
    // 1. حوض وخندق الميناء في الجزء العميق 
    if (x > 38.0f && x < 96.0f && z > 32.0f && z < 96.0f) {
        float dx = fminf(x - 38.0f, 96.0f - x);
        float dz = fminf(z - 32.0f, 96.0f - z);
        float edge = fminf(dx, dz);
        float t = fminf(edge / 14.0f, 1.0f); // انحدار سلس لقاع الميناء
        return -9.0f * (t * t * (3.0f - 2.0f * t));
    }

    // 2. ساحة منصة الصاروخ (شمالاً) تبقى مستوية تماماً عند Y = 0
    if (x >= -24.0f && x <= 24.0f && z >= -134.0f && z <= -96.0f) {
        return 0.0f;
    }

    // 3. مناطق البناء الأربعة الرئيسية تبقى مستوية تماماً عند Y = 0
    if (fabsf(x) <= 100.0f && fabsf(z) <= 100.0f) {
        return 0.0f;
    }

    // 4. التضاريس الخارجية على الأطراف تلال رملية + خندق سحيق في الغرب
    float overX = fmaxf(0.0f, fabsf(x) - 100.0f);
    float overZ = fmaxf(0.0f, fabsf(z) - 100.0f);
    float distOut = sqrtf(overX * overX + overZ * overZ);
    float blend = fminf(distOut / 22.0f, 1.0f);

    // خندق بحري سحيق عند الحافة الجنوبية الغربية
    if (x < -105.0f && z > 15.0f && z < 110.0f) {
        float trenchDepth = -11.0f * blend;
        return trenchDepth + 1.2f * sinf(x * 0.15f) * cosf(z * 0.15f);
    }

    // تلال رملية متموجة كرتونية حول المدينة
    float dune = 5.0f + 4.5f * sinf(x * 0.06f) * cosf(z * 0.06f)
        + 2.2f * sinf((x + z) * 0.045f);
    return blend * dune;
}

void Terrain::init(CollisionManager& collision) {
    quadric = gluNewQuadric();
    gluQuadricNormals(quadric, GLU_SMOOTH);

    // تحميل صور الإكساء إن وجدت وإن لم توضع بعد يظهر اللون الذهبي والرمادي تلقائياً
    sandTex = TextureManager::loadTexture("assets/textures/env/sand.jpg", true);
    roadTex = TextureManager::loadTexture("assets/textures/env/road.jpg", true);

    // بناء القوائم  (Display Lists)
    buildTerrainList();
    buildRocksList();

    // توليد 45 فقاعة مائية متحركة متوزعة في المدينة
    srand(42);
    bubbles.clear();
    for (int i = 0; i < 45; ++i) {
        Bubble b;
        b.x = -110.0f + (rand() % 220);
        b.z = -110.0f + (rand() % 220);
        b.y = 2.0f + (rand() % 55);
        b.radius = 0.35f + (rand() % 10) * 0.07f;
        b.speed = 2.2f + (rand() % 10) * 0.35f;
        b.phase = (rand() % 628) / 100.0f;
        bubbles.push_back(b);
    }
}

void Terrain::drawRoadSegment(float x1, float x2, float z1, float z2, int stepsX, int stepsZ) const {
    float dx = (x2 - x1) / stepsX;
    float dz = (z2 - z1) / stepsZ;
    float y = 0.08f; // رفع طفيف فوق الرمل لمنع تداخل الأسطح (Z-Fighting)

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int ix = 0; ix < stepsX; ++ix) {
        for (int iz = 0; iz < stepsZ; ++iz) {
            float xa = x1 + ix * dx;
            float xb = xa + dx;
            float za = z1 + iz * dz;
            float zb = za + dz;

            glTexCoord2f(xa * 0.1f, za * 0.1f); glVertex3f(xa, y, za);
            glTexCoord2f(xa * 0.1f, zb * 0.1f); glVertex3f(xa, y, zb);
            glTexCoord2f(xb * 0.1f, zb * 0.1f); glVertex3f(xb, y, zb);
            glTexCoord2f(xb * 0.1f, za * 0.1f); glVertex3f(xb, y, za);
        }
    }
    glEnd();
}

void Terrain::buildTerrainList() {
    terrainList = glGenLists(1);
    glNewList(terrainList, GL_COMPILE);

    // 1. رسم شبكة التضاريس الرملية (60x60 خلية تغطي -150 إلى +150
    const float minCoord = -150.0f;
    const float maxCoord = 150.0f;
    const int gridN = 60;
    const float step = (maxCoord - minCoord) / gridN;
    const float texScale = 0.06f;

    if (sandTex != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, sandTex);
        glColor3f(1.0f, 0.96f, 0.85f); // دفء ذهبي خفيف فوق الصورة
    }
    else {
        glDisable(GL_TEXTURE_2D);
        glColor3f(0.93f, 0.78f, 0.44f); // لون رمل قاع الهامور الذهبي
    }

    auto emitVertex = [&](float x, float z) {
        float h = getHeight(x, z);
        // حساب المتجه الناظم (Normal) لتتفاعل التلال مع ضوء الشمس بنعومة
        float hL = getHeight(x - 1.0f, z);
        float hR = getHeight(x + 1.0f, z);
        float hD = getHeight(x, z - 1.0f);
        float hU = getHeight(x, z + 1.0f);
        float nx = hL - hR;
        float ny = 2.0f;
        float nz = hD - hU;
        float len = sqrtf(nx * nx + ny * ny + nz * nz);
        glNormal3f(nx / len, ny / len, nz / len);

        // تغميق طفيف للأماكن العميقة داخل الخنادق لإبراز العمق
        if (sandTex == 0) {
            if (h < -1.0f) glColor3f(0.42f, 0.56f, 0.52f);
            else           glColor3f(0.93f, 0.78f, 0.44f);
        }

        glTexCoord2f(x * texScale, z * texScale);
        glVertex3f(x, h, z);
        };

    for (int iz = 0; iz < gridN; ++iz) {
        float z0 = minCoord + iz * step;
        float z1 = z0 + step;
        glBegin(GL_TRIANGLE_STRIP);
        for (int ix = 0; ix <= gridN; ++ix) {
            float x = minCoord + ix * step;
            emitVertex(x, z0);
            emitVertex(x, z1);
        }
        glEnd();
    }

    // 2. رسم الشوارع المتقاطعة (+) التي تفصل المناطق الأربعة وتصل لمنصة الصاروخ
    if (roadTex != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, roadTex);
        glColor3f(0.85f, 0.85f, 0.88f);
    }
    else {
        glDisable(GL_TEXTURE_2D);
        glColor3f(0.28f, 0.32f, 0.36f); // لون الشارع الرمادي الداكن في الصورة
    }

    // الشارع الشمالي - الجنوبي من ساحة الصاروخ إلى جنوب المدينة
    drawRoadSegment(-6.0f, 6.0f, -104.0f, 98.0f, 2, 24);
    // الشارع الشرقي - الغربي مقسوم لجزئين حول التقاطع لعدم تداخل الطبقات
    drawRoadSegment(-98.0f, -6.0f, -6.0f, 6.0f, 12, 2);
    drawRoadSegment(6.0f, 98.0f, -6.0f, 6.0f, 12, 2);

    // 3. خطوط تحديد خفيفة على حواف الشارع أرصفة رملية/حجرية بسيطة
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.55f, 0.58f, 0.60f);
    drawRoadSegment(-6.6f, -6.0f, -104.0f, -6.0f, 1, 10);
    drawRoadSegment(6.0f, 6.6f, -104.0f, -6.0f, 1, 10);
    drawRoadSegment(-6.6f, -6.0f, 6.0f, 98.0f, 1, 10);
    drawRoadSegment(6.0f, 6.6f, 6.0f, 98.0f, 1, 10);

    glEndList();
}

void Terrain::buildRocksList() {
    rocksList = glGenLists(1);
    glNewList(rocksList, GL_COMPILE);
    glDisable(GL_TEXTURE_2D);

    // تشكيلات صخرية ومرجانية بنفسجية متموجة محيطة بالأفق
    const int rockCount = 24;
    for (int i = 0; i < rockCount; ++i) {
        float angle = (2.0f * PI * i) / rockCount;
        float angleDeg = angle * 180.0f / PI;
        float r = 122.0f + (i % 3) * 8.0f;
        float rx = cosf(angle) * r;
        float rz = sinf(angle) * r;

        // ترك ممر منصة الصاروخ شمالاً مفتوحاً
        if (rx > -32.0f && rx < 32.0f && rz < -90.0f) continue;

        float ry = getHeight(rx, rz);

        glPushMatrix();
        glTranslatef(rx, ry - 1.2f, rz);
        // توجيه كل قوس أو موجة صخرية بعرضها الكامل نحو المدينة
        glRotatef(90.0f - angleDeg, 0.0f, 1.0f, 0.0f);

        // درجات بنفسجي
        int colorIdx = i % 3;
        if (colorIdx == 0)      glColor3f(0.60f, 0.38f, 0.76f);
        else if (colorIdx == 1) glColor3f(0.52f, 0.34f, 0.69f);
        else                    glColor3f(0.66f, 0.44f, 0.80f);

        int shapeType = i % 3;
        if (shapeType == 0) {
            // 1. قوس مرجاني مموج مثبّت بالأرض من الطرفين
            float archW = 9.5f + (i % 2) * 2.0f;
            float archH = 7.0f + (i % 4) * 1.2f;
            const int segs = 22;
            for (int s = 0; s <= segs; ++s) {
                float t = (float)s / segs;
                float theta = PI * t;
                float ax = cosf(theta) * archW;
                float ay = sinf(theta) * archH + sinf(t * 3.0f * PI) * 0.75f;
                float az = sinf(t * 2.0f * PI) * 1.2f;
                float rad = 2.0f + (1.0f - sinf(theta)) * 0.9f + 0.3f * sinf(t * 5.0f * PI);

                glPushMatrix();
                glTranslatef(ax, ay, az);
                gluSphere(quadric, rad, 10, 8);
                glPopMatrix();
            }
        }
        else if (shapeType == 1) {
            // 2. هضبة صخرية متعرجة متعددة الانعواجات
            float halfW = 11.5f + (i % 2) * 2.5f;
            const int segs = 16;
            for (int s = 0; s <= segs; ++s) {
                float u = (float)s / segs;
                float wx = (u * 2.0f - 1.0f) * halfW;
                float env = sinf(u * PI);
                float wy = env * (4.8f + 2.4f * sinf(u * 4.0f * PI));
                float wz = sinf(u * 2.0f * PI) * 1.8f;
                float rad = 1.9f + env * 2.7f;

                glPushMatrix();
                glTranslatef(wx, wy, wz);
                glScalef(1.15f, 0.85f, 1.0f);
                gluSphere(quadric, rad, 10, 8);
                glPopMatrix();
            }
        }
        else {
            // 3. سلسلة تلال مرجانية ناعمة ومتدرجة
            const float offsets[5][3] = {
                { -8.5f, 0.0f,  1.2f },
                { -4.2f, 2.2f, -0.8f },
                {  0.2f, 3.8f,  0.5f },
                {  4.6f, 1.8f, -1.0f },
                {  8.8f, 0.2f,  1.0f }
            };
            const float radii[5] = { 3.5f, 4.4f, 5.1f, 3.9f, 3.2f };
            for (int k = 0; k < 5; ++k) {
                glPushMatrix();
                glTranslatef(offsets[k][0], offsets[k][1], offsets[k][2]);
                glScalef(1.25f, 0.85f + (k % 2) * 0.15f, 1.05f);
                gluSphere(quadric, radii[k], 12, 10);
                glPopMatrix();
            }
        }

        glPopMatrix();
    }

    glEndList();
}

void Terrain::drawFlowerCloud(float cx, float cy, float cz, float scale, float rotY) const {
    glPushMatrix();
    glTranslatef(cx, cy, cz);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);
    glScalef(scale, scale, scale);

    // زهرة قاع الهامور الخماسية الشفافة في السماء المائية
    glColor4f(0.58f, 0.38f, 0.75f, 0.32f);
    for (int p = 0; p < 5; ++p) {
        float a = p * (2.0f * PI / 5.0f);
        float px = cosf(a) * 1.25f;
        float py = sinf(a) * 1.25f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(px, py, 0.0f);
        for (int k = 0; k <= 12; ++k) {
            float ka = k * (2.0f * PI / 12.0f);
            glVertex3f(px + cosf(ka) * 0.95f, py + sinf(ka) * 0.95f, 0.0f);
        }
        glEnd();
    }
    // مركز الزهرة
    glColor4f(0.75f, 0.92f, 0.98f, 0.35f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.0f, 0.0f, 0.1f);
    for (int k = 0; k <= 12; ++k) {
        float ka = k * (2.0f * PI / 12.0f);
        glVertex3f(cosf(ka) * 0.55f, sinf(ka) * 0.55f, 0.1f);
    }
    glEnd();

    glPopMatrix();
}

void Terrain::drawSunbeams() const {
    // أشعة الشمس المائلة المخترقة لسطح الماء 
    glBegin(GL_QUADS);
    for (int i = 0; i < 6; ++i) {
        float angle = (i * 60.0f + 25.0f) * PI / 180.0f;
        float r = 195.0f;
        float x = cosf(angle) * r;
        float z = sinf(angle) * r;
        float tx = -sinf(angle) * 16.0f;
        float tz = cosf(angle) * 16.0f;

        // أعلى الشعاع أكثر سطوعاً، وأسفله يتلاشى في الماء
        glColor4f(0.78f, 0.98f, 1.0f, 0.18f);
        glVertex3f(x - tx * 0.6f, 165.0f, z - tz * 0.6f);
        glVertex3f(x + tx * 0.6f, 165.0f, z + tz * 0.6f);

        glColor4f(0.45f, 0.88f, 0.98f, 0.0f);
        glVertex3f(x + tx * 2.2f + 28.0f, 5.0f, z + tz * 2.2f);
        glVertex3f(x - tx * 2.2f + 28.0f, 5.0f, z - tz * 2.2f);
    }
    glEnd();
}

void Terrain::drawWaterSkyDome() const {
    glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_FOG);
    glDepthMask(GL_FALSE);

    // 1. قبة التدرج اللوني المائي أزرق عميق بالأفق ← أزرق فاتح ساطع بسطح الماء
    const float R = 260.0f;
    const int stacks = 12;
    const int slices = 24;

    for (int i = 0; i < stacks; ++i) {
        float lat0 = -0.15f + (PI * 0.58f) * ((float)i / stacks);
        float lat1 = -0.15f + (PI * 0.58f) * ((float)(i + 1) / stacks);

        float t0 = (float)i / stacks;
        float t1 = (float)(i + 1) / stacks;

        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= slices; ++j) {
            float lon = 2.0f * PI * ((float)j / slices);
            float cx = cosf(lon), cz = sinf(lon);

            // تدرج لوني مائي زاهٍ
            glColor3f(0.14f + 0.20f * t0, 0.64f + 0.28f * t0, 0.84f + 0.14f * t0);
            glVertex3f(R * cosf(lat0) * cx, R * sinf(lat0), R * cosf(lat0) * cz);

            glColor3f(0.14f + 0.20f * t1, 0.64f + 0.28f * t1, 0.84f + 0.14f * t1);
            glVertex3f(R * cosf(lat1) * cx, R * sinf(lat1), R * cosf(lat1) * cz);
        }
        glEnd();
    }

    // 2. أشعة الشمس وغيوم الزهور الكرتونية
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    drawSunbeams();

    drawFlowerCloud(-95.0f, 78.0f, -185.0f, 11.0f, 25.0f);
    drawFlowerCloud(85.0f, 92.0f, -175.0f, 14.0f, -20.0f);
    drawFlowerCloud(180.0f, 82.0f, -40.0f, 12.0f, -80.0f);
    drawFlowerCloud(150.0f, 75.0f, 135.0f, 13.0f, -135.0f);
    drawFlowerCloud(-40.0f, 88.0f, 195.0f, 14.0f, 175.0f);
    drawFlowerCloud(-175.0f, 72.0f, 55.0f, 11.0f, 75.0f);

    glPopAttrib();
}

void Terrain::update(float dt) {
    elapsedTime += dt;
    for (size_t i = 0; i < bubbles.size(); ++i) {
        bubbles[i].y += bubbles[i].speed * dt;
        // إعادة الفقاعة للقاع بعد وصولها للأعلى
        if (bubbles[i].y > 68.0f) {
            bubbles[i].y = 1.5f;
        }
    }
}

void Terrain::drawOpaque() const {
    // 1. القبة المائية والغيوم والأشعة أولاً كخلفية
    drawWaterSkyDome();

    // 2. الأرضية والشوارع من ال Display List
    if (terrainList) glCallList(terrainList);

    // 3. الصخور البنفسجية المحيطة من ال Display List
    if (rocksList) glCallList(rocksList);
}

void Terrain::drawTransparent() const {
    glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    glColor4f(0.75f, 0.95f, 1.0f, 0.42f);
    for (size_t i = 0; i < bubbles.size(); ++i) {
        const Bubble& b = bubbles[i];
        float wobbleX = sinf(elapsedTime * 2.0f + b.phase) * 0.6f;
        glPushMatrix();
        glTranslatef(b.x + wobbleX, b.y, b.z);
        gluSphere(quadric, b.radius, 10, 8);
        glPopMatrix();
    }

    glPopAttrib();
}