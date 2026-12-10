# include <GL/freeglut.h>
#include <math.h>

bool bIsFullScreen = true;
int main(int argc, char* argv[])
{
    // Function Declaration
    void initialize(void);
    void unInitialize(void);
    void resize(int, int);
    
    void display(void);
    void keyboard(unsigned char, int, int);
    void mouse(int, int, int, int);
    void drawMountains(void);
    void drawHouse(void);
    void drawSun(void);

    // Code
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGBA);
    glutInitWindowSize(1920, 1200);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("My Second RTR7 Program: Pranali Sudam Hirve: Scenery");

    initialize();

    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutCloseFunc(unInitialize);

    glutMainLoop();

    // Flow should not come here
    return(0);
}

void initialize(void)
{
    // Code
    glClearColor(0.8f, 1.0f, 1.0f, 1.0f);
}

void resize(int width, int height)
{
    // Code
    if (height <= 0)
        height = 1;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glViewport(0, 0, (GLsizei)width, (GLsizei)height);
}

void drawMountains(void)
{
    // Code
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Triangle 1
    glBegin(GL_TRIANGLES);
    glColor3f(0.7f, 0.3f, 0.2f);
    glVertex2f(-1.0f, 0.3f);

    glColor3f(0.6f, 0.4f, 0.3f);
    glVertex2f(-0.8f, 0.7f);

    glColor3f(0.7f, 0.3f, 0.2f);
    glVertex2f(-0.6f, 0.3f);

    glEnd();

    // Triangle 2
    glBegin(GL_TRIANGLES);
    glColor3f(0.7f, 0.3f, 0.2f);
    glVertex2f(-0.6f, 0.3f);

    glColor3f(0.6f, 0.4f, 0.3f);
    glVertex2f(-0.4f, 0.7f);

    glColor3f(0.7f, 0.3f, 0.2f);
    glVertex2f(-0.2f, 0.3f);

    glEnd();

    // Triangle 3
    glBegin(GL_TRIANGLES);
    glColor3f(0.7f, 0.3f, 0.2f);
    glVertex2f(-0.2f, 0.3f);

    glColor3f(0.6f, 0.4f, 0.3f);
    glVertex2f(0.0f, 0.7f);

    glColor3f(0.7f, 0.3f, 0.2f);
    glVertex2f(0.2f, 0.3f);

    glEnd();

    // Triangle 4
    glBegin(GL_TRIANGLES);
    glColor3f(0.7f, 0.3f, 0.2f);
    glVertex2f(0.2f, 0.3f);

    glColor3f(0.6f, 0.4f, 0.3f);
    glVertex2f(0.4f, 0.7f);

    glColor3f(0.7f, 0.3f, 0.2f);
    glVertex2f(0.6f, 0.3f);

    glEnd();

    // Triangle 5
    glBegin(GL_TRIANGLES);
    glColor3f(0.7f, 0.3f, 0.2f);
    glVertex2f(0.6f, 0.3f);

    glColor3f(0.6f, 0.4f, 0.3f);
    glVertex2f(0.8f, 0.7f);

    glColor3f(0.7f, 0.3f, 0.2f);
    glVertex2f(1.0f, 0.3f);

    glEnd();

}

void drawHouse(void)
{
    // Triangle 1
    glBegin(GL_TRIANGLES);
    glColor3f(1.0f, 0.7f, 0.7f);
    glVertex2f(0.0f, -0.3f);

    glColor3f(0.7f, 0.2f, 0.2f);
    glVertex2f(0.2f, -0.1f);

    glColor3f(1.0f, 0.7f, 0.7f);
    glVertex2f(0.4f, -0.3f);

    glEnd();

    // quad 1
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.2f, 0.2f);
    glVertex2f(0.2f, -0.1f);

    glColor3f(0.5f, 0.2f, 0.2f);
    glVertex2f(0.4f, -0.3f);

    glColor3f(0.7f, 0.4f, 0.3f);
    glVertex2f(1.0f, -0.3f);

    glColor3f(0.7f, 0.4f, 0.3f);
    glVertex2f(0.8f, -0.1f);

    glEnd();

    // quad 2
    glBegin(GL_QUADS);
    glColor3f(0.7f, 0.7f, 1.0f);
    glVertex2f(0.0f, -0.3f);

    glColor3f(0.7f, 0.7f, 1.0f);
    glVertex2f(0.0f, -0.7f);

    glColor3f(0.7f, 0.7f, 0.2f);
    glVertex2f(0.4f, -0.7f);

    glColor3f(0.7f, 0.7f, 0.2f);
    glVertex2f(0.4f, -0.3f);

    glEnd();

    // quad 3
    glBegin(GL_QUADS);

    glColor3f(0.7f, 0.7f, 1.0f);
    glVertex2f(0.4f, -0.3f);

    glColor3f(0.7f, 0.7f, 1.0f);
    glVertex2f(0.4f, -0.7f);

    glColor3f(0.7f, 0.7f, 0.2f);
    glVertex2f(1.0f, -0.7f);

    glColor3f(0.7f, 0.7f, 0.2f);
    glVertex2f(1.0f, -0.3f);

    glEnd();
}

void drawSun(void)
{
    glBegin(GL_TRIANGLE_FAN);

    glColor3f(1.0f, 0.8f, 0.2f);
    glVertex2f(0.2f, 0.8f);

    for (int i = 0; i <= 150; i++) {
        float theta = 2.0f * 3.14 * i / 150;
        float x =0.2f +  0.1 * (float)cos(theta);
        float y =0.8f + 0.15 * (float)sin(theta);
        glVertex2f(x, y);
    }
    
    glEnd();
}

void keyboard(unsigned char key, int x, int y)
{
    // Code
    switch (key)
    {
        case 27:
            glutLeaveMainLoop();
            break;
        case 'F':
        case 'f':
            if (bIsFullScreen == false)
            {
                glutFullScreen();
                bIsFullScreen = true;
            }
            else
            {
                glutLeaveFullScreen();
                bIsFullScreen = false;
            }
            break;
        default:
            break;
    }
}

void mouse(int button, int state, int x, int y)
{
    // Code
    switch (button)
    {
        case GLUT_RIGHT_BUTTON:
            glutLeaveMainLoop();
            break;
        default:
            break;
    }
}

void display(void)
{
    // Code
    glClear(GL_COLOR_BUFFER_BIT);

    drawMountains();
    drawHouse();
    drawSun();
    glutSwapBuffers();
}

void unInitialize(void)
{
    // Code
}