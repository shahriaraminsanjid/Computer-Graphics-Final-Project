// environment.cpp - sky, sun/moon, clouds, vegetation, ground, road, cars, street lights, birds, rain, lightning, info panel
#include "campus.h"

//  SKY, CELESTIAL BODIES, CLOUDS

// FUNCTION ID: OBJ-01 | OBJECT: Sky
void drawSky() {
    rectGrad(0, 0, WORLD_W, WORLD_H, skyTop, skyBot, false);
    // soft glow along the horizon at sunrise / sunset
    float warm = std::max(std::max(0.0f, 1.0f - fabsf(timeOfDay - 6.3f) / 1.6f),
                          std::max(0.0f, 1.0f - fabsf(timeOfDay - 18.3f) / 1.8f));
    glowSpot(timeOfDay < 12 ? 1450.0f : 150.0f, 650, 700, 1.0f, 0.55f, 0.25f, 0.45f * warm * (1 - rainAmt));
}
// FUNCTION ID: UTIL-CELESTIALPOS | SUPPORT FUNCTION
void celestialPos(bool sun, float& x, float& y, bool& vis, float& u) {
    float tt = timeOfDay;
    if (sun) u = (tt - 5.5f) / 13.0f;
    else { if (tt < 12) tt += 24; u = (tt - 17.5f) / 13.0f; }
    vis = (u > 0.0f && u < 1.0f);
    x = 1500.0f - u * 1400.0f; y = 640.0f + sinf(PI * u) * 360.0f;
}
// FUNCTION ID: OBJ-02 | OBJECT: Sun
void drawSun() {
    float x, y, u; bool vis; celestialPos(true, x, y, vis, u);
    if (!vis) return;
    float elev = sinf(PI * u), k = clampf(elev * 2.2f, 0, 1), a = 1.0f - 0.92f * rainAmt;
    float r = lerpf(1.0f, 1.0f, k), g = lerpf(0.45f, 0.95f, k), b = lerpf(0.15f, 0.72f, k);
    glowSpot(x, y, 260, r, g, b, 0.40f * a);
    glowSpot(x, y, 120, r, g, b, 0.55f * a);
    Rc(r, g, b, a); disc(x, y, 42, 40);
    // slow rotating rays
    Rc(r, g, b, 0.35f * a); glLineWidth(2);
    glBegin(GL_LINES);
    for (int i = 0; i < 16; i++) { float an = 2 * PI * i / 16 + animTime * 0.15f;
        glVertex2f(x + cosf(an) * 52, y + sinf(an) * 52); glVertex2f(x + cosf(an) * (68 + 8 * sinf(animTime * 2 + i)), y + sinf(an) * (68 + 8 * sinf(animTime * 2 + i))); }
    glEnd();
}
// FUNCTION ID: OBJ-03 | OBJECT: Moon
void drawMoon() {
    float x, y, u; bool vis; celestialPos(false, x, y, vis, u);
    if (!vis) return;
    float a = clampf((0.6f - light) / 0.4f, 0, 1) * (1.0f - 0.9f * rainAmt);
    if (a <= 0.01f) return;
    glowSpot(x, y, 170, 0.6f, 0.7f, 1.0f, 0.30f * a);
    Rc(0.93f, 0.94f, 0.86f, a); disc(x, y, 34, 40);
    Rc(0.72f, 0.74f, 0.70f, 0.55f * a);
    disc(x - 10, y + 8, 7, 14); disc(x + 11, y - 6, 9, 14); disc(x + 2, y + 17, 4.5f, 12); disc(x - 14, y - 12, 4, 12);
    // crescent shade
    Rc(skyTop[0] * 0.5f + skyBot[0] * 0.5f, skyTop[1] * 0.5f + skyBot[1] * 0.5f, skyTop[2] * 0.5f + skyBot[2] * 0.5f, 0.0f);
}
// FUNCTION ID: OBJ-04 | OBJECT: Stars
void drawStars() {
    float a = nightness * (1.0f - rainAmt);
    if (a <= 0.01f) return;
    for (int i = 0; i < 240; i++) {
        float tw = 0.55f + 0.45f * sinf(animTime * 2.5f + stars[i].phase);
        glPointSize(stars[i].size);
        glBegin(GL_POINTS); Rc(1.0f, 1.0f, 0.92f, a * tw); glVertex2f(stars[i].x, stars[i].y); glEnd();
    }
}
// FUNCTION ID: UTIL-CLOUDSHAPE | SUPPORT FUNCTION
void cloudShape(float x, float y, float s) {
    static const float P[][3] = {{-70, 0, 34}, {-35, 14, 44}, {10, 20, 50}, {55, 8, 42}, {88, -4, 32}, {0, -2, 48}, {-40, -6, 36}, {45, -6, 36}};
    for (int i = 0; i < 8; i++) disc(x + P[i][0] * s, y + P[i][1] * s, P[i][2] * s, 22);
}
// FUNCTION ID: OBJ-05 | OBJECT: Clouds
void drawClouds() {
    float dark = rainAmt;
    for (int i = 0; i < 9; i++) {
        float shade = lerpf(1.0f, 0.38f, dark);
        float a = lerpf(0.80f, 0.95f, dark);
        Tc(shade * 0.98f, shade * 0.98f, shade, a);
        cloudShape(clouds[i].x, clouds[i].y, clouds[i].s * (1.0f + 0.3f * dark));
        Tc(shade * 0.80f, shade * 0.82f, shade * 0.88f, a * 0.6f);              // underside shadow
        ellipseFill(clouds[i].x + 10 * clouds[i].s, clouds[i].y - 22 * clouds[i].s, 90 * clouds[i].s, 14 * clouds[i].s, 22);
    }
    if (rainAmt > 0.01f) { // dark overcast layer across the top of the sky
        glBegin(GL_QUADS);
        Rc(0.12f, 0.13f, 0.17f, 0.0f);                   glVertex2f(0, 600); glVertex2f(1600, 600);
        Rc(0.10f, 0.11f, 0.15f, 0.55f * rainAmt);         glVertex2f(1600, 1000); glVertex2f(0, 1000);
        glEnd();
    }
}

//  VEGETATION

// FUNCTION ID: UTIL-DRAWPALM | SUPPORT FUNCTION
void drawPalm(float x, float y, float h, float s, float seed) {
    float sw = sinf(animTime * 1.4f + seed) * 4.0f * s;
    float topx = x + sw + 6 * s * cosf(seed), topy = y + h;
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= 8; i++) {
        float t = i / 8.0f, cx = lerpf(x, topx, t * t), cy = y + h * t, w = lerpf(4.5f, 2.6f, t) * s;
        Tc(0.40f + 0.06f * (i % 2), 0.30f, 0.20f); glVertex2f(cx - w, cy); glVertex2f(cx + w, cy);
    }
    glEnd();
    for (int k = 0; k < 9; k++) {
        float a = PI * 0.08f + k * (PI * 0.84f / 8.0f) + 0.07f * sinf(animTime * 2.0f + seed + k);
        float L = h * (0.62f + 0.16f * hash2(k, (int)seed * 7)), droop = 0.62f, wid = h * 0.055f;
        glBegin(GL_TRIANGLE_STRIP);
        for (int i = 0; i <= 8; i++) {
            float t = i / 8.0f;
            float px = topx + cosf(a) * L * t, py = topy + sinf(a) * L * t * 0.75f - droop * L * t * t;
            float w = wid * (1.0f - t) + 0.4f;
            if (k % 2) Tc(0.10f, 0.42f, 0.14f); else Tc(0.16f, 0.52f, 0.18f);
            glVertex2f(px, py + w); glVertex2f(px, py - w);
        }
        glEnd();
    }
}
// FUNCTION ID: UTIL-DRAWTREE | SUPPORT FUNCTION
void drawTree(float x, float y, float h, float s, float seed) {
    static const float P[][3] = {{-0.38f, 0.00f, 0.34f}, {0.38f, 0.02f, 0.33f}, {0.0f, 0.12f, 0.42f}, {-0.22f, 0.36f, 0.31f}, {0.24f, 0.34f, 0.31f}, {0.0f, 0.52f, 0.28f}};
    float sw = sinf(animTime * 1.2f + seed) * 3.0f * s;
    Tc(0.33f, 0.24f, 0.14f); rect(x - 3 * s, y, 6 * s, h * 0.55f);
    float R = h * 0.5f, cy = y + h * 0.5f;
    for (int i = 0; i < 6; i++) {
        float off = sw * (0.4f + P[i][1] * 1.5f);
        Tc(0.10f, 0.34f, 0.13f); disc(x + P[i][0] * R + off, cy + P[i][1] * R, P[i][2] * R, 20);
    }
    for (int i = 0; i < 6; i++) {
        float off = sw * (0.4f + P[i][1] * 1.5f);
        Tc(0.20f, 0.50f, 0.20f, 0.9f); disc(x + P[i][0] * R * 0.9f - R * 0.08f + off, cy + P[i][1] * R + R * 0.08f, P[i][2] * R * 0.62f, 16);
    }
}
// FUNCTION ID: UTIL-DRAWBUSH | SUPPORT FUNCTION
void drawBush(float x, float y, float r, float seed, int flower) {
    float sw = sinf(animTime * 1.8f + seed) * 1.5f;
    Tc(0.12f, 0.36f, 0.14f); disc(x - r * 0.6f, y + r * 0.5f, r * 0.7f, 14); disc(x + r * 0.6f + sw, y + r * 0.5f, r * 0.7f, 14); disc(x + sw * 0.5f, y + r * 0.85f, r * 0.8f, 14);
    Tc(0.22f, 0.52f, 0.22f, 0.85f); disc(x - r * 0.2f, y + r * 1.0f, r * 0.45f, 12);
    if (flower) {
        for (int i = 0; i < 14; i++) {
            float fx = x + (hash2((int)seed + i, 3) - 0.5f) * r * 2.0f, fy = y + r * (0.4f + hash2(i, (int)seed) * 0.9f);
            if (flower == 1) Tc(0.85f, 0.25f, 0.60f); else Tc(0.98f, 0.80f, 0.20f);
            disc(fx + sw * 0.5f, fy, r * 0.14f, 8);
        }
    }
}
// FUNCTION ID: OBJ-06 | OBJECT: Trees and vegetation
void drawTrees() {
    // dense belt of trees behind the court and around the sphere
    for (int i = 0; i < 9; i++) drawBush(520 + i * 29, 394, 16, (float)i, 0);
    for (int i = 0; i < 4; i++) drawBush(1112 + i * 18, 395 + i * 6, 15, 20.0f + i, 1);
    drawTree(430, 360, 70, 1.0f, 1.0f); drawTree(500, 350, 80, 1.0f, 2.0f); drawTree(380, 315, 62, 1.0f, 3.0f);
    drawTree(50, 300, 70, 1.0f, 4.0f);  drawTree(100, 240, 66, 1.0f, 5.0f); drawTree(300, 235, 70, 1.0f, 6.0f);
    drawTree(170, 190, 62, 1.0f, 7.0f); drawTree(30, 140, 72, 1.0f, 8.0f);
    drawPalm(130, 300, 60, 1.0f, 1.0f); drawPalm(215, 285, 56, 1.0f, 2.0f); drawPalm(290, 280, 64, 1.0f, 3.0f);
    drawPalm(320, 250, 58, 1.0f, 4.0f); drawPalm(250, 210, 52, 1.0f, 5.0f); drawPalm(105, 195, 50, 1.0f, 6.0f);
    // right side flowering bushes and trees beside the gallery
    drawBush(1395, 150, 34, 31, 1); drawBush(1440, 105, 32, 32, 1); drawBush(1385, 205, 26, 33, 1);
    drawBush(1500, 130, 24, 34, 2); drawBush(1130, 340, 24, 35, 1);
    drawTree(1460, 240, 70, 1.0f, 9.0f); drawTree(1560, 300, 80, 1.0f, 10.0f); drawTree(1535, 190, 68, 1.0f, 11.0f);
    drawTree(1170, 440, 66, 1.0f, 12.0f); drawTree(1230, 390, 56, 1.0f, 13.0f);
    // front palms and garden (in front of the football ground)
    for (int i = 0; i < 12; i++) {
        float x = 480 + i * 58 + (hash2(i, 2) - 0.5f) * 20;
        drawPalm(x, 64 + hash2(i, 5) * 8, 70 + hash2(i, 1) * 34, 1.0f + hash2(i, 4) * 0.3f, (float)i * 1.7f);
    }
    for (int i = 0; i < 16; i++) drawBush(470 + i * 45, 62, 17, 40.0f + i, (i % 5 == 0) ? 2 : 0);
}
// FUNCTION ID: OBJ-08 | OBJECT: Campus ground
void drawGround() {
    float t[3] = {0.20f, 0.38f, 0.18f}, b[3] = {0.10f, 0.26f, 0.12f};
    glBegin(GL_POLYGON);
    vcol(b, true); glVertex2f(0, 0); glVertex2f(1600, 0); glVertex2f(1600, 330);
    vcol(t, true); glVertex2f(1280, 380); glVertex2f(1180, 470); glVertex2f(1000, 492); glVertex2f(0, 492);
    glEnd();
}

//  ROAD, CARS, STREET LIGHTS

// FUNCTION ID: OBJ-20 | OBJECT: Road
void drawRoad() {
    Tc(0.64f, 0.62f, 0.58f); rect(0, 50, 1600, 12);
    Tc(0.82f, 0.82f, 0.80f); rect(0, 60, 1600, 3);
    float g = lerpf(0.30f, 0.16f, rainAmt);
    Tc(g, g, g * 1.06f); rect(0, 0, 1600, 50);
    Tc(0.92f, 0.92f, 0.80f); for (float x = 10; x < 1600; x += 80) rect(x, 24, 44, 3);
    Tc(0.85f, 0.85f, 0.85f); rect(0, 47, 1600, 2); rect(0, 2, 1600, 2);
    if (rainAmt > 0.01f) {
        glBegin(GL_QUADS);
        Rc(skyBot[0], skyBot[1], skyBot[2], 0.0f);  glVertex2f(0, 0); glVertex2f(1600, 0);
        Rc(skyBot[0], skyBot[1], skyBot[2], 0.30f * rainAmt); glVertex2f(1600, 50); glVertex2f(0, 50);
        glEnd();
        for (int i = 0; i < 9; i++) {
            float px = 100 + i * 180 + hash2(i, 3) * 60, py = 8 + hash2(i, 8) * 34;
            Rc(skyBot[0] * 1.2f, skyBot[1] * 1.2f, skyBot[2] * 1.25f, 0.45f * rainAmt); ellipseFill(px, py, 34 + hash2(i, 1) * 18, 4.5f, 18);
        }
    }
}
// FUNCTION ID: UTIL-DRAWCAR | SUPPORT FUNCTION
void drawCar(const Car& c) {
    float dir = (c.lane == 0) ? 1.0f : -1.0f;
    float y = (c.lane == 0) ? 4.0f : 26.0f;
    glPushMatrix(); glTranslatef(c.x, y, 0); glScalef(dir, 1, 1);
    Rc(0, 0, 0, 0.28f); ellipseFill(0, 2, c.type ? 60.0f : 42.0f, 4, 16);
    if (c.type == 0) {
        Tc(c.r, c.g, c.b);
        glBegin(GL_POLYGON);
        glVertex2f(-38, 7); glVertex2f(-38, 16); glVertex2f(-30, 19); glVertex2f(-16, 21); glVertex2f(-9, 33);
        glVertex2f(17, 33); glVertex2f(27, 21); glVertex2f(37, 18); glVertex2f(38, 7);
        glEnd();
        Tc(c.r * 0.7f, c.g * 0.7f, c.b * 0.7f); rect(-38, 7, 76, 4);
        Tc(0.55f, 0.78f, 0.92f);
        glBegin(GL_POLYGON); glVertex2f(-7, 22); glVertex2f(-11, 31); glVertex2f(0, 31); glVertex2f(0, 22); glEnd();
        glBegin(GL_POLYGON); glVertex2f(3, 22); glVertex2f(3, 31); glVertex2f(15, 31); glVertex2f(23, 22); glEnd();
    } else {
        Tc(c.r, c.g, c.b); rect(-60, 7, 120, 30);
        Tc(0.95f, 0.95f, 0.95f); rect(-60, 7, 120, 7);
        Tc(0.55f, 0.78f, 0.92f); for (int i = 0; i < 6; i++) rect(-54 + i * 17, 21, 13, 12);
        rect(46, 16, 12, 18);
    }
    float wx[2] = {c.type ? -38.0f : -23.0f, c.type ? 38.0f : 23.0f};
    for (int i = 0; i < 2; i++) {
        Tc(0.07f, 0.07f, 0.08f); disc(wx[i], 7, 7.5f, 18);
        Tc(0.62f, 0.64f, 0.68f); disc(wx[i], 7, 3.8f, 12);
        glLineWidth(1.5f); Tc(0.25f, 0.25f, 0.28f); glBegin(GL_LINES);
        for (int k = 0; k < 4; k++) { float a = c.wheel + k * PI / 2; glVertex2f(wx[i], 7); glVertex2f(wx[i] + cosf(a) * 3.8f, 7 + sinf(a) * 3.8f); }
        glEnd();
    }
    float hx = c.type ? 60.0f : 38.0f, hy = c.type ? 20.0f : 13.0f;
    Rc(1.0f, 0.95f, 0.7f); rect(hx - 3, hy, 3, 4);
    Rc(0.9f, 0.1f, 0.1f);  rect(-hx, hy, 3, 4);
    if (lampLevel > 0.05f) {
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glBegin(GL_TRIANGLES); glColor4f(1, 0.95f, 0.7f, 0.35f * lampLevel); glVertex2f(hx, hy + 2);
        glColor4f(1, 0.95f, 0.7f, 0.0f); glVertex2f(hx + 85, hy - 10); glVertex2f(hx + 85, hy + 20); glEnd();
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glowSpot(hx, hy + 2, 18, 1, 0.95f, 0.7f, 0.7f * lampLevel);
    }
    glPopMatrix();
}
// FUNCTION ID: OBJ-21 | OBJECT: Vehicles
void drawCars() {
    for (int lane = 1; lane >= 0; lane--) for (int i = 0; i < 7; i++) if (cars[i].lane == lane) drawCar(cars[i]);
}
// FUNCTION ID: UTIL-DRAWLAMP | SUPPORT FUNCTION
void drawLamp(float x, float y, float s) {
    Tc(0.30f, 0.32f, 0.36f); rect(x - 2 * s, y, 4 * s, 95 * s);
    thick(x, y + 95 * s, x + 20 * s, y + 99 * s, 3 * s);
    Tc(0.22f, 0.24f, 0.28f); rect(x + 12 * s, y + 93 * s, 16 * s, 5 * s);
    Rc(1.0f, 0.93f, 0.65f, 0.25f + 0.75f * lampLevel); rect(x + 13 * s, y + 91 * s, 14 * s, 3 * s);
    glowSpot(x + 20 * s, y + 92 * s, 80 * s, 1.0f, 0.88f, 0.55f, 0.65f * lampLevel);
    if (lampLevel > 0.05f) {
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glBegin(GL_TRIANGLES); glColor4f(1, 0.9f, 0.6f, 0.17f * lampLevel); glVertex2f(x + 20 * s, y + 91 * s);
        glColor4f(1, 0.9f, 0.6f, 0.0f); glVertex2f(x - 30 * s, y - 5); glVertex2f(x + 70 * s, y - 5); glEnd();
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        if (rainAmt > 0.1f && y < 80) {
            glBegin(GL_QUADS); Rc(1, 0.9f, 0.6f, 0.30f * lampLevel * rainAmt); glVertex2f(x + 12, y - 2); glVertex2f(x + 28, y - 2);
            Rc(1, 0.9f, 0.6f, 0.0f); glVertex2f(x + 34, 1); glVertex2f(x + 6, 1); glEnd();
        }
    }
}
// FUNCTION ID: OBJ-22 | OBJECT: Streetlights
void drawStreetLights() {
    static const float SL[][3] = {{90, 62, 1.0f}, {300, 62, 1.0f}, {1170, 62, 1.0f}, {1400, 62, 1.0f}, {1560, 62, 1.0f},
                                  {370, 328, 0.7f}, {248, 240, 0.7f}, {500, 415, 0.6f}};
    for (int i = 0; i < 8; i++) drawLamp(SL[i][0], SL[i][1], SL[i][2]);
}

//  BIRDS, RAIN, LIGHTNING

// FUNCTION ID: OBJ-23 | OBJECT: Birds
void drawBirds() {
    if (!birdsOn) return;
    float a = clampf(light * 1.6f, 0, 1) * (1.0f - 0.6f * rainAmt);
    if (a < 0.05f) return;
    for (int i = 0; i < 10; i++) {
        const Bird& b = birds[i]; if (!b.active) continue;
        float s = b.size * 11.0f, f = sinf(b.phase);
        glPushMatrix(); glTranslatef(b.x, b.y, 0); glScalef(b.dir, 1, 1);
        Tc(0.10f, 0.10f, 0.13f, a);
        ellipseFill(0, 0, s * 0.8f, s * 0.28f, 10);
        tri(s * 0.7f, 0, s * 1.15f, s * 0.12f, s * 0.7f, s * 0.2f);
        glBegin(GL_TRIANGLES);
        glVertex2f(-s * 0.1f, s * 0.1f); glVertex2f(s * 0.45f, s * 0.1f); glVertex2f(-s * 0.35f, s * (0.2f + 1.4f * f));
        glVertex2f(-s * 0.1f, -s * 0.02f); glVertex2f(s * 0.45f, -s * 0.02f); glVertex2f(-s * 0.4f, s * (-0.1f + 1.1f * f) - s * 0.5f * (1 - f));
        glEnd();
        glPopMatrix();
    }
}
// FUNCTION ID: OBJ-24 | OBJECT: Rain
void drawRain() {
    if (rainAmt < 0.01f) return;
    // grey mist over the whole scene
    Rc(0.45f, 0.50f, 0.58f, 0.14f * rainAmt); rect(0, 0, WORLD_W, WORLD_H);
    int active = 400 * rainLevel;
    float wind = 120.0f + 50.0f * rainLevel;
    glLineWidth(1.2f);
    glBegin(GL_LINES);
    for (int i = 0; i < active; i++) {
        const Drop& d = drops[i];
        float k = d.len / d.speed;
        Rc(0.75f, 0.82f, 0.95f, (0.28f + 0.10f * rainLevel) * rainAmt);
        glVertex2f(d.x, d.y); glVertex2f(d.x + wind * k, d.y + d.speed * k);
    }
    glEnd();
    glPointSize(2.0f); glBegin(GL_POINTS);
    for (int i = 0; i < active; i += 2) { Rc(0.9f, 0.95f, 1.0f, 0.5f * rainAmt); glVertex2f(drops[i].x, drops[i].y); }
    glEnd();

    glLineWidth(1);
    for (int s = 0; s < 160; s++) if (splashes[s].age < 0.4f) {
        float t = splashes[s].age / 0.4f;
        Rc(0.85f, 0.92f, 1.0f, (1 - t) * 0.6f * rainAmt); ellipseLine(splashes[s].x, splashes[s].y, 2 + 9 * t, 1 + 3 * t, 10);
    }
}
// FUNCTION ID: OBJ-25 | OBJECT: Lightning
void drawLightning() {
    if (flashAmt > 0.30f && boltN > 1) {
        glLineWidth(5); glBegin(GL_LINE_STRIP); Rc(0.55f, 0.65f, 1.0f, 0.55f * flashAmt); for (int i = 0; i < boltN; i++) glVertex2f(boltX[i], boltY[i]); glEnd();
        glLineWidth(2); glBegin(GL_LINE_STRIP); Rc(1, 1, 1, flashAmt); for (int i = 0; i < boltN; i++) glVertex2f(boltX[i], boltY[i]); glEnd();
        glLineWidth(1.5f); glBegin(GL_LINE_STRIP); Rc(1, 1, 1, flashAmt * 0.8f);       // side branch
        glVertex2f(boltX[6], boltY[6]); glVertex2f(boltX[6] + 40, boltY[6] - 40); glVertex2f(boltX[6] + 25, boltY[6] - 85); glEnd();
    }
    if (flashAmt > 0.0f) { Rc(0.85f, 0.9f, 1.0f, 0.55f * flashAmt); rect(0, 0, WORLD_W, WORLD_H); }
}

//  INFORMATION PANEL (drawn in pixel space)

// FUNCTION ID: UTIL-DRAWTEXT | SUPPORT FUNCTION
void drawText(float x, float y, void* font, const char* s) {
    glRasterPos2f(x, y); for (; *s; s++) glutBitmapCharacter(font, *s);
}
// FUNCTION ID: UTIL-TIMELABEL | SUPPORT FUNCTION
const char* timeLabel() {
    float t = timeOfDay;
    if (t < 5.0f)  return "Night";
    if (t < 7.0f)  return "Sunrise";
    if (t < 12.0f) return "Morning";
    if (t < 16.5f) return "Afternoon";
    if (t < 17.8f) return "Evening";
    if (t < 19.6f) return "Sunset";
    if (t < 21.0f) return "Dusk";
    return "Night";
}
// FUNCTION ID: OBJ-26 | OBJECT: Information panel
void drawInfoPanel() {
    if (!panelOn) return;
    glViewport(0, 0, winW, winH);
    glMatrixMode(GL_PROJECTION); glLoadIdentity(); gluOrtho2D(0, winW, 0, winH);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    float px = 10, pw = 330, ph = 196, py = winH - 10 - ph;
    glBegin(GL_QUADS);
    glColor4f(0.04f, 0.07f, 0.14f, 0.78f); glVertex2f(px, py); glVertex2f(px + pw, py);
    glColor4f(0.08f, 0.14f, 0.26f, 0.78f); glVertex2f(px + pw, py + ph); glVertex2f(px, py + ph);
    glEnd();
    glColor4f(0.35f, 0.75f, 1.0f, 0.9f); glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP); glVertex2f(px, py); glVertex2f(px + pw, py); glVertex2f(px + pw, py + ph); glVertex2f(px, py + ph); glEnd();
    char buf[160]; float y = py + ph - 20;
    glColor3f(1.0f, 0.85f, 0.35f); drawText(px + 10, y, GLUT_BITMAP_HELVETICA_18, "AIUB Campus - 2D Animated Scene"); y -= 20;
    glColor3f(0.9f, 0.95f, 1.0f);
    const char* wx = rainAmt > 0.5f ? (rainLevel == 1 ? "Rainy (light)" : rainLevel == 2 ? "Rainy (moderate)" : "Rainy (heavy)") : "Clear";
    snprintf(buf, sizeof buf, "Weather: %s", wx); drawText(px + 10, y, GLUT_BITMAP_HELVETICA_12, buf); y -= 15;
    int hh = (int)timeOfDay, mm = (int)((timeOfDay - hh) * 60);
    snprintf(buf, sizeof buf, "Time: %02d:%02d  (%s)   Cycle: %s", hh, mm, timeLabel(), autoCycle ? "AUTO" : "MANUAL");
    drawText(px + 10, y, GLUT_BITMAP_HELVETICA_12, buf); y -= 15;
    snprintf(buf, sizeof buf, "%s | Speed x%.2f | Lights: %s", paused ? "PAUSED" : "RUNNING", animSpeed, lightMode == 0 ? "auto" : (lightMode == 1 ? "on" : "off"));
    drawText(px + 10, y, GLUT_BITMAP_HELVETICA_12, buf); y -= 15;
    snprintf(buf, sizeof buf, "Football: %s  Birds: %s  Vehicles: %s", footballOn ? "ON" : "off", birdsOn ? "ON" : "off", vehiclesOn ? "ON" : "off");
    drawText(px + 10, y, GLUT_BITMAP_HELVETICA_12, buf); y -= 18;
    glColor3f(0.65f, 0.80f, 0.95f);
    static const char* help[] = {
        "D/N/S/E  Day / Night / Sunrise / Sunset",
        "R/C Rain/Clear   W/Q Rain intensity +/-",
        "F/B/V Football/Birds/Vehicles   L Lights",
        "M Auto cycle  SPACE Pause  UP/DOWN Speed",
        "Click: weather | Right-click: menu | H Hide"};
    for (int i = 0; i < 5; i++) { drawText(px + 10, y, GLUT_BITMAP_HELVETICA_10, help[i]); y -= 13; }
}
