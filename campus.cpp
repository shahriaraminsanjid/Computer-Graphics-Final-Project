// campus.cpp - buildings, football field, basketball court, people
#include "campus.h"

//  BACKGROUND TOWERS / RESIDENTIAL BUILDINGS

// FUNCTION ID: UTIL-DRAWTOWER | SUPPORT FUNCTION
void drawTower(float x, float y, float w, float h, float r, float g, float b,
                      int rows, int cols, int seed, bool glass, bool balcony) {
    Tc(r, g, b); rect(x, y, w, h);
    Tc(r * 0.80f, g * 0.80f, b * 0.82f); rect(x + w * 0.84f, y, w * 0.16f, h);
    float cw = w / cols, rh = h / rows;
    for (int rr = 0; rr < rows; rr++) for (int cc = 0; cc < cols; cc++) {
        float wx = x + cc * cw + cw * 0.2f, wy = y + rr * rh + rh * 0.28f, ww = cw * 0.6f, wh = rh * 0.5f;
        if (glass) Tc(0.25f, 0.38f, 0.56f); else Tc(0.28f, 0.34f, 0.42f);
        rect(wx, wy, ww, wh);
        if (hash2(seed + rr * 31, cc * 17 + seed) < 0.55f && glowAmt > 0.03f) { Rc(1.0f, 0.84f, 0.45f, glowAmt * 0.9f); rect(wx, wy, ww, wh); }
    }
    if (balcony) { Tc(r * 0.6f, g * 0.6f, b * 0.6f); for (int rr = 0; rr < rows; rr++) rect(x, y + rr * rh + rh * 0.22f, w, 2); }
    Tc(r * 0.65f, g * 0.65f, b * 0.68f); rect(x - 2, y + h, w + 4, 4);
    Tc(0.5f, 0.5f, 0.52f); rect(x + w * 0.2f, y + h + 4, w * 0.18f, 7);
    Tc(0.4f, 0.4f, 0.42f); line(x + w * 0.7f, y + h + 4, x + w * 0.7f, y + h + 24, 1);
}
// FUNCTION ID: OBJ-07 | OBJECT: Residential buildings
void drawResidentialBuildings() {
    for (int i = 0; i < 16; i++) {
        float x = 1150 + i * 30, h = 110 + hash2(i, 9) * 120;
        drawTower(x, 470 - 140, 34, h + 140, 0.74f, 0.75f, 0.78f, (int)(h / 16), 2, i + 100, false, false);
    }
    for (int i = 0; i < 9; i++) {
        float x = 200 + i * 28, h = 130 + hash2(i, 4) * 90;
        drawTower(x, 470, 30, h, 0.72f, 0.74f, 0.78f, (int)(h / 16), 2, i + 300, false, false);
    }
    drawTower(-5, 470, 235, 265, 0.22f, 0.33f, 0.50f, 13, 8, 11, true, false);
    drawTower(262, 470, 100, 212, 0.80f, 0.80f, 0.78f, 14, 5, 21, false, true);
    drawTower(355, 470, 115, 150, 0.86f, 0.84f, 0.79f, 10, 6, 31, false, true);
    drawTower(1014, 400, 123, 340, 0.90f, 0.80f, 0.70f, 21, 5, 41, false, true);
    Tc(0.85f, 0.50f, 0.35f); rect(1014, 400, 8, 340);
    drawTower(1137, 340, 150, 280, 0.78f, 0.74f, 0.70f, 17, 7, 51, false, true);
    drawTower(1215, 340, 120, 340, 0.87f, 0.86f, 0.82f, 20, 5, 61, false, true);
    drawTower(1273, 330, 165, 310, 0.91f, 0.90f, 0.86f, 18, 6, 71, false, true);
    drawTower(1370, 330, 100, 250, 0.84f, 0.82f, 0.79f, 15, 4, 81, false, true);
    drawTower(1448, 320, 152, 292, 0.62f, 0.27f, 0.22f, 17, 5, 91, false, true);
    Tc(0.90f, 0.88f, 0.85f); for (int i = 0; i < 6; i++) rect(1448 + i * 26, 320, 3, 292);
}
//  MAIN ACADEMIC BUILDING

// FUNCTION ID: OBJ-09 | OBJECT: Main academic building
void drawMainBuilding() {
    const float yb = 490, yt = 745;
    // dark glass tower behind on the right + rooftop details
    rectGradT(955, yb, 45, 315, 0.20f, 0.25f, 0.34f, 0.12f, 0.16f, 0.24f);
    Tc(0.32f, 0.38f, 0.48f); for (float y = yb + 10; y < yb + 300; y += 14) rect(960, y, 35, 3);
    // main white facade
    Tc(0.90f, 0.91f, 0.92f); rect(520, yb, 458, yt - yb);
    const int floors = 8; float fh = (yt - yb) / floors;
    for (int f = 0; f < floors; f++) {
        float y = yb + f * fh, gx = 590, gw = 385;
        rectGradT(gx, y + 7, gw, fh - 13, 0.38f, 0.55f, 0.74f, 0.18f, 0.32f, 0.50f);   // blue glass band
        Tc(0.90f, 0.92f, 0.94f); for (float x = gx + 36; x < gx + gw; x += 36) rect(x, y + 7, 2, fh - 13);
        if (glowAmt > 0.02f) {
            for (int c = 0; c < 10; c++) if (hash2(f * 13 + 5, c * 7 + 1) < 0.62f) {
                Rc(1.0f, 0.86f, 0.50f, glowAmt * 0.85f); rect(gx + c * 36 + 3, y + 9, 31, fh - 17); }
        }
        Tc(0.97f, 0.97f, 0.96f); rect(520, y, 458, 6);                                  // concrete slab
        Rc(0, 0, 0, 0.16f); rect(gx, y + fh - 8, gw, 3);                               // shadow under slab
    }
    Tc(0.97f, 0.97f, 0.96f); rect(520, yt, 458, 6);
    // roof-garden terrace (floor 4)
    float ty = yb + 4 * fh;
    Tc(0.95f, 0.95f, 0.94f); rect(505, ty - 3, 483, 10);
    Rc(0, 0, 0, 0.2f); rect(505, ty - 7, 483, 4);
    static const float tp[] = {620, 672, 738, 855, 910, 962};
    for (int i = 0; i < 6; i++) {
        Tc(0.33f, 0.24f, 0.14f); rect(tp[i] - 1.5f, ty + 7, 3, 10);
        Tc(0.15f, 0.45f, 0.17f); disc(tp[i], ty + 20, 9, 12);
    }
    for (float x = 590; x < 975; x += 22) { Tc(0.15f, 0.42f, 0.18f); disc(x, ty + 9, 5, 8); }
    // left reflective glass tower (protruding)
    rectGradT(462, yb, 86, yt - yb + 10, 0.30f, 0.48f, 0.70f, 0.12f, 0.25f, 0.42f);
    Tc(0.58f, 0.74f, 0.88f, 0.55f);
    glLineWidth(1);
    glBegin(GL_LINES);
    for (float y = yb; y < yt + 10; y += 16) { glVertex2f(462, y); glVertex2f(548, y); }
    for (float x = 462; x <= 548; x += 14)   { glVertex2f(x, yb); glVertex2f(x, yt + 10); }
    glEnd();
    if (glowAmt > 0.02f) for (int r = 0; r < 16; r++) for (int c = 0; c < 6; c++)
        if (hash2(r * 3 + 1, c * 5 + 2) < 0.5f) { Rc(1.0f, 0.85f, 0.5f, glowAmt * 0.7f); rect(463 + c * 14, yb + r * 16 + 2, 12, 12); }
    Tc(0.85f, 0.92f, 0.98f, 0.7f); rect(462, yb, 3, yt - yb + 10);
    // rooftop: red pergolas, machinery, antenna
    Tc(0.72f, 0.14f, 0.17f);
    rect(585, yt + 6, 190, 5); rect(585, yt + 17, 190, 4);
    for (float x = 585; x <= 775; x += 24) rect(x, yt + 6, 3, 15);
    for (float x = 590; x < 770; x += 12) rect(x, yt + 21, 6, 2);
    rect(850, yt + 6, 95, 4); rect(850, yt + 24, 95, 5);
    rect(850, yt + 6, 4, 23); rect(941, yt + 6, 4, 23);
    Tc(0.55f, 0.57f, 0.60f); rect(790, yt + 6, 40, 12); rect(520, yt + 6, 50, 10);
    Tc(0.35f, 0.37f, 0.40f); line(730, yt + 6, 730, yt + 62, 2);
    // base: hedges and white tent canopy
    Tc(0.10f, 0.32f, 0.14f); rect(520, yb - 6, 458, 12);
    Tc(0.93f, 0.94f, 0.95f); ellipseFill(465, 478, 95, 14, 30);
    Tc(0.78f, 0.80f, 0.84f); ellipseLine(465, 478, 95, 14, 30);
}

//  SPHERICAL GLASS BUILDING

// FUNCTION ID: UTIL-SPHEREBAND | SUPPORT FUNCTION
void sphereBand(float cx, float cy, float r, float yA, float yB, float a, bool lit) {
    // horizontal glass band clipped to the sphere, bowed downward (view from above)
    float hw = std::min(sqrtf(std::max(0.0f, r * r - (yA - cy) * (yA - cy))), sqrtf(std::max(0.0f, r * r - (yB - cy) * (yB - cy))));
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= 24; i++) {
        float t = -1 + 2.0f * i / 24, x = cx + t * hw, bow = 0.10f * hw * (1 - t * t);
        if (lit) glColor4f(1.0f, 0.85f, 0.5f, a * glowAmt);
        else Tc(0.26f + 0.1f * (1 - t * t), 0.44f + 0.08f * (1 - t * t), 0.62f, a);
        glVertex2f(x, yA - bow); glVertex2f(x, yB - bow);
    }
    glEnd();
}
// FUNCTION ID: OBJ-10 | OBJECT: Spherical glass building
void drawSphericalBuilding() {
    const float cx = 201, cy = 504, r = 173;
    // pedestal rings under the sphere
    Tc(0.60f, 0.63f, 0.68f); ellipseFill(cx, 338, 112, 16, 30);
    Tc(0.40f, 0.42f, 0.48f); ellipseFill(cx, 328, 86, 12, 30);
    // sphere body: shaded fan with an off-centre highlight
    glBegin(GL_TRIANGLE_FAN);
    Tc(0.86f, 0.90f, 0.96f); glVertex2f(cx - 45, cy + 55);
    for (int i = 0; i <= 56; i++) {
        float a = 2 * PI * i / 56;
        float sh = 0.5f + 0.5f * (-cosf(a) * 0.6f + sinf(a) * 0.8f);
        Tc(lerpf(0.34f, 0.66f, sh), lerpf(0.39f, 0.72f, sh), lerpf(0.50f, 0.82f, sh));
        glVertex2f(cx + cosf(a) * r, cy + sinf(a) * r);
    }
    glEnd();
    // meridians
    Tc(0.28f, 0.33f, 0.42f, 0.55f); glLineWidth(1);
    for (int k = 1; k < 12; k++) { float a = PI * k / 12; ellipseLine(cx, cy, r * sinf(a), r, 50); }
    // latitude rings, bowed
    for (int j = -7; j <= 7; j++) {
        float y = cy + r * sinf(j * PI / 17.0f), hw = r * cosf(j * PI / 17.0f);
        glBegin(GL_LINE_STRIP);
        for (int i = 0; i <= 20; i++) { float t = -1 + 2.0f * i / 20; glVertex2f(cx + t * hw, y - 0.10f * hw * (1 - t * t)); }
        glEnd();
    }
    // blue glass bands around the equator
    static const float bands[4][2] = {{48, 36}, {8, -14}, {-26, -44}, {-58, -72}};
    for (int i = 0; i < 4; i++) {
        sphereBand(cx, cy, r, cy + bands[i][0], cy + bands[i][1], 0.88f, false);
        if (glowAmt > 0.03f) sphereBand(cx, cy, r, cy + bands[i][0], cy + bands[i][1], 0.75f, true);
        Tc(0.82f, 0.86f, 0.90f); // frame lines
    }
    // specular highlight
    glowSpot(cx - 60, cy + 70, 70, 1, 1, 1, 0.22f * (1 - nightness));
    // lower ring floors (stacked discs of the pedestal in front of the sphere)
    Tc(0.78f, 0.80f, 0.84f); ellipseFill(cx, 352, 128, 14, 30);
    Tc(0.35f, 0.40f, 0.50f); ellipseFill(cx, 346, 120, 8, 30);
    Tc(0.80f, 0.82f, 0.86f); ellipseFill(cx, 335, 90, 11, 30);
    Tc(0.25f, 0.28f, 0.34f); ellipseFill(cx, 326, 60, 8, 30);
    Tc(0.70f, 0.72f, 0.76f); ellipseFill(cx, 318, 55, 7, 30);
}


//  GREEN-ROOF HALL, SPECTATOR GALLERY, SMALL STRUCTURES, PATHS

// FUNCTION ID: OBJ-11 | OBJECT: Campus pathways
void drawPaths() {
    Tc(0.74f, 0.70f, 0.64f);
    thick(223, 182, 369, 320, 30); thick(369, 320, 462, 370, 30); thick(462, 370, 534, 423, 28);
    thick(10, 80, 223, 182, 26);
    Tc(0.60f, 0.57f, 0.52f);  line(215, 195, 361, 333, 1);   // edge line
    // walkway lights strip on the sphere side
    Tc(0.85f, 0.82f, 0.76f); for (int i = 0; i < 8; i++) thick(260 + i * 28, 232 + i * 26, 262 + i * 28, 236 + i * 26, 4);
}
// FUNCTION ID: OBJ-12 | OBJECT: Green-roof building and small structures
void drawGreenRoofBuilding() {
    const float A[2] = {224, 53}, B[2] = {471, 421}, C[2] = {748, 412}, D[2] = {622, 92};
    // white parapet on the field side
    Tc(0.92f, 0.94f, 0.95f); thick(C[0] + 6, C[1], D[0] + 6, D[1], 14);
    // roof
    glBegin(GL_QUADS);
    Tc(0.50f, 0.68f, 0.54f); glVertex2f(A[0], A[1]); glVertex2f(D[0], D[1]);
    Tc(0.60f, 0.76f, 0.62f); glVertex2f(C[0], C[1]); glVertex2f(B[0], B[1]);
    glEnd();
    // corrugated ribs
    Tc(0.38f, 0.56f, 0.42f); glLineWidth(1); glBegin(GL_LINES);
    for (int i = 1; i < 22; i++) {
        float s = i / 22.0f;
        glVertex2f(lerpf(A[0], D[0], s), lerpf(A[1], D[1], s)); glVertex2f(lerpf(B[0], C[0], s), lerpf(B[1], C[1], s));
    }
    glEnd();
    // cross gutters (step between the roof levels)
    Tc(0.90f, 0.93f, 0.94f);
    for (int k = 0; k < 2; k++) { float t = k == 0 ? 0.52f : 0.80f;
        thick(lerpf(A[0], B[0], t), lerpf(A[1], B[1], t), lerpf(D[0], C[0], t), lerpf(D[1], C[1], t), 8); }
    Tc(0.45f, 0.62f, 0.50f); thick(A[0] + 20, A[1] + 28, B[0] + 15, B[1] - 5, 3);
    // solar panels and water tanks
    Tc(0.15f, 0.22f, 0.40f);
    glBegin(GL_QUADS); for (int i = 0; i < 3; i++) { float ox = 560 + i * 52; glVertex2f(ox, 418); glVertex2f(ox + 44, 418); glVertex2f(ox + 54, 452); glVertex2f(ox + 10, 452); } glEnd();
    Tc(0.35f, 0.45f, 0.65f); for (int i = 0; i < 3; i++) { float ox = 560 + i * 52; line(ox + 5, 435, ox + 49, 435, 1); }
    Tc(0.92f, 0.94f, 0.95f); rect(690, 428, 45, 24); rect(745, 424, 20, 26);
    Tc(0.70f, 0.72f, 0.76f); for (int i = 0; i < 4; i++) rect(694 + i * 10, 430, 2, 20);
    // fence along the field side
    Tc(0.35f, 0.45f, 0.40f, 0.7f); thick(C[0] + 14, C[1] - 4, D[0] + 14, D[1], 2);
    Tc(0.35f, 0.45f, 0.40f, 0.35f);
    glLineWidth(1); glBegin(GL_LINES);
    for (int i = 0; i <= 30; i++) { float s = i / 30.0f; float x = lerpf(C[0] + 14, D[0] + 14, s), y = lerpf(C[1] - 4, D[1], s); glVertex2f(x, y); glVertex2f(x, y + 14); }
    glEnd();
    // bottom-left brick building with grey roof
    Tc(0.60f, 0.28f, 0.22f); rect(0, 55, 170, 60);
    Tc(0.50f, 0.50f, 0.54f); glBegin(GL_QUADS); glVertex2f(0, 115); glVertex2f(170, 115); glVertex2f(150, 150); glVertex2f(0, 150); glEnd();
    Tc(0.72f, 0.38f, 0.30f); for (int i = 0; i < 4; i++) rect(14 + i * 40, 70, 24, 30);
    Tc(0.35f, 0.5f, 0.62f); for (int i = 0; i < 4; i++) rect(18 + i * 40, 74, 16, 22);
    // bottom-right corrugated shed
    Tc(0.46f, 0.38f, 0.38f); glBegin(GL_QUADS); glVertex2f(1160, 62); glVertex2f(1490, 62); glVertex2f(1478, 105); glVertex2f(1172, 105); glEnd();
    Tc(0.36f, 0.28f, 0.28f); glBegin(GL_LINES); for (int i = 0; i < 30; i++) { glVertex2f(1160 + i * 11, 62); glVertex2f(1172 + i * 10.6f, 105); } glEnd();
}
// FUNCTION ID: OBJ-13 | OBJECT: Spectator gallery
void drawSpectatorGallery() {
    // blue seating terraces
    Tc(0.10f, 0.18f, 0.48f);
    glBegin(GL_QUADS); glVertex2f(1165, 400); glVertex2f(1425, 268); glVertex2f(1445, 230); glVertex2f(1215, 335); glEnd();
    for (int i = 1; i < 6; i++) {
        float t = i / 6.0f; Tc(0.18f, 0.35f, 0.82f);
        thick(lerpf(1170, 1215, t), lerpf(396, 335, t), lerpf(1425, 1440, t), lerpf(268, 232, t), 3);
    }
    // spectators
    for (int i = 0; i < 14; i++) {
        float t = hash2(i, 77), row = hash2(i, 12) * 0.7f + 0.1f;
        float x = lerpf(lerpf(1180, 1228, row), lerpf(1410, 1428, row), t), y = lerpf(lerpf(388, 342, row), lerpf(276, 240, row), t);
        Tc(0.8f, 0.3f + 0.5f * hash2(i, 3), 0.3f); disc(x, y + 5, 3.2f, 8); Tc(0.9f, 0.7f, 0.55f); disc(x, y + 10, 2.2f, 8);
    }
    // white tensile canopies
    for (int i = 0; i < 6; i++) {
        float t = i / 5.0f, cx = lerpf(1195, 1395, t), cy = lerpf(405, 295, t);
        Tc(0.95f, 0.96f, 0.97f); ellipseFill(cx + 10, cy + 8, 70, 24, 26);
        Tc(0.84f, 0.86f, 0.90f); glBegin(GL_TRIANGLES); glVertex2f(cx - 60, cy + 4); glVertex2f(cx + 80, cy + 4); glVertex2f(cx + 10, cy + 34); glEnd();
        Tc(0.76f, 0.78f, 0.83f); line(cx - 55, cy + 6, cx + 10, cy + 31, 1); line(cx + 75, cy + 6, cx + 10, cy + 31, 1);
        Tc(0.55f, 0.57f, 0.62f); line(cx - 60, cy + 4, cx - 60, cy - 22, 2);       // posts
    }
    // railing along the field side
    Tc(0.85f, 0.87f, 0.90f); thick(1160, 395, 1432, 262, 2);
}
// FUNCTION ID: OBJ-14 | OBJECT: Campus roadside
void drawCampusRoadSide() {
    Tc(0.48f, 0.48f, 0.48f);
    glBegin(GL_POLYGON); glVertex2f(1490, 62); glVertex2f(1600, 62); glVertex2f(1600, 340); glVertex2f(1520, 300); glVertex2f(1500, 150); glEnd();
    Tc(0.80f, 0.80f, 0.78f); thick(1490, 62, 1500, 150, 3); thick(1500, 150, 1520, 300, 3);
}

//  FOOTBALL FIELD

// FUNCTION ID: UTIL-UVLINE | SUPPORT FUNCTION
void uvLine(float u1, float v1, float u2, float v2, float w) {
    float x1, y1, x2, y2; fieldPt(u1, v1, x1, y1); fieldPt(u2, v2, x2, y2); line(x1, y1, x2, y2, w);
}
// FUNCTION ID: UTIL-UVARC | SUPPORT FUNCTION
void uvArc(float cu, float cv, float ru, float rv, float a0, float a1) {
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 24; i++) { float a = lerpf(a0, a1, i / 24.0f), x, y; fieldPt(cu + cosf(a) * ru, cv + sinf(a) * rv, x, y); glVertex2f(x, y); }
    glEnd();
}
// FUNCTION ID: UTIL-DRAWGOAL | SUPPORT FUNCTION
void drawGoal(float u, float v, float w, float h) {
    float x, y; fieldPt(u, v, x, y);
    Rc(1, 1, 1, 0.95f); glLineWidth(2);
    glBegin(GL_LINE_STRIP); glVertex2f(x - w, y); glVertex2f(x - w, y + h); glVertex2f(x + w, y + h); glVertex2f(x + w, y); glEnd();
    Rc(1, 1, 1, 0.25f); glLineWidth(1);
    glBegin(GL_LINES); for (int i = 1; i < 8; i++) { float xx = x - w + 2 * w * i / 8; glVertex2f(xx, y); glVertex2f(xx, y + h); }
    for (int i = 1; i < 4; i++) { float yy = y + h * i / 4; glVertex2f(x - w, yy); glVertex2f(x + w, yy); } glEnd();
}
// FUNCTION ID: OBJ-15 | OBJECT: Football field
void drawFootballField() {
    // mowing stripes
    for (int k = 0; k < 12; k++) {
        float v0 = k / 12.0f, v1 = (k + 1) / 12.0f, x, y;
        float cA = (k % 2) ? 0.14f : 0.11f, cB = (k % 2) ? 0.47f : 0.42f, cC = 0.14f;
        glBegin(GL_QUADS);
        float f0 = lerpf(1.0f, 0.78f, v0), f1 = lerpf(1.0f, 0.78f, v1);
        Tc(cA * f0, cB * f0, cC * f0); fieldPt(0, v0, x, y); glVertex2f(x, y); fieldPt(1, v0, x, y); glVertex2f(x, y);
        Tc(cA * f1, cB * f1, cC * f1); fieldPt(1, v1, x, y); glVertex2f(x, y); fieldPt(0, v1, x, y); glVertex2f(x, y);
        glEnd();
    }
    // markings
    Tc(0.95f, 0.97f, 0.95f, 0.9f);
    glLineWidth(2);
    uvLine(0, 0, 1, 0, 2); uvLine(1, 0, 1, 1, 2); uvLine(1, 1, 0, 1, 2); uvLine(0, 1, 0, 0, 2);
    uvLine(0, 0.5f, 1, 0.5f, 2);
    uvArc(0.5f, 0.5f, 0.10f, 0.15f, 0, 2 * PI);
    uvLine(0.22f, 0, 0.22f, 0.17f, 2); uvLine(0.78f, 0, 0.78f, 0.17f, 2); uvLine(0.22f, 0.17f, 0.78f, 0.17f, 2);
    uvLine(0.22f, 1, 0.22f, 0.83f, 2); uvLine(0.78f, 1, 0.78f, 0.83f, 2); uvLine(0.22f, 0.83f, 0.78f, 0.83f, 2);
    uvLine(0.38f, 0, 0.38f, 0.06f, 2); uvLine(0.62f, 0, 0.62f, 0.06f, 2); uvLine(0.38f, 0.06f, 0.62f, 0.06f, 2);
    uvLine(0.38f, 1, 0.38f, 0.94f, 2); uvLine(0.62f, 1, 0.62f, 0.94f, 2); uvLine(0.38f, 0.94f, 0.62f, 0.94f, 2);
    uvArc(0.5f, 0.12f, 0.10f, 0.12f, 0.64f, PI - 0.64f);
    uvArc(0.5f, 0.88f, 0.10f, 0.12f, PI + 0.64f, 2 * PI - 0.64f);
    glPointSize(4); glBegin(GL_POINTS); float sx, sy;
    fieldPt(0.5f, 0.5f, sx, sy); glVertex2f(sx, sy); fieldPt(0.5f, 0.12f, sx, sy); glVertex2f(sx, sy); fieldPt(0.5f, 0.88f, sx, sy); glVertex2f(sx, sy); glEnd();
    // corner flags
    float fx, fy; const float cu[4] = {0, 1, 0, 1}, cv[4] = {0, 0, 1, 1};
    for (int i = 0; i < 4; i++) { fieldPt(cu[i], cv[i], fx, fy); Tc(0.9f, 0.9f, 0.9f); line(fx, fy, fx, fy + 10, 1); Tc(1, 0.8f, 0.1f); tri(fx, fy + 10, fx + 6, fy + 8, fx, fy + 6); }
    drawGoal(0.5f, 1.0f, 15, 11);
    drawGoal(0.5f, 0.0f, 24, 17);
    // wet-grass darkening
    if (rainAmt > 0.01f) { glBegin(GL_POLYGON); Rc(0.0f, 0.05f, 0.05f, 0.18f * rainAmt);
        float x, y; fieldPt(0, 0, x, y); glVertex2f(x, y); fieldPt(1, 0, x, y); glVertex2f(x, y); fieldPt(1, 1, x, y); glVertex2f(x, y); fieldPt(0, 1, x, y); glVertex2f(x, y); glEnd(); }
}

//  PEOPLE

// FUNCTION ID: UTIL-DRAWPERSON | SUPPORT FUNCTION
void drawPerson(float x, float y, float s, float dir, float phase, float r, float g, float b,
                       float sr, float sg, float sb, bool running) {
    float sw = sinf(phase) * (running ? 0.9f : 0.6f), h = 30 * s;
    Rc(0, 0, 0, 0.22f); ellipseFill(x, y, h * 0.32f, h * 0.08f, 12);
    glLineWidth(std::max(1.0f, 2.0f * s));
    Tc(sr * 0.5f, sg * 0.5f, sb * 0.5f);
    glBegin(GL_LINES);
    glVertex2f(x, y + h * 0.42f); glVertex2f(x + sw * h * 0.22f * dir, y);
    glVertex2f(x, y + h * 0.42f); glVertex2f(x - sw * h * 0.22f * dir, y);
    glEnd();
    Tc(r, g, b); rect(x - h * 0.13f, y + h * 0.42f, h * 0.26f, h * 0.30f);
    Tc(sr, sg, sb); rect(x - h * 0.13f, y + h * 0.38f, h * 0.26f, h * 0.08f);
    Tc(r * 0.8f, g * 0.8f, b * 0.8f); glBegin(GL_LINES);
    glVertex2f(x, y + h * 0.68f); glVertex2f(x - sw * h * 0.2f * dir, y + h * 0.46f);
    glVertex2f(x, y + h * 0.68f); glVertex2f(x + sw * h * 0.2f * dir, y + h * 0.46f);
    glEnd();
    Tc(0.85f, 0.65f, 0.50f); disc(x, y + h * 0.82f, h * 0.11f, 10);
    Tc(0.1f, 0.08f, 0.06f);  rect(x - h * 0.1f, y + h * 0.86f, h * 0.2f, h * 0.06f);
}
// FUNCTION ID: OBJ-16 | OBJECT: Football players and ball
void drawFootballPlayers() {
    int order[22]; for (int i = 0; i < 22; i++) order[i] = i;
    std::sort(order, order + 22, [](int a, int b) { return players[a].v > players[b].v; });
    float bx, by; fieldPt(ballU, ballV, bx, by);
    float ballLift = (ballProg < 1.0f) ? sinf(PI * ballProg) * 26.0f : 0.0f;
    bool ballDrawn = false;
    for (int k = 0; k < 22; k++) {
        int i = order[k]; const Player& p = players[i];
        if (!ballDrawn && ballV >= p.v) {
            float bs = 0.55f + 0.45f * (1 - ballV);
            Rc(0, 0, 0, 0.3f); ellipseFill(bx, by - 1, 4 * bs, 1.5f * bs, 10);
            Tc(0.98f, 0.98f, 0.98f); disc(bx, by + 3 * bs + ballLift, 3.6f * bs, 12);
            Tc(0.1f, 0.1f, 0.1f); disc(bx, by + 3 * bs + ballLift, 1.5f * bs, 6);
            ballDrawn = true;
        }
        float x, y; fieldPt(p.u, p.v, x, y);
        float s = 0.55f + 0.5f * (1 - p.v);
        float dirx = (p.tu >= p.u) ? 1.0f : -1.0f;
        if (p.team == 0) drawPerson(x, y, s, dirx, p.phase, 0.12f, 0.30f, 0.88f, 0.1f, 0.1f, 0.3f, true);
        else             drawPerson(x, y, s, dirx, p.phase, 0.95f, 0.95f, 0.95f, 0.15f, 0.15f, 0.2f, true);
    }
    if (!ballDrawn) {
        float bs = 0.55f + 0.45f * (1 - ballV);
        Tc(0.98f, 0.98f, 0.98f); disc(bx, by + 3 * bs + ballLift, 3.6f * bs, 12);
        Tc(0.1f, 0.1f, 0.1f);    disc(bx, by + 3 * bs + ballLift, 1.5f * bs, 6);
    }
}
// FUNCTION ID: OBJ-18 | OBJECT: Pedestrians
void drawWalkers() {
    for (int i = 0; i < 8; i++) {
        const Walker& w = walkers[i];
        float dir = w.dir > 0 ? 1.0f : -1.0f;
        drawPerson(w.x, w.y, w.scale, dir, w.phase, w.r, w.g, w.b, 0.15f, 0.18f, 0.3f, false);
    }
    // a few spectators / students standing near the right-hand road
    for (int i = 0; i < 5; i++) drawPerson(1535 + i * 11, 100 + (i % 2) * 6.0f, 0.55f, 1, 0.0f, 0.3f + 0.12f * i, 0.4f, 0.75f - 0.1f * i, 0.2f, 0.2f, 0.25f, false);
}

//  COURT (futsal + basketball), FLOODLIGHTS, FENCES

// FUNCTION ID: OBJ-19 | OBJECT: Floodlights
void drawFloodlight(float x, float y, float h) {
    Tc(0.55f, 0.57f, 0.60f); rect(x - 1.5f, y, 3, h);
    Tc(0.30f, 0.32f, 0.35f); rect(x - 9, y + h, 18, 5);
    Rc(1.0f, 0.97f, 0.8f, 0.2f + 0.8f * lampLevel); rect(x - 7, y + h + 1, 14, 3);
    glowSpot(x, y + h + 3, 55, 1.0f, 0.97f, 0.75f, 0.60f * lampLevel);
    if (lampLevel > 0.05f) {
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glBegin(GL_TRIANGLES); glColor4f(1, 0.97f, 0.8f, 0.15f * lampLevel); glVertex2f(x, y + h);
        glColor4f(1, 0.97f, 0.8f, 0.0f); glVertex2f(x - 50, y - 25); glVertex2f(x + 50, y - 25); glEnd();
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }
}
// FUNCTION ID: UTIL-DRAWHOOP | SUPPORT FUNCTION
void drawHoop(float x, float y, float dir) {
    Tc(0.35f, 0.35f, 0.38f); rect(x - 1.5f, y, 3, 32);
    Tc(0.92f, 0.92f, 0.95f); rect(x + dir * 2 - 1, y + 26, 2, 16);
    Tc(0.9f, 0.3f, 0.1f); glLineWidth(2); line(x + dir * 2, y + 28, x + dir * 10, y + 28, 2);
    Tc(0.95f, 0.95f, 0.95f, 0.7f); glLineWidth(1); glBegin(GL_LINES);
    for (int i = 0; i < 4; i++) { glVertex2f(x + dir * (3 + i * 2), y + 28); glVertex2f(x + dir * (4 + i * 1.5f), y + 21); } glEnd();
}
// FUNCTION ID: OBJ-17 | OBJECT: Basketball court and players
void drawBasketballCourt() {
    // court surface (teal futsal area + peach basketball area)
    Tc(0.18f, 0.66f, 0.70f); glBegin(GL_POLYGON); glVertex2f(790, 467); glVertex2f(1092, 467); glVertex2f(1112, 390); glVertex2f(772, 390); glEnd();
    Tc(0.86f, 0.62f, 0.50f); glBegin(GL_POLYGON); glVertex2f(1018, 464); glVertex2f(1092, 464); glVertex2f(1107, 394); glVertex2f(1008, 394); glEnd();
    Tc(0.18f, 0.66f, 0.70f, 0.0f);
    // court lines
    Tc(0.95f, 0.97f, 0.97f, 0.9f); glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP); glVertex2f(795, 463); glVertex2f(1090, 463); glVertex2f(1106, 394); glVertex2f(776, 394); glEnd();
    line(930, 463, 934, 394, 1.5f);
    ellipseLine(932, 428, 34, 11, 26);
    glBegin(GL_LINE_STRIP); glVertex2f(800, 445); glVertex2f(826, 445); glVertex2f(826, 410); glVertex2f(796, 410); glEnd();     // futsal box
    glBegin(GL_LINE_STRIP); glVertex2f(1010, 440); glVertex2f(1030, 440); glVertex2f(1032, 412); glVertex2f(1010, 412); glEnd();  // basketball key
    glBegin(GL_LINE_STRIP); glVertex2f(1092, 440); glVertex2f(1072, 440); glVertex2f(1075, 412); glVertex2f(1095, 412); glEnd();
    ellipseLine(1035, 428, 12, 8, 16);
    // hoops (poles with backboards)
    drawHoop(1008, 420, 1.0f); drawHoop(1100, 420, -1.0f);
    // futsal goals
    Rc(1, 1, 1, 0.9f); glLineWidth(2);
    glBegin(GL_LINE_STRIP); glVertex2f(796, 418); glVertex2f(796, 436); glVertex2f(786, 440); glEnd();
    // wet court shine
    if (rainAmt > 0.01f) { Rc(0.8f, 0.9f, 1.0f, 0.12f * rainAmt); ellipseFill(930, 428, 120, 18, 24); }
    // basketball players
    for (int i = 0; i < 4; i++) {
        const Hooper& h = hoopers[i];
        float dir = (h.tx >= h.x) ? 1.0f : -1.0f;
        if (h.team == 0) drawPerson(h.x, h.y, 0.55f, dir, h.phase, 0.95f, 0.75f, 0.15f, 0.1f, 0.1f, 0.2f, true);
        else             drawPerson(h.x, h.y, 0.55f, dir, h.phase, 0.9f, 0.2f, 0.25f, 0.1f, 0.1f, 0.2f, true);
    }
    float bxx = hoopers[0].x + 5, byy = hoopers[0].y + 8 + fabsf(sinf(hoopBallPhase)) * 9;
    Tc(0.95f, 0.45f, 0.1f); disc(bxx, byy, 2.8f, 10); Tc(0.2f, 0.1f, 0.05f); line(bxx - 2.8f, byy, bxx + 2.8f, byy, 1);
    // chain-link fence (front and sides)
    Tc(0.75f, 0.82f, 0.85f, 0.45f); glLineWidth(1); glBegin(GL_LINES);
    for (float x = 772; x <= 1112; x += 9) { glVertex2f(x, 372); glVertex2f(x + (x - 940) * 0.02f, 392); }
    for (float y = 374; y <= 390; y += 5) { glVertex2f(772, y); glVertex2f(1112, y); }
    glEnd();
    Tc(0.85f, 0.88f, 0.9f, 0.8f); line(772, 392, 1112, 392, 2);
    // floodlights
    drawFloodlight(880, 468, 70); drawFloodlight(975, 468, 70); drawFloodlight(1128, 462, 60); drawFloodlight(780, 468, 60);
}

