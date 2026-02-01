#include <windows.h>
#include <mmsystem.h> // For PlaySound
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string>
#define PI 3.14159265358979323846

int isCoverPage=1;
int isMusic=1;
int isSettings=0;
int playGameOverSound=1;
int gameState=1;
int highScore = 0;
int scoreSaved = 0;
int gameStarted=0;
int fire = 0;
float ballY = 35.0f;
float ballSpeed = 8.0f;
int score=0;
int scoreIncrease=5;
int live=3;
int gameOver=0;
char chars[] = {'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z','a','b','c','d','e','f',
                'g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z','0','1','2','3','4','5','6','7','8','9'};
char c1=chars[(rand()%62)];
char c2=chars[(rand()%62)];
int  bl1=(rand()%5)+1;
int  bl2=(rand()%5)+1;
int cannonX=400;
int rndmX1=rand()%700+1;//balloons random position for x axis
int rndmX2=rand()%700+1;//ia
float baloon1 = 500.0f;   // baloon position1
float bspeed1 = 1.0f;
float baloon2 = 500.0f;   // baloon position2
float bspeed2 = 0.75f;
int level=1;

float xDay = -57.0f;   // Sun/Moon X position
float speed = 0.4f;
int cloud1=(rand() % 3)+1;
int cloud2=(rand() % 3)+1;
int cloud3=(rand() % 3)+1;
float xCloud1 = 990;
float speed1 = 0.7f;
float xCloud2 = -400.0f;
float speed2 = 1.5f;
float xCloud3 = 990;
float speed3 = 2.5f;
bool isDay = true;


void update(int value){
    xDay += speed;
    if (xDay > 820)
    {
        xDay = -60;      // reset to left

        if(isDay==true){ //day night shift
            isDay=false;
        }else{
            isDay=true;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);   // ~60 FPS
}
void updateCloud1(int value){
    xCloud1 -= speed1;

    if (xCloud1 < -600)   // FULLY OFF SCREEN
    {
        xCloud1 = 990;        // start outside right
        cloud1 = rand() % 3 + 1;  // 1,2,3 (IMPORTANT)
    }

    glutPostRedisplay();
    glutTimerFunc(16, updateCloud1, 0);
}
void updateCloud2(int value){
    xCloud2 += speed2;

    if (xCloud2 > 1200)   // FULLY OFF SCREEN
    {
        xCloud2 = -400;      // start outside left
        cloud2 = rand() % 3 + 1;
    }

    glutPostRedisplay();
    glutTimerFunc(16, updateCloud2, 0);
}
void updateCloud3(int value){
    xCloud3 -= speed3;

    if (xCloud3 < -400)
    {
        xCloud3 = 990;
        cloud3 = rand() % 3 + 1;
    }

    glutPostRedisplay();
    glutTimerFunc(16, updateCloud3, 0);
}
void updateLevel(){
    if (gameStarted==1 && gameOver==0) {
        if(score>0 && score<50) {
            level = 1;
        }
        else if (score >= 50 && score < 100) {
            level = 2;
        } else if (score >= 100 && score < 150) {
            level = 3;
        } else if (score >= 150&& score < 200) {
            level = 4; // etc
        }else if (score >= 200 && score<250) {
            level = 5; // etc
        }else if (score >= 250 ) {
            level = 6; // etc
        }

        bspeed1 = 1.f + 0.75f * (level - 1);
        bspeed2 = 0.75f + 0.5f * (level - 1);
    }
}
void baloonUpdate1(int value){
    if (gameStarted==1 && gameOver==0) {
        baloon1 -= bspeed1;

        if (baloon1 <0)
        {
            baloon1 = 600;      // reset to bottom
            c1=chars[(rand()%62)];
            bl1=(rand()%5)+1;
            rndmX1=(rand()%700)+1;
            live--;
        }

    }
    glutPostRedisplay();
    glutTimerFunc(16, baloonUpdate1, 0);   // ~60 FPS
}
void baloonUpdate2(int value){
    if (gameStarted==1 && gameOver==0) {
        baloon2-= bspeed2;
        if (baloon2 <0)
        {
            baloon2 = 600;      // reset to bottom

            c2=chars[(rand()%62)];
            bl2=(rand()%5)+1;
            rndmX2=(rand()%700)+1;
            live--;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16, baloonUpdate2, 0);   // ~60 FPS
}
void cannonBallUpdate(int value){
    if (gameStarted==1 && gameOver==0) {
            if (fire) {
            ballY += ballSpeed;

            // Collision with balloon 1
            if (abs(cannonX - (50 + rndmX1)) < 25 &&
                abs(ballY - baloon1) < 25) {

                score += scoreIncrease;    // score up
                baloon1 = 600;             // pop balloon
                fire = 0;
                ballY = 35;
                c1=chars[(rand()%62)];
                bl1=(rand()%5)+1;
                rndmX1=(rand()%700)+1;

                updateLevel();
                }

                // Collision with balloon 2
                if (abs(cannonX - (50 + rndmX2)) < 25 &&
                    abs(ballY - baloon2) < 25) {

                    score += scoreIncrease;
                    baloon2 = 600;
                    fire = 0;
                    ballY = 35;
                    c2=chars[(rand()%62)];
                    bl2=(rand()%5)+1;
                    rndmX2=(rand()%700)+1;
                    updateLevel();
                }

                // Missed shot → reset
                if (ballY > 600) {
                    fire = 0;
                    ballY = 35;
                }
            }
    }

    glutPostRedisplay();
    glutTimerFunc(16, cannonBallUpdate, 0);
}
void drawText(const char* text, float x, float y, void* font) {
    glColor3ub(0, 0, 0); // text color (black)
    glRasterPos2f(x, y);
    for (int i = 0; text[i] != '\0'; i++) {
        glutBitmapCharacter(font, text[i]);
    }
}
void init() {
    // Set up 2D orthographic viewing region
    glMatrixMode(GL_PROJECTION);      // Switch to the projection matrix
    glLoadIdentity();                 // Reset projection matrix
    gluOrtho2D(0.0, 800.0, 0.0, 600.0); // Set the 2D clipping area
}
void drawBaloon(int n,char letter){
    char str[2];      // create a string of length 2
    str[0] = letter;  // assign your single character
    str[1] = '\0';    // null terminate

    int i;
    GLfloat x; GLfloat y; GLfloat radius;
    int triangleAmount = 100;
    GLfloat twicePi = 2.0f * PI;

    if(n==1){
    glPushMatrix();
    glTranslatef(-200,-200, 0);
    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(73, 9, 184);//lowertriangle
    glVertex2f(200,168);
    glVertex2f(184,190);
    glVertex2f(216,190);
    glEnd();
    glLineWidth(2);//ropeee
    glBegin(GL_LINES);
    glColor3ub(73, 9, 184);
    glVertex2f(200,173);
    glVertex2f(200,155);
    glEnd();
    x=200; y=200; radius =20;
    glColor3ub(85, 64, 122);
    glBegin(GL_TRIANGLE_FAN);//uppercircle of baloon
    glVertex2f(x, y);
    glColor3ub(73, 9, 184);
    for(i = 0; i <= triangleAmount;i++)
    {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
    drawText(str, x - 5, y - 5, GLUT_BITMAP_HELVETICA_18);
    glPopMatrix();
    ////////////////Baloon End
    }
    else if(n==2){
    glPushMatrix();
    glTranslatef(-200,-200, 0);
    ////////////Baloon
    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(40, 140, 60);//lowertriangle
    glVertex2f(200,168);
    glVertex2f(184,190);
    glVertex2f(216,190);
    glEnd();
    glLineWidth(2);//ropeee
    glBegin(GL_LINES);
    glVertex2f(200,173);
    glVertex2f(200,155);
    glEnd();
    x=200; y=200; radius =20;
    glColor3ub(120, 200, 140);   // center
    glBegin(GL_TRIANGLE_FAN);//uppercircle of baloon
    glVertex2f(x, y);
    glColor3ub(40, 140, 60);
    for(i = 0; i <= triangleAmount;i++)
    {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
    drawText(str, x - 5, y - 5, GLUT_BITMAP_HELVETICA_18);
    ////////////////Baloon End
    glPopMatrix();
    }
    else if(n==3){
    glPushMatrix();//red Baloon
    glTranslatef(-200,-200, 0);
    ////////////Baloon
    glBegin(GL_TRIANGLE_FAN);
   glColor3ub(170, 20, 20);//lowertriangle
    glVertex2f(200,168);
    glVertex2f(184,190);
    glVertex2f(216,190);
    glEnd();
    glLineWidth(2);//ropeee
    glBegin(GL_LINES);
    glVertex2f(200,173);
    glVertex2f(200,155);
    glEnd();
    x=200; y=200; radius =20;
    glColor3ub(220, 80, 80);     // center
    glBegin(GL_TRIANGLE_FAN);//uppercircle of baloon
    glVertex2f(x, y);
    glColor3ub(170, 20, 20);
    for(i = 0; i <= triangleAmount;i++)
    {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
    drawText(str, x - 5, y - 5, GLUT_BITMAP_HELVETICA_18);
    ////////////////Baloon End
    glPopMatrix();
    }else if(n==4){
    glPushMatrix();//Yellow baloon
    glTranslatef(-200,-200, 0);
    ////////////Baloon
    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(200, 150, 20);//lowertriangle
    glVertex2f(200,168);
    glVertex2f(184,190);
    glVertex2f(216,190);
    glEnd();
    glLineWidth(2);//ropeee
    glBegin(GL_LINES);
    glVertex2f(200,173);
    glVertex2f(200,155);
    glEnd();
    x=200; y=200; radius =20;
    glColor3ub(255, 220, 120);     // center
    glBegin(GL_TRIANGLE_FAN);//uppercircle of baloon
    glVertex2f(x, y);
    glColor3ub(200, 150, 20);
    for(i = 0; i <= triangleAmount;i++)
    {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
    drawText(str, x - 5, y - 5, GLUT_BITMAP_HELVETICA_18);
    ////////////////Baloon End
    glPopMatrix();
    }
    else if(n==5){
    glPushMatrix();//Blue baloon
    glTranslatef(-200,-200, 0);
    ////////////Baloon
    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(30, 80, 170);//lowertriangle
    glVertex2f(200,168);
    glVertex2f(184,190);
    glVertex2f(216,190);
    glEnd();
    glLineWidth(2);//ropeee
    glBegin(GL_LINES);
    glVertex2f(200,173);
    glVertex2f(200,155);
    glEnd();
    x=200; y=200; radius =20;
    glColor3ub(120, 160, 230);     // center
    glBegin(GL_TRIANGLE_FAN);//uppercircle of baloon
    glVertex2f(x, y);
    glColor3ub(30, 80, 170);
    for(i = 0; i <= triangleAmount;i++)
    {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
    drawText(str, x - 5, y - 5, GLUT_BITMAP_HELVETICA_18);
    ////////////////Baloon End
    glPopMatrix();

    }
}
void cannonBall(){
    int i;
    // === CHANGED: y now moves ===
    GLfloat x = cannonX, y = ballY; GLfloat radius = 8.0f;
    int triangleAmount = 100;
    GLfloat twicePi = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(153, 15, 5);
    glVertex2f(x, y);
    glColor3ub(199, 21, 8);
    for (i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
}
void drawCannon() {

    glPushMatrix();
    glTranslatef(cannonX,0,0);
    glPushMatrix();
    glTranslatef(-199,0,0);
    int i;
    GLfloat x = 199, y = 35, radius = 20.0f;
    int triangleAmount = 100;
    GLfloat twicePi = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(45, 45, 48);
    glVertex2f(x, y);
    glColor3ub(2, 1, 15);
    for (i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();

     glBegin(GL_LINE_LOOP);
    glColor3ub(45, 45, 48);
    glVertex2f(x, y);
    glColor3ub(230,200,200);
    for (i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();


    glBegin(GL_TRIANGLE_FAN);//upper cannon
    glColor3ub(2, 1, 15);
    glVertex2f(179, 35);
    glVertex2f(221, 35);
    glColor3ub(21, 20, 28);
    glVertex2f(211, 70);
    glVertex2f(189, 70);
    glEnd();

    glBegin(GL_LINE_LOOP);//upper cannon
    glColor3ub(237, 200, 200);
    glVertex2f(179, 35);
    glVertex2f(221, 35);
    glColor3ub(80, 80, 85);
    glVertex2f(211, 70);
    glVertex2f(189, 70);
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//cannon holder
    glColor3ub(92, 64, 38);
    glVertex2f(187, 15);
    glVertex2f(199, 35);
    glVertex2f(212, 15);
    glVertex2f(222, 15);
    glColor3ub(55, 35, 20);
    glVertex2f(222, 5);
    glVertex2f(176, 5);
    glVertex2f(176, 15);
    glEnd();

    glPopMatrix();
    glPopMatrix();
}
void renderBitmapString(float x, float y, float z, void *font, char *string){
    char *c;
    glRasterPos3f(x, y,z);
    for (c=string; *c != '\0'; c++)
    {
        glutBitmapCharacter(font, *c);
    }
}
void drawGrash(){
    int i;
    GLfloat x; GLfloat y; GLfloat radius;
    int triangleAmount = 100;
    GLfloat twicePi = 2.0f * PI;

    x=80; y=40; radius =5;
    glColor3ub(201, 247, 35);
    glBegin(GL_TRIANGLE_FAN);//uppercircle of baloon
    glVertex2f(x, y);
    glColor3ub(201, 247, 35);
    for(i = 0; i <= triangleAmount;i++)
    {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();

    glPushMatrix();
    glTranslatef(8,0, 0);
     x=80; y=40; radius =5;
    glBegin(GL_TRIANGLE_FAN);//uppercircle of baloon
    glVertex2f(x, y);
    glColor3ub(201, 247, 35);
    for(i = 0; i <= triangleAmount;i++)
    {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(8,5, 0);
     x=80; y=40; radius =5;
    glBegin(GL_TRIANGLE_FAN);//uppercircle of baloon
    glVertex2f(x, y);
    glColor3ub(201, 247, 35);
    for(i = 0; i <= triangleAmount;i++)
    {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0,5, 0);
     x=80; y=40; radius =5;
    glBegin(GL_TRIANGLE_FAN);//uppercircle of baloon
    glVertex2f(x, y);
    glColor3ub(201, 247, 35);
    for(i = 0; i <= triangleAmount;i++)
    {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(4,2.5, 0);
     x=80; y=40; radius =5;
     glColor3ub(107, 112, 40);
    glBegin(GL_TRIANGLE_FAN);//uppercircle of baloon
    glVertex2f(x, y);
    glColor3ub(107, 112, 40);
    for(i = 0; i <= triangleAmount;i++)
    {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
    glPopMatrix();

}
void drawCloud(int n){
    int i;
    GLfloat x; GLfloat y; GLfloat radius;
    int triangleAmount = 100;
    GLfloat twicePi = 2.0f * PI;

    if(n==1){
         i=0;
    x=350.0f;  y=422.0f; radius =28.0f;
    glBegin(GL_TRIANGLE_FAN);
    //glColor3ub(232, 237, 237);
    glVertex2f(x, y);
    for(i = 0; i <= triangleAmount; i++)
    {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();

    glPushMatrix();
    glTranslatef(-22,0,0);
    i=0;
    x=350.0f;  y=422.0f; radius =20.0f;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for(i = 0; i <= triangleAmount; i++)
    {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-35,-3,0);
    i=0;
    x=350.0f;  y=422.0f; radius =15.0f;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for(i = 0; i <= triangleAmount; i++)
    {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(22,0,0);
    i=0;
    x=350.0f;  y=422.0f; radius =20.0f;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for(i = 0; i <= triangleAmount; i++)
    {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(35,3,0);
    i=0;
    x=350.0f;  y=422.0f; radius =15.0f;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for(i = 0; i <= triangleAmount; i++)
    {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
    glPopMatrix();
    //cloudend
    }
    else if(n==2){

        glPushMatrix();
        glTranslatef(0,0,0);
        i=0;
        x=350.0f;  y=422.0f; radius =28.0f;
        glBegin(GL_TRIANGLE_FAN);
        //glColor3ub(232, 237, 237);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();

        glPushMatrix();
        glTranslatef(-22,0,0);
        i=0;
        x=350.0f;  y=422.0f; radius =20.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(-36,-3,0);
        i=0;
        x=350.0f;  y=422.0f; radius =15.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(22,0,0);
        i=0;
        x=350.0f;  y=422.0f; radius =20.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(36,-3,0);
        i=0;
        x=350.0f;  y=422.0f; radius =15.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(48,-3,0);
        i=0;
        x=350.0f;  y=422.0f; radius =10.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-48,-3,0);
        i=0;
        x=350.0f;  y=422.0f; radius =10.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();
        //cloudend
        glPopMatrix();

    }
    else if(n==3){


        glPushMatrix();
        glTranslatef(-240,-13,0);
        i=0;
        x=350.0f;  y=422.0f; radius =28.0f;
        glBegin(GL_TRIANGLE_FAN);
        //glColor3ub(232, 237, 237);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();

        glPushMatrix();
        glTranslatef(-22,0,0);
        i=0;
        x=350.0f;  y=422.0f; radius =20.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(-36,-3,0);
        i=0;
        x=350.0f;  y=422.0f; radius =15.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(22,0,0);
        i=0;
        x=350.0f;  y=422.0f; radius =20.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(36,-3,0);
        i=0;
        x=350.0f;  y=422.0f; radius =15.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(48,-3,0);
        i=0;
        x=350.0f;  y=422.0f; radius =10.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-48,-3,0);
        i=0;
        x=350.0f;  y=422.0f; radius =10.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-200,-40,0);
        i=0;
        x=350.0f;  y=422.0f; radius =28.0f;
        glBegin(GL_TRIANGLE_FAN);
        //glColor3ub(232, 237, 237);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();

        glPushMatrix();
        glTranslatef(-22,0,0);
        i=0;
        x=350.0f;  y=422.0f; radius =20.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(-36,-3,0);
        i=0;
        x=350.0f;  y=422.0f; radius =15.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(22,0,0);
        i=0;
        x=350.0f;  y=422.0f; radius =20.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(36,-3,0);
        i=0;
        x=350.0f;  y=422.0f; radius =15.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(48,-3,0);
        i=0;
        x=350.0f;  y=422.0f; radius =10.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-48,-3,0);
        i=0;
        x=350.0f;  y=422.0f; radius =10.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
        glEnd();
        glPopMatrix();
        glPopMatrix();

    }

}
void drawSun(){

    int i;

    GLfloat x=0.0f; GLfloat y=522.0f; GLfloat radius =35.0f;
    int triangleAmount = 100; //# of lines used to draw circle

    //GLfloat radius = 0.8f; //radius
    GLfloat twicePi = 2.0f * PI;

        glColor3ub(255, 255, 230);

    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); // center of circle
        glColor3ub(255, 190, 60);
        for(i = 0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
    glEnd();
}
void drawMoon(){

    ///////Circle start-----MOON
    int i;
    GLfloat x=0.0f; GLfloat y=522.0f; GLfloat radius =28.0f;
    int triangleAmount = 100;
    GLfloat twicePi = 2.0f * PI;
    glColor3ub(117, 119, 120);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    glColor3ub(225, 225, 225);

    for(i = 0; i <= triangleAmount;i++)
    {

        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
//////Moon end

}
void drawHouse(){
    /////////////////building shadow
    glPushMatrix();
    glTranslatef(-240,20,0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(130,32);//1
        glVertex2f(130, 140);//1
        glVertex2f(160,240);//1
        glVertex2f(195, 140);//1
        glVertex2f(195,32);//2
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(200, 170);//1
        glVertex2f(260, 170);//1
        glVertex2f(260,32);//2
        glVertex2f(200,32);//1
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(265, 150);//1
        glVertex2f(273, 150);//1
        glVertex2f(273,32);//2
        glVertex2f(265,32);//1
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(275, 150);//1
        glVertex2f(285, 150);//1
        glVertex2f(285,32);//2
        glVertex2f(275,32);//1
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(292, 140);//1
        glVertex2f(292, 150);//1
        glVertex2f(313,150);//2
        glVertex2f(313,140);//2
        glVertex2f(320,140);//2
        glVertex2f(320, 32);//4
        glVertex2f(287, 32);//5
        glVertex2f(287, 140);//1
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(330, 140);//1
        glVertex2f(352,140);//2
        glVertex2f(360,120);//2
        glVertex2f(360, 32);//4
        glVertex2f(325, 32);//5
        glVertex2f(325, 120);//1
    glEnd();
    glPopMatrix();

    //..........................................................................................

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(130,32);//1
        glVertex2f(130, 140);//1
        glVertex2f(160,240);//1
        glVertex2f(195, 140);//1
        glVertex2f(195,32);//2
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(200, 170);//1
        glVertex2f(260, 170);//1
        glVertex2f(260,32);//2
        glVertex2f(200,32);//1
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(265, 150);//1
        glVertex2f(273, 150);//1
        glVertex2f(273,32);//2
        glVertex2f(265,32);//1
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(275, 150);//1
        glVertex2f(285, 150);//1
        glVertex2f(285,32);//2
        glVertex2f(275,32);//1
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(292, 140);//1
        glVertex2f(292, 150);//1
        glVertex2f(313,150);//2
        glVertex2f(313,140);//2
        glVertex2f(320,140);//2
        glVertex2f(320, 32);//4
        glVertex2f(287, 32);//5
        glVertex2f(287, 140);//1
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(330, 140);//1
        glVertex2f(352,140);//2
        glVertex2f(360,120);//2
        glVertex2f(360, 32);//4
        glVertex2f(325, 32);//5
        glVertex2f(325, 120);//1
    glEnd();

    //////////////////////////////////////////////////////////

    glPushMatrix();
    glTranslatef(180,-40,0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(130,32);//1
        glVertex2f(130, 140);//1
        glVertex2f(160,240);//1
        glVertex2f(195, 140);//1
        glVertex2f(195,32);//2
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(200, 170);//1
        glVertex2f(260, 170);//1
        glVertex2f(260,32);//2
        glVertex2f(200,32);//1
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(265, 150);//1
        glVertex2f(273, 150);//1
        glVertex2f(273,32);//2
        glVertex2f(265,32);//1
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(275, 150);//1
        glVertex2f(285, 150);//1
        glVertex2f(285,32);//2
        glVertex2f(275,32);//1
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(292, 140);//1
        glVertex2f(292, 150);//1
        glVertex2f(313,150);//2
        glVertex2f(313,140);//2
        glVertex2f(320,140);//2
        glVertex2f(320, 32);//4
        glVertex2f(287, 32);//5
        glVertex2f(287, 140);//1
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(330, 140);//1
        glVertex2f(352,140);//2
        glVertex2f(360,120);//2
        glVertex2f(360, 32);//4
        glVertex2f(325, 32);//5
        glVertex2f(325, 120);//1
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(430,30,0);

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(200, 170);//1
        glVertex2f(260, 170);//1
        glVertex2f(260,32);//2
        glVertex2f(200,32);//1
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(265, 150);//1
        glVertex2f(273, 150);//1
        glVertex2f(273,32);//2
        glVertex2f(265,32);//1
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(275, 150);//1
        glVertex2f(285, 150);//1
        glVertex2f(285,32);//2
        glVertex2f(275,32);//1
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(292, 140);//1
        glVertex2f(292, 150);//1
        glVertex2f(313,150);//2
        glVertex2f(313,140);//2
        glVertex2f(320,140);//2
        glVertex2f(320, 32);//4
        glVertex2f(287, 32);//5
        glVertex2f(287, 140);//1
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(330, 140);//1
        glVertex2f(352,140);//2
        glVertex2f(360,120);//2
        glVertex2f(360, 32);//4
        glVertex2f(325, 32);//5
        glVertex2f(325, 120);//1
    glEnd();
    glPopMatrix();

///////////////////////////////////////////////

    glPushMatrix();
    glTranslatef(20,-20,0);
    glPushMatrix();
    glTranslatef(300,30,0);

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(200, 170);//1
        glVertex2f(260, 170);//1
        glVertex2f(260,32);//2
        glVertex2f(200,32);//1
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(180,30,0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(265, 150);//1
        glVertex2f(273, 150);//1
        glVertex2f(273,32);//2
        glVertex2f(265,32);//1
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(210,30,0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(275, 150);//1
        glVertex2f(285, 150);//1
        glVertex2f(285,32);//2
        glVertex2f(275,32);//1
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(170,30,0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(292, 140);//1
        glVertex2f(292, 150);//1
        glVertex2f(313,150);//2
        glVertex2f(313,140);//2
        glVertex2f(320,140);//2
        glVertex2f(320, 32);//4
        glVertex2f(287, 32);//5
        glVertex2f(287, 140);//1
    glEnd();
    glPopMatrix();


    glPushMatrix();
    glTranslatef(240,30,0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(194, 201, 209);
        glVertex2f(330, 140);//1
        glVertex2f(352,140);//2
        glVertex2f(360,120);//2
        glVertex2f(360, 32);//4
        glVertex2f(325, 32);//5
        glVertex2f(325, 120);//1
    glEnd();
    glPopMatrix();
    glPopMatrix();


    ////////////////////////////////BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(166, 93, 65);
        glVertex2f(430.8, 135.98);//1
        glVertex2f(455.8,135.98);//2
        glVertex2f(455.8, 119.98);//4
        glVertex2f(430.8, 119.98);//5
    glEnd();
     glLineWidth(2);
    glBegin(GL_LINE_LOOP);//brickHouse
        glColor3ub(61, 49, 45);
        glVertex2f(430.8, 135.98);//1
        glVertex2f(455.8,135.98);//2
        glVertex2f(455.8, 119.98);//4
        glVertex2f(430.8, 119.98);//5
    glEnd();
    glLineWidth(10);
    glBegin(GL_LINES);//brickHouse
        glColor3ub(66, 22, 5);
        glVertex2f(421.8, 119.98);//1
        glVertex2f(478.8,119.98);//2
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(140, 43, 4);
        glVertex2f(421.8, 119.98);//1
        glVertex2f(478.8,119.98);//2
        glVertex2f(478.8, 32);//4
        glVertex2f(421.8, 32);//5
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0,-20, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0,-40, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0,-60, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPopMatrix();


    glPushMatrix();
    glTranslatef(100,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(166, 93, 65);
        glVertex2f(430.8, 135.98);//1
        glVertex2f(455.8,135.98);//2
        glVertex2f(455.8, 119.98);//4
        glVertex2f(430.8, 119.98);//5
    glEnd();
     glLineWidth(2);
    glBegin(GL_LINE_LOOP);//brickHouse
        glColor3ub(61, 49, 45);
        glVertex2f(430.8, 135.98);//1
        glVertex2f(455.8,135.98);//2
        glVertex2f(455.8, 119.98);//4
        glVertex2f(430.8, 119.98);//5
    glEnd();
    glLineWidth(10);
    glBegin(GL_LINES);//brickHouse
        glColor3ub(66, 22, 5);
        glVertex2f(421.8, 119.98);//1
        glVertex2f(478.8,119.98);//2
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(140, 43, 4);
        glVertex2f(421.8, 119.98);//1
        glVertex2f(478.8,119.98);//2
        glVertex2f(478.8, 32);//4
        glVertex2f(421.8, 32);//5
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0,-20, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0,-40, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0,-60, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPopMatrix();

    glPopMatrix();



    //////////Brichose3333333333333333333333HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH

    glPushMatrix();
    glTranslatef(155,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(166, 93, 65);
        glVertex2f(430.8, 135.98);//1
        glVertex2f(455.8,135.98);//2
        glVertex2f(455.8, 119.98);//4
        glVertex2f(430.8, 119.98);//5
    glEnd();
     glLineWidth(2);
    glBegin(GL_LINE_LOOP);//brickHouse
        glColor3ub(61, 49, 45);
        glVertex2f(430.8, 135.98);//1
        glVertex2f(455.8,135.98);//2
        glVertex2f(455.8, 119.98);//4
        glVertex2f(430.8, 119.98);//5
    glEnd();
    glLineWidth(10);
    glBegin(GL_LINES);//brickHouse
        glColor3ub(66, 22, 5);
        glVertex2f(421.8, 119.98);//1
        glVertex2f(478.8,119.98);//2
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(140, 43, 4);
        glVertex2f(421.8, 119.98);//1
        glVertex2f(478.8,119.98);//2
        glVertex2f(478.8, 32);//4
        glVertex2f(421.8, 32);//5
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0,-20, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0,-40, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0,-60, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPopMatrix();

    glPopMatrix();


    /////////////
    glPushMatrix();
    glTranslatef(210,10, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(166, 93, 65);
        glVertex2f(430.8, 135.98);//1
        glVertex2f(455.8,135.98);//2
        glVertex2f(455.8, 119.98);//4
        glVertex2f(430.8, 119.98);//5
    glEnd();
     glLineWidth(2);
    glBegin(GL_LINE_LOOP);//brickHouse
        glColor3ub(61, 49, 45);
        glVertex2f(430.8, 135.98);//1
        glVertex2f(455.8,135.98);//2
        glVertex2f(455.8, 119.98);//4
        glVertex2f(430.8, 119.98);//5
    glEnd();
    glLineWidth(10);
    glBegin(GL_LINES);//brickHouse
        glColor3ub(66, 22, 5);
        glVertex2f(421.8, 119.98);//1
        glVertex2f(478.8,119.98);//2
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(245, 206, 193);
        glVertex2f(421.8, 119.98);//1
        glVertex2f(478.8,119.98);//2
        glVertex2f(478.8, 32);//4
        glVertex2f(421.8, 32);//5
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0,-20, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0,-40, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0,-60, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPopMatrix();

    glPopMatrix();

    ////////////HHHHH
    glPushMatrix();
    glTranslatef(-140,-20, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(166, 93, 65);
        glVertex2f(430.8, 135.98);//1
        glVertex2f(455.8,135.98);//2
        glVertex2f(455.8, 119.98);//4
        glVertex2f(430.8, 119.98);//5
    glEnd();
     glLineWidth(2);
    glBegin(GL_LINE_LOOP);//brickHouse
        glColor3ub(61, 49, 45);
        glVertex2f(430.8, 135.98);//1
        glVertex2f(455.8,135.98);//2
        glVertex2f(455.8, 119.98);//4
        glVertex2f(430.8, 119.98);//5
    glEnd();
    glLineWidth(10);
    glBegin(GL_LINES);//brickHouse
        glColor3ub(66, 22, 5);
        glVertex2f(421.8, 119.98);//1
        glVertex2f(478.8,119.98);//2
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(230, 221, 218);
        glVertex2f(421.8, 119.98);//1
        glVertex2f(478.8,119.98);//2
        glVertex2f(478.8, 32);//4
        glVertex2f(421.8, 32);//5
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0,-20, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0,-40, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0,-60, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPushMatrix();
    glTranslatef(18,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(35,0, 0);
    glBegin(GL_TRIANGLE_FAN);//brickHouse
        glColor3ub(200, 230, 255);//Window
        glVertex2f(425.8, 110.98);//1
        glVertex2f(440.8,110.98);//2
        glColor3ub(90, 130, 180);
        glVertex2f(440.8, 100);//4
        glVertex2f(425.8, 100);//5
    glEnd();
    glPopMatrix();
    glPopMatrix();

    glPopMatrix();
    //////////////////////////////////////HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH
///////////////////////////////////////////////////////////////singlehouse
    glPushMatrix();
    glTranslatef(540,20, 0);
glLineWidth(6);
    glBegin(GL_LINE_STRIP);
        glColor3ub(135, 54, 14);//house1
        glVertex2f(228.7, 75);//1
        glVertex2f(253.8,103 );//2
        glVertex2f(273,75);//3
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(215, 224, 200);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
        glVertex2f(273, 32);//4
        glVertex2f(229.7, 32);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(215, 224, 200);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
    glEnd();


    glBegin(GL_QUADS);   // window1
        glColor3ub(200, 230, 255);
        glVertex2f(242, 88);
        glVertex2f(258, 88);
        glColor3ub(90, 130, 180);
        glVertex2f(258, 80);
        glVertex2f(244, 80);
    glEnd();

    glBegin(GL_QUADS);   // window2
        glColor3ub(200, 230, 255);
        glVertex2f(240, 72);//1
        glVertex2f(262,72);//
        glColor3ub(90, 130, 180);
        glVertex2f(262, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(240, 72);//1
        glVertex2f(251,72);//3
        glVertex2f(251, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(251, 72);//1
        glVertex2f(262,72);//3
        glVertex2f(262, 65);//4
        glVertex2f(251, 65);//5
    glEnd();

    glBegin(GL_QUADS);   // window3
        glColor3ub(200, 230, 255);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glColor3ub(90, 130, 180);
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();
    glBegin(GL_LINE_LOOP);  //window3
        glColor3ub(194, 169, 114);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();

    glBegin(GL_QUADS);   // door
        glColor3ub(145, 130, 93);
        glVertex2f(251, 60);//1
        glVertex2f(262,60);//3
        glColor3ub(117, 99, 57);
        glVertex2f(262, 32);//4
        glVertex2f(251, 32);//5
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  //door
        glColor3ub(194, 169, 114);
        glVertex2f(251,60);//1
        glVertex2f(262,60);//3
        glVertex2f(262,32);//4
        glVertex2f(251,32);//5
    glEnd();
    glPopMatrix();
///////////////////////////////////////////////////////////////singlehouse
    glPushMatrix();
    glTranslatef(490,40, 0);
glLineWidth(6);
    glBegin(GL_LINE_STRIP);
        glColor3ub(135, 54, 14);//house1
        glVertex2f(228.7, 75);//1
        glVertex2f(253.8,103 );//2
        glVertex2f(273,75);//3
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(136, 164, 166);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
        glVertex2f(273, 32);//4
        glVertex2f(229.7, 32);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(136, 164, 166);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
    glEnd();


    glBegin(GL_QUADS);   // window1
        glColor3ub(200, 230, 255);
        glVertex2f(242, 88);
        glVertex2f(258, 88);
        glColor3ub(90, 130, 180);
        glVertex2f(258, 80);
        glVertex2f(244, 80);
    glEnd();

    glBegin(GL_QUADS);   // window2
        glColor3ub(200, 230, 255);
        glVertex2f(240, 72);//1
        glVertex2f(262,72);//3
        glColor3ub(90, 130, 180);
        glVertex2f(262, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(240, 72);//1
        glVertex2f(251,72);//3
        glVertex2f(251, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(251, 72);//1
        glVertex2f(262,72);//3
        glVertex2f(262, 65);//4
        glVertex2f(251, 65);//5
    glEnd();

    glBegin(GL_QUADS);   // window3
        glColor3ub(200, 230, 255);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glColor3ub(90, 130, 180);
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();
    glBegin(GL_LINE_LOOP);  //window3
        glColor3ub(194, 169, 114);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();

    glBegin(GL_QUADS);   // door
        glColor3ub(145, 130, 93);
        glVertex2f(251, 60);//1
        glVertex2f(262,60);//3
        glColor3ub(117, 99, 57);
        glVertex2f(262, 32);//4
        glVertex2f(251, 32);//5
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  //door
        glColor3ub(194, 169, 114);
        glVertex2f(251,60);//1
        glVertex2f(262,60);//3
        glVertex2f(262,32);//4
        glVertex2f(251,32);//5
    glEnd();
    glPopMatrix();

///////////////////////////////////////////////////////////////singlehouse
    glPushMatrix();
    glTranslatef(420,15, 0);
glLineWidth(6);
    glBegin(GL_LINE_STRIP);
        glColor3ub(135, 54, 14);//house1
        glVertex2f(228.7, 75);//1
        glVertex2f(253.8,103 );//2
        glVertex2f(273,75);//3
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(166, 139, 131);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
        glVertex2f(273, 32);//4
        glVertex2f(229.7, 32);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(166, 139, 131);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
    glEnd();


    glBegin(GL_QUADS);   // window1
        glColor3ub(200, 230, 255);
        glVertex2f(242, 88);
        glVertex2f(258, 88);
        glColor3ub(90, 130, 180);
        glVertex2f(258, 80);
        glVertex2f(244, 80);
    glEnd();

    glBegin(GL_QUADS);   // window2
        glColor3ub(200, 230, 255);
        glVertex2f(240, 72);//1
        glVertex2f(262,72);//3
        glColor3ub(90, 130, 180);
        glVertex2f(262, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(240, 72);//1
        glVertex2f(251,72);//3
        glVertex2f(251, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(251, 72);//1
        glVertex2f(262,72);//3
        glVertex2f(262, 65);//4
        glVertex2f(251, 65);//5
    glEnd();

    glBegin(GL_QUADS);   // window3
        glColor3ub(200, 230, 255);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glColor3ub(90, 130, 180);
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();
    glBegin(GL_LINE_LOOP);  //window3
        glColor3ub(194, 169, 114);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();

    glBegin(GL_QUADS);   // door
        glColor3ub(145, 130, 93);
        glVertex2f(251, 60);//1
        glVertex2f(262,60);//3
        glColor3ub(117, 99, 57);
        glVertex2f(262, 32);//4
        glVertex2f(251, 32);//5
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  //door
        glColor3ub(194, 169, 114);
        glVertex2f(251,60);//1
        glVertex2f(262,60);//3
        glVertex2f(262,32);//4
        glVertex2f(251,32);//5
    glEnd();
    glPopMatrix();
///LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL
///////////////////////////////////////////////////////////////singlehouse
    glPushMatrix();
    glTranslatef(-112,30, 0);
glLineWidth(6);
    glBegin(GL_LINE_STRIP);
        glColor3ub(135, 54, 14);//house1
        glVertex2f(228.7, 75);//1
        glVertex2f(253.8,103 );//2
        glVertex2f(273,75);//3
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(231, 210, 250);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
        glVertex2f(273, 32);//4
        glVertex2f(229.7, 32);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(231, 210, 250);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
    glEnd();


    glBegin(GL_QUADS);   // window1
        glColor3ub(200, 230, 255);
        glVertex2f(242, 88);
        glVertex2f(258, 88);
        glColor3ub(90, 130, 180);
        glVertex2f(258, 80);
        glVertex2f(244, 80);
    glEnd();

    glBegin(GL_QUADS);   // window2
        glColor3ub(200, 230, 255);
        glVertex2f(240, 72);//1
        glVertex2f(262,72);//3
        glColor3ub(90, 130, 180);
        glVertex2f(262, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(240, 72);//1
        glVertex2f(251,72);//3
        glVertex2f(251, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(251, 72);//1
        glVertex2f(262,72);//3
        glVertex2f(262, 65);//4
        glVertex2f(251, 65);//5
    glEnd();

    glBegin(GL_QUADS);   // window3
        glColor3ub(200, 230, 255);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glColor3ub(90, 130, 180);
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();
    glBegin(GL_LINE_LOOP);  //window3
        glColor3ub(194, 169, 114);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();

    glBegin(GL_QUADS);   // door
        glColor3ub(145, 130, 93);
        glVertex2f(251, 60);//1
        glVertex2f(262,60);//3
        glColor3ub(117, 99, 57);
        glVertex2f(262, 32);//4
        glVertex2f(251, 32);//5
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  //door
        glColor3ub(194, 169, 114);
        glVertex2f(251,60);//1
        glVertex2f(262,60);//3
        glVertex2f(262,32);//4
        glVertex2f(251,32);//5
    glEnd();
    glPopMatrix();
///////////////////////////////////////////////////////////////singlehouse
    glPushMatrix();
    glTranslatef(-155,40, 0);
glLineWidth(6);
    glBegin(GL_LINE_STRIP);
        glColor3ub(135, 54, 14);//house1
        glVertex2f(228.7, 75);//1
        glVertex2f(253.8,103 );//2
        glVertex2f(273,75);//3
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(136, 164, 166);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
        glVertex2f(273, 32);//4
        glVertex2f(229.7, 32);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(136, 164, 166);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
    glEnd();


    glBegin(GL_QUADS);   // window1
        glColor3ub(200, 230, 255);
        glVertex2f(242, 88);
        glVertex2f(258, 88);
        glColor3ub(90, 130, 180);
        glVertex2f(258, 80);
        glVertex2f(244, 80);
    glEnd();

    glBegin(GL_QUADS);   // window2
        glColor3ub(200, 230, 255);
        glVertex2f(240, 72);//1
        glVertex2f(262,72);//3
        glColor3ub(90, 130, 180);
        glVertex2f(262, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(240, 72);//1
        glVertex2f(251,72);//3
        glVertex2f(251, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(251, 72);//1
        glVertex2f(262,72);//3
        glVertex2f(262, 65);//4
        glVertex2f(251, 65);//5
    glEnd();

    glBegin(GL_QUADS);   // window3
        glColor3ub(200, 230, 255);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glColor3ub(90, 130, 180);
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();
    glBegin(GL_LINE_LOOP);  //window3
        glColor3ub(194, 169, 114);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();

    glBegin(GL_QUADS);   // door
        glColor3ub(145, 130, 93);
        glVertex2f(251, 60);//1
        glVertex2f(262,60);//3
        glColor3ub(117, 99, 57);
        glVertex2f(262, 32);//4
        glVertex2f(251, 32);//5
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  //door
        glColor3ub(194, 169, 114);
        glVertex2f(251,60);//1
        glVertex2f(262,60);//3
        glVertex2f(262,32);//4
        glVertex2f(251,32);//5
    glEnd();
    glPopMatrix();

///////////////////////////////////////////////////////////////singlehouse
    glPushMatrix();
    glTranslatef(-70,35, 0);
glLineWidth(6);
    glBegin(GL_LINE_STRIP);
        glColor3ub(135, 54, 14);//house1
        glVertex2f(228.7, 75);//1
        glVertex2f(253.8,103 );//2
        glVertex2f(273,75);//3
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(166, 139, 131);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
        glVertex2f(273, 32);//4
        glVertex2f(229.7, 32);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(166, 139, 131);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
    glEnd();


    glBegin(GL_QUADS);   // window1
        glColor3ub(200, 230, 255);
        glVertex2f(242, 88);
        glVertex2f(258, 88);
        glColor3ub(90, 130, 180);
        glVertex2f(258, 80);
        glVertex2f(244, 80);
    glEnd();

    glBegin(GL_QUADS);   // window2
        glColor3ub(200, 230, 255);
        glVertex2f(240, 72);//1
        glVertex2f(262,72);//3
        glColor3ub(90, 130, 180);
        glVertex2f(262, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(240, 72);//1
        glVertex2f(251,72);//3
        glVertex2f(251, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(251, 72);//1
        glVertex2f(262,72);//3
        glVertex2f(262, 65);//4
        glVertex2f(251, 65);//5
    glEnd();

    glBegin(GL_QUADS);   // window3
        glColor3ub(200, 230, 255);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glColor3ub(90, 130, 180);
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();
    glBegin(GL_LINE_LOOP);  //window3
        glColor3ub(194, 169, 114);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();

    glBegin(GL_QUADS);   // door
        glColor3ub(145, 130, 93);
        glVertex2f(251, 60);//1
        glVertex2f(262,60);//3
        glColor3ub(117, 99, 57);
        glVertex2f(262, 32);//4
        glVertex2f(251, 32);//5
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  //door
        glColor3ub(194, 169, 114);
        glVertex2f(251,60);//1
        glVertex2f(262,60);//3
        glVertex2f(262,32);//4
        glVertex2f(251,32);//5
    glEnd();
    glPopMatrix();

////sssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssss
///////////////////////////////////////////////////////////////singlehouse
    glPushMatrix();
    glTranslatef(110,-9, 0);
glLineWidth(6);
    glBegin(GL_LINE_STRIP);
        glColor3ub(135, 54, 14);//house1
        glVertex2f(228.7, 75);//1
        glVertex2f(253.8,103 );//2
        glVertex2f(273,75);//3
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(150, 80, 133);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
        glVertex2f(273, 32);//4
        glVertex2f(229.7, 32);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(150, 80, 133);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
    glEnd();


    glBegin(GL_QUADS);   // window1
        glColor3ub(200, 230, 255);
        glVertex2f(242, 88);
        glVertex2f(258, 88);
        glColor3ub(90, 130, 180);
        glVertex2f(258, 80);
        glVertex2f(244, 80);
    glEnd();

    glBegin(GL_QUADS);   // window2
        glColor3ub(200, 230, 255);
        glVertex2f(240, 72);//1
        glVertex2f(262,72);//3
        glColor3ub(90, 130, 180);
        glVertex2f(262, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(240, 72);//1
        glVertex2f(251,72);//3
        glVertex2f(251, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(251, 72);//1
        glVertex2f(262,72);//3
        glVertex2f(262, 65);//4
        glVertex2f(251, 65);//5
    glEnd();

    glBegin(GL_QUADS);   // window3
        glColor3ub(200, 230, 255);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glColor3ub(90, 130, 180);
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();
    glBegin(GL_LINE_LOOP);  //window3
        glColor3ub(194, 169, 114);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();

    glBegin(GL_QUADS);   // door
        glColor3ub(145, 130, 93);
        glVertex2f(251, 60);//1
        glVertex2f(262,60);//3
        glColor3ub(117, 99, 57);
        glVertex2f(262, 32);//4
        glVertex2f(251, 32);//5
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  //door
        glColor3ub(194, 169, 114);
        glVertex2f(251,60);//1
        glVertex2f(262,60);//3
        glVertex2f(262,32);//4
        glVertex2f(251,32);//5
    glEnd();
    glPopMatrix();
///////////////////////////////////////////////////////////////singlehouse
    glPushMatrix();
    glTranslatef(155,-15, 0);
glLineWidth(6);
    glBegin(GL_LINE_STRIP);
        glColor3ub(135, 54, 14);//house1
        glVertex2f(228.7, 75);//1
        glVertex2f(253.8,103 );//2
        glVertex2f(273,75);//3
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(94, 76, 90);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
        glVertex2f(273, 32);//4
        glVertex2f(229.7, 32);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(94, 76, 90);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
    glEnd();


    glBegin(GL_QUADS);   // window1
        glColor3ub(200, 230, 255);
        glVertex2f(242, 88);
        glVertex2f(258, 88);
        glColor3ub(90, 130, 180);
        glVertex2f(258, 80);
        glVertex2f(244, 80);
    glEnd();

    glBegin(GL_QUADS);   // window2
        glColor3ub(200, 230, 255);
        glVertex2f(240, 72);//1
        glVertex2f(262,72);//3
        glColor3ub(90, 130, 180);
        glVertex2f(262, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(240, 72);//1
        glVertex2f(251,72);//3
        glVertex2f(251, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(251, 72);//1
        glVertex2f(262,72);//3
        glVertex2f(262, 65);//4
        glVertex2f(251, 65);//5
    glEnd();

    glBegin(GL_QUADS);   // window3
        glColor3ub(200, 230, 255);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glColor3ub(90, 130, 180);
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();
    glBegin(GL_LINE_LOOP);  //window3
        glColor3ub(194, 169, 114);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();

    glBegin(GL_QUADS);   // door
        glColor3ub(145, 130, 93);
        glVertex2f(251, 60);//1
        glVertex2f(262,60);//3
        glColor3ub(117, 99, 57);
        glVertex2f(262, 32);//4
        glVertex2f(251, 32);//5
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  //door
        glColor3ub(194, 169, 114);
        glVertex2f(251,60);//1
        glVertex2f(262,60);//3
        glVertex2f(262,32);//4
        glVertex2f(251,32);//5
    glEnd();
    glPopMatrix();

///////////////////////////////////////////////////////////////singlehouse
    glPushMatrix();
    glTranslatef(205,-05, 0);
glLineWidth(6);
    glBegin(GL_LINE_STRIP);
        glColor3ub(135, 54, 14);//house1
        glVertex2f(228.7, 75);//1
        glVertex2f(253.8,103 );//2
        glVertex2f(273,75);//3
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(242, 241, 184);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
        glVertex2f(273, 32);//4
        glVertex2f(229.7, 32);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(242, 241, 184);
        glVertex2f(229.7, 76);//1
        glVertex2f(253.8,102 );//2
        glVertex2f(273,76);//3
    glEnd();


    glBegin(GL_QUADS);   // window1
        glColor3ub(200, 230, 255);
        glVertex2f(242, 88);
        glVertex2f(258, 88);
        glColor3ub(90, 130, 180);
        glVertex2f(258, 80);
        glVertex2f(244, 80);
    glEnd();

    glBegin(GL_QUADS);   // window2
        glColor3ub(200, 230, 255);
        glVertex2f(240, 72);//1
        glVertex2f(262,72);//3
        glColor3ub(90, 130, 180);
        glVertex2f(262, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(240, 72);//1
        glVertex2f(251,72);//3
        glVertex2f(251, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(251, 72);//1
        glVertex2f(262,72);//3
        glVertex2f(262, 65);//4
        glVertex2f(251, 65);//5
    glEnd();

    glBegin(GL_QUADS);   // window3
        glColor3ub(200, 230, 255);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glColor3ub(90, 130, 180);
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();
    glBegin(GL_LINE_LOOP);  //window3
        glColor3ub(194, 169, 114);
        glVertex2f(236,55);//1
        glVertex2f(246,55);//3
        glVertex2f(246, 40);//4
        glVertex2f(236, 40);//5
    glEnd();

    glBegin(GL_QUADS);   // door
        glColor3ub(145, 130, 93);
        glVertex2f(251, 60);//1
        glVertex2f(262,60);//3
        glColor3ub(117, 99, 57);
        glVertex2f(262, 32);//4
        glVertex2f(251, 32);//5
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  //door
        glColor3ub(194, 169, 114);
        glVertex2f(251,60);//1
        glVertex2f(262,60);//3
        glVertex2f(262,32);//4
        glVertex2f(251,32);//5
    glEnd();
    glPopMatrix();



//?????????????????????????????????????????????????????????????????????????????????????????????????????????????????????????
    glPushMatrix();
    glTranslatef(500, 20, 0);
////houseno1=====1111111111111111111111111111111111111111111111111111111111=======================
    glLineWidth(6);
    glBegin(GL_LINE_STRIP);
        glColor3ub(135, 54, 14);//house1
        glVertex2f(232.7, 75);//1
        glVertex2f(251.8,104 );//2
        glVertex2f(250.8,103 );//2
        glVertex2f(269,75);//3
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(150, 101, 66);
        glVertex2f(233.7, 76);//1
        glVertex2f(251.8,102 );//2
        glVertex2f(268,76);//3
        glVertex2f(268, 32);//4
        glVertex2f(233.7, 32);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house
        glColor3ub(201, 172, 109);
        glVertex2f(233.7, 76);//1
        glVertex2f(251.8,102 );//2
        glVertex2f(268,76);//3
    glEnd();


    glBegin(GL_QUADS);   // window1
        glColor3ub(200, 230, 255);
        glVertex2f(244, 88);
        glVertex2f(258, 88);
        glColor3ub(90, 130, 180);
        glVertex2f(258, 80);
        glVertex2f(244, 80);
    glEnd();

    glBegin(GL_QUADS);   // window2
        glColor3ub(200, 230, 255);
        glVertex2f(240, 72);//1
        glVertex2f(262,72);//3
        glColor3ub(90, 130, 180);
        glVertex2f(262, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(240, 72);//1
        glVertex2f(251,72);//3
        glVertex2f(251, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(251, 72);//1
        glVertex2f(262,72);//3
        glVertex2f(262, 65);//4
        glVertex2f(251, 65);//5
    glEnd();

    glBegin(GL_QUADS);   // window3
        glColor3ub(200, 230, 255);
        glVertex2f(238,55);//1
        glVertex2f(248,55);//3
        glColor3ub(90, 130, 180);
        glVertex2f(248, 40);//4
        glVertex2f(238, 40);//5
    glEnd();
    glBegin(GL_LINE_LOOP);  //window3
        glColor3ub(194, 169, 114);
        glVertex2f(238,55);//1
        glVertex2f(248,55);//3
        glVertex2f(248, 40);//4
        glVertex2f(238, 40);//5
    glEnd();

    glBegin(GL_QUADS);   // door
        glColor3ub(145, 130, 93);
        glVertex2f(251, 60);//1
        glVertex2f(262,60);//3
        glColor3ub(117, 99, 57);
        glVertex2f(262, 36);//4
        glVertex2f(251, 36);//5
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  //door
        glColor3ub(194, 169, 114);
        glVertex2f(251,60);//1
        glVertex2f(262,60);//3
        glVertex2f(262,36);//4
        glVertex2f(251,36);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house2
        glColor3ub(74, 54, 5);//rooftop
        glVertex2f(233.7, 75);//1
        glVertex2f(233.7, 60);//2
        glVertex2f(225, 71);//2
        glVertex2f(217, 60);//2
        glVertex2f(197, 60);//2
        glVertex2f(205, 75);//2

    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house2
        glColor3ub(150, 101, 66);
        glVertex2f(233.7, 60);//2
        glVertex2f(225, 71);//2
        glVertex2f(217, 60);//2
        glVertex2f(197, 60);//2
        glVertex2f(197, 32);//1
        glVertex2f(233.7,32);//5*/
    glEnd();
    glBegin(GL_LINE_LOOP);//h2door
        glColor3ub(201, 174, 107);
        glVertex2f(232.7, 52);//2
        glVertex2f(222, 52);//2
        glVertex2f(222, 32);//2
        glVertex2f(232.7,32);//5*/
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//h2door
        glColor3ub(130, 99, 21);
        glVertex2f(232.7, 52);//2
        glVertex2f(222, 52);//2
        glVertex2f(222, 32);//2
        glVertex2f(232.7,32);//5*/
    glEnd();

    glLineWidth(1);
    glBegin(GL_LINE_LOOP);//house
        glColor3ub(48, 44, 35);
        glVertex2f(233.7, 60);//2
        glVertex2f(225, 71);//2
        glVertex2f(217, 60);//2
        glVertex2f(217, 32);//2
        glVertex2f(233.7,32);//5*/
    glEnd();
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);//house
        glColor3ub(48, 44, 35);
        glVertex2f(217, 60);//2
        glVertex2f(197, 60);//2
        glVertex2f(197, 32);//1
        glVertex2f(217,32);//5*/
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//h2window
        glColor3ub(200, 230, 255);
        glVertex2f(212, 50);//2
        glVertex2f(200, 50);//2
        glColor3ub(90, 130, 180);
        glVertex2f(200, 40);//2
        glVertex2f(212, 40);//2
    glEnd();
    glLineWidth(1.5);
    glBegin(GL_LINE_LOOP);  // window
        glColor3ub(201, 174, 107);
        glVertex2f(212, 50);//2
        glVertex2f(200, 50);//2
        glVertex2f(200, 40);//2
        glVertex2f(212, 40);//2
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house3
        glColor3ub(71, 56, 20);
        glVertex2f(268,74);//3
        glVertex2f(290,73);//3
        glVertex2f(299,59);//3
        glVertex2f(268,58);//3
        //glVertex2f(268, 32);//4
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house
        glColor3ub(150, 101, 66);
        glVertex2f(268,58);//3
        glVertex2f(299,59);//3
        glVertex2f(299, 32);//4
        glVertex2f(268, 32);//4
        //
    glEnd();
    glBegin(GL_TRIANGLE_FAN); //window
        glColor3ub(200, 230, 255);
        glVertex2f(275,52);//3
        glVertex2f(287,52);//3
        glColor3ub(90, 130, 180);
        glVertex2f(287, 42);//4
        glVertex2f(275, 42);//4
        //
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  // window
        glColor3ub(194, 169, 114);
        glVertex2f(275,52);//3
        glVertex2f(287,52);//3
        glVertex2f(287, 42);//4
        glVertex2f(275, 42);//4
    glEnd();
    glPopMatrix();
////////////////////////////////////////////////////////////////////
    glPushMatrix();
    glTranslatef(-200, 50, 0);
////houseno1========111111111111111111111111111111111111111111111111111111111111111
    glLineWidth(6);
    glBegin(GL_LINE_STRIP);
        glColor3ub(135, 54, 14);//house1
        glVertex2f(232.7, 75);//1
        glVertex2f(251.8,104 );//2
        glVertex2f(250.8,103 );//2
        glVertex2f(269,75);//3
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(245, 239, 235);
        glVertex2f(233.7, 76);//1
        glVertex2f(251.8,102 );//2
        glVertex2f(268,76);//3
        glVertex2f(268, 32);//4
        glVertex2f(233.7, 32);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house
        glColor3ub(201, 172, 109);
        glVertex2f(233.7, 76);//1
        glVertex2f(251.8,102 );//2
        glVertex2f(268,76);//3
    glEnd();


    glBegin(GL_QUADS);   // window1
        glColor3ub(200, 230, 255);
        glVertex2f(244, 88);
        glVertex2f(258, 88);
        glColor3ub(90, 130, 180);
        glVertex2f(258, 80);
        glVertex2f(244, 80);
    glEnd();

    glBegin(GL_QUADS);   // window2
        glColor3ub(200, 230, 255);
        glVertex2f(240, 72);//1
        glVertex2f(262,72);//3
        glColor3ub(90, 130, 180);
        glVertex2f(262, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(240, 72);//1
        glVertex2f(251,72);//3
        glVertex2f(251, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(251, 72);//1
        glVertex2f(262,72);//3
        glVertex2f(262, 65);//4
        glVertex2f(251, 65);//5
    glEnd();

    glBegin(GL_QUADS);   // window3
        glColor3ub(200, 230, 255);
        glVertex2f(238,55);//1
        glVertex2f(248,55);//3
        glColor3ub(90, 130, 180);
        glVertex2f(248, 40);//4
        glVertex2f(238, 40);//5
    glEnd();
    glBegin(GL_LINE_LOOP);  //window3
        glColor3ub(194, 169, 114);
        glVertex2f(238,55);//1
        glVertex2f(248,55);//3
        glVertex2f(248, 40);//4
        glVertex2f(238, 40);//5
    glEnd();

    glBegin(GL_QUADS);   // door
        glColor3ub(145, 130, 93);
        glVertex2f(251, 60);//1
        glVertex2f(262,60);//3
        glColor3ub(117, 99, 57);
        glVertex2f(262, 36);//4
        glVertex2f(251, 36);//5
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  //door
        glColor3ub(194, 169, 114);
        glVertex2f(251,60);//1
        glVertex2f(262,60);//3
        glVertex2f(262,36);//4
        glVertex2f(251,36);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house2
        glColor3ub(74, 54, 5);
        glVertex2f(233.7, 75);//1
        glVertex2f(233.7, 60);//2
        glVertex2f(225, 71);//2
        glVertex2f(217, 60);//2
        glVertex2f(197, 60);//2
        glVertex2f(205, 75);//2

    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house2
        glColor3ub(245, 239, 235);
        glVertex2f(233.7, 60);//2
        glVertex2f(225, 71);//2
        glVertex2f(217, 60);//2
        glVertex2f(197, 60);//2
        glVertex2f(197, 32);//1
        glVertex2f(233.7,32);//5*/
    glEnd();
    glBegin(GL_LINE_LOOP);//h2door
        glColor3ub(201, 174, 107);
        glVertex2f(232.7, 52);//2
        glVertex2f(222, 52);//2
        glVertex2f(222, 32);//2
        glVertex2f(232.7,32);//5*/
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//h2door
        glColor3ub(130, 99, 21);
        glVertex2f(232.7, 52);//2
        glVertex2f(222, 52);//2
        glVertex2f(222, 32);//2
        glVertex2f(232.7,32);//5*/
    glEnd();

    glLineWidth(1);
    glBegin(GL_LINE_LOOP);//house
        glColor3ub(48, 44, 35);
        glVertex2f(233.7, 60);//2
        glVertex2f(225, 71);//2
        glVertex2f(217, 60);//2
        glVertex2f(217, 32);//2
        glVertex2f(233.7,32);//5*/
    glEnd();
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);//house
        glColor3ub(48, 44, 35);
        glVertex2f(217, 60);//2
        glVertex2f(197, 60);//2
        glVertex2f(197, 32);//1
        glVertex2f(217,32);//5*/
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//h2window
        glColor3ub(200, 230, 255);
        glVertex2f(212, 50);//2
        glVertex2f(200, 50);//2
        glColor3ub(90, 130, 180);
        glVertex2f(200, 40);//2
        glVertex2f(212, 40);//2
    glEnd();
    glLineWidth(1.5);
    glBegin(GL_LINE_LOOP);  // window
        glColor3ub(201, 174, 107);
        glVertex2f(212, 50);//2
        glVertex2f(200, 50);//2
        glVertex2f(200, 40);//2
        glVertex2f(212, 40);//2
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house3
        glColor3ub(71, 56, 20);//rooftop
        glVertex2f(268,74);//3
        glVertex2f(290,73);//3
        glVertex2f(299,59);//3
        glVertex2f(268,58);//3
        //glVertex2f(268, 32);//4
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house
        glColor3ub(245, 239, 235);
        glVertex2f(268,58);//3
        glVertex2f(299,59);//3
        glVertex2f(299, 32);//4
        glVertex2f(268, 32);//4
        //
    glEnd();
    glBegin(GL_TRIANGLE_FAN); //window
        glColor3ub(200, 230, 255);
        glVertex2f(275,52);//3
        glVertex2f(287,52);//3
        glColor3ub(90, 130, 180);
        glVertex2f(287, 42);//4
        glVertex2f(275, 42);//4
        //
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  // window
        glColor3ub(194, 169, 114);
        glVertex2f(275,52);//3
        glVertex2f(287,52);//3
        glVertex2f(287, 42);//4
        glVertex2f(275, 42);//4
    glEnd();
    glPopMatrix();

////houseno1=====11111111111111111111111111111111111111111111111111111111111111111111111111111111111111111========================================================
    glLineWidth(6);
    glBegin(GL_LINE_STRIP);
        glColor3ub(135, 54, 14);//house1
        glVertex2f(232.7, 75);//1
        glVertex2f(251.8,104 );//2
        glVertex2f(250.8,103 );//2
        glVertex2f(269,75);//3
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(171, 53, 17);
        glVertex2f(233.7, 76);//1
        glVertex2f(251.8,102 );//2
        glVertex2f(268,76);//3
        glVertex2f(268, 32);//4
        glVertex2f(233.7, 32);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(201, 112, 85);
        glVertex2f(233.7, 76);//1
        glVertex2f(251.8,102 );//2
        glVertex2f(268,76);//3
    glEnd();


    glBegin(GL_QUADS);   // window1
        glColor3ub(200, 230, 255);
        glVertex2f(244, 88);
        glVertex2f(258, 88);
        glColor3ub(90, 130, 180);
        glVertex2f(258, 80);
        glVertex2f(244, 80);
    glEnd();

    glBegin(GL_QUADS);   // window2
        glColor3ub(200, 230, 255);
        glVertex2f(240, 72);//1
        glVertex2f(262,72);//3
        glColor3ub(90, 130, 180);
        glVertex2f(262, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(240, 72);//1
        glVertex2f(251,72);//3
        glVertex2f(251, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(251, 72);//1
        glVertex2f(262,72);//3
        glVertex2f(262, 65);//4
        glVertex2f(251, 65);//5
    glEnd();

    glBegin(GL_QUADS);   // window3
        glColor3ub(200, 230, 255);
        glVertex2f(238,55);//1
        glVertex2f(248,55);//3
        glColor3ub(90, 130, 180);
        glVertex2f(248, 40);//4
        glVertex2f(238, 40);//5
    glEnd();
    glBegin(GL_LINE_LOOP);  //window3
        glColor3ub(194, 169, 114);
        glVertex2f(238,55);//1
        glVertex2f(248,55);//3
        glVertex2f(248, 40);//4
        glVertex2f(238, 40);//5
    glEnd();

    glBegin(GL_QUADS);   // door
        glColor3ub(145, 130, 93);
        glVertex2f(251, 60);//1
        glVertex2f(262,60);//3
        glColor3ub(117, 99, 57);
        glVertex2f(262, 36);//4
        glVertex2f(251, 36);//5
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  //door
        glColor3ub(194, 169, 114);
        glVertex2f(251,60);//1
        glVertex2f(262,60);//3
        glVertex2f(262,36);//4
        glVertex2f(251,36);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house2
        glColor3ub(74, 54, 5);//rooftop
        glVertex2f(233.7, 75);//1
        glVertex2f(233.7, 60);//2
        glVertex2f(225, 71);//2
        glVertex2f(217, 60);//2
        glVertex2f(197, 60);//2
        glVertex2f(205, 75);//2

    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house2
        glColor3ub(171, 53, 17);
        glVertex2f(233.7, 60);//2
        glVertex2f(225, 71);//2
        glVertex2f(217, 60);//2
        glVertex2f(197, 60);//2
        glVertex2f(197, 32);//1
        glVertex2f(233.7,32);//5*/
    glEnd();
    glLineWidth(1.5);
    glBegin(GL_LINE_LOOP);//h2door
        glColor3ub(201, 174, 107);
        glVertex2f(232.7, 52);//2
        glVertex2f(222, 52);//2
        glVertex2f(222, 32);//2
        glVertex2f(232.7,32);//5*/
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//h2door
        glColor3ub(130, 99, 21);
        glVertex2f(232.7, 52);//2
        glVertex2f(222, 52);//2
        glVertex2f(222, 32);//2
        glVertex2f(232.7,32);//5*/
    glEnd();

    glLineWidth(1);
    glBegin(GL_LINE_LOOP);//house2
        glColor3ub(48, 44, 35);
        glVertex2f(233.7, 60);//2
        glVertex2f(225, 71);//2
        glVertex2f(217, 60);//2
        glVertex2f(217, 32);//2
        glVertex2f(233.7,32);//5*/
    glEnd();
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);//house2
        glColor3ub(48, 44, 35);
        glVertex2f(217, 60);//2
        glVertex2f(197, 60);//2
        glVertex2f(197, 32);//1
        glVertex2f(217,32);//5*/
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//h2window
        glColor3ub(200, 230, 255);
        glVertex2f(212, 50);//2
        glVertex2f(200, 50);//2
        glColor3ub(90, 130, 180);
        glVertex2f(200, 40);//2
        glVertex2f(212, 40);//2
    glEnd();
    glLineWidth(1.5);
    glBegin(GL_LINE_LOOP);  // h2window
        glColor3ub(201, 174, 107);
        glVertex2f(212, 50);//2
        glVertex2f(200, 50);//2
        glVertex2f(200, 40);//2
        glVertex2f(212, 40);//2
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house3
        glColor3ub(71, 56, 20);//rooftop
        glVertex2f(268,74);//3
        glVertex2f(290,73);//3
        glVertex2f(299,59);//3
        glVertex2f(268,58);//3
        //glVertex2f(268, 32);//4
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house3
        glColor3ub(171, 53, 17);
        glVertex2f(268,58);//3
        glVertex2f(299,59);//3
        glVertex2f(299, 32);//4
        glVertex2f(268, 32);//4
        //
    glEnd();
    glBegin(GL_TRIANGLE_FAN); //window
        glColor3ub(200, 230, 255);
        glVertex2f(275,52);//3
        glVertex2f(287,52);//3
        glColor3ub(90, 130, 180);
        glVertex2f(287, 42);//4
        glVertex2f(275, 42);//4
        //
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  // window
        glColor3ub(194, 169, 114);
        glVertex2f(275,52);//3
        glVertex2f(287,52);//3
        glVertex2f(287, 42);//4
        glVertex2f(275, 42);//4
    glEnd();

    glPushMatrix();
    glTranslatef(280, -2, 0);
////houseno1=111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111=====================
    glLineWidth(6);
    glBegin(GL_LINE_STRIP);
        glColor3ub(135, 54, 14);//house1
        glVertex2f(232.7, 75);//1
        glVertex2f(251.8,104 );//2
        glVertex2f(250.8,103 );//2
        glVertex2f(269,75);//3
    glEnd();

    glBegin(GL_TRIANGLE_FAN);//house1
        glColor3ub(222, 209, 158);
        glVertex2f(233.7, 76);//1
        glVertex2f(251.8,102 );//2
        glVertex2f(268,76);//3
        glVertex2f(268, 32);//4
        glVertex2f(233.7, 32);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house
        glColor3ub(201, 172, 109);
        glVertex2f(233.7, 76);//1
        glVertex2f(251.8,102 );//2
        glVertex2f(268,76);//3
    glEnd();


    glBegin(GL_QUADS);   // window1
        glColor3ub(200, 230, 255);
        glVertex2f(244, 88);
        glVertex2f(258, 88);
        glColor3ub(90, 130, 180);
        glVertex2f(258, 80);
        glVertex2f(244, 80);
    glEnd();

    glBegin(GL_QUADS);   // window2
        glColor3ub(200, 230, 255);
        glVertex2f(240, 72);//1
        glVertex2f(262,72);//3
        glColor3ub(90, 130, 180);
        glVertex2f(262, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(240, 72);//1
        glVertex2f(251,72);//3
        glVertex2f(251, 65);//4
        glVertex2f(240, 65);//5
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);   // window2
        glColor3ub(194, 169, 114);
        glVertex2f(251, 72);//1
        glVertex2f(262,72);//3
        glVertex2f(262, 65);//4
        glVertex2f(251, 65);//5
    glEnd();

    glBegin(GL_QUADS);   // window3
        glColor3ub(200, 230, 255);
        glVertex2f(238,55);//1
        glVertex2f(248,55);//3
        glColor3ub(90, 130, 180);
        glVertex2f(248, 40);//4
        glVertex2f(238, 40);//5
    glEnd();
    glBegin(GL_LINE_LOOP);  //window3
        glColor3ub(194, 169, 114);
        glVertex2f(238,55);//1
        glVertex2f(248,55);//3
        glVertex2f(248, 40);//4
        glVertex2f(238, 40);//5
    glEnd();

    glBegin(GL_QUADS);   // door
        glColor3ub(145, 130, 93);
        glVertex2f(251, 60);//1
        glVertex2f(262,60);//3
        glColor3ub(117, 99, 57);
        glVertex2f(262, 36);//4
        glVertex2f(251, 36);//5
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  //door
        glColor3ub(194, 169, 114);
        glVertex2f(251,60);//1
        glVertex2f(262,60);//3
        glVertex2f(262,36);//4
        glVertex2f(251,36);//5
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house2
        glColor3ub(74, 54, 5);
        glVertex2f(233.7, 75);//1
        glVertex2f(233.7, 60);//2
        glVertex2f(225, 71);//2
        glVertex2f(217, 60);//2
        glVertex2f(197, 60);//2
        glVertex2f(205, 75);//2

    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house2
        glColor3ub(189, 167, 115);
        glVertex2f(233.7, 60);//2
        glVertex2f(225, 71);//2
        glVertex2f(217, 60);//2
        glVertex2f(197, 60);//2
        glVertex2f(197, 32);//1
        glVertex2f(233.7,32);//5*/
    glEnd();
    glBegin(GL_LINE_LOOP);//h2door
        glColor3ub(201, 174, 107);
        glVertex2f(232.7, 52);//2
        glVertex2f(222, 52);//2
        glVertex2f(222, 32);//2
        glVertex2f(232.7,32);//5*/
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//h2door
        glColor3ub(130, 99, 21);
        glVertex2f(232.7, 52);//2
        glVertex2f(222, 52);//2
        glVertex2f(222, 32);//2
        glVertex2f(232.7,32);//5*/
    glEnd();

    glLineWidth(1);
    glBegin(GL_LINE_LOOP);//house
        glColor3ub(48, 44, 35);
        glVertex2f(233.7, 60);//2
        glVertex2f(225, 71);//2
        glVertex2f(217, 60);//2
        glVertex2f(217, 32);//2
        glVertex2f(233.7,32);//5*/
    glEnd();
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);//house
        glColor3ub(48, 44, 35);
        glVertex2f(217, 60);//2
        glVertex2f(197, 60);//2
        glVertex2f(197, 32);//1
        glVertex2f(217,32);//5*/
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//h2window
        glColor3ub(200, 230, 255);
        glVertex2f(212, 50);//2
        glVertex2f(200, 50);//2
        glColor3ub(90, 130, 180);
        glVertex2f(200, 40);//2
        glVertex2f(212, 40);//2
    glEnd();
    glLineWidth(1.5);
    glBegin(GL_LINE_LOOP);  // window
        glColor3ub(201, 174, 107);
        glVertex2f(212, 50);//2
        glVertex2f(200, 50);//2
        glVertex2f(200, 40);//2
        glVertex2f(212, 40);//2
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house3
        glColor3ub(71, 56, 20);
        glVertex2f(268,74);//3
        glVertex2f(290,73);//3
        glVertex2f(299,59);//3
        glVertex2f(268,58);//3
        //glVertex2f(268, 32);//4
    glEnd();
    glBegin(GL_TRIANGLE_FAN);//house
        glColor3ub(214, 186, 120);
        glVertex2f(268,58);//3
        glVertex2f(299,59);//3
        glVertex2f(299, 32);//4
        glVertex2f(268, 32);//4
        //
    glEnd();
    glBegin(GL_TRIANGLE_FAN); //window
        glColor3ub(200, 230, 255);
        glVertex2f(275,52);//3
        glVertex2f(287,52);//3
        glColor3ub(90, 130, 180);
        glVertex2f(287, 42);//4
        glVertex2f(275, 42);//4
        //
    glEnd();

    glLineWidth(2);
    glBegin(GL_LINE_LOOP);  // window
        glColor3ub(194, 169, 114);
        glVertex2f(275,52);//3
        glVertex2f(287,52);//3
        glVertex2f(287, 42);//4
        glVertex2f(275, 42);//4
    glEnd();
    glPopMatrix();

//house============================================================================================



    glBegin(GL_TRIANGLE_FAN);////Grasss

    glColor3ub(92, 179, 4);////////colorrrrrrrrrr
    glVertex2f(800, 70);


    glVertex2f(800, 70.00);
    glVertex2f(796, 69.99);
    glVertex2f(792, 69.97);
    glVertex2f(788, 69.94);
    glVertex2f(784, 69.90);
    glVertex2f(780, 69.84);
    glVertex2f(776, 69.78);
    glVertex2f(772, 69.70);
    glVertex2f(768, 69.61);
    glVertex2f(764, 69.51);

    glVertex2f(760, 69.40);
    glVertex2f(756, 69.27);
    glVertex2f(752, 69.14);
    glVertex2f(748, 68.99);
    glVertex2f(744, 68.84);
    glVertex2f(740, 68.67);
    glVertex2f(736, 68.49);
    glVertex2f(732, 68.30);
    glVertex2f(728, 68.09);
    glVertex2f(724, 67.88);

    glVertex2f(720, 67.65);
    glVertex2f(716, 67.41);
    glVertex2f(712, 67.16);
    glVertex2f(708, 66.89);
    glVertex2f(704, 66.62);
    glVertex2f(700, 66.33);
    glVertex2f(696, 66.03);
    glVertex2f(692, 65.72);
    glVertex2f(688, 65.39);
    glVertex2f(684, 65.06);

    glColor3ub(143, 199, 12);///colorrrrrrrrrrrr22222222

    glVertex2f(680, 64.71);
    glVertex2f(676, 64.35);
    glVertex2f(672, 63.98);
    glVertex2f(668, 63.60);
    glVertex2f(664, 63.21);
    glVertex2f(660, 62.80);
    glVertex2f(656, 62.39);
    glVertex2f(652, 61.96);
    glVertex2f(648, 61.52);
    glVertex2f(644, 61.07);

    glVertex2f(640, 60.61);
    glVertex2f(636, 60.14);
    glVertex2f(632, 59.65);
    glVertex2f(628, 59.16);
    glVertex2f(624, 58.65);
    glVertex2f(620, 58.13);
    glVertex2f(616, 57.60);
    glVertex2f(612, 57.06);
    glVertex2f(608, 56.50);
    glVertex2f(604, 55.94);

    glVertex2f(600, 55.36);
    glVertex2f(596, 54.77);
    glVertex2f(592, 54.17);
    glVertex2f(588, 53.56);
    glVertex2f(584, 52.94);
    glVertex2f(580, 52.30);
    glVertex2f(576, 51.66);
    glVertex2f(572, 51.00);
    glVertex2f(568, 50.33);
    glVertex2f(564, 49.65);



    glColor3ub(141, 224, 56);///colorrrrrrrrr
    glVertex2f(560, 48.96);
    glVertex2f(556, 48.26);
    glVertex2f(552, 47.54);
    glVertex2f(548, 46.82);
    glVertex2f(544, 46.08);
    glVertex2f(540, 45.33);
    glVertex2f(536, 44.57);
    glVertex2f(532, 43.80);
    glVertex2f(528, 43.01);
    glVertex2f(524, 42.22);

    glVertex2f(520, 41.41);
    glVertex2f(516, 40.59);
    glVertex2f(512, 39.76);
    glVertex2f(508, 38.92);
    glVertex2f(504, 38.07);
    glVertex2f(500, 37.20);
    glVertex2f(496, 36.33);
    glVertex2f(492, 35.44);
    glVertex2f(488, 34.54);
    glVertex2f(484, 33.63);



    glVertex2f(480, 32.71);
    glVertex2f(476, 31.78);
    glVertex2f(472, 30.83);
    glVertex2f(468, 29.88);
    glVertex2f(464, 28.91);
    glVertex2f(460, 27.93);
    glVertex2f(456, 26.94);
    glVertex2f(452, 25.94);
    glVertex2f(448, 24.93);
    glVertex2f(444, 23.90);


    glColor3ub(153, 209, 96);///colorrrrrrrrr
    glVertex2f(440, 22.87);
    glVertex2f(436, 21.82);
    glVertex2f(432, 20.77);
    glVertex2f(428, 19.70);
    glVertex2f(424, 18.62);
    glVertex2f(420, 17.53);
    glVertex2f(416, 16.43);
    glVertex2f(412, 15.32);
    glVertex2f(408, 14.20);
    glVertex2f(404, 13.07);

    glVertex2f(400, 11.93);
    glVertex2f(396, 10.78);
    glVertex2f(392, 9.62);
    glVertex2f(388, 8.45);
    glVertex2f(384, 7.27);
    glVertex2f(380, 6.08);
    glVertex2f(376, 4.88);
    glVertex2f(372, 3.67);
    glVertex2f(368, 2.45);
    glVertex2f(364, 1.22);
    glVertex2f(360, 0.00);

    glColor3ub(138, 184, 92);///colorrrrrrrrrrrrr
    glVertex2f(100, 0);
    glVertex2f(800, 0);

    glEnd();







    glBegin(GL_TRIANGLE_FAN);

    glColor3ub(92, 179, 4);///colorrrrrrrrrr
    glVertex2f(0, 90);

    glVertex2f(60.00, 82.00);
    glVertex2f(65.83, 81.98);
    glVertex2f(71.67, 81.91);
    glVertex2f(77.50, 81.79);
    glVertex2f(83.33, 81.62);
    glVertex2f(89.17, 81.39);
    glVertex2f(95.00, 81.12);
    glVertex2f(100.83, 80.79);
    glVertex2f(106.67, 80.42);
    glVertex2f(112.50, 79.99);

    glVertex2f(118.33, 79.51);
    glVertex2f(124.17, 78.97);
    glVertex2f(130.00, 78.38);
    glVertex2f(135.83, 77.73);
    glVertex2f(141.67, 77.02);
    glVertex2f(147.50, 76.26);
    glVertex2f(153.33, 75.44);
    glVertex2f(159.17, 74.57);
    glVertex2f(165.00, 73.64);
    glVertex2f(170.83, 72.65);

    glColor3ub(141, 224, 56);///colorrrrrrrrr


    glVertex2f(176.67, 71.61);
    glVertex2f(182.50, 70.51);
    glVertex2f(188.33, 69.35);
    glVertex2f(194.17, 68.14);
    glVertex2f(200.00, 66.87);
    glVertex2f(205.83, 65.55);
    glVertex2f(211.67, 64.17);
    glVertex2f(217.50, 62.73);
    glVertex2f(223.33, 61.24);
    glVertex2f(229.17, 59.69);

    glVertex2f(235.00, 58.09);
    glVertex2f(240.83, 56.43);
    glVertex2f(246.67, 54.71);
    glVertex2f(252.50, 52.94);
    glVertex2f(258.33, 51.11);
    glVertex2f(264.17, 49.23);
    glVertex2f(270.00, 47.29);
    glVertex2f(275.83, 45.29);
    glVertex2f(281.67, 43.24);
    glVertex2f(287.50, 41.13);

    glColor3ub(153, 209, 96);///colorrrrrrrrr

    glVertex2f(293.33, 38.97);
    glVertex2f(299.17, 36.75);
    glVertex2f(305.00, 34.47);
    glVertex2f(310.83, 32.14);
    glVertex2f(316.67, 29.75);
    glVertex2f(322.50, 27.31);
    glVertex2f(328.33, 24.81);
    glVertex2f(334.17, 22.25);
    glVertex2f(340.00, 19.64);
    glVertex2f(345.83, 16.97);

    glColor3ub(138, 184, 92);///colorrrrrrrrrrrrr
    glVertex2f(400, 0);
    glVertex2f(0, 0);
    glEnd();
}
void drawStar(int n) {

    if(n==1){
    glPushMatrix();
    glTranslatef(70.5*5.7, 67*8.57, 0);
    glScalef(0.5f, 0.5f, 1.0f);
    glTranslatef(-(70.5*5.7), -(67*8.57), 0);
    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(170, 184, 191);
    glVertex2f(70.5*5.7, 67*8.57);//1
    glVertex2f(71*5.7, 67*8.57);//2
    glColor3ub(140, 142, 143);
    glVertex2f(70.7*5.7, 66.5*8.57);//3
    glVertex2f(71*5.7, 66*8.57);//4
    glVertex2f(70*5.7, 66.3*8.57);//5
    glVertex2f(69*5.7, 66*8.57);//6
    glVertex2f(69.5*5.7, 66.5*8.57);//7
    glVertex2f(69*5.7, 67*8.57);//8
    glVertex2f(69.5*5.7,67*8.57);
    glColor3ub(255,255,255);
    glVertex2f(70* 5.7, 67.7*8.57);//10
    glEnd();
    glPopMatrix();
    }
    else if(n==2){

            int i;
            GLfloat x=350.0f; GLfloat y=522.0f; GLfloat radius =2.0f;
            int triangleAmount = 100;
            GLfloat twicePi = 2.0f * PI;
            glColor3ub(255, 255, 255);
            glBegin(GL_TRIANGLE_FAN);
            glVertex2f(x, y);

            glColor3ub(117, 119, 120);

            for(i = 0; i <= triangleAmount;i++)
            {
                glVertex2f(
                    x + (radius * cos(i * twicePi / triangleAmount)),
                    y + (radius * sin(i * twicePi / triangleAmount))
                );
            }
            glEnd();

    }



}
void callStar(){
    ////starrrrrrrr
    drawStar(2);
    drawStar(1);

    glPushMatrix();
    glTranslatef(280, -20, 0);
    drawStar(2);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(400, 30, 0);
    drawStar(2);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(180, -30, 0);
    drawStar(2);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-280, -70, 0);
    drawStar(2);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-180,30, 0);
    drawStar(2);
    glPopMatrix();


     glPushMatrix();
    glTranslatef(-80,30, 0);
    drawStar(2);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-70,-80, 0);
    drawStar(2);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(70,-72, 0);
    drawStar(2);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(150,60, 0);
    drawStar(2);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(350,-90, 0);
    drawStar(2);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(280,-10, 0);
    drawStar(1);
    glPopMatrix();
}
void callGrash(){
    drawGrash();
    glPushMatrix();
    glTranslatef(380,-20, 0);
    drawGrash();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(580,-10, 0);
    drawGrash();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(680,10, 0);
    drawGrash();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(710,-15, 0);
    drawGrash();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(20,10, 0);
    drawGrash();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(20,-10, 0);
    drawGrash();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(40,5, 0);
    drawGrash();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(40,-10, 0);
    drawGrash();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(-30,30, 0);
    drawGrash();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(-40,-10, 0);
    drawGrash();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(100,-10, 0);
    drawGrash();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(160,-12, 0);
    drawGrash();
    glPopMatrix();
}
void alphabetButton(){
    glBegin(GL_QUADS);   // Alphabets button
    glColor3ub(28, 22, 48);
    glVertex2f(600, 500);
    glVertex2f(200, 500);
    glColor3ub(28, 22, 48);
    glVertex2f(200, 460);
    glVertex2f(600, 460);
    glEnd();
    glColor3ub(255,255,255);
    renderBitmapString(200+123, 500-25, 0.0f, GLUT_BITMAP_HELVETICA_18,"Alphabets Popup");

}
void settingsButton(){
    glBegin(GL_QUADS);   // score
    glColor3ub(28, 22, 48);
    glVertex2f(600, 458);
    glVertex2f(200, 458);
    glColor3ub(28, 22, 48);
    glVertex2f(200, 418);
    glVertex2f(600, 418);
    glEnd();
    glColor3ub(255,255,255);
    renderBitmapString(340, 458-24, 0.0f, GLUT_BITMAP_HELVETICA_18,"SETTINGS");
}
void highScoreButton(){
    glBegin(GL_QUADS);   // score
    glColor3ub(28, 22, 48);
    glVertex2f(600, 416);
    glVertex2f(200, 416);
    glColor3ub(28, 22, 48);
    glVertex2f(200, 376);
    glVertex2f(600, 376);
    glEnd();
    glColor3ub(255,255,255);
    renderBitmapString(335, 416-24, 0.0f, GLUT_BITMAP_HELVETICA_18,"HIGHSCORE");
}
void instructionButton(){
    glBegin(GL_QUADS);   // score
    glColor3ub(28, 22, 48);
    glVertex2f(600, 372);
    glVertex2f(200, 372);
    glColor3ub(28, 22, 48);
    glVertex2f(200, 332);
    glVertex2f(600, 332);
    glEnd();
    glColor3ub(255,255,255);
    renderBitmapString(325,372-24, 0.0f, GLUT_BITMAP_HELVETICA_18,"INSTRUCTION");
}

void saveHighScore(){
    printf("saveHighScore() CALLED, highScore=%d\n", highScore);

    FILE *fp = fopen("D:/Computer Graphics/Final_Project/bin/Debug/highScore.txt", "w");

    if (!fp)
    {
        printf("FILE OPEN FAILED\n");
        return;
    }

    fprintf(fp, "%d\n", highScore);
    fflush(fp);   // VERY IMPORTANT
    fclose(fp);

    printf("FILE WRITE SUCCESS\n");
}

void loadHighScore(){
    printf("loadHighScore() CALLED, highScore=%d\n", highScore);
    FILE *fp = fopen("D:/Computer Graphics/Final_Project/bin/Debug/highScore.txt", "r");
    if (!fp)
    {
        highScore = 0;
        return;
    }
    fscanf(fp, "%d", &highScore);
    fclose(fp);
    printf("HighScore loaded: %d\n", highScore);
}

void displayGameOver() {
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);   // Set background color to white and opaque
    glClear(GL_COLOR_BUFFER_BIT);  // Clear the color buffer (background)

     glBegin(GL_QUADS);///background
        glColor3ub(122, 10, 4);
        glVertex2f(0, 0);
        glVertex2f(800, 0);
        glColor3ub(38, 1, 21);
        glVertex2f(800, 600);
        glVertex2f(0, 600);
        glEnd();


    glBegin(GL_QUADS);   // score
    glColor3ub(41, 4, 26);
    glVertex2f(500, 400);
    glVertex2f(300, 400);
    glColor3ub(122, 10, 4);
    glVertex2f(300, 200);
    glVertex2f(500, 200);
    glEnd();

    glColor3ub(255, 255, 255);
    char scores[50];
    sprintf(scores, "Score: %d", score);//converting int to char
    renderBitmapString(300+70, 450-100, 0.0f, GLUT_BITMAP_HELVETICA_18, scores);
    renderBitmapString(300+45, 450-150, 0.0f, GLUT_BITMAP_HELVETICA_18,"GAME OVER");
    renderBitmapString(300+20, 450-180, 0.0f, GLUT_BITMAP_HELVETICA_18,"Press 'R' to Restart.");
    renderBitmapString(300+80, 450-205, 0.0f, GLUT_BITMAP_HELVETICA_18,"OR");
    renderBitmapString(300+20, 450-230, 0.0f, GLUT_BITMAP_HELVETICA_18,"Press 'M' to Menu.");

    glutSwapBuffers(); // Render now
}

void handleGameOver(){

    if(playGameOverSound==1 && isMusic==1){
        playGameOverSound=0;
        PlaySound(TEXT("gameOver.wav"), NULL, SND_ASYNC);
        playGameOverSound=0;
    }
    if (!scoreSaved)
    {
        if (score > highScore)
        {
            highScore = score;
            saveHighScore();
        }
        scoreSaved = 1;
        glutDisplayFunc(displayGameOver);
    }
}

void displayAlpahbetGame() {
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);   // Set background color to white and opaque
    glClear(GL_COLOR_BUFFER_BIT);  // Clear the color buffer (background)


    if(isDay==true){

        glBegin(GL_QUADS);
        glColor3ub(206, 229, 242);//day sky
        glVertex2f(00, 00);
        glVertex2f(800, 00);
        glColor3ub(128, 194, 232);
        glVertex2f(800,600);
        glVertex2f(00, 600);
        glEnd();

        glPushMatrix();
        glTranslatef(xDay, 0, 0);
        drawSun();
        glPopMatrix();

        drawHouse();//drawHouse
        callGrash();//drawing grash

    }
    else{

        glBegin(GL_QUADS);///night sky
        glColor3ub(206, 214, 222);
        glVertex2f(0, 0);
        glVertex2f(800, 0);
        glColor3ub(52, 72, 92);
        glVertex2f(800, 300);
        glVertex2f(0, 300);
        glEnd();
        glBegin(GL_QUADS);///night sky
        glColor3ub(52, 72, 92);
        glVertex2f(0, 300);
        glVertex2f(800, 300);
        glColor3ub(1, 17, 36);
        glVertex2f(800, 600);
        glVertex2f(0, 600);
        glEnd();

        callStar();//drawing star

        glPushMatrix();//drawing moon
        glTranslatef(xDay, 0, 0);
        drawMoon();
        glPopMatrix();

        drawHouse();//drawHouse
        callGrash();//drawing grash

    }
        if(isDay==true){
            glColor3ub(181, 212, 230);
        }else{
            glColor3ub(52, 72, 92);
        }

        glPushMatrix();
        glTranslatef(xCloud1, 0, 0);
        drawCloud(cloud1);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(xCloud2,150, 0);
        drawCloud(cloud2);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(xCloud3,60, 0);
        drawCloud(cloud3);
        glPopMatrix();

    //////////baloon drawing
    glPushMatrix();
    glTranslatef(50+rndmX1, baloon1, 0);
    drawBaloon(bl1,c1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(50+rndmX2, baloon2, 0);
    drawBaloon(bl2,c2);
    glPopMatrix();
    /////////////////baloon drawing



    glBegin(GL_QUADS);   // score
    glColor3ub(171, 96, 58);
    glVertex2f(800, 600);
    glVertex2f(600, 600);
    glColor3ub(230, 129, 78);
    glVertex2f(600, 560);
    glVertex2f(800, 560);
    glEnd();

    glColor3ub(255, 255, 255);
    char scores[50];
    sprintf(scores, "Score: %d", score);//converting int to char
    renderBitmapString(600+30, 600-23, 0.0f, GLUT_BITMAP_HELVETICA_18, scores);

    glBegin(GL_QUADS);   // live
    glColor3ub(232, 153, 114);
    glVertex2f(800, 560);
    glVertex2f(650, 560);
    glColor3ub(209, 102, 48);
    glVertex2f(650, 520);
    glVertex2f(800, 520);
    glEnd();//score
    glColor3ub(255, 255, 255);
    char lives[50];
    sprintf(lives, "Lives:%d", live);//converting int to char
    renderBitmapString(650+20, 560-23, 0.0f, GLUT_BITMAP_HELVETICA_18, lives);


    glBegin(GL_QUADS);   // line to move cannon
    glColor3ub(215, 220, 225);
    glVertex2f(0, 15);
    glVertex2f(800, 15);
    glColor3ub(26, 26, 28);
    glVertex2f(800, 5);
    glVertex2f(0, 5);
    glEnd();//lineeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee
    cannonBall();
    drawCannon();

    /*if (live <= 0 && !scoreSaved)
    {
        gameOver = 1;

        if (score > highScore)
        {
            highScore = score;
            saveHighScore();
        }

        scoreSaved = 1;
        glutDisplayFunc(displayGameOver);
    }
    */

    if (live <= 0)
    {
        gameOver = 1;
        handleGameOver();
    }


    glutSwapBuffers(); // Render now
}

void displayHighScore() {
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);   // Set background color to white and opaque
    glClear(GL_COLOR_BUFFER_BIT);  // Clear the color buffer (background)
    glBegin(GL_QUADS);///background
        glColor3ub(4, 54, 5);
        glVertex2f(0, 0);
        glVertex2f(800, 0);
        glColor3ub(27, 48, 28);
        glVertex2f(800, 600);
        glVertex2f(0, 600);
        glEnd();


    glBegin(GL_QUADS);   // score
    glColor3ub(1, 36, 3);
    glVertex2f(200, 550);
    glVertex2f(600, 550);
    glColor3ub(43, 66, 47);
    glVertex2f(600, 200);
    glVertex2f(200, 200);
    glEnd();
    glColor3ub(255,255,255);
    renderBitmapString(200+150, 550-30, 0.0f, GLUT_BITMAP_HELVETICA_18,"HIGH SCORE");

    char hghScr[50];
    sprintf(hghScr, "HIGH SCORE: %d", highScore);

    renderBitmapString(320, 380, 0, GLUT_BITMAP_HELVETICA_18, hghScr);
    renderBitmapString(300, 280, 0, GLUT_BITMAP_HELVETICA_18, "Press M to return Menu");


    glutSwapBuffers();
}

void displaySettings(){
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);   // Set background color to white and opaque
    glClear(GL_COLOR_BUFFER_BIT);  // Clear the color buffer (background)

        glBegin(GL_QUADS);///night sky
        glColor3ub(206, 214, 222);
        glVertex2f(0, 0);
        glVertex2f(800, 0);
        glColor3ub(52, 72, 92);
        glVertex2f(800, 300);
        glVertex2f(0, 300);
        glEnd();
        glBegin(GL_QUADS);///night sky
        glColor3ub(52, 72, 92);
        glVertex2f(0, 300);
        glVertex2f(800, 300);
        glColor3ub(1, 17, 36);
        glVertex2f(800, 600);
        glVertex2f(0, 600);
        glEnd();

    glBegin(GL_QUADS);   // score
    glColor3ub(10, 3, 36);
    glVertex2f(280, 550);
    glVertex2f(520, 550);
    glColor3ub(53, 45, 82);
    glVertex2f(520, 500);
    glVertex2f(280, 500);
    glEnd();
    glColor3ub(255,255,255);
    renderBitmapString(280+70, 550-30, 0.0f, GLUT_BITMAP_HELVETICA_18,"SETTINGS");

    glPushMatrix();
    glTranslatef(50,0,0);

    glPushMatrix();
    glTranslatef(-80,-100,0);
    glBegin(GL_QUADS);   // score
    glColor3ub(30, 19, 186);
    glVertex2f(280, 550);
    glVertex2f(500, 550);
    glColor3ub(167, 165, 196);
    glVertex2f(500, 500);
    glVertex2f(280, 500);
    glEnd();
    glColor3ub(255,255,255);
    renderBitmapString(280+70, 550-30, 0.0f, GLUT_BITMAP_HELVETICA_18,"Music");
    glPopMatrix();

    if(isMusic==1){
        glPushMatrix();
        glTranslatef(150,-100,0);
        glBegin(GL_QUADS);   // score
        glColor3ub(10, 99, 11);
        glVertex2f(280, 550);
        glVertex2f(350, 550);
        glColor3ub(125, 173, 125);
        glVertex2f(350, 500);
        glVertex2f(280, 500);
        glEnd();
        glColor3ub(255,255,255);
        renderBitmapString(280+20, 550-30, 0.0f, GLUT_BITMAP_HELVETICA_18,"ON");
        glPopMatrix();
    }else if(isMusic==0){
        glPushMatrix();
        glTranslatef(150,-100,0);
        glBegin(GL_QUADS);   // score
        glColor3ub(148, 12, 19);
        glVertex2f(280, 550);
        glVertex2f(350, 550);
        glColor3ub(235, 108, 114);
        glVertex2f(350, 500);
        glVertex2f(280, 500);
        glEnd();
        glColor3ub(255,255,255);
        renderBitmapString(280+20, 550-30, 0.0f, GLUT_BITMAP_HELVETICA_18,"OFF");
        glPopMatrix();
    }
    glPopMatrix();


    renderBitmapString(280, 250, 0, GLUT_BITMAP_HELVETICA_18, "Press M to return Menu");


    glutSwapBuffers();
}


void displayInstruction(){

    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_QUADS);///night sky
        glColor3ub(41, 53, 94);
        glVertex2f(0, 0);
        glVertex2f(800, 0);
        glColor3ub(52, 72, 92);
        glColor3ub(1, 17, 36);
        glVertex2f(800, 600);
        glVertex2f(0, 600);
    glEnd();

    glColor3ub(255,255,255);
    renderBitmapString(340, 600-30, 0.0f, GLUT_BITMAP_HELVETICA_18,"INSTRUCTION");

    renderBitmapString(20, 600-60,  0.0f, GLUT_BITMAP_HELVETICA_18," In this game your have to pop the balloon before it touches the ground.");
    renderBitmapString(20, 600-90,  0.0f, GLUT_BITMAP_HELVETICA_18," You must type the correct keyboard character shown on the balloon to pop it.");
    renderBitmapString(20, 600-120, 0.0f, GLUT_BITMAP_HELVETICA_18," If any balloon touches the ground, your life will decrease.");
    renderBitmapString(20, 600-150, 0.0f, GLUT_BITMAP_HELVETICA_18," Game Over happens when life becomes 0.");

    renderBitmapString(20, 600-190, 0.0f, GLUT_BITMAP_HELVETICA_18," Controls:");
    renderBitmapString(20, 600-220, 0.0f, GLUT_BITMAP_HELVETICA_18," - Type the balloon character to shoot and pop.");
    renderBitmapString(20, 600-250, 0.0f, GLUT_BITMAP_HELVETICA_18," - Press 'r' to restart after game over.");
    renderBitmapString(20, 600-280, 0.0f, GLUT_BITMAP_HELVETICA_18," - Press 'm' to return to menu.");

    renderBitmapString(20, 600-320, 0.0f, GLUT_BITMAP_HELVETICA_18," Settings:");
    renderBitmapString(20, 600-350, 0.0f, GLUT_BITMAP_HELVETICA_18," - You can turn background music ON/OFF from the settings menu.");
    renderBitmapString(20, 600-380, 0.0f, GLUT_BITMAP_HELVETICA_18," - You can view your highest score using the high score button.");

    renderBitmapString(200, 600-560, 0.0f, GLUT_BITMAP_HELVETICA_18," press 'm' to return to menu.");


    glutSwapBuffers();
}

void displayMenu() {
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);   // Set background color to white and opaque
    glClear(GL_COLOR_BUFFER_BIT);  // Clear the color buffer (background)

        glBegin(GL_QUADS);///night sky
        glColor3ub(206, 214, 222);
        glVertex2f(0, 0);
        glVertex2f(800, 0);
        glColor3ub(52, 72, 92);
        glVertex2f(800, 300);
        glVertex2f(0, 300);
        glEnd();
        glBegin(GL_QUADS);///night sky
        glColor3ub(52, 72, 92);
        glVertex2f(0, 300);
        glVertex2f(800, 300);
        glColor3ub(1, 17, 36);
        glVertex2f(800, 600);
        glVertex2f(0, 600);
        glEnd();


    glPushMatrix();
    glTranslatef(10,-120,0);

    glBegin(GL_QUADS);   // score
    glColor3ub(15, 9, 36);
    glVertex2f(200, 550);
    glVertex2f(600, 550);
    glColor3ub(28, 22, 48);
    glVertex2f(600, 332);
    glVertex2f(200, 332);
    glEnd();

    glColor3ub(255,255,255);
    renderBitmapString(280,650, 0.0f, GLUT_BITMAP_HELVETICA_18,"LETTER POP-UP,");
    renderBitmapString(200+160, 610, 0.0f, GLUT_BITMAP_HELVETICA_18,"Pop the balloons!");
    renderBitmapString(200+160, 550-30, 0.0f, GLUT_BITMAP_HELVETICA_18,"MENU");
    alphabetButton();
    settingsButton();
    highScoreButton();
    glPushMatrix();
    glTranslatef(0,2,0);
    instructionButton();
     glPopMatrix();

    glPopMatrix();

    if(gameStarted==1){
        gameState=0;
        glutDisplayFunc(displayAlpahbetGame);
    }
    if(gameStarted==2){
        glutDisplayFunc(displaySettings);//for settings
        //glutDisplayFunc(displayAlpahbetGame);//for word game
    }
    if(gameStarted==3){
       glutDisplayFunc(displayHighScore);
    }
    if(gameStarted==4){
         glutDisplayFunc(displayInstruction);//for instruction
    }


    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y){
     // Exit on ESC key
    if (key == 27) {
        exit(0);
    }
        if (key == c1  && !fire && gameStarted==1) {
            cannonX = rndmX1+50;  // move first
            fire = 1;
        }

        if (key == c2  && !fire && gameStarted==1) {
            cannonX = rndmX2+50;
            fire = 1;
        }
        if (gameOver == 1 && tolower(key) == 'r' && gameStarted==1) {
            // Reset game variables
            live = 3;
            score = 0;
            cannonX = 400;        // reset cannon position
            fire = 0;             // stop firing
            gameOver = 0;         // restart game
            baloon1 = 500;
            baloon2 = 500;
            bspeed2 = 0.75f;
            bspeed1 = 1.0f;
            rndmX1 = rand() % 700 + 1;
            rndmX2 = rand() % 700 + 1;
            scoreSaved = 0;
            playGameOverSound=1;
            if(isMusic==1){
                PlaySound(TEXT("backGround.wav"), NULL, SND_ASYNC | SND_LOOP);
            }
            glutDisplayFunc(displayAlpahbetGame);
            glutPostRedisplay();
        }


        if (gameOver == 1 && tolower(key) == 'm'  && gameStarted==1) {
            // Reset game variables
            live = 3;
            score = 0;
            cannonX = 400;        // reset cannon position
            fire = 0;             // stop firing
            gameOver = 0;         // restart game
            gameStarted=0;
            baloon1 = 520; baloon2 = 520;
            bspeed2 = 0.75f;
            bspeed1 = 1.0f;
            rndmX1 = rand() % 700 + 1;
            rndmX2 = rand() % 700 + 1;
            gameState=1;
            scoreSaved =0;
            playGameOverSound=1;
            if(isMusic==1){
                PlaySound(TEXT("backGround.wav"), NULL, SND_ASYNC | SND_LOOP);
            }
            glutDisplayFunc(displayMenu);
            glutPostRedisplay();
            }
        if (gameStarted == 2 && tolower(key) == 'm') {
            gameStarted = 0;
            glutDisplayFunc(displayMenu);
            glutPostRedisplay();
        }
        if (gameStarted == 3 && tolower(key) == 'm') {
            gameStarted = 0;
            glutDisplayFunc(displayMenu);
            glutPostRedisplay();
        }
        if (gameStarted == 4 && tolower(key) == 'm') {
            gameStarted = 0;
            glutDisplayFunc(displayMenu);
            glutPostRedisplay();
        }
}

void mouse(int button, int state, int x, int y){
    y = 600 - y;   // Convert GLUT → OpenGL

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {

        if (x >= 280+150+50 && x <= 350+150+50 && y >= 500-100 && y <= 550-100 && isSettings == 1)
        {
            if(isMusic==1){
                isMusic=0;
            }else{
                isMusic=1;
            }
            if (isMusic==0){
                 PlaySound(NULL, 0, 0);
            }else{
                PlaySound(TEXT("backGround.wav"), NULL, SND_ASYNC | SND_LOOP);
            }
            glutPostRedisplay();
        }

        // Check Alphabets button click
        if (x >= 200+10 && x <= 600+10 && y >= 461-120 && y <= 499-120)
        {
            gameStarted = 1;   // Start Alphabet game

            live = 3;
            score = 0;
            fire = 0;
            gameOver = 0;

            baloon1 = 540;  // reset balloons
            baloon2 = 540;
            rndmX1 = rand() % 700 + 1;
            rndmX2 = rand() % 700 + 1;
            scoreSaved = 0;
            playGameOverSound = 1;
            glutPostRedisplay();
        }
        // Check Word button click
        if (x >= 200+10 && x <= 600+10 && y >= 419-120  && y <= 457-120)
        {
           isSettings=1;
            gameStarted = 2;   // open settings
            glutPostRedisplay();
        }
        // Check Arithmatic button click
        if (x >= 200+10 && x <= 600+10 && y >= 375-120  && y <= 413-120)
        {
              gameStarted = 3;   // open highScores
            glutPostRedisplay();
        }
        // Check logical button click
        if (x >= 200+10 && x <= 600+10 && y >= 333-120 && y <= 371-120)
        {
            gameStarted = 4;   // Instruction
            glutPostRedisplay();
        }

    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);

    // IMPORTANT for smooth rendering
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(800, 600);
    glutInitWindowPosition(80, 50);
    glutCreateWindow("2D Orthographic Projection");

    init();

    // Start directly from MENU (cover removed)
    glutDisplayFunc(displayMenu);

    loadHighScore();

    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);

    glutTimerFunc(0, update, 0);
    glutTimerFunc(0, updateCloud1, 0);
    glutTimerFunc(0, updateCloud2, 0);
    glutTimerFunc(0, updateCloud3, 0);

    glutTimerFunc(0, baloonUpdate1, 0);
    glutTimerFunc(0, baloonUpdate2, 0);
    glutTimerFunc(0, cannonBallUpdate, 0);

    // Start background music (only if your logic wants it always)
    PlaySound(TEXT("backGround.wav"), NULL, SND_ASYNC | SND_LOOP);

    glutMainLoop();
    return 0;
}
