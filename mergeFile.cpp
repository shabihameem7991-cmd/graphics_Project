//  MERGED SCENES
//  Press 1 → Road Scene   (D=Day | N=Night | R=Rain)
//  Press 2 → Village Scene (N=Day/Night toggle | R=Rain | ESC=Exit)

#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <cmath>
#include <stdlib.h>

#define PI 3.141516f

//  SCENE SELECTOR
int currentScene = 1;   // 1 = Road Scene,  2 = Village Scene


// SCENE 1 — ROAD SCENE  GLOBALS
bool s1_isDay   = true;
float s1_angle  = 0.0f;

// Bird
float s1_birdX      = 0.0f,  s1_birdY     = 7.2f;
float s1_birdWingY  = -1.0f, s1_birdDir   = 1.0f;

// Clouds
float s1_cloud1X = 0.0f,  s1_cloud1Y = 7.0f;
float s1_cloud2X = 3.5f,  s1_cloud2Y = 7.4f;
float s1_cloud3X = 6.5f,  s1_cloud3Y = 7.1f;

// Rain
#define S1_MAX_DROPS 1500
float s1_dropX[S1_MAX_DROPS];
float s1_dropY[S1_MAX_DROPS];
float s1_dropSpeed[S1_MAX_DROPS];
int   s1_dropCount = 0;
bool  s1_isRain    = false;

// Cars
float s1_angle1   = 0.0f;
float s1_car1Move = 0.0f;
float s1_car2Move = 9.0f;

// Boat
float s1_boatX = 0.0f;

// Planes
float s1_plane1X = 1.0f;
float s1_plane2X = 5.5f;



// SCENE 2 — VILLAGE SCENE  GLOBALS
float s2_boatX      = 0.0f;
float s2_dayNight   = 0.0f;   // 0 = day, 1 = night
int   s2_nightMode  = 0;
float s2_cloudX     = 0.0f;
float s2_waveOffset = 0.0f;

// Rain
int   s2_rainOn = 1;
float s2_rainX[150], s2_rainY[150];

// Ripples
float s2_rippleRadius[5], s2_rippleAlpha[5], s2_rippleX[5];
int   s2_rippleActive[5];
float s2_rippleTimer = 0.0f;


//  SCENE 2 INIT HELPERS
void s2_initRain()
{
    for (int i = 0; i < 150; i++) {
        s2_rainX[i] = (float)(rand() % 900) / 100.0f;
        s2_rainY[i] = (float)(rand() % 800) / 100.0f;
    }
}

void s2_initRipples()
{
    for (int i = 0; i < 5; i++) {
        s2_rippleRadius[i] = 0.0f;
        s2_rippleAlpha[i]  = 0.0f;
        s2_rippleX[i]      = 1.0f + (float)(rand() % 700) / 100.0f;
        s2_rippleActive[i] = 0;
    }
}

//  SHARED / SCENE-1 DRAWING HELPERS
void drawCircleBlob(float cx, float cy, float r)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 30; ++i) {
        float theta = 2.0f * PI * float(i) / 30.0f;
        glVertex2f(cx + r * cosf(theta), cy + r * sinf(theta));
    }
    glEnd();
}

void drawCloud_S1(float x, float y, float s)
{
    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircleBlob(x,           y,           0.28f * s);
    drawCircleBlob(x + 0.28f*s, y + 0.10f*s, 0.22f * s);
    drawCircleBlob(x - 0.28f*s, y + 0.08f*s, 0.20f * s);
    drawCircleBlob(x + 0.50f*s, y,           0.18f * s);
    drawCircleBlob(x - 0.48f*s, y,           0.16f * s);
}

void polygon(float coords[][2], int count,
             int r, int g, int b,
             float Tx=0, float Ty=0, float sc=1)
{
    glColor3ub(r, g, b);
    glBegin(GL_POLYGON);
    for (int i = 0; i < count; i++)
        glVertex2f(Tx + sc * coords[i][0], Ty + sc * coords[i][1]);
    glEnd();
}

void bird_S1(float Tx, float Ty, float direction, float wingY,
             int r=0, int g=0, int b=0, float s=1)
{
    float body[][2] = {
        {28.65f*direction,  2.99f},{31.98f*direction,  1.74f},
        {31.6f *direction,  0.23f},{31.93f*direction, -1.29f},
        {30.43f*direction, -0.38f},{28.77f*direction, -1.12f},
        {24.29f*direction, -4.59f},{16.47f*direction, -5.28f},
        {10.7f *direction, -4.96f},{ 2.95f*direction,-10.29f},
        { 8.55f*direction, -3.22f},{ 0.18f*direction,  1.29f},
        { 9.57f*direction, -0.31f},{11.02f*direction,  0.27f},
        {22.82f*direction,  1.86f},{28.65f*direction,  2.99f}
    };
    float wing[][2] = {
        {22.82f*direction, wingY*1.86f},{23.38f*direction, wingY*8.57f},
        { 9.98f*direction, wingY*25.45f},{11.02f*direction, wingY*0.27f}
    };
    polygon(body, 16, r, g, b, Tx, Ty, s);
    polygon(wing,  4, r, g, b, Tx, Ty, s);
}

void drawTree_S1(float x, float y)
{
    glColor3f(0.55f, 0.27f, 0.07f);
    glBegin(GL_QUADS);
        glVertex2f(x-0.03f, y);     glVertex2f(x+0.03f, y);
        glVertex2f(x+0.03f, y+0.3f);glVertex2f(x-0.03f, y+0.3f);
    glEnd();
    glPushMatrix();
    glTranslatef(x, y+0.3f, 0);
    glRotatef(10*sinf(s1_angle), 0, 0, 1);
    glTranslatef(-x, -(y+0.3f), 0);
    if (s1_isDay) glColor3f(0.0f, 0.6f, 0.0f);
    else           glColor3f(0.0f, 0.3f, 0.0f);
    for (float i = 0; i < 3; ++i) {
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y+0.3f+i*0.05f);
        for (int j = 0; j <= 20; ++j) {
            float theta = 2.0f*PI*float(j)/20.0f;
            glVertex2f(x+0.12f*cosf(theta), y+0.3f+i*0.05f+0.12f*sinf(theta));
        }
        glEnd();
    }
    glPopMatrix();
}

void drawBigTree_S1(float x, float y, float trunkH, float trunkW, float canopyR, int numBlobs)
{
    glColor3ub(33, 23, 2);
    glBegin(GL_QUADS);
        glVertex2f(x-trunkW, y);       glVertex2f(x+trunkW, y);
        glVertex2f(x+trunkW, y+trunkH);glVertex2f(x-trunkW, y+trunkH);
    glEnd();
    float pivotY = y + trunkH;
    glPushMatrix();
    glTranslatef(x, pivotY, 0);
    glRotatef(8*sinf(s1_angle), 0, 0, 1);
    glTranslatef(-x, -pivotY, 0);
    if (s1_isDay) glColor3ub(31,  92, 48);
    else           glColor3ub(10,  45, 20);
    float blobOffsets[][3] = {
        { 0.0f, 0.30f,1.00f},{-0.50f, 0.50f,0.92f},{ 0.05f, 0.55f,1.10f},
        { 0.50f, 0.20f,0.75f},{ 0.00f, 0.20f,1.25f},{-0.25f,-0.05f,0.60f},
        { 0.30f, 0.40f,0.80f},{ 0.30f, 0.30f,0.85f},
    };
    int n = (numBlobs < 8) ? numBlobs : 8;
    for (int b = 0; b < n; ++b) {
        float bx = x + blobOffsets[b][0]*canopyR;
        float by = pivotY + blobOffsets[b][1]*canopyR;
        float br = blobOffsets[b][2]*canopyR;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(bx, by);
        for (int j = 0; j <= 24; ++j) {
            float theta = 2.0f*PI*float(j)/24.0f;
            glVertex2f(bx+br*cosf(theta), by+br*sinf(theta));
        }
        glEnd();
    }
    glPopMatrix();
}

void drawMoonAndStars_S1()
{
    glColor3f(1.0f, 1.0f, 0.82f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(1.5f, 7.5f);
    for (int i = 0; i <= 100; i++) {
        float a = 2.0f*PI*i/100;
        glVertex2f(1.5f+0.3f*cosf(a), 7.5f+0.3f*sinf(a));
    }
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(3.0f);
    glBegin(GL_POINTS);
        glVertex2f(3.0f,7.7f); glVertex2f(4.5f,7.3f); glVertex2f(5.8f,7.8f);
        glVertex2f(6.5f,7.1f); glVertex2f(2.5f,6.8f); glVertex2f(7.2f,7.5f);
        glVertex2f(8.0f,6.9f); glVertex2f(0.8f,7.2f);
    glEnd();
    glPointSize(1.0f);
}

void drawRaindrops_S1()
{
    glColor3f(0.2f, 0.4f, 1.0f);
    glLineWidth(1.2f);
    for (int i = 0; i < s1_dropCount; i++) {
        glBegin(GL_LINES);
            glVertex2f(s1_dropX[i], s1_dropY[i]);
            glVertex2f(s1_dropX[i], s1_dropY[i] - 0.22f);
        glEnd();
    }
    glLineWidth(1.0f);
}

void drawCar_S1(float cx, float cy, float s, float carAngle, int direction)
{
    float d = (float)direction;
    glPushMatrix();
    glTranslatef(cx, cy, 0);

    glColor3ub(220,30,30);
    glBegin(GL_POLYGON);
        glVertex2f(d*0.0f*s, 0.0f);      glVertex2f(d*0.7f*s, 0.0f);
        glVertex2f(d*0.7f*s, 0.28f*s);   glVertex2f(d*0.0f*s, 0.28f*s);
    glEnd();
    glColor3ub(180,20,20);
    glBegin(GL_POLYGON);
        glVertex2f(d*0.12f*s, 0.28f*s);  glVertex2f(d*0.58f*s, 0.28f*s);
        glVertex2f(d*0.50f*s, 0.48f*s);  glVertex2f(d*0.20f*s, 0.48f*s);
    glEnd();
    glColor3ub(180,220,255);
    glBegin(GL_POLYGON);
        glVertex2f(d*0.50f*s, 0.29f*s);  glVertex2f(d*0.56f*s, 0.29f*s);
        glVertex2f(d*0.49f*s, 0.46f*s);  glVertex2f(d*0.42f*s, 0.46f*s);
    glEnd();
    glColor3ub(180,220,255);
    glBegin(GL_POLYGON);
        glVertex2f(d*0.14f*s, 0.29f*s);  glVertex2f(d*0.20f*s, 0.29f*s);
        glVertex2f(d*0.22f*s, 0.46f*s);  glVertex2f(d*0.15f*s, 0.46f*s);
    glEnd();
    glColor3ub(80,80,80);
    glBegin(GL_POLYGON);
        glVertex2f(d*0.62f*s, 0.04f*s);  glVertex2f(d*0.72f*s, 0.04f*s);
        glVertex2f(d*0.72f*s, 0.10f*s);  glVertex2f(d*0.62f*s, 0.10f*s);
    glEnd();
    glColor3ub(80,80,80);
    glBegin(GL_POLYGON);
        glVertex2f(d*-0.02f*s, 0.04f*s); glVertex2f(d*0.08f*s, 0.04f*s);
        glVertex2f(d* 0.08f*s, 0.10f*s); glVertex2f(d*-0.02f*s,0.10f*s);
    glEnd();
    glColor3ub(255,255,180);
    glBegin(GL_POLYGON);
        glVertex2f(d*0.64f*s, 0.14f*s);  glVertex2f(d*0.70f*s, 0.14f*s);
        glVertex2f(d*0.70f*s, 0.22f*s);  glVertex2f(d*0.64f*s, 0.22f*s);
    glEnd();

    // wheel 1 (rear)
    glPushMatrix(); glTranslatef(d*0.13f*s, 0.0f, 0);
    glColor3ub(30,30,30);
    glBegin(GL_TRIANGLE_FAN); glVertex2f(0,0);
    for(int j=0;j<=30;j++){float a=2*PI*j/30;glVertex2f(0.11f*s*cosf(a),0.11f*s*sinf(a));}
    glEnd();
    glPushMatrix(); glRotatef(carAngle*d,0,0,1);
    glColor3ub(200,200,200); glBegin(GL_LINES);
    for(int j=0;j<4;j++){float a=PI*j/4;
        glVertex2f(0.09f*s*cosf(a),0.09f*s*sinf(a));
        glVertex2f(-0.09f*s*cosf(a),-0.09f*s*sinf(a));}
    glEnd(); glPopMatrix(); glPopMatrix();

    // wheel 2 (front)
    glPushMatrix(); glTranslatef(d*0.57f*s, 0.0f, 0);
    glColor3ub(30,30,30);
    glBegin(GL_TRIANGLE_FAN); glVertex2f(0,0);
    for(int j=0;j<=30;j++){float a=2*PI*j/30;glVertex2f(0.11f*s*cosf(a),0.11f*s*sinf(a));}
    glEnd();
    glPushMatrix(); glRotatef(carAngle*d,0,0,1);
    glColor3ub(200,200,200); glBegin(GL_LINES);
    for(int j=0;j<4;j++){float a=PI*j/4;
        glVertex2f(0.09f*s*cosf(a),0.09f*s*sinf(a));
        glVertex2f(-0.09f*s*cosf(a),-0.09f*s*sinf(a));}
    glEnd(); glPopMatrix(); glPopMatrix();

    glPopMatrix();
}

void drawBoat_S1(float x)
{
    float y = 5.75f + sinf(x*1.8f)*0.04f;
    glColor3f(0.50f,0.15f,0.07f);
    glBegin(GL_POLYGON);
        glVertex2f(x-0.28f,y); glVertex2f(x+0.30f,y);
        glVertex2f(x+0.22f,y+0.11f); glVertex2f(x-0.20f,y+0.11f);
    glEnd();
    glColor3f(0.72f,0.32f,0.12f);
    glBegin(GL_QUADS);
        glVertex2f(x-0.20f,y+0.09f); glVertex2f(x+0.22f,y+0.09f);
        glVertex2f(x+0.22f,y+0.11f); glVertex2f(x-0.20f,y+0.11f);
    glEnd();
    glColor3f(0.82f,0.63f,0.33f);
    glBegin(GL_QUADS);
        glVertex2f(x-0.18f,y+0.11f); glVertex2f(x+0.20f,y+0.11f);
        glVertex2f(x+0.20f,y+0.13f); glVertex2f(x-0.18f,y+0.13f);
    glEnd();
    glColor3f(0.88f,0.73f,0.38f);
    glBegin(GL_QUADS);
        glVertex2f(x-0.07f,y+0.13f); glVertex2f(x+0.10f,y+0.13f);
        glVertex2f(x+0.10f,y+0.23f); glVertex2f(x-0.07f,y+0.23f);
    glEnd();
    glColor3f(0.58f,0.12f,0.09f);
    glBegin(GL_POLYGON);
        glVertex2f(x-0.10f,y+0.23f); glVertex2f(x+0.13f,y+0.23f);
        glVertex2f(x+0.08f,y+0.29f); glVertex2f(x-0.05f,y+0.29f);
    glEnd();
    glColor3f(0.55f,0.82f,1.0f);
    glBegin(GL_QUADS);
        glVertex2f(x+0.01f,y+0.15f); glVertex2f(x+0.08f,y+0.15f);
        glVertex2f(x+0.08f,y+0.21f); glVertex2f(x+0.01f,y+0.21f);
    glEnd();
    glColor3f(0.30f,0.17f,0.04f);
    glBegin(GL_QUADS);
        glVertex2f(x-0.007f,y+0.13f); glVertex2f(x+0.007f,y+0.13f);
        glVertex2f(x+0.007f,y+0.58f); glVertex2f(x-0.007f,y+0.58f);
    glEnd();
    glColor3f(0.96f,0.93f,0.84f);
    glBegin(GL_TRIANGLES);
        glVertex2f(x,y+0.56f); glVertex2f(x,y+0.13f); glVertex2f(x-0.24f,y+0.22f);
    glEnd();
    glColor3f(0.90f,0.87f,0.78f);
    glBegin(GL_TRIANGLES);
        glVertex2f(x,y+0.53f); glVertex2f(x,y+0.13f); glVertex2f(x+0.19f,y+0.23f);
    glEnd();
    glColor3f(0.88f,0.10f,0.10f);
    glBegin(GL_TRIANGLES);
        glVertex2f(x,y+0.58f); glVertex2f(x,y+0.50f); glVertex2f(x+0.07f,y+0.54f);
    glEnd();
}

void drawFlyingPlane_S1(float cx, float cy, float sc)
{
    glPushMatrix();
    glTranslatef(cx, cy, 0.0f);
    glScalef(-sc, sc, 1.0f);
    glColor3f(0.75f,0.75f,0.75f);
    glBegin(GL_POLYGON);
        glVertex2f(10,10);glVertex2f(20,15);glVertex2f(80,15);
        glVertex2f(90,10);glVertex2f(80,5);glVertex2f(20,5);
    glEnd();
    glColor3f(1.0f,0.1f,0.1f);
    glBegin(GL_POLYGON); glVertex2f(75,15);glVertex2f(85,30);glVertex2f(80,15); glEnd();
    glBegin(GL_POLYGON); glVertex2f(70,10);glVertex2f(85,5); glVertex2f(75,10); glEnd();
    glColor3f(0.65f,0.65f,0.65f);
    glBegin(GL_POLYGON);
        glVertex2f(40,10);glVertex2f(60,-10);glVertex2f(70,-10);glVertex2f(50,10);
    glEnd();
    glBegin(GL_POLYGON);
        glVertex2f(45,15);glVertex2f(60,25);glVertex2f(65,25);glVertex2f(55,15);
    glEnd();
    for(int i=0;i<5;i++){
        float ex=30+i*8.0f;
        glColor3f(0.1f,0.1f,0.1f);
        glBegin(GL_TRIANGLE_FAN); glVertex2f(ex,10);
        for(int j=0;j<=20;j++){float a=2*PI*j/20;glVertex2f(ex+1.5f*cosf(a),10+1.5f*sinf(a));}
        glEnd();
    }
    glPopMatrix();
}

//  SCENE 2 DRAWING HELPERS
void drawCircle_S2(float cx, float cy, float r, int segs,
                   unsigned char R, unsigned char G, unsigned char B)
{
    glBegin(GL_TRIANGLE_FAN);
        glColor3ub(R, G, B);
        glVertex2f(cx, cy);
        for (int i = 0; i <= segs; i++) {
            float angle = 2.0f * PI * i / segs;
            glVertex2f(cx + r * cosf(angle), cy + r * sinf(angle));
        }
    glEnd();
}

void drawRipple_S2(float cx, float cy, float r, float alpha)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glLineWidth(1.2f);
    glBegin(GL_LINE_LOOP);
        glColor4f(0.88f, 0.94f, 1.0f, alpha);
        for (int i = 0; i <= 40; i++) {
            float angle = 2.0f * PI * i / 40;
            glVertex2f(cx + r * cosf(angle), cy + r * 0.28f * sinf(angle));
        }
    glEnd();
    glDisable(GL_BLEND);
}


//  SCENE 1 — DISPLAY
void displayScene1()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Road layer 1 (bottom) — darker at bottom, lighter at top
    glBegin(GL_QUADS);
        if (s1_isDay) glColor3ub(40,41,42); else glColor3ub(18,18,20);
        glVertex2f(0,0); glVertex2f(9,0);
        if (s1_isDay) glColor3ub(70,71,72); else glColor3ub(38,38,40);
        glVertex2f(9,2); glVertex2f(0,2);
    glEnd();

    // Lane markings bottom road
    glColor3ub(250,251,252);
    glBegin(GL_QUADS); glVertex2f(1,1);glVertex2f(2,1);glVertex2f(2,.9f);glVertex2f(1,.9f); glEnd();
    glBegin(GL_QUADS); glVertex2f(3,1);glVertex2f(4,1);glVertex2f(4,.9f);glVertex2f(3,.9f); glEnd();
    glBegin(GL_QUADS); glVertex2f(5,1);glVertex2f(6,1);glVertex2f(6,.9f);glVertex2f(5,.9f); glEnd();
    glBegin(GL_QUADS); glVertex2f(7,1);glVertex2f(8,1);glVertex2f(8,.9f);glVertex2f(7,.9f); glEnd();

    // Kerb
    glColor3ub(162,165,168);
    glBegin(GL_QUADS); glVertex2f(0,2);glVertex2f(0,2.2f);glVertex2f(9,2.2f);glVertex2f(9,2); glEnd();
    glColor3ub(250,251,252);
    float kerbX[]={1,2,3,4,5,6,7,8};
    for(int k=0;k<8;k++){
        glBegin(GL_QUADS);
            glVertex2f(kerbX[k],2.2f);glVertex2f(kerbX[k]+.1f,2.2f);
            glVertex2f(kerbX[k]+.1f,2);glVertex2f(kerbX[k],2);
        glEnd();
    }

    // Lower grass — bright at bottom edge, darker toward upper road
    glBegin(GL_QUADS);
        if (s1_isDay) glColor3ub(30,200,45); else glColor3ub(8,90,14);
        glVertex2f(0,2.2f); glVertex2f(9,2.2f);
        if (s1_isDay) glColor3ub(10,140,20); else glColor3ub(3,50,7);
        glVertex2f(9.3f,3); glVertex2f(0,3);
    glEnd();

    // Road layer 2 (upper) — lighter at bottom, darker at top
    glBegin(GL_QUADS);
        if (s1_isDay) glColor3ub(60,60,62); else glColor3ub(28,28,30);
        glVertex2f(0,3); glVertex2f(9,3);
        if (s1_isDay) glColor3ub(32,32,33); else glColor3ub(12,12,14);
        glVertex2f(9,4.5f); glVertex2f(0,4.5f);
    glEnd();

    // Upper road kerb
    glColor3ub(175,175,179);
    glBegin(GL_QUADS); glVertex2f(0,4.5f);glVertex2f(0,4.6f);glVertex2f(9,4.6f);glVertex2f(9,4.5f); glEnd();
    glColor3ub(250,250,252);
    for(int k=0;k<8;k++){
        float x=1.0f+k*1.0f;
        glBegin(GL_QUADS);
            glVertex2f(x,4.5f);glVertex2f(x,4.6f);glVertex2f(x+.1f,4.6f);glVertex2f(x+.1f,4.5f);
        glEnd();
    }

    // Centre lane markings
    glColor3ub(250,250,252);
    glBegin(GL_QUADS); glVertex2f(0.5f,3.6f);glVertex2f(0.5f,3.7f);glVertex2f(1.4f,3.7f);glVertex2f(1.4f,3.6f); glEnd();
    glBegin(GL_QUADS); glVertex2f(2.5f,3.6f);glVertex2f(2.5f,3.7f);glVertex2f(3.5f,3.7f);glVertex2f(3.5f,3.6f); glEnd();
    glBegin(GL_QUADS); glVertex2f(5.0f,3.6f);glVertex2f(5.0f,3.7f);glVertex2f(6.0f,3.7f);glVertex2f(6.0f,3.6f); glEnd();
    glBegin(GL_QUADS); glVertex2f(7.0f,3.6f);glVertex2f(7.0f,3.7f);glVertex2f(8.0f,3.7f);glVertex2f(8.0f,3.6f); glEnd();

    // Upper grass — lighter at bottom, darker toward sky
    glBegin(GL_QUADS);
        if (s1_isDay) glColor3ub(55,200,38); else glColor3ub(12,90,12);
        glVertex2f(0,4.6f); glVertex2f(9,4.6f);
        if (s1_isDay) glColor3ub(22,130,15); else glColor3ub(5,45,5);
        glVertex2f(9,5.2f); glVertex2f(0,5.2f);
    glEnd();

    // Sky lower band — blue fading upward
    glBegin(GL_QUADS);
        if (s1_isDay) glColor3ub(80,170,255); else glColor3ub(8,8,55);
        glVertex2f(0,5.2f); glVertex2f(9,5.2f);
        if (s1_isDay) glColor3ub(30,120,230); else glColor3ub(3,3,30);
        glVertex2f(9,6.5f); glVertex2f(0,6.5f);
    glEnd();
    // Sky upper band — warm orange (day) / deep dark (night)
    glBegin(GL_QUADS);
        if (s1_isDay) glColor3ub(255,190,80); else glColor3ub(4,4,28);
        glVertex2f(0,6.5f); glVertex2f(9,6.5f);
        if (s1_isDay) glColor3ub(235,140,60); else glColor3ub(1,1,15);
        glVertex2f(9,8); glVertex2f(0,8);
    glEnd();

    if (!s1_isDay) drawMoonAndStars_S1();

    // Upper road car
    drawCar_S1(s1_car2Move, 3.55f, 1.0f, s1_angle1, -1);

    // Lamps
    glColor3ub(250,180,17);
    glBegin(GL_QUADS); glVertex2f(1.55f,2.2f);glVertex2f(1.55f,2.9f);glVertex2f(1.65f,2.9f);glVertex2f(1.65f,2.2f); glEnd();
    glBegin(GL_QUADS); glVertex2f(4.55f,2.2f);glVertex2f(4.55f,2.9f);glVertex2f(4.65f,2.9f);glVertex2f(4.65f,2.2f); glEnd();
    glBegin(GL_QUADS); glVertex2f(7.55f,2.2f);glVertex2f(7.55f,2.9f);glVertex2f(7.65f,2.9f);glVertex2f(7.65f,2.2f); glEnd();
    glColor3ub(64,46,6);
    glBegin(GL_QUADS); glVertex2f(1.575f,2.9f);glVertex2f(1.575f,3.725f);glVertex2f(1.625f,3.725f);glVertex2f(1.625f,2.9f); glEnd();
    glBegin(GL_QUADS); glVertex2f(4.575f,2.9f);glVertex2f(4.575f,3.725f);glVertex2f(4.625f,3.725f);glVertex2f(4.625f,2.9f); glEnd();
    glBegin(GL_QUADS); glVertex2f(7.575f,2.9f);glVertex2f(7.575f,3.725f);glVertex2f(7.625f,3.725f);glVertex2f(7.625f,2.9f); glEnd();
    glColor3ub(64,46,6);
    glBegin(GL_TRIANGLES); glVertex2f(1.2f,4.1f);glVertex2f(1.2f,4.175f);glVertex2f(1.6f,3.725f); glEnd();
    glBegin(GL_TRIANGLES); glVertex2f(2.0f,4.175f);glVertex2f(2.05f,4.175f);glVertex2f(1.6f,3.725f); glEnd();
    glBegin(GL_TRIANGLES); glVertex2f(4.2f,4.1f);glVertex2f(4.2f,4.175f);glVertex2f(4.6f,3.725f); glEnd();
    glBegin(GL_TRIANGLES); glVertex2f(5.0f,4.175f);glVertex2f(5.05f,4.175f);glVertex2f(4.6f,3.725f); glEnd();
    glBegin(GL_TRIANGLES); glVertex2f(7.2f,4.1f);glVertex2f(7.2f,4.175f);glVertex2f(7.6f,3.725f); glEnd();
    glBegin(GL_TRIANGLES); glVertex2f(8.0f,4.175f);glVertex2f(8.05f,4.175f);glVertex2f(7.6f,3.725f); glEnd();

    drawBoat_S1(s1_boatX);

    // Upper lamp posts
    glColor3ub(33,23,2);
    glBegin(GL_QUADS); glVertex2f(0.9f,5.2f);glVertex2f(0.9f,6.1f);glVertex2f(1.0f,6.1f);glVertex2f(1.0f,5.2f); glEnd();
    glBegin(GL_QUADS); glVertex2f(2.0f,5.2f);glVertex2f(2.0f,5.8f);glVertex2f(2.1f,5.8f);glVertex2f(2.1f,5.2f); glEnd();
    glBegin(GL_QUADS); glVertex2f(6.1f,5.2f);glVertex2f(6.1f,5.8f);glVertex2f(6.2f,5.8f);glVertex2f(6.2f,5.2f); glEnd();
    glBegin(GL_QUADS); glVertex2f(7.0f,5.2f);glVertex2f(7.0f,5.5f);glVertex2f(7.1f,5.5f);glVertex2f(7.1f,5.2f); glEnd();
    glBegin(GL_QUADS); glVertex2f(7.7f,5.2f);glVertex2f(7.7f,5.5f);glVertex2f(7.8f,5.5f);glVertex2f(7.8f,5.2f); glEnd();

    // Small pine triangles
    if (s1_isDay) glColor3ub(47,143,23); else glColor3ub(15,60,8);
    glBegin(GL_TRIANGLES); glVertex2f(6.8f,5.5f);glVertex2f(7.3f,5.5f);glVertex2f(7.05f,5.9f); glEnd();
    glBegin(GL_TRIANGLES); glVertex2f(7.6f,5.5f);glVertex2f(7.9f,5.5f);glVertex2f(7.7f,6.0f);  glEnd();

    // Lamp head circles
    int i; GLfloat tp=2.0f*PI;
    if (s1_isDay) glColor3ub(252,252,252); else glColor3ub(255,220,80);
    struct { float px,py,pr; } lamps[]={
        {1.123f,4.175f,0.20f},{2.0f,4.175f,0.2025f},
        {4.123f,4.175f,0.20f},{5.0f,4.175f,0.2025f},
        {7.123f,4.175f,0.20f},{8.0f,4.175f,0.2025f}
    };
    for(int L=0;L<6;L++){
        glBegin(GL_TRIANGLE_FAN); glVertex2f(lamps[L].px,lamps[L].py);
        for(i=0;i<=100;i++) glVertex2f(lamps[L].px+lamps[L].pr*cosf(i*tp/100),
                                        lamps[L].py+lamps[L].pr*sinf(i*tp/100));
        glEnd();
    }

    // 4 small animated roadside trees
    drawTree_S1(0.55f,2.2f); drawTree_S1(2.95f,2.2f);
    drawTree_S1(5.95f,2.2f); drawTree_S1(8.45f,2.2f);

    // 2 flying planes
    drawFlyingPlane_S1(s1_plane1X, 7.05f, 0.0075f);
    drawFlyingPlane_S1(s1_plane2X, 6.65f, 0.0065f);

    // 3 moving clouds
    drawCloud_S1(s1_cloud1X, s1_cloud1Y, 0.55f);
    drawCloud_S1(s1_cloud2X, s1_cloud2Y, 0.42f);
    drawCloud_S1(s1_cloud3X, s1_cloud3Y, 0.35f);

    // Static upper-sky circle clusters
    float clusters[][4]={
        {0.6f,6.0f,0.3f,0},{0.5f,6.5f,0.35f,0},{1.05f,6.55f,0.38f,0},
        {1.5f,6.2f,0.26f,0},{1.0f,6.2f,0.43f,0},{1.8f,5.75f,0.2f,0},
        {2.1f,5.9f,0.32f,0},{2.3f,5.8f,0.28f,0},{6.0f,5.8f,0.29f,0},
        {6.2f,6.0f,0.32f,0},{6.4f,5.8f,0.25f,0}
    };
    glColor3ub(31,92,48);
    for(int c=0;c<11;c++){
        glBegin(GL_TRIANGLE_FAN); glVertex2f(clusters[c][0],clusters[c][1]);
        for(i=0;i<=100;i++) glVertex2f(clusters[c][0]+clusters[c][2]*cosf(i*tp/100),
                                        clusters[c][1]+clusters[c][2]*sinf(i*tp/100));
        glEnd();
    }

    // 2 animated big trees
    drawBigTree_S1(1.0f,5.2f,0.85f,0.055f,0.43f,8);
    drawBigTree_S1(6.2f,5.2f,0.60f,0.05f, 0.32f,5);

    // Red sun (day only)
    if (s1_isDay){
        glColor3ub(240,58,55);
        glBegin(GL_TRIANGLE_FAN); glVertex2f(8.3f,7.4f);
        for(i=0;i<=100;i++) glVertex2f(8.3f+0.365f*cosf(i*tp/100),7.4f+0.365f*sinf(i*tp/100));
        glEnd();
    }

    // Bottom road car
    drawCar_S1(s1_car1Move, 0.35f, 1.0f, s1_angle1, 1);

    // Rain
    if (s1_isRain) drawRaindrops_S1();

    // Birds
    bird_S1(s1_birdX,        s1_birdY,        s1_birdDir,  s1_birdWingY, 30,30,30,0.008f);
    bird_S1(s1_birdX-0.25f,  s1_birdY+0.18f,  s1_birdDir, -s1_birdWingY,30,30,30,0.006f);
    bird_S1(s1_birdX-0.45f,  s1_birdY+0.32f,  s1_birdDir,  s1_birdWingY, 30,30,30,0.005f);
    bird_S1(s1_birdX-0.60f,  s1_birdY+0.44f,  s1_birdDir,  s1_birdWingY, 30,30,30,0.004f);
    bird_S1(s1_birdX-0.75f,  s1_birdY+0.54f,  s1_birdDir,  s1_birdWingY, 30,30,30,0.003f);

    glutSwapBuffers();
}

//  SCENE 2 — DISPLAY
void displayScene2()
{
    glClear(GL_COLOR_BUFFER_BIT);
    float n = s2_dayNight;

    // Sky
    float skyR=(151*(1-n)+8*n)/255.0f;
    float skyG=(216*(1-n)+8*n)/255.0f;
    float skyB=(232*(1-n)+35*n)/255.0f;
    glBegin(GL_QUADS);
        glColor3f(skyR,skyG,skyB);
        glVertex2f(0,5);glVertex2f(0,8);glVertex2f(9,8);glVertex2f(9,5);
    glEnd();

    // Stars
    if (n > 0.35f) {
        float starAlpha=(n-0.35f)/0.65f;
        float stars[20][2]={
            {0.5f,6.9f},{1.0f,7.8f},{1.5f,7.2f},{1.8f,6.6f},{2.2f,7.6f},
            {2.8f,7.0f},{3.0f,6.8f},{3.5f,7.5f},{4.0f,6.6f},{4.7f,7.7f},
            {5.2f,6.9f},{5.5f,7.9f},{5.8f,7.4f},{6.3f,6.7f},{6.8f,7.8f},
            {7.0f,6.6f},{7.2f,7.1f},{7.6f,7.6f},{8.0f,6.8f},{8.4f,7.3f}
        };
        glPointSize(2.5f);
        glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        glBegin(GL_POINTS);
        for(int s=0;s<20;s++){glColor4f(1,1,0.85f,starAlpha);glVertex2f(stars[s][0],stars[s][1]);}
        glEnd();
        glDisable(GL_BLEND);
    }

    // Sun / Moon
    if (n < 0.5f) {
        drawCircle_S2(8.1f,7.4f,0.35f,40,247,219,57);
    } else {
        drawCircle_S2(8.1f,7.4f,0.30f,40,225,225,195);
        drawCircle_S2(8.32f,7.5f,0.21f,40,
            (unsigned char)(skyR*255),(unsigned char)(skyG*255),(unsigned char)(skyB*255));
    }

    // Hills
    unsigned char hR=(unsigned char)(16*(1-n)+3*n);
    unsigned char hG=(unsigned char)(59*(1-n)+12*n);
    unsigned char hB=(unsigned char)(19*(1-n)+5*n);
    glBegin(GL_TRIANGLES);
        glColor3ub(hR,hG,hB);
        glVertex2f(0,5);glVertex2f(2.5f,5.9f);glVertex2f(5,5);
    glEnd();
    glBegin(GL_TRIANGLES);
        glColor3ub(hR,hG,hB);
        glVertex2f(2.9f,5);glVertex2f(6.6f,6.5f);glVertex2f(9,5);
    glEnd();

    // Clouds
    unsigned char cR=(unsigned char)(242*(1-n)+45*n);
    unsigned char cG=(unsigned char)(246*(1-n)+45*n);
    unsigned char cB=(unsigned char)(247*(1-n)+55*n);
    float cl1[6][3]={{3.3f,7.4f,.30f},{3.8f,7.5f,.40f},{4.2f,7.3f,.37f},
                     {4.8f,7.0f,.30f},{5.2f,7.2f,.40f},{5.6f,7.2f,.28f}};
    for(int k=0;k<6;k++){
        float cx=cl1[k][0]+s2_cloudX; if(cx>10.5f) cx-=10.5f;
        drawCircle_S2(cx,cl1[k][1],cl1[k][2],30,cR,cG,cB);
    }
    float cl2[4][3]={{1.0f,6.8f,.28f},{1.4f,7.0f,.35f},{1.8f,6.9f,.30f},{2.2f,6.8f,.25f}};
    for(int k=0;k<4;k++){
        float cx=cl2[k][0]+s2_cloudX*0.55f; if(cx>10.5f) cx-=10.5f;
        drawCircle_S2(cx,cl2[k][1],cl2[k][2],30,cR,cG,cB);
    }

    // Grass
    glBegin(GL_QUADS);
        glColor3ub((unsigned char)(122*(1-n)+18*n),(unsigned char)(176*(1-n)+28*n),(unsigned char)(77*(1-n)+8*n));
        glVertex2f(0,2.5f); glVertex2f(9,2.5f);
        glColor3ub((unsigned char)(16*(1-n)+2*n),(unsigned char)(59*(1-n)+8*n),(unsigned char)(19*(1-n)+3*n));
        glVertex2f(9,5); glVertex2f(0,5);
    glEnd();

    // River
    glBegin(GL_QUADS);
        glColor3ub((unsigned char)(7*(1-n)+2*n),(unsigned char)(35*(1-n)+8*n),(unsigned char)(120*(1-n)+35*n));
        glVertex2f(0,0); glVertex2f(9,0);
        glColor3ub((unsigned char)(4*(1-n)+1*n),(unsigned char)(132*(1-n)+28*n),(unsigned char)(207*(1-n)+55*n));
        glVertex2f(9,2.5f); glVertex2f(0,2.5f);
    glEnd();

    // Wave lines
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glLineWidth(1.2f);
    for(int w=0;w<4;w++){
        float wy=0.4f+w*0.5f;
        glBegin(GL_LINE_STRIP);
        for(int x=0;x<=90;x++){
            float wx=x*0.1f;
            float wh=0.025f*sinf((wx*2.5f)+s2_waveOffset+w*1.2f);
            glColor4f(1,1,1,0.16f); glVertex2f(wx,wy+wh);
        }
        glEnd();
    }
    glDisable(GL_BLEND);

    // River ripples
    if (s2_rainOn) {
        for(int i=0;i<5;i++)
            if(s2_rippleActive[i])
                drawRipple_S2(s2_rippleX[i],0.4f+(i%3)*0.6f,s2_rippleRadius[i],s2_rippleAlpha[i]);
    }

    // Fence
    glLineWidth(4.0f); glColor3ub(145,110,4);
    glBegin(GL_LINES); glVertex2f(0,4.0f);glVertex2f(9,4.0f); glEnd();
    glBegin(GL_LINES); glVertex2f(0,4.1f);glVertex2f(9,4.1f); glEnd();
    glBegin(GL_LINES); glVertex2f(0,4.2f);glVertex2f(9,4.2f); glEnd();
    glBegin(GL_LINES); glVertex2f(0,4.3f);glVertex2f(9,4.3f); glEnd();
    float posts[]={0.2f,0.4f,0.6f,0.8f,1.6f,1.8f,2.0f,2.2f,4.1f,
                   6.4f,6.6f,6.8f,7.0f,7.2f,7.4f,7.6f,7.8f,8.0f,8.2f,8.4f,8.6f,8.8f};
    for(int p=0;p<22;p++){
        glBegin(GL_LINES); glVertex2f(posts[p],3.9f);glVertex2f(posts[p],4.4f); glEnd();
    }

    // House 1
    glBegin(GL_QUADS); glColor3ub(158,32,13);
        glVertex2f(2.2f,4.3f);glVertex2f(2.7f,4.8f);glVertex2f(2.8f,4.7f);glVertex2f(2.4f,4.3f); glEnd();
    glBegin(GL_POLYGON); glColor3ub(158,32,13);
        glVertex2f(2.7f,4.8f);glVertex2f(3.6f,4.8f);glVertex2f(4.0f,4.3f);glVertex2f(3.0f,4.3f); glEnd();
    glBegin(GL_POLYGON); glColor3ub(52,235,174);
        glVertex2f(2.4f,4.3f);glVertex2f(2.4f,3.6f);glVertex2f(3.0f,3.6f);glVertex2f(3.0f,4.3f); glEnd();
    glBegin(GL_LINES); glColor3ub(19,20,20);
        glVertex2f(3.0f,4.3f);glVertex2f(3.0f,3.5f); glEnd();
    glBegin(GL_POLYGON); glColor3ub(52,235,174);
        glVertex2f(3.9f,4.3f);glVertex2f(3.9f,3.6f);glVertex2f(3.0f,3.6f);glVertex2f(3.0f,4.3f); glEnd();
    glBegin(GL_QUADS); glColor3ub(158,32,13);
        glVertex2f(2.5f,3.9f);glVertex2f(2.8f,3.9f);glVertex2f(2.8f,4.3f);glVertex2f(2.5f,4.3f); glEnd();
    glBegin(GL_QUADS); glColor3ub(158,32,13);
        glVertex2f(3.3f,3.6f);glVertex2f(3.6f,3.6f);glVertex2f(3.6f,4.0f);glVertex2f(3.3f,4.0f); glEnd();
    glBegin(GL_TRIANGLES); glColor3ub(52,235,174);
        glVertex2f(2.4f,4.3f);glVertex2f(3.0f,4.3f);glVertex2f(2.8f,4.7f); glEnd();
    glBegin(GL_QUADS); glColor3ub(19,20,20);
        glVertex2f(2.3f,3.6f);glVertex2f(2.3f,3.5f);glVertex2f(4.1f,3.5f);glVertex2f(4.1f,3.6f); glEnd();
    if (n > 0.45f) {
        glBegin(GL_QUADS); glColor3ub(255,210,60);
            glVertex2f(2.5f,3.9f);glVertex2f(2.8f,3.9f);glVertex2f(2.8f,4.3f);glVertex2f(2.5f,4.3f); glEnd();
    }

    // House 2
    glBegin(GL_QUADS); glColor3ub(9,16,61);
        glVertex2f(4.0f,4.0f);glVertex2f(5.4f,4.0f);glVertex2f(5.8f,4.7f);glVertex2f(4.6f,4.7f); glEnd();
    glBegin(GL_QUADS); glColor3ub(9,16,61);
        glVertex2f(5.8f,4.7f);glVertex2f(6.4f,4.0f);glVertex2f(6.2f,4.0f);glVertex2f(5.7f,4.5f); glEnd();
    glBegin(GL_QUADS); glColor3ub(94,104,173);
        glVertex2f(4.2f,4.0f);glVertex2f(4.2f,3.0f);glVertex2f(5.4f,3.0f);glVertex2f(5.4f,4.0f); glEnd();
    glBegin(GL_LINES); glColor3ub(19,20,20);
        glVertex2f(5.4f,4.0f);glVertex2f(5.4f,3.0f); glEnd();
    glBegin(GL_QUADS); glColor3ub(94,104,173);
        glVertex2f(5.4f,4.0f);glVertex2f(5.4f,3.0f);glVertex2f(6.2f,3.0f);glVertex2f(6.2f,4.0f); glEnd();
    glBegin(GL_TRIANGLES); glColor3ub(94,104,173);
        glVertex2f(5.7f,4.5f);glVertex2f(5.4f,4.0f);glVertex2f(6.2f,4.0f); glEnd();
    glBegin(GL_QUADS); glColor3ub(9,16,61);
        glVertex2f(4.6f,3.0f);glVertex2f(5.0f,3.0f);glVertex2f(5.0f,3.5f);glVertex2f(4.6f,3.5f); glEnd();
    glBegin(GL_QUADS); glColor3ub(9,16,61);
        glVertex2f(5.6f,3.3f);glVertex2f(6.0f,3.3f);glVertex2f(6.0f,3.7f);glVertex2f(5.6f,3.7f); glEnd();
    glBegin(GL_QUADS); glColor3ub(19,20,20);
        glVertex2f(4.0f,2.9f);glVertex2f(6.5f,2.9f);glVertex2f(6.5f,3.0f);glVertex2f(4.0f,3.0f); glEnd();
    if (n > 0.45f) {
        glBegin(GL_QUADS); glColor3ub(255,210,60);
            glVertex2f(5.6f,3.3f);glVertex2f(6.0f,3.3f);glVertex2f(6.0f,3.7f);glVertex2f(5.6f,3.7f); glEnd();
    }

    // Boat
    glBegin(GL_POLYGON); glColor3ub(1,3,15);
        glVertex2f(2.1f+s2_boatX,1.0f);glVertex2f(2.5f+s2_boatX,0.7f);
        glVertex2f(4.0f+s2_boatX,0.7f);glVertex2f(4.5f+s2_boatX,1.0f);
        glVertex2f(4.0f+s2_boatX,0.9f);glVertex2f(2.5f+s2_boatX,0.9f);
    glEnd();
    glBegin(GL_QUADS); glColor3ub(156,69,8);
        glVertex2f(2.5f+s2_boatX,0.9f);glVertex2f(4.0f+s2_boatX,0.9f);
        glVertex2f(4.0f+s2_boatX,1.3f);glVertex2f(2.5f+s2_boatX,1.3f);
    glEnd();
    glLineWidth(2.0f); glColor3ub(214,168,28);
    glBegin(GL_LINES);
        glVertex2f(2.5f+s2_boatX,1.0f);glVertex2f(4.0f+s2_boatX,1.0f);
        glVertex2f(2.5f+s2_boatX,1.1f);glVertex2f(4.0f+s2_boatX,1.1f);
        glVertex2f(2.5f+s2_boatX,1.2f);glVertex2f(4.0f+s2_boatX,1.2f);
        glVertex2f(2.6f+s2_boatX,0.9f);glVertex2f(2.6f+s2_boatX,1.3f);
        glVertex2f(2.8f+s2_boatX,0.9f);glVertex2f(2.8f+s2_boatX,1.3f);
        glVertex2f(3.0f+s2_boatX,0.9f);glVertex2f(3.0f+s2_boatX,1.3f);
        glVertex2f(3.2f+s2_boatX,0.9f);glVertex2f(3.2f+s2_boatX,1.3f);
        glVertex2f(3.4f+s2_boatX,0.9f);glVertex2f(3.4f+s2_boatX,1.3f);
        glVertex2f(3.6f+s2_boatX,0.9f);glVertex2f(3.6f+s2_boatX,1.3f);
        glVertex2f(3.8f+s2_boatX,0.9f);glVertex2f(3.8f+s2_boatX,1.3f);
    glEnd();
    glLineWidth(8.0f); glColor3ub(156,69,8);
    glBegin(GL_LINES);
        glVertex2f(4.0f+s2_boatX,0.9f);glVertex2f(4.0f+s2_boatX,2.3f);
    glEnd();
    glBegin(GL_POLYGON); glColor3ub(152,203,245);
        glVertex2f(4.0f+s2_boatX,2.2f);glVertex2f(4.0f+s2_boatX,1.8f);
        glVertex2f(4.1f+s2_boatX,1.6f);glVertex2f(4.5f+s2_boatX,2.0f);
    glEnd();
    glBegin(GL_POLYGON); glColor3ub(152,203,245);
        glVertex2f(4.1f+s2_boatX,1.6f);glVertex2f(4.0f+s2_boatX,0.9f);
        glVertex2f(4.5f+s2_boatX,1.7f);glVertex2f(4.5f+s2_boatX,2.0f);
    glEnd();
    glBegin(GL_TRIANGLES); glColor3ub(152,203,245);
        glVertex2f(3.7f+s2_boatX,2.0f);glVertex2f(4.0f+s2_boatX,1.8f);glVertex2f(4.0f+s2_boatX,2.2f);
    glEnd();

    // Tree trunk
    glBegin(GL_QUADS); glColor3ub(87,34,3);
        glVertex2f(0.9f,4.4f);glVertex2f(0.5f,3.0f);glVertex2f(1.4f,3.0f);glVertex2f(1.4f,4.4f); glEnd();
    glBegin(GL_QUADS); glColor3ub(87,34,3);
        glVertex2f(0.9f,4.4f);glVertex2f(1.2f,4.4f);glVertex2f(0.6f,5.6f);glVertex2f(0.4f,5.4f); glEnd();
    glBegin(GL_QUADS); glColor3ub(87,34,3);
        glVertex2f(1.2f,4.4f);glVertex2f(1.4f,4.4f);glVertex2f(2.0f,5.8f);glVertex2f(1.8f,5.8f); glEnd();

    // Tree foliage
    unsigned char fR=(unsigned char)(9*(1-n)+2*n);
    unsigned char fG=(unsigned char)(61*(1-n)+14*n);
    unsigned char fB=(unsigned char)(7*(1-n)+2*n);
    float leaves[8][3]={
        {0.2f,5.5f,.35f},{0.5f,6.0f,.45f},{0.9f,5.7f,.43f},{1.0f,6.2f,.40f},
        {1.7f,5.8f,.30f},{1.8f,6.4f,.42f},{2.4f,6.4f,.42f},{2.2f,5.9f,.38f}
    };
    for(int k=0;k<8;k++) drawCircle_S2(leaves[k][0],leaves[k][1],leaves[k][2],40,fR,fG,fB);

    // Rain
    if (s2_rainOn) {
        glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        glLineWidth(1.0f);
        glBegin(GL_LINES);
        for(int i=0;i<150;i++){
            glColor4f(0.55f,0.72f,0.98f,0.58f);
            glVertex2f(s2_rainX[i],        s2_rainY[i]);
            glVertex2f(s2_rainX[i]+0.022f, s2_rainY[i]-0.10f);
        }
        glEnd();
        glDisable(GL_BLEND);
    }

    glutSwapBuffers();
}

//  UNIFIED DISPLAY CALLBACK
void display()
{
    if (currentScene == 1) displayScene1();
    else                   displayScene2();
}


//  SCENE 1 — UPDATE
void updateScene1()
{
    s1_angle += 0.08f;
    if (s1_angle > 2*PI) s1_angle -= 2*PI;

    // Bird
    s1_birdX += 0.035f * s1_birdDir;
    s1_birdWingY += 0.05f;
    if (s1_birdWingY >  1.0f) s1_birdWingY = -1.0f;
    if (s1_birdX >  10.5f) s1_birdDir = -1.0f;
    if (s1_birdX <  -1.5f) s1_birdDir =  1.0f;

    // Clouds
    float spd=0.008f;
    s1_cloud1X+=spd; s1_cloud2X+=spd*0.7f; s1_cloud3X+=spd*1.2f;
    if(s1_cloud1X>10.5f) s1_cloud1X=-2.0f;
    if(s1_cloud2X>10.5f) s1_cloud2X=-2.0f;
    if(s1_cloud3X>10.5f) s1_cloud3X=-2.0f;

    // Rain
    if (s1_isRain) {
        for(int k=0;k<8;k++){
            if(s1_dropCount<S1_MAX_DROPS){
                s1_dropX[s1_dropCount]=(float)rand()/(RAND_MAX/9.0f);
                s1_dropY[s1_dropCount]=8.0f;
                s1_dropSpeed[s1_dropCount]=0.06f+(rand()%40)/1000.0f;
                s1_dropCount++;
            }
        }
        for(int i=0;i<s1_dropCount;){
            s1_dropY[i]-=s1_dropSpeed[i];
            if(s1_dropY[i]<=0.0f){
                s1_dropX[i]=s1_dropX[s1_dropCount-1];
                s1_dropY[i]=s1_dropY[s1_dropCount-1];
                s1_dropSpeed[i]=s1_dropSpeed[s1_dropCount-1];
                s1_dropCount--;
            } else i++;
        }
    }

    // Cars
    s1_angle1+=2.0f;
    s1_car1Move+=0.02f; if(s1_car1Move>10.0f) s1_car1Move=-1.0f;
    s1_car2Move-=0.02f; if(s1_car2Move<-1.0f) s1_car2Move=10.0f;

    // Boat & planes
    s1_boatX+=0.015f; if(s1_boatX>9.5f) s1_boatX=-0.5f;
    s1_plane1X+=0.018f; if(s1_plane1X>11.0f) s1_plane1X=-2.0f;
    s1_plane2X+=0.012f; if(s1_plane2X>11.0f) s1_plane2X=-2.0f;
}

//  SCENE 2 — UPDATE
void updateScene2()
{
    s2_boatX+=0.007f; if(s2_boatX>6.9f) s2_boatX=-5.0f;

    float target=s2_nightMode?1.0f:0.0f;
    float diff=target-s2_dayNight;
    if(diff> 0.0004f) s2_dayNight+=0.0006f;
    if(diff<-0.0004f) s2_dayNight-=0.0006f;

    s2_cloudX+=0.0012f; if(s2_cloudX>10.5f) s2_cloudX=0.0f;
    s2_waveOffset+=0.015f; if(s2_waveOffset>2*PI) s2_waveOffset-=2*PI;

    if (s2_rainOn) {
        for(int i=0;i<150;i++){
            s2_rainY[i]-=0.022f;
            s2_rainX[i]+=0.005f;
            if(s2_rainY[i]<-0.2f){
                s2_rainY[i]=8.1f;
                s2_rainX[i]=(float)(rand()%900)/100.0f;
            }
        }
        s2_rippleTimer+=0.016f;
        if(s2_rippleTimer>0.70f){
            s2_rippleTimer=0.0f;
            for(int i=0;i<5;i++){
                if(!s2_rippleActive[i]){
                    s2_rippleActive[i]=1; s2_rippleRadius[i]=0.01f;
                    s2_rippleAlpha[i]=0.80f;
                    s2_rippleX[i]=0.6f+(float)(rand()%780)/100.0f;
                    break;
                }
            }
        }
        for(int i=0;i<5;i++){
            if(s2_rippleActive[i]){
                s2_rippleRadius[i]+=0.004f;
                s2_rippleAlpha[i] -=0.010f;
                if(s2_rippleAlpha[i]<=0.0f) s2_rippleActive[i]=0;
            }
        }
    }
}

//  UNIFIED TIMER CALLBACK
void update(int value)
{
    // Always update the active scene; idle the other
    if (currentScene == 1) updateScene1();
    else                   updateScene2();

    glutPostRedisplay();
    glutTimerFunc(30, update, 0);
}

//  UNIFIED KEYBOARD CALLBACK
void keyboard(unsigned char key, int x, int y)
{
    //Scene switching
    if (key == '1') { currentScene = 1; glutPostRedisplay(); return; }
    if (key == '2') { currentScene = 2; glutPostRedisplay(); return; }

    //Scene-specific keys
    if (currentScene == 1) {
        if (key=='d'||key=='D') s1_isDay=true;
        if (key=='n'||key=='N') s1_isDay=false;
        if (key=='r'||key=='R') {
            s1_isRain=!s1_isRain;
            if(!s1_isRain) s1_dropCount=0;
        }
    } else {
        if (key=='n'||key=='N') s2_nightMode=!s2_nightMode;
        if (key=='r'||key=='R') {
            s2_rainOn=!s2_rainOn;
            if(s2_rainOn) s2_initRain();
        }
        if (key==27) exit(0);
    }
    glutPostRedisplay();
}

//  MAIN
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 800);
    glutCreateWindow("Scenes  |  1=Road Scene  2=Village Scene  |  D/N=Day/Night  R=Rain  ESC=Exit");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    gluOrtho2D(0, 9, 0, 8);
    glShadeModel(GL_SMOOTH);

    s2_initRain();
    s2_initRipples();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, update, 0);
    glutMainLoop();
    return 0;
}
