#include "solar_system.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 全局变量（完全保留原配置）
GLfloat sunScale[3] = { 0.8, 0.8, 0.8 };
GLfloat lightAmbient[] = { 0.3f, 0.3f, 0.3f, 1.0f };
GLfloat lightDiffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat lightSpecular[] = { 0.5f, 0.5f, 0.5f, 1.0f };
GLfloat lightPosition[] = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat black[] = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat sunYellow[] = { 1.0f, 0.8f, 0.0f, 1.0f };
GLfloat orbitScales[PLANET_COUNT] = { 1.18, 1.6, 2.0, 2.4, 3.2, 4.0, 4.2, 4.52 };
Planet solarPlanets[PLANET_COUNT];

// 跨平台字符串拷贝宏
#if defined(_WIN32) || defined(_WIN64)
#define STRCPY(dst, size, src) strcpy_s(dst, size, src)
#else
#define STRCPY(dst, size, src) strncpy(dst, src, size); dst[size-1] = '\0'
#endif

// 光照初始化（保留）
void initLighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
}

// 窗口适配（保留）
void reshape(int width, int height) {
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0f, (float)width / height, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// 初始化行星参数（保留原尺寸/颜色）
void myInit() {
    glClearColor(0.0f, 0.0f, 0.05f, 0.0f);
    glClearDepth(1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glPointSize(1.0f);
    glLineWidth(1.8f);
    glEnable(GL_SMOOTH);

    // 水星
    STRCPY(solarPlanets[0].name, sizeof(solarPlanets[0].name), "Mercury");
    solarPlanets[0].orbitRadius = 1.5f;
    solarPlanets[0].size = 0.16f;
    solarPlanets[0].rotateSpeed = 2.0f;
    solarPlanets[0].r = 0.8f;
    solarPlanets[0].g = 0.8f;
    solarPlanets[0].b = 0.8f;
    solarPlanets[0].angle = 0.0f;
    solarPlanets[0].hasMoon = 0;

    // 金星
    STRCPY(solarPlanets[1].name, sizeof(solarPlanets[1].name), "Venus");
    solarPlanets[1].orbitRadius = 2.0f;
    solarPlanets[1].size = 0.2f;
    solarPlanets[1].rotateSpeed = 0.9f;
    solarPlanets[1].r = 0.9f;
    solarPlanets[1].g = 0.3f;
    solarPlanets[1].b = 0.0f;
    solarPlanets[1].angle = 0.0f;
    solarPlanets[1].hasMoon = 0;

    // 地球
    STRCPY(solarPlanets[2].name, sizeof(solarPlanets[2].name), "Earth");
    solarPlanets[2].orbitRadius = 2.5f;
    solarPlanets[2].size = 0.46f;
    solarPlanets[2].rotateSpeed = 0.7f;
    solarPlanets[2].r = 0.0f;
    solarPlanets[2].g = 0.3f;
    solarPlanets[2].b = 0.9f;
    solarPlanets[2].angle = 0.0f;
    solarPlanets[2].hasMoon = 1;
    solarPlanets[2].moonSize = 0.08f;
    solarPlanets[2].moonOrbit = 1.3f;
    solarPlanets[2].moonSpeed = 2.0f;
    solarPlanets[2].moonAngle = 0.0f;

    // 火星
    STRCPY(solarPlanets[3].name, sizeof(solarPlanets[3].name), "Mars");
    solarPlanets[3].orbitRadius = 3.0f;
    solarPlanets[3].size = 0.34f;
    solarPlanets[3].rotateSpeed = 0.5f;
    solarPlanets[3].r = 0.8f;
    solarPlanets[3].g = 0.2f;
    solarPlanets[3].b = 0.0f;
    solarPlanets[3].angle = 0.0f;
    solarPlanets[3].hasMoon = 0;

    // 木星
    STRCPY(solarPlanets[4].name, sizeof(solarPlanets[4].name), "Jupiter");
    solarPlanets[4].orbitRadius = 4.0f;
    solarPlanets[4].size = 1.0f;
    solarPlanets[4].rotateSpeed = 0.2f;
    solarPlanets[4].r = 0.6f;
    solarPlanets[4].g = 0.4f;
    solarPlanets[4].b = 0.0f;
    solarPlanets[4].angle = 0.0f;
    solarPlanets[4].hasMoon = 0;

    // 土星
    STRCPY(solarPlanets[5].name, sizeof(solarPlanets[5].name), "Saturn");
    solarPlanets[5].orbitRadius = 5.0f;
    solarPlanets[5].size = 0.8f;
    solarPlanets[5].rotateSpeed = 0.1f;
    solarPlanets[5].r = 0.9f;
    solarPlanets[5].g = 0.6f;
    solarPlanets[5].b = 0.0f;
    solarPlanets[5].angle = 0.0f;
    solarPlanets[5].hasMoon = 0;

    // 天王星
    STRCPY(solarPlanets[6].name, sizeof(solarPlanets[6].name), "Uranus");
    solarPlanets[6].orbitRadius = 5.2f;
    solarPlanets[6].size = 0.46f;
    solarPlanets[6].rotateSpeed = 0.05f;
    solarPlanets[6].r = 0.0f;
    solarPlanets[6].g = 0.8f;
    solarPlanets[6].b = 0.9f;
    solarPlanets[6].angle = 30.0f;
    solarPlanets[6].hasMoon = 0;

    // 海王星
    STRCPY(solarPlanets[7].name, sizeof(solarPlanets[7].name), "Neptune");
    solarPlanets[7].orbitRadius = 5.7f;
    solarPlanets[7].size = 0.4f;
    solarPlanets[7].rotateSpeed = 0.02f;
    solarPlanets[7].r = 0.0f;
    solarPlanets[7].g = 0.0f;
    solarPlanets[7].b = 0.9f;
    solarPlanets[7].angle = 60.0f;
    solarPlanets[7].hasMoon = 0;
}

// 绘制背景（保留）
void drawBackground() {
    glDisable(GL_LIGHTING);
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex3f(-50.0f, 50.0f, -20.0f);
    glColor3f(0.0f, 0.0f, 0.2f);
    glVertex3f(50.0f, 50.0f, -20.0f);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex3f(50.0f, -50.0f, -20.0f);
    glColor3f(0.0f, 0.0f, 0.1f);
    glVertex3f(-50.0f, -50.0f, -20.0f);
    glEnd();
    glEnable(GL_LIGHTING);
}

// 绘制轨道（保留）
void drawOrbits() {
    glDisable(GL_LIGHTING);
    glColor3f(0.5f, 0.5f, 0.5f);
    for (int i = 0; i < PLANET_COUNT; i++) {
        glPushMatrix();
        if (i == 5) glRotatef(45.0f, 1.0f, 0.0f, 0.0f);
        else glRotatef(63.0f, 1.0f, 0.0f, 0.0f);
        glScalef(orbitScales[i], orbitScales[i], orbitScales[i]);
        glBegin(GL_POINTS);
        double angle = 0.0f;
        for (int j = 0; j < 300; j++) {
            glVertex2d(cos(angle), sin(angle));
            angle += ORBIT_STEP;
        }
        glEnd();
        glPopMatrix();
    }
    glEnable(GL_LIGHTING);
}

// 绘制太阳（保留）
void drawSun() {
    glPushMatrix();
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, sunYellow);
    glColor3f(sunYellow[0], sunYellow[1], sunYellow[2]);
    glScalef(sunScale[0], sunScale[1], sunScale[2]);
    glutSolidSphere(1.0f, 50, 50);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    glPopMatrix();
}

// 绘制行星（修正版：确保土星只被绘制一次）
void drawPlanets() {
    glPushMatrix();
    glScalef(0.8f, 0.8f, 0.8f); // 全局缩放

    for (int i = 0; i < PLANET_COUNT; i++) {
        Planet* p = &solarPlanets[i];
        glPushMatrix();

        // 行星公共位移/旋转
        glRotatef(p->angle, 0.0f, 1.0f, -0.5f);
        glTranslatef((i < 3 ? p->orbitRadius : -p->orbitRadius), 0.0f, 0.0f);

        // ========== 土星专属绘制 ==========
        if (i == 5) {
            // 1. 设置土星颜色
            glColor3f(p->r, p->g, p->b);

            // 2. 应用土星自身缩放
            glScalef(p->size, p->size, p->size);

            // 3. 绘制土星球体（确保光照开启）
            glEnable(GL_LIGHTING);
            glutSolidSphere(1.0f, 50, 50);

            // 4. 在同一位置绘制土星环（临时禁用光照以获得更好效果）
            glDisable(GL_LIGHTING);
            glColor3f(0.9f, 0.85f, 0.65f); // 土星环颜色

            // 保存当前矩阵状态
            glPushMatrix();

            // 应用土星特有的倾斜角度
            glRotatef(45.0f, 1.0f, 0.0f, 0.0f);   // 轨道倾斜
            glRotatef(26.7f, 0.0f, 1.0f, 0.0f);   // 土星环自身倾斜

            // 绘制圆环（与土星同圆心）
            glutSolidTorus(0.08f, 1.2f, 15, 100);

            // 恢复矩阵状态
            glPopMatrix();

            // 重新启用光照
            glEnable(GL_LIGHTING);
        }
        // ========== 其他行星绘制 ==========
        else {
            // 设置行星颜色
            glColor3f(p->r, p->g, p->b);

            // 应用行星自身缩放
            glScalef(p->size, p->size, p->size);

            // 绘制行星（确保光照开启）
            glEnable(GL_LIGHTING);
            glutSolidSphere(1.0f, 50, 50);
        }

        // 月球绘制（仅地球）
        if (p->hasMoon) {
            glPushMatrix();
            glRotatef(p->moonAngle, 0.0f, 0.1f, 0.05f);
            glTranslatef(p->moonOrbit, 0.0f, 0.0f);
            glColor3f(1.0f, 1.0f, 1.0f);
            glScalef(p->moonSize, p->moonSize, p->moonSize);
            glutSolidSphere(0.5f, 20, 20);
            glPopMatrix();
        }

        glPopMatrix();
    }
    glPopMatrix();
}

// 绘制小行星带（保留）
void drawAsteroidBelt() {
    glPushMatrix();
    glColor3f(0.6f, 0.6f, 0.6f);
    glRotatef(63.0f, 1.0f, 0.0f, 0.0f);
    int div = 90;
    float size = 4.0f;
    float scl[4] = { 13.2f, 13.6f, 13.4f, 12.8f };
    for (int j = 0; j < 4; j++) {
        glPushMatrix();
        size -= 0.6f;
        if (size < 2.0f) size = 2.0f;
        glPointSize(size);
        glScalef(scl[j], scl[j], scl[j]);
        glBegin(GL_POINTS);
        double angle = 0.0f - solarPlanets[3].angle;
        double step = (2 * PI) / div;
        for (int i = 0; i < div; i++) {
            glVertex2d(cos(angle), sin(angle));
            angle += step;
        }
        div += 10;
        glEnd();
        glPopMatrix();
    }
    glPopMatrix();
}

// 场景渲染（检查是否有其他地方调用了土星绘制）
void displayScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(0.0f, 8.0f, 8.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);

    // 只调用一次绘制函数
    drawBackground();
    drawOrbits();
    drawSun();
    drawPlanets();  // 这里会绘制所有行星（包括土星）
    drawAsteroidBelt();

    glutSwapBuffers();
}

// 动画更新（保留）
void updateScene(int value) {
    static float angleMoonGlobal = 0.0f;
    if (angleMoonGlobal >= 0 && angleMoonGlobal < 180) {
        sunScale[0] -= 0.0003f;
        sunScale[1] -= 0.0003f;
        sunScale[2] -= 0.0003f;
    }
    else {
        sunScale[0] += 0.0003f;
        sunScale[1] += 0.0003f;
        sunScale[2] += 0.0003f;
    }
    angleMoonGlobal += 2.0f;
    for (int i = 0; i < PLANET_COUNT; i++) {
        Planet* p = &solarPlanets[i];
        p->angle += p->rotateSpeed;
        if (p->angle > 360.0f) p->angle -= 360.0f;
        if (p->hasMoon) {
            p->moonAngle += p->moonSpeed;
            if (p->moonAngle > 360.0f) p->moonAngle -= 360.0f;
        }
    }
    if (angleMoonGlobal > 360.0f) angleMoonGlobal -= 360.0f;
    glutPostRedisplay();
    glutTimerFunc(20, updateScene, 0);
}

// 主函数（保留）
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Solar System with Saturn Rings (Single Saturn)");
    myInit();
    initLighting();
    glutDisplayFunc(displayScene);
    glutReshapeFunc(reshape);
    glutTimerFunc(25, updateScene, 0);
    reshape(800, 800);
    glutMainLoop();
    return 0;
}