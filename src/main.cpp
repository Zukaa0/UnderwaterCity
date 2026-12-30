#include <windows.h>
#include <mmsystem.h>
#include "core/SceneManager.h"
#include <glut.h>
#include <iostream>
#include "core/Camera.h"
#include "core/CollisionManager.h"
#include "core/Terrain.h"
#include "core/TextureManager.h"

Camera camera;
CollisionManager collisionManager;
Terrain terrain;

SceneManager sceneManager;
bool showZoneGuides = false;

int lastTimeMs = 0;
bool showDebugColliders = false;

void setupLightingAndFog() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_NORMALIZE);

    // ضوء الشمس المخترق للماء (Directional Light)
    GLfloat sunDir[] = { 0.4f, 1.0f, 0.35f, 0.0f };
    GLfloat sunAmbient[] = { 0.32f, 0.46f, 0.54f, 1.0f };
    GLfloat sunDiffuse[] = { 0.96f, 0.96f, 0.88f, 1.0f };
    GLfloat sunSpecular[] = { 0.65f, 0.75f, 0.80f, 1.0f };

    glLightfv(GL_LIGHT0, GL_POSITION, sunDir);
    glLightfv(GL_LIGHT0, GL_AMBIENT, sunAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, sunDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, sunSpecular);

    // الضباب المائي الفيروزي
    GLfloat waterFogColor[] = { 0.14f, 0.66f, 0.84f, 1.0f };
    glClearColor(waterFogColor[0], waterFogColor[1], waterFogColor[2], 1.0f);

    glEnable(GL_FOG);
    glFogi(GL_FOG_MODE, GL_LINEAR);
    glFogfv(GL_FOG_COLOR, waterFogColor);
    glFogf(GL_FOG_START, 75.0f);
    glFogf(GL_FOG_END, 245.0f);
}

void startBackgroundMusic() {
    MCIERROR err = mciSendString(
        "open \"assets\\sounds\\spongebob_theme.mp3\" type mpegvideo alias bgm",
        NULL, 0, NULL);
    if (err != 0) {
        std::cout << "[Audio] Warning: Could not load assets\\sounds\\spongebob_theme.mp3\n";
        return;
    }
    // مستوى الصوت من 0 (مكتوم) إلى 1000 (أعلى صوت) -> 220 خافت ومريح
    mciSendString("setaudio bgm volume to 140", NULL, 0, NULL);
    mciSendString("play bgm repeat", NULL, 0, NULL);
}

void stopBackgroundMusic() {
    mciSendString("close bgm", NULL, 0, NULL);
}

void init() {
    setupLightingAndFog();
    terrain.init(collisionManager);
    sceneManager.init(collisionManager);
    startBackgroundMusic();
    lastTimeMs = glutGet(GLUT_ELAPSED_TIME);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    camera.applyView();

    // تثبيت اتجاه الشمس بالنسبة للعالم
    GLfloat sunDir[] = { 0.4f, 1.0f, 0.35f, 0.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, sunDir);

    // 1. رسم الأجسام المعتمة أولاً التضاريس ثم مناطق الفريق
    terrain.drawOpaque();
    sceneManager.drawOpaque();

    // 2. رسم الأجسام الشفافة في النهاية القاعدة الذهبية للشفافية
    terrain.drawTransparent();
    sceneManager.drawTransparent();

    // 3. إطارات حدود المناطق زر G وصناديق التصادم زر B للتجربة
    if (showZoneGuides) {
        sceneManager.drawZoneGuides();
    }

    if (showDebugColliders) {
        collisionManager.drawDebugBoxes();
    }

    glutSwapBuffers();
}


void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)w / (double)h, 0.5, 450.0);
    glMatrixMode(GL_MODELVIEW);
}

void timer(int value) {
    int currentTimeMs = glutGet(GLUT_ELAPSED_TIME);
    float dt = (currentTimeMs - lastTimeMs) / 1000.0f;
    lastTimeMs = currentTimeMs;
    if (dt > 0.1f) dt = 0.1f;

    camera.update(dt, collisionManager);
    terrain.update(dt);
    sceneManager.update(dt, camera);

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void keyboardDown(unsigned char key, int x, int y) {
    if (key == 27) {
        stopBackgroundMusic();
        TextureManager::clearAll();
        sceneManager.cleanup();
        exit(0);
    }
    if (key == 'b' || key == 'B') showDebugColliders = !showDebugColliders;
    if (key == 'g' || key == 'G') showZoneGuides = !showZoneGuides;

    camera.onKeyDown(key);
    sceneManager.onKeyDown(key);
}


void keyboardUp(unsigned char key, int x, int y) { camera.onKeyUp(key); }
void specialKeys(int key, int x, int y) { camera.onSpecialKey(key); }
void mouseBtn(int button, int state, int x, int y) { camera.onMouseButton(button, state, x, y); }
void mouseMotion(int x, int y) { camera.onMouseMotion(x, y); }

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | GLUT_STENCIL);
    glutInitWindowSize(1280, 720);
    glutCreateWindow("Underwater City");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboardDown);
    glutKeyboardUpFunc(keyboardUp);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouseBtn);
    glutMotionFunc(mouseMotion);
    glutTimerFunc(16, timer, 0);

    glutMainLoop();
    return 0;
}