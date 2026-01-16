#pragma once
#ifndef SOLAR_SYSTEM_H
#define SOLAR_SYSTEM_H

#include <GL/glut.h>
#include <math.h>
#include <string.h>

// 宏定义
#define PI 3.1415926          // 圆周率精度
#define PLANET_COUNT 8        // 行星数量
#define ORBIT_STEP (2 * PI / 300)  // 轨道绘制步长
#define RING_STEP (2 * PI / 50)    // 环绘制步长

// 行星数据结构体
typedef struct {
    char name[20];        // 行星名称
    float orbitRadius;    // 轨道半径
    float size;           // 行星大小
    float rotateSpeed;    // 公转速度
    float r, g, b;        // 行星颜色（0~1 规范化）
    float angle;          // 当前公转角度
    int hasMoon;          // 是否拥有卫星（0=无，1=有）
    float moonSize;       // 卫星大小
    float moonOrbit;      // 卫星轨道半径
    float moonSpeed;      // 卫星公转速度
    float moonAngle;      // 卫星当前角度
} Planet;

// 全局变量声明（外部引用）
extern Planet solarPlanets[PLANET_COUNT];
extern GLfloat sunScale[3];
extern GLfloat lightAmbient[];
extern GLfloat lightDiffuse[];
extern GLfloat lightSpecular[];
extern GLfloat lightPosition[];
extern GLfloat black[];
extern GLfloat sunYellow[];
extern GLfloat orbitScales[PLANET_COUNT];

// 函数声明
void initLighting();       // 初始化光照
void myInit();             // 初始化OpenGL环境
void drawBackground();     // 绘制背景
void drawOrbits();         // 绘制行星轨道
void drawSun();            // 绘制太阳
void drawPlanets();        // 绘制所有行星（含卫星）
void drawAsteroidBelt();   // 绘制小行星带
void displayScene();       // 场景渲染主函数
void updateScene(int value);// 场景更新（动画逻辑）

#endif // SOLAR_SYSTEM_H