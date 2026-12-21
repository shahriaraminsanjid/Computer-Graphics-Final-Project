// main.cpp - globals, helpers, lighting model, display, input, main()
#include "campus.h"

int   winW = 1280, winH = 800;
float timeOfDay = 8.0f;
bool  autoCycle = true, paused = false, footballOn = true, birdsOn = true;
bool  vehiclesOn = true, rainy = false, panelOn = true;
int   lightMode = 0;
int   rainLevel = 2;
float rainAmt = 0.0f;
float animSpeed = 1.0f, animTime = 0.0f;
float lampLevel = 0.0f;
int   lastMs = 0;

// lighting results (recomputed every frame by computeLighting())
float light = 1.0f, glowAmt = 0.0f, nightness = 0.0f;
float amb[3] = {1, 1, 1};
float skyTop[3], skyBot[3];

// lightning
float flashAmt = 0.0f, lightningTimer = 5.0f, secondFlashT = -1.0f;
float boltX[16], boltY[16]; int boltN = 0;


//  Small math / random helpers

// FUNCTION ID: UTIL-CLAMPF | SUPPORT FUNCTION
float clampf(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }
// FUNCTION ID: UTIL-LERPF | SUPPORT FUNCTION
float lerpf(float a, float b, float t) { return a + (b - a) * t; }
// FUNCTION ID: UTIL-FRAND | SUPPORT FUNCTION
float frand() { return rand() / (float)RAND_MAX; }
// FUNCTION ID: UTIL-FRANDR | SUPPORT FUNCTION
float frandR(float a, float b) { return a + (b - a) * frand(); }
// FUNCTION ID: UTIL-HASH2 | SUPPORT FUNCTION
float hash2(int a, int b) {
    unsigned h = (unsigned)a * 374761393u + (unsigned)b * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return ((h ^ (h >> 16)) & 0xFFFF) / 65535.0f;
}

//  Colour helpers: Tc() applies the ambient light tint, Rc() is raw (self-lit)

// FUNCTION ID: UTIL-TC | SUPPORT FUNCTION
void Tc(float r, float g, float b, float a) { glColor4f(r * amb[0], g * amb[1], b * amb[2], a); }
// FUNCTION ID: UTIL-RC | SUPPORT FUNCTION
void Rc(float r, float g, float b, float a) { glColor4f(r, g, b, a); }
// FUNCTION ID: UTIL-VCOL | SUPPORT FUNCTION
void vcol(const float* c, bool tinted, float a) {
    if (tinted) glColor4f(c[0] * amb[0], c[1] * amb[1], c[2] * amb[2], a);
    else        glColor4f(c[0], c[1], c[2], a);
}

//  Drawing primitives

// FUNCTION ID: UTIL-RECT | SUPPORT FUNCTION
void rect(float x, float y, float w, float h) {
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}
// FUNCTION ID: UTIL-RECTGRAD | SUPPORT FUNCTION
void rectGrad(float x, float y, float w, float h, const float* top, const float* bot, bool tinted) {
    glBegin(GL_QUADS);
    vcol(bot, tinted); glVertex2f(x, y); glVertex2f(x + w, y);
    vcol(top, tinted); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}
// FUNCTION ID: UTIL-RECTGRADT | SUPPORT FUNCTION
void rectGradT(float x, float y, float w, float h,
                      float tr, float tg, float tb, float br, float bg, float bb) {
    float t[3] = {tr, tg, tb}, b[3] = {br, bg, bb};
    rectGrad(x, y, w, h, t, b, true);
}
// FUNCTION ID: UTIL-DISC | SUPPORT FUNCTION
void disc(float cx, float cy, float r, int seg) {
    glBegin(GL_TRIANGLE_FAN); glVertex2f(cx, cy);
    for (int i = 0; i <= seg; i++) { float a = 2 * PI * i / seg; glVertex2f(cx + cosf(a) * r, cy + sinf(a) * r); }
    glEnd();
}
// FUNCTION ID: UTIL-ELLIPSEFILL | SUPPORT FUNCTION
void ellipseFill(float cx, float cy, float rx, float ry, int seg) {
    glBegin(GL_TRIANGLE_FAN); glVertex2f(cx, cy);
    for (int i = 0; i <= seg; i++) { float a = 2 * PI * i / seg; glVertex2f(cx + cosf(a) * rx, cy + sinf(a) * ry); }
    glEnd();
}
// FUNCTION ID: UTIL-ELLIPSELINE | SUPPORT FUNCTION
void ellipseLine(float cx, float cy, float rx, float ry, int seg) {
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < seg; i++) { float a = 2 * PI * i / seg; glVertex2f(cx + cosf(a) * rx, cy + sinf(a) * ry); }
    glEnd();
}
// FUNCTION ID: UTIL-LINE | SUPPORT FUNCTION
void line(float x1, float y1, float x2, float y2, float w) {
    glLineWidth(w); glBegin(GL_LINES); glVertex2f(x1, y1); glVertex2f(x2, y2); glEnd();
}
// FUNCTION ID: UTIL-THICK | SUPPORT FUNCTION
void thick(float x1, float y1, float x2, float y2, float w) {
    float dx = x2 - x1, dy = y2 - y1, len = sqrtf(dx * dx + dy * dy);
    if (len < 0.001f) return;
    float nx = -dy / len * w * 0.5f, ny = dx / len * w * 0.5f;
    glBegin(GL_QUADS);
    glVertex2f(x1 + nx, y1 + ny); glVertex2f(x2 + nx, y2 + ny);
    glVertex2f(x2 - nx, y2 - ny); glVertex2f(x1 - nx, y1 - ny);
    glEnd();
}
// FUNCTION ID: UTIL-TRI | SUPPORT FUNCTION
void tri(float x1, float y1, float x2, float y2, float x3, float y3) {
    glBegin(GL_TRIANGLES); glVertex2f(x1, y1); glVertex2f(x2, y2); glVertex2f(x3, y3); glEnd();
}
// FUNCTION ID: UTIL-GLOWSPOT | SUPPORT FUNCTION
void glowSpot(float x, float y, float r, float cr, float cg, float cb, float a) {
    if (a <= 0.003f) return;
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(cr, cg, cb, a); glVertex2f(x, y);
    glColor4f(cr, cg, cb, 0.0f);
    for (int i = 0; i <= 28; i++) { float an = 2 * PI * i / 28; glVertex2f(x + cosf(an) * r, y + sinf(an) * r); }
    glEnd();
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

//  Day / night lighting model (colour interpolation between key frames)

struct SkyKey { float t; float top[3]; float bot[3]; float light; };
static const SkyKey KEYS[] = {
    { 0.0f, {0.02f, 0.03f, 0.10f}, {0.05f, 0.07f, 0.18f}, 0.02f},
    { 5.0f, {0.05f, 0.07f, 0.20f}, {0.20f, 0.20f, 0.38f}, 0.10f},
    { 6.3f, {0.35f, 0.50f, 0.80f}, {1.00f, 0.65f, 0.45f}, 0.55f},   // sunrise
    { 8.0f, {0.45f, 0.70f, 0.95f}, {0.80f, 0.88f, 0.97f}, 0.88f},   // morning
    {12.5f, {0.30f, 0.58f, 0.95f}, {0.70f, 0.85f, 0.98f}, 1.00f},   // noon
    {16.5f, {0.32f, 0.60f, 0.93f}, {0.78f, 0.86f, 0.95f}, 0.95f},   // afternoon
    {18.3f, {0.35f, 0.25f, 0.55f}, {1.00f, 0.50f, 0.20f}, 0.60f},   // sunset
    {19.5f, {0.15f, 0.12f, 0.35f}, {0.75f, 0.35f, 0.30f}, 0.28f},   // dusk
    {21.0f, {0.04f, 0.05f, 0.16f}, {0.10f, 0.10f, 0.28f}, 0.05f},   // night
    {24.0f, {0.02f, 0.03f, 0.10f}, {0.05f, 0.07f, 0.18f}, 0.02f}
};

// FUNCTION ID: UTIL-COMPUTELIGHTING | SUPPORT FUNCTION
void computeLighting() {
    const int n = sizeof(KEYS) / sizeof(KEYS[0]);
    int i = 0;
    while (i < n - 2 && timeOfDay >= KEYS[i + 1].t) i++;
    float f = clampf((timeOfDay - KEYS[i].t) / (KEYS[i + 1].t - KEYS[i].t), 0, 1);
    f = f * f * (3 - 2 * f);
    for (int k = 0; k < 3; k++) {
        skyTop[k] = lerpf(KEYS[i].top[k], KEYS[i + 1].top[k], f);
        skyBot[k] = lerpf(KEYS[i].bot[k], KEYS[i + 1].bot[k], f);
    }
    light = lerpf(KEYS[i].light, KEYS[i + 1].light, f);

    // overcast sky when raining
    float grey = 0.38f * (0.30f + 0.70f * light);
    for (int k = 0; k < 3; k++) {
        float g = grey * (k == 2 ? 1.18f : (k == 1 ? 1.05f : 1.0f));
        skyTop[k] = lerpf(skyTop[k], g * 0.80f, rainAmt * 0.88f);
        skyBot[k] = lerpf(skyBot[k], g * 1.15f, rainAmt * 0.88f);
    }
    // ambient tint: cool & dark at night, warm near sunrise / sunset
    float nt[3] = {0.30f, 0.36f, 0.60f};
    for (int k = 0; k < 3; k++) amb[k] = lerpf(nt[k], 1.0f, light);
    float warm = std::max(std::max(0.0f, 1.0f - fabsf(timeOfDay - 6.3f) / 1.6f),
                          std::max(0.0f, 1.0f - fabsf(timeOfDay - 18.3f) / 1.8f));
    amb[1] *= 1.0f - 0.10f * warm; amb[2] *= 1.0f - 0.28f * warm;
    float rainDark = lerpf(1.0f, 0.74f, rainAmt);
    for (int k = 0; k < 3; k++) amb[k] *= rainDark;

    float effLight = light * (1.0f - 0.45f * rainAmt);
    glowAmt   = clampf((0.55f - effLight) / 0.25f, 0, 1);     // windows / lamps need to be lit
    nightness = clampf((0.35f - light) / 0.30f, 0, 1);         // stars / moon
}

//  SCENE COMPOSITION & DISPLAY

// FUNCTION ID: UTIL-DRAWCAMPUSENVIRONMENT | SUPPORT FUNCTION
static void drawCampusEnvironment() {
    drawSky();
    drawStars();
    drawSun();
    drawMoon();
    drawClouds();
    drawResidentialBuildings();
    drawGround();
    drawMainBuilding();
    drawSphericalBuilding();
    drawPaths();
    drawBasketballCourt();
    drawFootballField();
    drawFootballPlayers();
    drawGreenRoofBuilding();
    drawSpectatorGallery();
    drawCampusRoadSide();
    drawRoad();
    drawTrees();
    drawStreetLights();
    drawCars();
    drawWalkers();
    drawBirds();
    drawRain();
    drawLightning();
}

// FUNCTION ID: UTIL-DISPLAY | SUPPORT FUNCTION
static void display() {
    glViewport(0, 0, winW, winH);
    glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT);
    // letter-boxed viewport keeps the world aspect ratio
    float asp = WORLD_W / WORLD_H; int vw = winW, vh = (int)(winW / asp);
    if (vh > winH) { vh = winH; vw = (int)(winH * asp); }
    glViewport((winW - vw) / 2, (winH - vh) / 2, vw, vh);
    glMatrixMode(GL_PROJECTION); glLoadIdentity(); gluOrtho2D(0, WORLD_W, 0, WORLD_H);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    drawCampusEnvironment();
    // information panel (pixel-space overlay)
    drawInfoPanel();
    glutSwapBuffers();
}
// FUNCTION ID: UTIL-RESHAPE | SUPPORT FUNCTION
static void reshape(int w, int h) { winW = w; winH = (h == 0) ? 1 : h; glutPostRedisplay(); }


//  INPUT

// ANIMATION FUNCTION ID: ANI-22
static void command(unsigned char k) {
    k = (unsigned char)tolower(k);
    switch (k) {
        case 'd': timeOfDay = 13.0f; autoCycle = false; break;
        case 'n': timeOfDay = 23.0f; autoCycle = false; break;
        case 's': timeOfDay = 6.2f;  autoCycle = false; break;
        case 'e': timeOfDay = 18.3f; autoCycle = false; break;
        case 'r': rainy = true; break;
        case 'c': rainy = false; break;
        case 'f': footballOn = !footballOn; break;
        case 'b': birdsOn = !birdsOn; break;
        case 'v': vehiclesOn = !vehiclesOn; break;
        case 'l': lightMode = (lightMode + 1) % 3; break;
        case 'w': rainLevel = rainLevel % 3 + 1; rainy = true; break;
        case 'q': rainLevel = (rainLevel > 1) ? rainLevel - 1 : 1; break;
        case '1': rainLevel = 1; rainy = true; break;
        case '2': rainLevel = 2; rainy = true; break;
        case '3': rainLevel = 3; rainy = true; break;
        case ' ': paused = !paused; break;
        case 'm': autoCycle = true; break;
        case 'h': panelOn = !panelOn; break;
        case 27:  exit(0);
        default: break;
    }
    computeLighting();
    glutPostRedisplay();
}
// ANIMATION FUNCTION ID: ANI-23
static void keyboard(unsigned char key, int, int) { command(key); }
// ANIMATION FUNCTION ID: ANI-24
static void special(int key, int, int) {
    if (key == GLUT_KEY_UP)   animSpeed = std::min(4.0f, animSpeed * 1.25f);
    if (key == GLUT_KEY_DOWN) animSpeed = std::max(0.1f, animSpeed / 1.25f);
}
// ANIMATION FUNCTION ID: ANI-25
static void mouse(int button, int state, int, int) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) { rainy = !rainy; }
}
// ANIMATION FUNCTION ID: ANI-26
static void menuCB(int value) { command((unsigned char)value); }
// ANIMATION FUNCTION ID: ANI-27
static void buildMenu() {
    int rainMenu = glutCreateMenu(menuCB);
    glutAddMenuEntry("Light rain", '1'); glutAddMenuEntry("Moderate rain", '2'); glutAddMenuEntry("Heavy rain", '3');
    int main = glutCreateMenu(menuCB); (void)main;
    glutAddMenuEntry("Day mode (D)", 'd');       glutAddMenuEntry("Night mode (N)", 'n');
    glutAddMenuEntry("Sunrise (S)", 's');        glutAddMenuEntry("Sunset (E)", 'e');
    glutAddMenuEntry("Auto day-night cycle (M)", 'm');
    glutAddMenuEntry("Rainy weather (R)", 'r');  glutAddMenuEntry("Clear weather (C)", 'c');
    glutAddSubMenu("Rain intensity", rainMenu);
    glutAddMenuEntry("Toggle football (F)", 'f'); glutAddMenuEntry("Toggle birds (B)", 'b');
    glutAddMenuEntry("Toggle vehicles (V)", 'v'); glutAddMenuEntry("Streetlights auto/on/off (L)", 'l');
    glutAddMenuEntry("Pause / Resume (SPACE)", ' '); glutAddMenuEntry("Show / hide panel (H)", 'h');
    glutAddMenuEntry("Exit (ESC)", 27);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
}


//  TIMER LOOP + MAIN

// ANIMATION FUNCTION ID: ANI-28
static void timerCB(int) {
    int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = (now - lastMs) / 1000.0f; lastMs = now;
    if (dt > 0.05f) dt = 0.05f;
    updateAll(dt);
    glutPostRedisplay();
    glutTimerFunc(16, timerCB, 0);
}
// FUNCTION ID: UTIL-MAIN | SUPPORT FUNCTION
int main(int argc, char** argv) {
    srand((unsigned)time(NULL));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("AIUB Campus - 2D Animated Environment (OpenGL / GLUT)");
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH); glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    glEnable(GL_POINT_SMOOTH); glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
    initClouds(); initBirds(); initCars(); initWalkers(); initPlayers(); initHoopers(); initStars(); initRain();
    computeLighting();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special);
    glutMouseFunc(mouse);
    buildMenu();
    lastMs = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(16, timerCB, 0);
    glutMainLoop();
    return 0;
}

