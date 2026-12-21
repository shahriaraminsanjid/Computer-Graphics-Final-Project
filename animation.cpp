// animation.cpp - entity state, init and update functions
#include "campus.h"

Cloud clouds[9];
Bird birds[10];
Car cars[7];
Walker walkers[8];
Player players[22];
float ballU = 0.5f, ballV = 0.5f, ballFromU, ballFromV, ballProg = 1.0f, ballHold = 0.5f;
int   ballHolder = 0, ballTarget = 0; float ballTravel = 0.3f;
Hooper hoopers[4];
float hoopBallPhase = 0.0f;
Star stars[240];
Drop drops[1400];
Splash splashes[160];


// ANIMATION FUNCTION ID: ANI-01
void initClouds() {
    for (int i = 0; i < 9; i++) { clouds[i].x = frandR(0, 1700); clouds[i].y = frandR(760, 960);
        clouds[i].s = frandR(0.7f, 1.6f); clouds[i].speed = frandR(6, 20); }
}
// ANIMATION FUNCTION ID: ANI-02
void spawnBird(Bird& b, bool anywhere) {
    b.dir = (rand() % 2) ? 1.0f : -1.0f;
    b.x = anywhere ? frandR(100, 1500) : (b.dir > 0 ? -60.0f : 1660.0f);
    b.y = frandR(770, 960); b.speed = frandR(70, 190); b.phase = frandR(0, 6.28f);
    b.size = frandR(0.7f, 1.3f); b.wob = frandR(0, 6.28f); b.active = true; b.respawn = 0;
}
// ANIMATION FUNCTION ID: ANI-03
void initBirds() {
    for (int i = 0; i < 10; i++) { spawnBird(birds[i], true); if (i % 3 == 2) { birds[i].active = false; birds[i].respawn = frandR(1, 6); } }
}
// ANIMATION FUNCTION ID: ANI-04
void spawnCar(Car& c, bool anywhere) {
    static const float pal[][3] = {{0.85f, 0.12f, 0.12f}, {0.12f, 0.35f, 0.85f}, {0.95f, 0.80f, 0.10f},
        {0.10f, 0.65f, 0.35f}, {0.90f, 0.90f, 0.92f}, {0.15f, 0.15f, 0.18f}, {0.95f, 0.45f, 0.10f}, {0.55f, 0.20f, 0.70f}};
    int k = rand() % 8; c.r = pal[k][0]; c.g = pal[k][1]; c.b = pal[k][2];
    c.speed = frandR(80, 230);
    if (!anywhere) c.x = (c.lane == 0) ? frandR(-300, -100) : frandR(1700, 1900);
}
// ANIMATION FUNCTION ID: ANI-05
void initCars() {
    for (int i = 0; i < 7; i++) {
        cars[i].lane = (i % 2); cars[i].type = (i == 3 || i == 6) ? 1 : 0; cars[i].wheel = 0;
        cars[i].x = frandR(0, 1600); spawnCar(cars[i], true);
    }
}
// ANIMATION FUNCTION ID: ANI-06
void initWalkers() {
    for (int i = 0; i < 8; i++) {
        Walker& w = walkers[i];
        w.onPath = (i >= 5); w.phase = frandR(0, 6.28f);
        w.r = frandR(0.2f, 0.95f); w.g = frandR(0.2f, 0.9f); w.b = frandR(0.2f, 0.9f);
        if (w.onPath) { w.t = frandR(0, 1); w.dir = (i % 2) ? 1.0f : -1.0f; w.speed = frandR(0.03f, 0.06f); w.scale = 0.8f; w.x = w.y = 0; }
        else { w.x = frandR(0, 1600); w.y = frandR(52, 58); w.dir = (i % 2) ? 1.0f : -1.0f; w.speed = frandR(20, 40); w.scale = 1.0f; w.t = 0; }
    }
}
// ANIMATION FUNCTION ID: ANI-07
void initPlayers() {
    static const float hb[11][2] = {{.5f,.06f},{.15f,.2f},{.38f,.18f},{.62f,.18f},{.85f,.2f},{.15f,.38f},{.38f,.36f},{.62f,.36f},{.85f,.38f},{.38f,.55f},{.62f,.55f}};
    for (int i = 0; i < 11; i++) {
        players[i].team = 0; players[i].hu = hb[i][0]; players[i].hv = hb[i][1];
        players[11 + i].team = 1; players[11 + i].hu = 1.0f - hb[i][0]; players[11 + i].hv = 1.0f - hb[i][1] * 0.95f;
    }
    for (int i = 0; i < 22; i++) {
        players[i].u = players[i].tu = players[i].hu; players[i].v = players[i].tv = players[i].hv;
        players[i].speed = frandR(0.04f, 0.075f); players[i].phase = frandR(0, 6.28f); players[i].moving = true;
    }
    ballHolder = 9; ballTarget = 9; ballProg = 1.0f; ballU = players[9].u; ballV = players[9].v;
}
// ANIMATION FUNCTION ID: ANI-08
void initHoopers() {
    for (int i = 0; i < 4; i++) {
        hoopers[i].x = frandR(1030, 1090); hoopers[i].y = frandR(400, 440);
        hoopers[i].tx = hoopers[i].x; hoopers[i].ty = hoopers[i].y;
        hoopers[i].speed = frandR(25, 45); hoopers[i].phase = frandR(0, 6); hoopers[i].team = i % 2;
    }
}
// ANIMATION FUNCTION ID: ANI-09
void initStars() {
    for (int i = 0; i < 240; i++) { stars[i].x = frandR(0, 1600); stars[i].y = frandR(560, 1000);
        stars[i].phase = frandR(0, 6.28f); stars[i].size = (i % 5 == 0) ? 3.0f : 2.0f; }
}
// ANIMATION FUNCTION ID: ANI-10
void initRain() {
    for (int i = 0; i < 1400; i++) {
        drops[i].x = frandR(-200, 1700); drops[i].y = frandR(0, 1000);
        drops[i].speed = frandR(650, 950); drops[i].len = frandR(10, 22); drops[i].landY = frandR(0, 760);
    }
    for (int i = 0; i < 160; i++) splashes[i].age = 99;
}

//  UPDATE FUNCTIONS

// ANIMATION FUNCTION ID: ANI-11
void updateDayNight(float dt) {
    if (autoCycle) { timeOfDay += dt * 24.0f / CYCLE_SECONDS; if (timeOfDay >= 24.0f) timeOfDay -= 24.0f; }
}
// ANIMATION FUNCTION ID: ANI-12
void updateClouds(float dt) {
    for (int i = 0; i < 9; i++) {
        clouds[i].x += clouds[i].speed * dt * (1.0f + rainAmt);
        if (clouds[i].x > 1800) { clouds[i].x = -260; clouds[i].y = frandR(760, 960); clouds[i].s = frandR(0.7f, 1.6f); }
    }
}
// ANIMATION FUNCTION ID: ANI-13
void updateBirds(float dt) {
    if (!birdsOn) return;
    for (int i = 0; i < 10; i++) {
        Bird& b = birds[i];
        if (!b.active) { b.respawn -= dt; if (b.respawn <= 0) spawnBird(b, false); continue; }
        b.x += b.speed * b.dir * dt; b.phase += dt * (9.0f + b.speed * 0.03f); b.wob += dt * 1.5f;
        b.y += sinf(b.wob) * 14.0f * dt;
        b.y = clampf(b.y, 740, 985);
        if (b.x < -90 || b.x > 1690) { b.active = false; b.respawn = frandR(2, 9); }
    }
}
// ANIMATION FUNCTION ID: ANI-14
void updateVehicles(float dt) {
    if (!vehiclesOn) return;
    for (int i = 0; i < 7; i++) {
        Car& c = cars[i];
        float dir = (c.lane == 0) ? 1.0f : -1.0f;
        c.x += dir * c.speed * dt; c.wheel += dir * c.speed * dt / 7.0f;
        if (c.lane == 0 && c.x > 1750) { c.x = frandR(-300, -120); spawnCar(c, true); }
        if (c.lane == 1 && c.x < -150) { c.x = frandR(1700, 1900); spawnCar(c, true); }
    }
    // keep a safe gap between cars in the same lane (simple following behaviour)
    for (int i = 0; i < 7; i++) for (int j = 0; j < 7; j++) {
        if (i == j || cars[i].lane != cars[j].lane) continue;
        float dir = (cars[i].lane == 0) ? 1.0f : -1.0f;
        float gap = (cars[j].x - cars[i].x) * dir;
        if (gap > 0 && gap < 130 && cars[i].speed > cars[j].speed) cars[i].speed = cars[j].speed;
    }
}
// ANIMATION FUNCTION ID: ANI-15
void updateWalkers(float dt) {
    for (int i = 0; i < 8; i++) {
        Walker& w = walkers[i];
        w.phase += dt * 6.0f;
        if (w.onPath) {
            w.t += w.dir * w.speed * dt;
            if (w.t > 1.0f) { w.t = 1.0f; w.dir = -1.0f; }
            if (w.t < 0.0f) { w.t = 0.0f; w.dir = 1.0f; }
            w.x = lerpf(223, 534, w.t); w.y = lerpf(182, 423, w.t) + 4;
        } else {
            w.x += w.dir * w.speed * dt;
            if (w.x > 1680) w.x = -40;
            if (w.x < -40) w.x = 1680;
        }
    }
}
// FUNCTION ID: UTIL-FIELDPT | SUPPORT FUNCTION
void fieldPt(float u, float v, float& x, float& y) {
    y = lerpf(90, 389, v);
    float xl = lerpf(612, 778, v), xr = lerpf(1351, 1128, v);
    x = lerpf(xl, xr, u);
}
// ANIMATION FUNCTION ID: ANI-16
void updateFootball(float dt) {
    if (!footballOn) return;
    for (int i = 0; i < 22; i++) {
        Player& p = players[i];
        float du = p.tu - p.u, dv = p.tv - p.v, d = sqrtf(du * du + dv * dv);
        if (d < 0.012f) {
            float bu = ballU - p.hu, bv = ballV - p.hv;
            p.tu = clampf(p.hu + bu * 0.35f + frandR(-0.08f, 0.08f), 0.04f, 0.96f);
            p.tv = clampf(p.hv + bv * 0.35f + frandR(-0.08f, 0.08f), 0.04f, 0.96f);
            p.moving = (frand() > 0.15f);
        } else if (p.moving) {
            p.u += du / d * p.speed * dt; p.v += dv / d * p.speed * dt; p.phase += dt * 9.0f;
        }
    }
    // ball: travels from holder to target player, then is dribbled for a moment
    if (ballProg < 1.0f) {
        ballProg += dt / ballTravel;
        if (ballProg >= 1.0f) { ballProg = 1.0f; ballHolder = ballTarget; ballHold = frandR(0.6f, 1.6f); }
        else {
            float tu = players[ballTarget].u, tv = players[ballTarget].v;
            ballU = lerpf(ballFromU, tu, ballProg); ballV = lerpf(ballFromV, tv, ballProg);
        }
    } else {
        ballU = players[ballHolder].u + 0.008f; ballV = players[ballHolder].v - 0.004f;
        ballHold -= dt;
        if (ballHold <= 0) {
            int t = rand() % 22; if (t == ballHolder) t = (t + 1) % 22;
            ballTarget = t; ballFromU = ballU; ballFromV = ballV; ballProg = 0.0f;
            float du = players[t].u - ballU, dv = players[t].v - ballV;
            ballTravel = clampf(sqrtf(du * du + dv * dv) / 0.45f, 0.35f, 1.4f);
        }
    }
}
// ANIMATION FUNCTION ID: ANI-17
void updateBasketball(float dt) {
    if (!footballOn) return;
    for (int i = 0; i < 4; i++) {
        Hooper& h = hoopers[i];
        float dx = h.tx - h.x, dy = h.ty - h.y, d = sqrtf(dx * dx + dy * dy);
        if (d < 2.0f) { h.tx = frandR(1025, 1095); h.ty = frandR(399, 445); }
        else { h.x += dx / d * h.speed * dt; h.y += dy / d * h.speed * dt; h.phase += dt * 8; }
    }
    hoopBallPhase += dt * 7.0f;
}
// ANIMATION FUNCTION ID: ANI-18
void makeBolt() {
    float x = frandR(300, 1500); boltN = 16;
    for (int i = 0; i < boltN; i++) {
        float t = i / (float)(boltN - 1);
        boltY[i] = lerpf(1000, 520, t);
        x += frandR(-45, 45); boltX[i] = x;
    }
}
// ANIMATION FUNCTION ID: ANI-19
void updateRain(float dt) {
    float target = rainy ? 1.0f : 0.0f;
    rainAmt += (target - rainAmt) * clampf(dt * 0.8f, 0, 1);
    if (fabsf(rainAmt - target) < 0.002f) rainAmt = target;

    int active = 400 * rainLevel;
    float wind = 120.0f + 50.0f * rainLevel;
    for (int i = 0; i < 1400; i++) {
        if (i >= active) break;
        Drop& d = drops[i];
        d.y -= d.speed * dt; d.x -= wind * dt;
        if (d.y < d.landY) {
            if (d.landY < 400 && rainAmt > 0.3f) {
                for (int s = 0; s < 160; s++) if (splashes[s].age > 0.4f) { splashes[s].x = d.x; splashes[s].y = d.landY; splashes[s].age = 0; break; }
            }
            d.x = frandR(-100, 1800); d.y = 1000 + frandR(0, 150); d.landY = frandR(0, 760);
        }
    }
    for (int s = 0; s < 160; s++) if (splashes[s].age < 5) splashes[s].age += dt;
    // lightning
    if (rainAmt > 0.6f) {
        lightningTimer -= dt;
        if (lightningTimer <= 0) { flashAmt = 1.0f; secondFlashT = 0.16f; makeBolt(); lightningTimer = frandR(3.0f, 9.0f) / (0.6f + 0.4f * rainLevel); }
    }
    if (secondFlashT > 0) { secondFlashT -= dt; if (secondFlashT <= 0) flashAmt = 0.85f; }
    flashAmt = std::max(0.0f, flashAmt - dt * 3.2f);
}
// ANIMATION FUNCTION ID: ANI-20
void updateLamps(float dt) {
    bool on = (lightMode == 1) || (lightMode == 0 && glowAmt > 0.15f);
    float target = on ? 1.0f : 0.0f;
    lampLevel += (target - lampLevel) * clampf(dt * 3.0f, 0, 1);
}
// ANIMATION FUNCTION ID: ANI-21
void updateAll(float dt) {
    if (!paused) {
        float sdt = dt * animSpeed;
        animTime += sdt;
        updateDayNight(sdt);
        updateClouds(sdt);
        updateBirds(sdt);
        updateVehicles(sdt);
        updateWalkers(sdt);
        updateFootball(sdt);
        updateBasketball(sdt);
        updateRain(sdt);
        computeLighting();
        updateLamps(sdt);
    } else {
        computeLighting();
    }
}
