#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#define PI 3.141516

// ================================================================
//   GLOBAL STATE
// ================================================================

float boatX      = 0.0f;   // Boat horizontal position

float dayNight   = 0.0f;   // 0.0 = full day,  1.0 = full night
int   nightMode  = 0;      // Toggled by pressing N key

float cloudX     = 0.0f;   // Cloud horizontal offset
float waveOffset = 0.0f;   // River wave phase

// Rain
int   rainOn = 1;
float rainX[150], rainY[150];

// River ripples (splash when rain hits water)
float rippleRadius[5], rippleAlpha[5], rippleX[5];
int   rippleActive[5];
float rippleTimer = 0.0f;

// ================================================================
//   INIT HELPERS
// ================================================================

void initRain() {
    for (int i = 0; i < 150; i++) {
        rainX[i] = (float)(rand() % 900) / 100.0f;
        rainY[i] = (float)(rand() % 800) / 100.0f;
    }
}

void initRipples() {
    for (int i = 0; i < 5; i++) {
        rippleRadius[i] = 0.0f;
        rippleAlpha[i]  = 0.0f;
        rippleX[i]      = 1.0f + (float)(rand() % 700) / 100.0f;
        rippleActive[i] = 0;
    }
}

// ================================================================
//   DRAWING HELPERS
// ================================================================

// Filled circle using triangle fan
void drawCircle(float cx, float cy, float r, int segs,
                unsigned char R, unsigned char G, unsigned char B)
{
    glBegin(GL_TRIANGLE_FAN);
        glColor3ub(R, G, B);
        glVertex2f(cx, cy);
        for (int i = 0; i <= segs; i++) {
            float angle = 2.0f * PI * i / segs;
            glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
        }
    glEnd();
}

// Flat elliptical ring — fades as it expands (ripple effect)
void drawRipple(float cx, float cy, float r, float alpha) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glLineWidth(1.2f);
    glBegin(GL_LINE_LOOP);
        glColor4f(0.88f, 0.94f, 1.0f, alpha);
        for (int i = 0; i <= 40; i++) {
            float angle = 2.0f * PI * i / 40;
            glVertex2f(cx + r * cos(angle),
                       cy + r * 0.28f * sin(angle)); // Flat ellipse on water
        }
    glEnd();
    glDisable(GL_BLEND);
}

// ================================================================
//   DISPLAY
// ================================================================

void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    float n = dayNight; // Shorthand — 0 = day, 1 = night

    // ----------------------------------------------------------
    // SKY  —  soft blue (day) → deep indigo (night)
    // ----------------------------------------------------------
    float skyR = (151*(1-n) +  8*n) / 255.0f;
    float skyG = (216*(1-n) +  8*n) / 255.0f;
    float skyB = (232*(1-n) + 35*n) / 255.0f;

    glBegin(GL_QUADS);
        glColor3f(skyR, skyG, skyB);
        glVertex2f(0.0f, 5.0f);
        glVertex2f(0.0f, 8.0f);
        glVertex2f(9.0f, 8.0f);
        glVertex2f(9.0f, 5.0f);
    glEnd();

    // ----------------------------------------------------------
    // STARS  —  fade in as night deepens
    // ----------------------------------------------------------
    if (n > 0.35f) {
        float starAlpha = (n - 0.35f) / 0.65f;
        float stars[20][2] = {
            {0.5f,6.9f},{1.0f,7.8f},{1.5f,7.2f},{1.8f,6.6f},{2.2f,7.6f},
            {2.8f,7.0f},{3.0f,6.8f},{3.5f,7.5f},{4.0f,6.6f},{4.7f,7.7f},
            {5.2f,6.9f},{5.5f,7.9f},{5.8f,7.4f},{6.3f,6.7f},{6.8f,7.8f},
            {7.0f,6.6f},{7.2f,7.1f},{7.6f,7.6f},{8.0f,6.8f},{8.4f,7.3f}
        };
        glPointSize(2.5f);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBegin(GL_POINTS);
            for (int s = 0; s < 20; s++) {
                glColor4f(1.0f, 1.0f, 0.85f, starAlpha);
                glVertex2f(stars[s][0], stars[s][1]);
            }
        glEnd();
        glDisable(GL_BLEND);
    }

    // ----------------------------------------------------------
    // SUN (day)  or  MOON with crescent (night)
    // ----------------------------------------------------------
    if (n < 0.5f) {
        drawCircle(8.1f, 7.4f, 0.35f, 40, 247, 219, 57);
    } else {
        // Full moon disc
        drawCircle(8.1f, 7.4f, 0.30f, 40, 225, 225, 195);
        // Bite out a piece using sky color — creates crescent
        drawCircle(8.32f, 7.5f, 0.21f, 40,
            (unsigned char)(skyR*255),
            (unsigned char)(skyG*255),
            (unsigned char)(skyB*255));
    }

    // ----------------------------------------------------------
    // HILLS  —  darken at night
    // ----------------------------------------------------------
    unsigned char hR = (unsigned char)(16*(1-n) + 3*n);
    unsigned char hG = (unsigned char)(59*(1-n) +12*n);
    unsigned char hB = (unsigned char)(19*(1-n) + 5*n);

    glBegin(GL_TRIANGLES);
        glColor3ub(hR, hG, hB);
        glVertex2f(0.0f, 5.0f);
        glVertex2f(2.5f, 5.9f);
        glVertex2f(5.0f, 5.0f);
    glEnd();
    glBegin(GL_TRIANGLES);
        glColor3ub(hR, hG, hB);
        glVertex2f(2.9f, 5.0f);
        glVertex2f(6.6f, 6.5f);
        glVertex2f(9.0f, 5.0f);
    glEnd();

    // ----------------------------------------------------------
    // CLOUDS  —  two layers drifting at different speeds
    // ----------------------------------------------------------
    unsigned char cR = (unsigned char)(242*(1-n) + 45*n);
    unsigned char cG = (unsigned char)(246*(1-n) + 45*n);
    unsigned char cB = (unsigned char)(247*(1-n) + 55*n);

    // Layer 1 — main cloud cluster
    float cl1[6][3] = {
        {3.3f,7.4f,0.30f},{3.8f,7.5f,0.40f},{4.2f,7.3f,0.37f},
        {4.8f,7.0f,0.30f},{5.2f,7.2f,0.40f},{5.6f,7.2f,0.28f}
    };
    for (int k = 0; k < 6; k++) {
        float cx = cl1[k][0] + cloudX;
        if (cx > 10.5f) cx -= 10.5f; // Wrap to left when off-screen right
        drawCircle(cx, cl1[k][1], cl1[k][2], 30, cR, cG, cB);
    }

    // Layer 2 — second cluster, slower parallax
    float cl2[4][3] = {
        {1.0f,6.8f,0.28f},{1.4f,7.0f,0.35f},
        {1.8f,6.9f,0.30f},{2.2f,6.8f,0.25f}
    };
    for (int k = 0; k < 4; k++) {
        float cx = cl2[k][0] + cloudX * 0.55f;
        if (cx > 10.5f) cx -= 10.5f;
        drawCircle(cx, cl2[k][1], cl2[k][2], 30, cR, cG, cB);
    }

    // ----------------------------------------------------------
    // GRASS  —  gradient, fades darker at night
    // ----------------------------------------------------------
    glBegin(GL_QUADS);
        glColor3ub((unsigned char)(122*(1-n)+18*n),
                   (unsigned char)(176*(1-n)+28*n),
                   (unsigned char)( 77*(1-n)+ 8*n));
        glVertex2f(0.0f, 2.5f);
        glVertex2f(9.0f, 2.5f);

        glColor3ub((unsigned char)(16*(1-n)+2*n),
                   (unsigned char)(59*(1-n)+8*n),
                   (unsigned char)(19*(1-n)+3*n));
        glVertex2f(9.0f, 5.0f);
        glVertex2f(0.0f, 5.0f);
    glEnd();

    // ----------------------------------------------------------
    // RIVER  —  gradient + gentle rolling waves
    // ----------------------------------------------------------
    glBegin(GL_QUADS);
        glColor3ub((unsigned char)( 7*(1-n)+2*n),
                   (unsigned char)(35*(1-n)+8*n),
                   (unsigned char)(120*(1-n)+35*n));
        glVertex2f(0.0f, 0.0f);
        glVertex2f(9.0f, 0.0f);

        glColor3ub((unsigned char)( 4*(1-n)+1*n),
                   (unsigned char)(132*(1-n)+28*n),
                   (unsigned char)(207*(1-n)+55*n));
        glVertex2f(9.0f, 2.5f);
        glVertex2f(0.0f, 2.5f);
    glEnd();

    // Slow rolling wave lines across the river
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glLineWidth(1.2f);
    for (int w = 0; w < 4; w++) {
        float wy = 0.4f + w * 0.5f;
        glBegin(GL_LINE_STRIP);
            for (int x = 0; x <= 90; x++) {
                float wx = x * 0.1f;
                // Small amplitude, slow sine wave
                float wh = 0.025f * sin((wx * 2.5f) + waveOffset + w * 1.2f);
                glColor4f(1.0f, 1.0f, 1.0f, 0.16f);
                glVertex2f(wx, wy + wh);
            }
        glEnd();
    }
    glDisable(GL_BLEND);

    // Rain ripples on river surface
    if (rainOn) {
        for (int i = 0; i < 5; i++) {
            if (rippleActive[i]) {
                drawRipple(rippleX[i],
                           0.4f + (i % 3) * 0.6f,
                           rippleRadius[i],
                           rippleAlpha[i]);
            }
        }
    }

    // ----------------------------------------------------------
    // FENCE
    // ----------------------------------------------------------
    glLineWidth(4.0f);
    glColor3ub(145, 110, 4);
    glBegin(GL_LINES); glVertex2f(0.0f,4.0f); glVertex2f(9.0f,4.0f); glEnd();
    glBegin(GL_LINES); glVertex2f(0.0f,4.1f); glVertex2f(9.0f,4.1f); glEnd();
    glBegin(GL_LINES); glVertex2f(0.0f,4.2f); glVertex2f(9.0f,4.2f); glEnd();
    glBegin(GL_LINES); glVertex2f(0.0f,4.3f); glVertex2f(9.0f,4.3f); glEnd();

    float posts[] = {
        0.2f,0.4f,0.6f,0.8f,
        1.6f,1.8f,2.0f,2.2f,
        4.1f,
        6.4f,6.6f,6.8f,7.0f,7.2f,
        7.4f,7.6f,7.8f,8.0f,8.2f,
        8.4f,8.6f,8.8f
    };
    for (int p = 0; p < 22; p++) {
        glBegin(GL_LINES);
            glVertex2f(posts[p], 3.9f);
            glVertex2f(posts[p], 4.4f);
        glEnd();
    }

    // ----------------------------------------------------------
    // HOUSE 1  (left — green walls, red roof)
    // ----------------------------------------------------------
    glBegin(GL_QUADS);   // Roof left slab
        glColor3ub(158,32,13);
        glVertex2f(2.2f,4.3f); glVertex2f(2.7f,4.8f);
        glVertex2f(2.8f,4.7f); glVertex2f(2.4f,4.3f);
    glEnd();
    glBegin(GL_POLYGON); // Roof main section
        glColor3ub(158,32,13);
        glVertex2f(2.7f,4.8f); glVertex2f(3.6f,4.8f);
        glVertex2f(4.0f,4.3f); glVertex2f(3.0f,4.3f);
    glEnd();
    glBegin(GL_POLYGON); // Wall left
        glColor3ub(52,235,174);
        glVertex2f(2.4f,4.3f); glVertex2f(2.4f,3.6f);
        glVertex2f(3.0f,3.6f); glVertex2f(3.0f,4.3f);
    glEnd();
    glBegin(GL_LINES);   // Wall centre divider
        glColor3ub(19,20,20);
        glVertex2f(3.0f,4.3f); glVertex2f(3.0f,3.5f);
    glEnd();
    glBegin(GL_POLYGON); // Wall right
        glColor3ub(52,235,174);
        glVertex2f(3.9f,4.3f); glVertex2f(3.9f,3.6f);
        glVertex2f(3.0f,3.6f); glVertex2f(3.0f,4.3f);
    glEnd();
    glBegin(GL_QUADS);   // Window
        glColor3ub(158,32,13);
        glVertex2f(2.5f,3.9f); glVertex2f(2.8f,3.9f);
        glVertex2f(2.8f,4.3f); glVertex2f(2.5f,4.3f);
    glEnd();
    glBegin(GL_QUADS);   // Door
        glColor3ub(158,32,13);
        glVertex2f(3.3f,3.6f); glVertex2f(3.6f,3.6f);
        glVertex2f(3.6f,4.0f); glVertex2f(3.3f,4.0f);
    glEnd();
    glBegin(GL_TRIANGLES); // Roof accent triangle
        glColor3ub(52,235,174);
        glVertex2f(2.4f,4.3f); glVertex2f(3.0f,4.3f); glVertex2f(2.8f,4.7f);
    glEnd();
    glBegin(GL_QUADS);   // Base border
        glColor3ub(19,20,20);
        glVertex2f(2.3f,3.6f); glVertex2f(2.3f,3.5f);
        glVertex2f(4.1f,3.5f); glVertex2f(4.1f,3.6f);
    glEnd();

    // Warm yellow window glow at night
    if (n > 0.45f) {
        glBegin(GL_QUADS);
            glColor3ub(255, 210, 60);
            glVertex2f(2.5f,3.9f); glVertex2f(2.8f,3.9f);
            glVertex2f(2.8f,4.3f); glVertex2f(2.5f,4.3f);
        glEnd();
    }

    // ----------------------------------------------------------
    // HOUSE 2  (right — blue walls, dark roof)
    // ----------------------------------------------------------
    glBegin(GL_QUADS);   // Main roof
        glColor3ub(9,16,61);
        glVertex2f(4.0f,4.0f); glVertex2f(5.4f,4.0f);
        glVertex2f(5.8f,4.7f); glVertex2f(4.6f,4.7f);
    glEnd();
    glBegin(GL_QUADS);   // Side roof section
        glColor3ub(9,16,61);
        glVertex2f(5.8f,4.7f); glVertex2f(6.4f,4.0f);
        glVertex2f(6.2f,4.0f); glVertex2f(5.7f,4.5f);
    glEnd();
    glBegin(GL_QUADS);   // Wall left
        glColor3ub(94,104,173);
        glVertex2f(4.2f,4.0f); glVertex2f(4.2f,3.0f);
        glVertex2f(5.4f,3.0f); glVertex2f(5.4f,4.0f);
    glEnd();
    glBegin(GL_LINES);   // Wall divider
        glColor3ub(19,20,20);
        glVertex2f(5.4f,4.0f); glVertex2f(5.4f,3.0f);
    glEnd();
    glBegin(GL_QUADS);   // Wall right
        glColor3ub(94,104,173);
        glVertex2f(5.4f,4.0f); glVertex2f(5.4f,3.0f);
        glVertex2f(6.2f,3.0f); glVertex2f(6.2f,4.0f);
    glEnd();
    glBegin(GL_TRIANGLES); // Roof accent
        glColor3ub(94,104,173);
        glVertex2f(5.7f,4.5f); glVertex2f(5.4f,4.0f); glVertex2f(6.2f,4.0f);
    glEnd();
    glBegin(GL_QUADS);   // Door
        glColor3ub(9,16,61);
        glVertex2f(4.6f,3.0f); glVertex2f(5.0f,3.0f);
        glVertex2f(5.0f,3.5f); glVertex2f(4.6f,3.5f);
    glEnd();
    glBegin(GL_QUADS);   // Window
        glColor3ub(9,16,61);
        glVertex2f(5.6f,3.3f); glVertex2f(6.0f,3.3f);
        glVertex2f(6.0f,3.7f); glVertex2f(5.6f,3.7f);
    glEnd();
    glBegin(GL_QUADS);   // Base border
        glColor3ub(19,20,20);
        glVertex2f(4.0f,2.9f); glVertex2f(6.5f,2.9f);
        glVertex2f(6.5f,3.0f); glVertex2f(4.0f,3.0f);
    glEnd();

    // Warm yellow window glow at night
    if (n > 0.45f) {
        glBegin(GL_QUADS);
            glColor3ub(255, 210, 60);
            glVertex2f(5.6f,3.3f); glVertex2f(6.0f,3.3f);
            glVertex2f(6.0f,3.7f); glVertex2f(5.6f,3.7f);
        glEnd();
    }

    // ----------------------------------------------------------
    // BOAT  —  drifts slowly left to right on the river
    // ----------------------------------------------------------

    // Hull — dark crescent shape
    glBegin(GL_POLYGON);
        glColor3ub(1,3,15);
        glVertex2f(2.1f+boatX, 1.0f);
        glVertex2f(2.5f+boatX, 0.7f);
        glVertex2f(4.0f+boatX, 0.7f);
        glVertex2f(4.5f+boatX, 1.0f);
        glVertex2f(4.0f+boatX, 0.9f);
        glVertex2f(2.5f+boatX, 0.9f);
    glEnd();

    // Upper body — wooden brown
    glBegin(GL_QUADS);
        glColor3ub(156,69,8);
        glVertex2f(2.5f+boatX, 0.9f);
        glVertex2f(4.0f+boatX, 0.9f);
        glVertex2f(4.0f+boatX, 1.3f);
        glVertex2f(2.5f+boatX, 1.3f);
    glEnd();

    // Horizontal plank lines
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glColor3ub(214,168,28);
        glVertex2f(2.5f+boatX,1.0f); glVertex2f(4.0f+boatX,1.0f);
        glVertex2f(2.5f+boatX,1.1f); glVertex2f(4.0f+boatX,1.1f);
        glVertex2f(2.5f+boatX,1.2f); glVertex2f(4.0f+boatX,1.2f);
    glEnd();

    // Vertical plank lines
    glBegin(GL_LINES);
        glColor3ub(214,168,28);
        glVertex2f(2.6f+boatX,0.9f); glVertex2f(2.6f+boatX,1.3f);
        glVertex2f(2.8f+boatX,0.9f); glVertex2f(2.8f+boatX,1.3f);
        glVertex2f(3.0f+boatX,0.9f); glVertex2f(3.0f+boatX,1.3f);
        glVertex2f(3.2f+boatX,0.9f); glVertex2f(3.2f+boatX,1.3f);
        glVertex2f(3.4f+boatX,0.9f); glVertex2f(3.4f+boatX,1.3f);
        glVertex2f(3.6f+boatX,0.9f); glVertex2f(3.6f+boatX,1.3f);
        glVertex2f(3.8f+boatX,0.9f); glVertex2f(3.8f+boatX,1.3f);
    glEnd();

    // Mast — tall vertical pole
    glLineWidth(8.0f);
    glBegin(GL_LINES);
        glColor3ub(156,69,8);
        glVertex2f(4.0f+boatX, 0.9f);
        glVertex2f(4.0f+boatX, 2.3f);
    glEnd();

    // Upper sail
    glBegin(GL_POLYGON);
        glColor3ub(152,203,245);
        glVertex2f(4.0f+boatX, 2.2f);
        glVertex2f(4.0f+boatX, 1.8f);
        glVertex2f(4.1f+boatX, 1.6f);
        glVertex2f(4.5f+boatX, 2.0f);
    glEnd();

    // Lower sail
    glBegin(GL_POLYGON);
        glColor3ub(152,203,245);
        glVertex2f(4.1f+boatX, 1.6f);
        glVertex2f(4.0f+boatX, 0.9f);
        glVertex2f(4.5f+boatX, 1.7f);
        glVertex2f(4.5f+boatX, 2.0f);
    glEnd();

    // Left jib sail
    glBegin(GL_TRIANGLES);
        glColor3ub(152,203,245);
        glVertex2f(3.7f+boatX, 2.0f);
        glVertex2f(4.0f+boatX, 1.8f);
        glVertex2f(4.0f+boatX, 2.2f);
    glEnd();

    // ----------------------------------------------------------
    // TREE TRUNK  —  branching structure
    // ----------------------------------------------------------
    glBegin(GL_QUADS);      // Main trunk
        glColor3ub(87,34,3);
        glVertex2f(0.9f,4.4f); glVertex2f(0.5f,3.0f);
        glVertex2f(1.4f,3.0f); glVertex2f(1.4f,4.4f);
    glEnd();
    glBegin(GL_QUADS);      // Left branch
        glColor3ub(87,34,3);
        glVertex2f(0.9f,4.4f); glVertex2f(1.2f,4.4f);
        glVertex2f(0.6f,5.6f); glVertex2f(0.4f,5.4f);
    glEnd();
    glBegin(GL_QUADS);      // Right branch
        glColor3ub(87,34,3);
        glVertex2f(1.2f,4.4f); glVertex2f(1.4f,4.4f);
        glVertex2f(2.0f,5.8f); glVertex2f(1.8f,5.8f);
    glEnd();

    // ----------------------------------------------------------
    // TREE FOLIAGE  —  overlapping circles, dark at night
    // ----------------------------------------------------------
    unsigned char fR = (unsigned char)(9 *(1-n)+2*n);
    unsigned char fG = (unsigned char)(61*(1-n)+14*n);
    unsigned char fB = (unsigned char)(7 *(1-n)+2*n);

    float leaves[8][3] = {
        {0.2f,5.5f,0.35f},{0.5f,6.0f,0.45f},
        {0.9f,5.7f,0.43f},{1.0f,6.2f,0.40f},
        {1.7f,5.8f,0.30f},{1.8f,6.4f,0.42f},
        {2.4f,6.4f,0.42f},{2.2f,5.9f,0.38f}
    };
    for (int k = 0; k < 8; k++) {
        drawCircle(leaves[k][0], leaves[k][1], leaves[k][2], 40, fR, fG, fB);
    }

    // ----------------------------------------------------------
    // RAIN  —  slow diagonal streaks
    // ----------------------------------------------------------
    if (rainOn) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glLineWidth(1.0f);
        glBegin(GL_LINES);
            for (int i = 0; i < 150; i++) {
                glColor4f(0.55f, 0.72f, 0.98f, 0.58f);
                glVertex2f(rainX[i],        rainY[i]);
                glVertex2f(rainX[i]+0.022f, rainY[i]-0.10f); // Short, angled drop
            }
        glEnd();
        glDisable(GL_BLEND);
    }

    glutSwapBuffers(); // Present the finished frame — smooth, no flicker
}

// ================================================================
//   UPDATE  —  called every 16 ms (~60 fps)
// ================================================================

void update(int value) {

    // -- Boat glides slowly across the river --
    boatX += 0.007f;
    if (boatX > 6.9f) boatX = -5.0f; // Wrap back to left off-screen

    // -- Day / Night smooth transition --
    // dayNight eases toward the target (0=day, 1=night)
    float target = nightMode ? 1.0f : 0.0f;
    float diff   = target - dayNight;
    if (diff >  0.0004f) dayNight += 0.0006f; // Slow fade to night
    if (diff < -0.0004f) dayNight -= 0.0006f; // Slow fade to day

    // -- Clouds drift gently rightward --
    cloudX += 0.0012f;
    if (cloudX > 10.5f) cloudX = 0.0f;

    // -- River waves roll slowly --
    waveOffset += 0.015f;
    if (waveOffset > 2.0f * PI) waveOffset -= 2.0f * PI;

    // -- Rain drops fall slowly with slight wind drift --
    if (rainOn) {
        for (int i = 0; i < 150; i++) {
            rainY[i] -= 0.022f; // Slow fall
            rainX[i] += 0.005f; // Gentle wind
            if (rainY[i] < -0.2f) {
                // Drop hit the ground — reset to top at random X
                rainY[i] = 8.1f;
                rainX[i] = (float)(rand() % 900) / 100.0f;
            }
        }

        // Spawn a new ripple every ~0.7 seconds
        rippleTimer += 0.016f;
        if (rippleTimer > 0.70f) {
            rippleTimer = 0.0f;
            for (int i = 0; i < 5; i++) {
                if (!rippleActive[i]) {
                    rippleActive[i] = 1;
                    rippleRadius[i] = 0.01f;
                    rippleAlpha[i]  = 0.80f;
                    rippleX[i]      = 0.6f + (float)(rand() % 780) / 100.0f;
                    break;
                }
            }
        }

        // Expand and fade each active ripple
        for (int i = 0; i < 5; i++) {
            if (rippleActive[i]) {
                rippleRadius[i] += 0.004f; // Expand slowly
                rippleAlpha[i]  -= 0.010f; // Fade slowly
                if (rippleAlpha[i] <= 0.0f) {
                    rippleActive[i] = 0; // Fully faded — deactivate
                }
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0); // Schedule next frame in 16ms
}

// ================================================================
//   KEYBOARD CONTROLS
// ================================================================

void keyboard(unsigned char key, int x, int y) {
    switch (key) {

        case 'n': case 'N':
            // Toggle day / night (scene transitions smoothly)
            nightMode = !nightMode;
            break;

        case 'r': case 'R':
            // Toggle rain on / off
            rainOn = !rainOn;
            if (rainOn) initRain(); // Fresh random positions when turning on
            break;

        case 27: // ESC — quit
            exit(0);
    }
}

// ================================================================
//   MAIN
// ================================================================

int main(int argc, char** argv) {

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB); // Double buffer — no flickering
    glutInitWindowSize(900, 800);
    glutCreateWindow("Village Scene  |  N = Day/Night    R = Rain    ESC = Exit");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    gluOrtho2D(0, 9, 0, 8);
    glShadeModel(GL_SMOOTH);

    initRain();    // Scatter rain drops randomly across the scene
    initRipples(); // Prepare ripple animation slots

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);   // Register keyboard handler
    glutTimerFunc(16, update, 0); // Kick off the animation loop

    glutMainLoop();
    return 0;
}
