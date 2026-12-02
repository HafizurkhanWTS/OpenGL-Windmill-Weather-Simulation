
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <ctime>

#define PI 3.14159265f

// ================= WINDOW SETTINGS =================

const int WIDTH = 1000;
const int HEIGHT = 600;

// ================= ANIMATION VARIABLES =================

float windAngle = 0.0f;
float windSpeed = 1.5f;

float cloudX = 0.0f;
float cloudX2 = 450.0f;
float birdX = -100.0f;

bool nightMode = false;
bool rainMode = false;
bool animationPaused = false;

const int RAIN_COUNT = 180;

float rainX[RAIN_COUNT];
float rainY[RAIN_COUNT];


// ================= CIRCLE =================

void circle(float x, float y, float radius,
            float r, float g, float b)
{
    glColor3f(r,g,b);

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(x,y);

    for(int i=0; i<=360; i++)
    {
        float a = i * PI / 180.0f;

        glVertex2f(
            x + cos(a)*radius,
            y + sin(a)*radius
        );
    }

    glEnd();
}


// ================= RECTANGLE =================

void rect(float x1,float y1,float x2,float y2,
          float r,float g,float b)
{
    glColor3f(r,g,b);

    glBegin(GL_QUADS);

    glVertex2f(x1,y1);
    glVertex2f(x2,y1);
    glVertex2f(x2,y2);
    glVertex2f(x1,y2);

    glEnd();
}


// ================= TEXT =================

void text(float x,float y,const char* str)
{
    glColor3f(1,1,1);

    glRasterPos2f(x,y);

    for(int i=0; str[i]!='\0'; i++)
    {
        glutBitmapCharacter(
            GLUT_BITMAP_HELVETICA_18,
            str[i]
        );
    }
}


// ================= CLOUD =================

void drawCloud(float x,float y)
{
    float r = nightMode ? 0.40f : 0.94f;
    float g = nightMode ? 0.43f : 0.96f;
    float b = nightMode ? 0.57f : 1.0f;

    circle(x,y,22,r,g,b);
    circle(x+25,y+12,29,r,g,b);
    circle(x+55,y+5,24,r,g,b);
    circle(x+32,y-12,24,r,g,b);
}


// ================= TREE =================

void drawTree(float x,float y,float scale)
{
    glPushMatrix();

    glTranslatef(x,y,0);
    glScalef(scale,scale,1);

    // Tree trunk
    rect(-8,0,8,65,
         0.35f,0.17f,0.07f);

    // Tree leaves
    circle(0,80,29,
           0.04f,0.38f,0.10f);

    circle(-20,65,23,
           0.06f,0.48f,0.10f);

    circle(20,65,23,
           0.07f,0.43f,0.08f);

    glPopMatrix();
}


// ================= SMALL COTTAGE HOUSE =================

void drawHouse()
{
    // House body
    rect(390,110,510,220,
         0.88f,0.72f,0.50f);

    // House roof
    glColor3f(0.48f,0.18f,0.10f);

    glBegin(GL_TRIANGLES);

    glVertex2f(375,215);
    glVertex2f(525,215);
    glVertex2f(450,295);

    glEnd();

    // Roof outline
    glColor3f(0.30f,0.12f,0.06f);

    glLineWidth(3);

    glBegin(GL_LINES);

    glVertex2f(375,215);
    glVertex2f(450,295);

    glVertex2f(450,295);
    glVertex2f(525,215);

    glEnd();

    glLineWidth(1);

    // Chimney
    rect(475,255,492,290,
         0.40f,0.16f,0.10f);

    // Door
    rect(435,110,470,185,
         0.30f,0.15f,0.07f);

    // Door knob
    circle(463,148,3,
           1.0f,0.85f,0.20f);

    // Left window
    rect(400,165,425,190,
         0.15f,0.45f,0.70f);

    // Right window
    rect(480,165,505,190,
         0.15f,0.45f,0.70f);

    // Window frames
    glColor3f(0.95f,0.85f,0.65f);

    glBegin(GL_LINES);

    glVertex2f(412,165);
    glVertex2f(412,190);

    glVertex2f(400,177);
    glVertex2f(425,177);

    glVertex2f(492,165);
    glVertex2f(492,190);

    glVertex2f(480,177);
    glVertex2f(505,177);

    glEnd();
}


// ================= COLORFUL FLOWERS =================

void drawFlowers()
{
    float positions[12][2] =
    {
        {50,65}, {100,85}, {160,55},
        {230,70}, {320,55}, {550,65},
        {600,90}, {850,55}, {950,80},
        {700,65}, {350,95}, {180,110}
    };

    for(int i=0; i<12; i++)
    {
        float x = positions[i][0];
        float y = positions[i][1];

        // Stem
        glColor3f(0.05f,0.35f,0.06f);

        glBegin(GL_LINES);

        glVertex2f(x,y);
        glVertex2f(x,y-15);

        glEnd();

        // Leaves
        circle(x-5,y-10,4,
               0.08f,0.50f,0.12f);

        circle(x+5,y-13,4,
               0.08f,0.50f,0.12f);

        // Flower colors
        float r,g,b;

        if(i%3==0)
        {
            r=1.0f;
            g=0.25f;
            b=0.35f;
        }
        else if(i%3==1)
        {
            r=1.0f;
            g=0.75f;
            b=0.10f;
        }
        else
        {
            r=0.75f;
            g=0.30f;
            b=1.0f;
        }

        // Petals
        circle(x-5,y,5,r,g,b);
        circle(x+5,y,5,r,g,b);
        circle(x,y+5,5,r,g,b);
        circle(x,y-5,5,r,g,b);

        // Center
        circle(x,y,3,
               1.0f,0.90f,0.15f);
    }
}


// ================= WINDMILL =================

void drawWindmill()
{
    // Tower
    glColor3f(0.86f,0.78f,0.61f);

    glBegin(GL_POLYGON);

    glVertex2f(700,100);
    glVertex2f(800,100);
    glVertex2f(785,350);
    glVertex2f(715,350);

    glEnd();

    // Door
    rect(735,100,765,185,
         0.30f,0.16f,0.07f);

    // Windows
    rect(720,240,740,265,
         0.12f,0.35f,0.58f);

    rect(760,240,780,265,
         0.12f,0.35f,0.58f);

    // Roof
    glColor3f(0.35f,0.18f,0.08f);

    glBegin(GL_TRIANGLES);

    glVertex2f(700,350);
    glVertex2f(800,350);
    glVertex2f(750,390);

    glEnd();

    // Rotating blades
    glPushMatrix();

    glTranslatef(750,350,0);

    glRotatef(windAngle,0,0,1);

    for(int i=0; i<4; i++)
    {
        glPushMatrix();

        glRotatef(i*90,0,0,1);

        // Blade
        glColor3f(0.36f,0.20f,0.09f);

        glBegin(GL_POLYGON);

        glVertex2f(-8,0);
        glVertex2f(8,0);
        glVertex2f(15,105);
        glVertex2f(-15,105);

        glEnd();

        // Blade detail
        glColor3f(0.78f,0.65f,0.43f);

        glBegin(GL_LINES);

        glVertex2f(0,10);
        glVertex2f(0,95);

        glEnd();

        glPopMatrix();
    }

    // Center hub
    circle(0,0,13,
           0.27f,0.15f,0.06f);

    glPopMatrix();
}


// ================= HILLS =================

void drawHills()
{
    glColor3f(0.17f,0.48f,0.20f);

    glBegin(GL_POLYGON);

    glVertex2f(0,180);
    glVertex2f(150,310);
    glVertex2f(300,220);
    glVertex2f(450,330);
    glVertex2f(650,210);
    glVertex2f(800,290);
    glVertex2f(1000,210);
    glVertex2f(1000,0);
    glVertex2f(0,0);

    glEnd();

    glColor3f(0.12f,0.43f,0.15f);

    glBegin(GL_POLYGON);

    glVertex2f(0,120);
    glVertex2f(220,220);
    glVertex2f(420,140);
    glVertex2f(680,220);
    glVertex2f(1000,130);
    glVertex2f(1000,0);
    glVertex2f(0,0);

    glEnd();
}


// ================= POND =================

void drawPond()
{
    // Water
    circle(460,85,58,
           0.12f,0.48f,0.72f);

    circle(460,85,48,
           0.18f,0.62f,0.82f);

    // Water reflections
    glColor3f(0.75f,0.90f,0.95f);

    glLineWidth(2);

    glBegin(GL_LINES);

    glVertex2f(425,95);
    glVertex2f(450,95);

    glVertex2f(460,75);
    glVertex2f(490,75);

    glVertex2f(445,60);
    glVertex2f(465,60);

    glEnd();

    glLineWidth(1);
}


// ================= FENCE =================

void drawFence()
{
    glColor3f(0.42f,0.22f,0.10f);

    glBegin(GL_QUADS);

    for(int i=0;i<8;i++)
    {
        float x=30+i*35;

        glVertex2f(x,140);
        glVertex2f(x+6,140);
        glVertex2f(x+6,185);
        glVertex2f(x,185);
    }

    glEnd();

    rect(25,150,280,157,
         0.45f,0.25f,0.12f);

    rect(25,175,280,182,
         0.45f,0.25f,0.12f);
}


// ================= BIRDS =================

void drawBird(float x,float y)
{
    glColor3f(0.08f,0.08f,0.12f);

    glBegin(GL_LINE_STRIP);

    glVertex2f(x-12,y);
    glVertex2f(x,y+8);
    glVertex2f(x+12,y);

    glEnd();
}

void drawBirds()
{
    drawBird(birdX,430);
    drawBird(birdX+35,450);
    drawBird(birdX+70,425);
}


// ================= GRASS =================

void drawGrass()
{
    glColor3f(0.07f,0.32f,0.07f);

    glBegin(GL_LINES);

    for(int i=0;i<1000;i+=18)
    {
        glVertex2f(i,30);
        glVertex2f(i-5,48);
    }

    glEnd();
}


// ================= RAIN =================

void drawRain()
{
    if(!rainMode) return;

    glColor3f(0.65f,0.80f,1.0f);

    glLineWidth(1.5f);

    glBegin(GL_LINES);

    for(int i=0;i<RAIN_COUNT;i++)
    {
        glVertex2f(rainX[i],rainY[i]);

        glVertex2f(
            rainX[i]-5,
            rainY[i]-15
        );
    }

    glEnd();

    glLineWidth(1);
}


// ================= STARS =================

void drawStars()
{
    // Fixed star positions
    srand(10);

    glColor3f(1.0f,1.0f,0.85f);

    glPointSize(2);

    glBegin(GL_POINTS);

    for(int i=0;i<120;i++)
    {
        float x=rand()%WIDTH;
        float y=220+rand()%370;

        glVertex2f(x,y);
    }

    glEnd();
}


// ================= SKY =================

void drawSky()
{
    if(nightMode)
    {
        rect(0,0,1000,600,
             0.035f,0.045f,0.15f);

        drawStars();

        // Moon
        circle(850,490,43,
               0.98f,0.97f,0.76f);

        circle(870,510,40,
               0.035f,0.045f,0.15f);
    }
    else
    {
        // Sky gradient
        glBegin(GL_QUADS);

        glColor3f(0.25f,0.55f,0.90f);

        glVertex2f(0,600);
        glVertex2f(1000,600);

        glColor3f(0.65f,0.86f,0.98f);

        glVertex2f(1000,0);
        glVertex2f(0,0);

        glEnd();

        // Sun
        circle(850,490,45,
               1.0f,0.83f,0.15f);

        // Sun rays
        glColor3f(1.0f,0.85f,0.25f);

        glLineWidth(3);

        glBegin(GL_LINES);

        for(int i=0;i<360;i+=45)
        {
            float a=i*PI/180.0f;

            glVertex2f(
                850+55*cos(a),
                490+55*sin(a)
            );

            glVertex2f(
                850+70*cos(a),
                490+70*sin(a)
            );
        }

        glEnd();

        glLineWidth(1);
    }
}


// ================= COMMAND PANEL =================




// ================= DISPLAY =================

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Sky
    drawSky();

    // Clouds
    drawCloud(cloudX,480);
    drawCloud(cloudX2,400);

    // Birds
    drawBirds();

    // Landscape
    drawHills();

    // Ground
    rect(0,0,1000,110,
         0.12f,0.48f,0.13f);

    // Pond and fence
    drawPond();
    drawFence();

    // Trees
    drawTree(120,100,1.0f);
    drawTree(270,100,0.9f);
    drawTree(920,100,1.1f);
    drawTree(570,110,0.7f);

    // Small cottage house
    drawHouse();

    // Windmill
    drawWindmill();

    // Grass
    drawGrass();

    // Colorful flowers
    drawFlowers();

    // Rain
    drawRain();

    // Commands panel
    //drawCommands();

    // Pause message
    if(animationPaused)
    {
        rect(410,280,590,325,
             0.04f,0.06f,0.12f);

        text(440,300,"ANIMATION PAUSED");
    }

    glutSwapBuffers();
}


// ================= UPDATE ANIMATION =================

void update(int value)
{
    if(!animationPaused)
    {
        // Windmill rotation
        windAngle += windSpeed;

        if(windAngle>=360)
            windAngle-=360;

        // Cloud movement
        cloudX+=0.45f;
        cloudX2+=0.30f;

        if(cloudX>1100)
            cloudX=-100;

        if(cloudX2>1100)
            cloudX2=-100;

        // Bird movement
        birdX+=1.0f;

        if(birdX>1100)
            birdX=-100;

        // Rain movement
        if(rainMode)
        {
            for(int i=0;i<RAIN_COUNT;i++)
            {
                rainY[i]-=8;

                if(rainY[i]<0)
                {
                    rainY[i]=600+rand()%200;
                    rainX[i]=rand()%WIDTH;
                }
            }
        }
    }

    glutPostRedisplay();

    glutTimerFunc(16,update,0);
}


// ================= KEYBOARD CONTROLS =================

void keyboard(unsigned char key,int x,int y)
{
    switch(key)
    {
        case 'd':
        case 'D':
            nightMode=false;
            break;

        case 'n':
        case 'N':
            nightMode=true;
            break;

        case 'r':
        case 'R':
            rainMode=true;
            nightMode=false;
            break;

        case 's':
        case 'S':
            rainMode=false;
            break;

        case 'w':
        case 'W':
            windSpeed+=0.5f;

            if(windSpeed>12)
                windSpeed=12;

            break;

        case 'q':
        case 'Q':
            windSpeed-=0.5f;

            if(windSpeed<0)
                windSpeed=0;

            break;

        case ' ':
            animationPaused=!animationPaused;
            break;

        case 27:
            exit(0);
            break;
    }

    glutPostRedisplay();
}


// ================= WINDOW RESIZE =================

void reshape(int w,int h)
{
    glViewport(0,0,w,h);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(0,1000,0,600);

    glMatrixMode(GL_MODELVIEW);

    glLoadIdentity();
}


// ================= MAIN FUNCTION =================

int main(int argc,char** argv)
{
    srand((unsigned int)time(NULL));

    // Initialize rain
    for(int i=0;i<RAIN_COUNT;i++)
    {
        rainX[i]=rand()%WIDTH;
        rainY[i]=rand()%HEIGHT;
    }

    glutInit(&argc,argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB
    );

    glutInitWindowSize(WIDTH,HEIGHT);

    glutInitWindowPosition(100,50);

    glutCreateWindow(
        "Windmill and Weather Simulation"
    );

    glClearColor(0,0,0,1);

    glutDisplayFunc(display);

    glutReshapeFunc(reshape);

    glutKeyboardFunc(keyboard);

    glutTimerFunc(16,update,0);

    glutMainLoop();

    return 0;
}





// drawText(..., "D : Day Mode");
// drawText(..., "N : Night Mode");
// drawText(..., "R : Start Rain");
// drawText(..., "S : Stop Rain");
// drawText(..., "W : Faster");
// drawText(..., "Q : Slower");
// drawText(..., "SPACE : Pause / Resume");
// drawText(..., "ESC : Exit");
