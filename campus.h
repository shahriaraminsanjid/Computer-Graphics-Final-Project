// AIUB Campus - 2D Animated Environment (OpenGL / GLUT)
#ifndef CAMPUS_H
#define CAMPUS_H

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <algorithm>

static const float WORLD_W = 1600.0f, WORLD_H = 1000.0f;
static const float PI = 3.14159265f;
static const float CYCLE_SECONDS = 120.0f;

// ---- global state (defined in main.cpp) ----
extern int   winW, winH;
extern float timeOfDay;
extern bool  autoCycle, paused, footballOn, birdsOn;
extern bool  vehiclesOn, rainy, panelOn;
extern int   lightMode;
extern int   rainLevel;
extern float rainAmt;
extern float animSpeed, animTime;
extern float lampLevel;
extern int   lastMs;
extern float light, glowAmt, nightness;
extern float amb[3];
extern float skyTop[3], skyBot[3];
extern float flashAmt, lightningTimer, secondFlashT;
extern float boltX[16], boltY[16];
extern int   boltN;

// ---- entities (defined in animation.cpp) ----
struct Cloud   { float x, y, s, speed; };
struct Bird    { float x, y, speed, dir, phase, size, wob, respawn; bool active; };
struct Car     { float x, speed, r, g, b, wheel; int lane, type; };
struct Walker  { float x, y, speed, dir, phase, r, g, b, scale, t; bool onPath; };
struct Player  { float u, v, hu, hv, tu, tv, speed, phase; int team; bool moving; };
struct Hooper  { float x, y, tx, ty, speed, phase; int team; };
struct Star    { float x, y, phase, size; };
struct Drop    { float x, y, speed, len, landY; };
struct Splash  { float x, y, age; };

extern Cloud   clouds[9];
extern Bird    birds[10];
extern Car     cars[7];
extern Walker  walkers[8];
extern Player  players[22];
extern float   ballU, ballV, ballFromU, ballFromV, ballProg, ballHold;
extern int     ballHolder, ballTarget;
extern float   ballTravel;
extern Hooper  hoopers[4];
extern float   hoopBallPhase;
extern Star    stars[240];
extern Drop    drops[1400];
extern Splash  splashes[160];

// ---- function prototypes ----
float clampf(float v, float a, float b);
float lerpf(float a, float b, float t);
float frand();
float frandR(float a, float b);
float hash2(int a, int b);
void Tc(float r, float g, float b, float a = 1.0f);
void Rc(float r, float g, float b, float a = 1.0f);
void vcol(const float* c, bool tinted, float a = 1.0f);
void rect(float x, float y, float w, float h);
void rectGrad(float x, float y, float w, float h, const float* top, const float* bot, bool tinted);
void rectGradT(float x, float y, float w, float h, float tr, float tg, float tb, float br, float bg, float bb);
void disc(float cx, float cy, float r, int seg = 28);
void ellipseFill(float cx, float cy, float rx, float ry, int seg = 28);
void ellipseLine(float cx, float cy, float rx, float ry, int seg = 28);
void line(float x1, float y1, float x2, float y2, float w = 1.0f);
void thick(float x1, float y1, float x2, float y2, float w);
void tri(float x1, float y1, float x2, float y2, float x3, float y3);
void glowSpot(float x, float y, float r, float cr, float cg, float cb, float a);
void computeLighting();
void initClouds();
void spawnBird(Bird& b, bool anywhere);
void initBirds();
void spawnCar(Car& c, bool anywhere);
void initCars();
void initWalkers();
void initPlayers();
void initHoopers();
void initStars();
void initRain();
void updateDayNight(float dt);
void updateClouds(float dt);
void updateBirds(float dt);
void updateVehicles(float dt);
void updateWalkers(float dt);
void fieldPt(float u, float v, float& x, float& y);
void updateFootball(float dt);
void updateBasketball(float dt);
void makeBolt();
void updateRain(float dt);
void updateLamps(float dt);
void updateAll(float dt);
void drawSky();
void celestialPos(bool sun, float& x, float& y, bool& vis, float& u);
void drawSun();
void drawMoon();
void drawStars();
void cloudShape(float x, float y, float s);
void drawClouds();
void drawPalm(float x, float y, float h, float s, float seed);
void drawTree(float x, float y, float h, float s, float seed);
void drawBush(float x, float y, float r, float seed, int flower);
void drawTrees();
void drawGround();
void drawRoad();
void drawCar(const Car& c);
void drawCars();
void drawLamp(float x, float y, float s);
void drawStreetLights();
void drawBirds();
void drawRain();
void drawLightning();
void drawText(float x, float y, void* font, const char* s);
const char* timeLabel();
void drawInfoPanel();
void drawTower(float x, float y, float w, float h, float r, float g, float b, int rows, int cols, int seed, bool glass, bool balcony);
void drawResidentialBuildings();
void drawMainBuilding();
void sphereBand(float cx, float cy, float r, float yA, float yB, float a, bool lit);
void drawSphericalBuilding();
void drawPaths();
void drawGreenRoofBuilding();
void drawSpectatorGallery();
void drawCampusRoadSide();
void uvLine(float u1, float v1, float u2, float v2, float w);
void uvArc(float cu, float cv, float ru, float rv, float a0, float a1);
void drawGoal(float u, float v, float w, float h);
void drawFootballField();
void drawPerson(float x, float y, float s, float dir, float phase, float r, float g, float b, float sr, float sg, float sb, bool running);
void drawFootballPlayers();
void drawWalkers();
void drawFloodlight(float x, float y, float h);
void drawHoop(float x, float y, float dir);
void drawBasketballCourt();

#endif // CAMPUS_H
