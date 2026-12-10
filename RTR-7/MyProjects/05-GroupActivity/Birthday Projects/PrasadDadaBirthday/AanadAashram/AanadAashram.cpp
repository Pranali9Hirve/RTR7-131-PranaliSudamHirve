    #include <GL/freeglut.h>
    #include <math.h>

    bool pshBIsFullScreen = true;
    float pshXPosition = 0.0f;
    float pshYPosition = 0.0f;

    int main(int argc, char* argv[])
    {
        // Function Declaration
        void initialize(void);
        void unInitialize(void);
        void resize(int, int);

        void display(void);
        void keyboard(unsigned char, int, int);
        void mouse(int, int, int, int);
        void drawSmallPillars(void);
        void drawUpperRoof(void);
        void drawSmallwalls(void);
        void drawBigPillars(void);
        void drawBirds(void);

        // Code
        glutInit(&argc, argv);
        glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGBA);
        glutInitWindowSize(1920, 1200);
        glutInitWindowPosition(0, 0);
        glutCreateWindow("Pranali Hirve: Aanand Aashram");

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
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    }

    void resize(int pshWidth, int pshHeight)
    {
        // Code
        if (pshHeight <= 0)
            pshHeight = 1;
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glViewport(0, 0, (GLsizei)pshWidth, (GLsizei)pshHeight);
    }

    void drawSmallPillars(void)
    {
        glBegin(GL_QUADS);
            glColor3f(0.4f, 0.2f, 0.1f);
            glVertex3f(0.61f, 0.27f, 0.0f);
            glVertex3f(0.61f, 0.22f, 0.0f);
            glVertex3f(0.58f, 0.22f, 0.0f);
            glVertex3f(0.58f, 0.27f, 0.0f);
        glEnd();
    }

    void drawSmallwalls(void)
    {
        glBegin(GL_QUADS);
            glColor3f(0.99f, 0.94f, 0.7f);
            glVertex3f(0.58f, 0.22f, 0.0f);
            glVertex3f(0.58f, 0.27f, 0.0f);
            glVertex3f(0.20f, 0.27f, 0.0f);
            glVertex3f(0.20f, 0.22f, 0.0f);
        glEnd();
    }

    void drawBigPillars(void)
    {
        glBegin(GL_QUADS);
            glColor3f(0.4f, 0.2f, 0.1f);
            glVertex3f(0.27f, 0.14f, 0.0f);
            glVertex3f(0.27f, -0.1f, 0.0f);
            glVertex3f(0.24f, -0.1f, 0.0f);
            glVertex3f(0.24f, 0.14f, 0.0f);
        glEnd();
    }

    void drawInnerQuad(void)
    {
        glBegin(GL_QUADS);
            glColor3f(0.42f,0.22f,0.10f);
            glVertex3f(-0.151f, -0.56f, 0.0f);
            glVertex3f(-0.151f, -0.46f, 0.0f);
            glVertex3f(-0.105f, -0.46f, 0.0f);
            glVertex3f(-0.105f, -0.56f, 0.0f);
        glEnd();
    }

    void drawGroundFloor()
    {
        // Wall
        glBegin(GL_QUADS);
            glColor3f(0.99f, 0.94f, 0.7f);
            glVertex3f(0.68f, -0.14f, 0.0f);
            glVertex3f(0.68f, -0.6f, 0.0f);
            glVertex3f(-0.68f, -0.6f, 0.0f);
            glVertex3f(-0.68f, -0.14f, 0.0f);
        glEnd();

        // left shutter
        glBegin(GL_QUADS);
            glColor3f(0.94f, 0.94f, 0.94f);
            glVertex3f(-0.60f, -0.58f, 0.0f);
            glVertex3f(-0.60f, -0.22f, 0.0f);
            glVertex3f(-0.35f, -0.22f, 0.0f);
            glVertex3f(-0.35f, -0.58f, 0.0f);
        glEnd();

        // Right shutter
        glBegin(GL_QUADS);
            glColor3f(0.94f, 0.94f, 0.94f);
            glVertex3f(0.60f, -0.58f, 0.0f);
            glVertex3f(0.60f, -0.22f, 0.0f);
            glVertex3f(0.35f, -0.22f, 0.0f);
            glVertex3f(0.35f, -0.58f, 0.0f);
        glEnd();

        // Bottom line
        glLineWidth(12.0f);
        glBegin(GL_LINES);
            glColor3f(0.7f, 0.5f, 0.3f);
            glVertex3f(-0.72f, -0.6f, 0.0f);
            glVertex3f(0.72f, -0.6f, 0.0f);
        glEnd();

        // Railings
        glLineWidth(5.0f);
        glBegin(GL_LINES);
            glColor3f(0.54f, 0.35f, 0.16f);
            glVertex3f(-0.72, -0.5f, 0.0f);
            glVertex3f(0.72, -0.5f, 0.0f);
        glEnd();
        for (float x = -0.7f; x < 0.74f; x += 0.04f)
        {
            glBegin(GL_LINES);
                glColor3f(0.54f, 0.35f, 0.16f);
                glVertex3f(x, -0.5f, 0.0f);
                glVertex3f(x, -0.6f, 0.0f);
            glEnd();
        }

        // Main door

        // door background
        glColor3f(0.95f,0.91f,0.80f);
        glBegin(GL_QUADS);
            glVertex3f(-0.23f,-0.58f, 0.0f);
            glVertex3f(-0.23f,-0.12f, 0.0f);
            glVertex3f( 0.23f,-0.12f, 0.0f);
            glVertex3f( 0.23f,-0.58f, 0.0f);
        glEnd();

        // Top Beam
        glColor3f(0.92f,0.86f,0.72f);
        glBegin(GL_QUADS);

            glVertex3f(-0.24f,-0.18f, 0.0f);
            glVertex3f(-0.24f,-0.10f, 0.0f);
            glVertex3f( 0.24f,-0.10f, 0.0f);
            glVertex3f( 0.24f,-0.18f, 0.0f);

        glEnd();


        glColor3f(0.42f,0.22f,0.10f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0.0f, -0.28f, 0.0f);
        for (int i = 0; i <= 180; i++)
        {
            float angle = i * 3.1415926f / 180.0f;
            float x = 0.18f * cos(angle);
            float y = 0.08f * sin(angle);
            glVertex3f(x, -0.28f + y, 0.0f);
        }

        glEnd();

        glBegin(GL_QUADS);

            glVertex3f(-0.18f, -0.59f, 0.0f);
            glVertex3f(-0.18f, -0.28f, 0.0f);
            glVertex3f( 0.18f, -0.28f, 0.0f);
            glVertex3f( 0.18f, -0.59f, 0.0f);

        glEnd();
        
        // Door body

        glColor3f(0.92f,0.86f,0.72f);

        glBegin(GL_TRIANGLE_FAN);
            glVertex3f(0.0f, -0.33f, 0.0f);
            for (int i = 0; i <= 180; i++)
            {
                float angle = i * 3.1415926f / 180.0f;
                float x = 0.16f * cos(angle);
                float y = 0.08f * sin(angle);
                glVertex3f(x, -0.33f + y, 0.0f);
            }

        glEnd();

        glBegin(GL_QUADS);

            glVertex3f(-0.16f, -0.42f, 0.0f);
            glVertex3f(-0.16f, -0.33f, 0.0f);
            glVertex3f( 0.16f, -0.33f, 0.0f);
            glVertex3f( 0.16f, -0.42f, 0.0f);

        glEnd(); 

        glBegin(GL_QUADS);

            glVertex3f(-0.16f, -0.57f, 0.0f);
            glVertex3f(-0.16f, -0.45f, 0.0f);
            glVertex3f( 0.16f, -0.45f, 0.0f);
            glVertex3f( 0.16f, -0.57f, 0.0f);

        glEnd();

        // center line
        glLineWidth(18.0f);
        glBegin(GL_LINES);
            glColor3f(0.42f,0.22f,0.10f);
            glVertex3f(0.0f, -0.22f, 0.0f);
            glVertex3f(0.0f, -0.57f, 0.0f);
        glEnd();

        glLineWidth(10.0f);
        glBegin(GL_LINES);
            glColor3f(0.42f,0.22f,0.10f);
            glVertex3f(0.085f, -0.26f, 0.0f);
            glVertex3f(0.085f, -0.57f, 0.0f);
        glEnd();

        glBegin(GL_LINES);
            glColor3f(0.42f,0.22f,0.10f);
            glVertex3f(-0.085f, -0.26f, 0.0f);
            glVertex3f(-0.085f, -0.57f, 0.0f);
        glEnd();

        glLineWidth(3.0f);
        glBegin(GL_LINES);
            glColor3f(0.0f,0.0f,0.0f);
            glVertex3f(-0.015f, -0.435f, 0.0f);
            glVertex3f(0.015f, -0.435f, 0.0f);
        glEnd();

        glPointSize(8.0f);
        glBegin(GL_POINTS);
            glVertex3f(0.0f, -0.435f, 0.0f);
        glEnd();

        drawInnerQuad();

        glTranslatef(0.082f, 0.0f, 0.0f);
        drawInnerQuad();

        glTranslatef(0.092f, 0.0f, 0.0f);
        drawInnerQuad();

        glTranslatef(0.082f, 0.0f, 0.0f);
        drawInnerQuad();
    }

    void drawFirstFloorRailings(float pshXPosition, float pshYPosition)
    {
        glLoadIdentity();
        glTranslatef(pshXPosition, pshYPosition, 0.0f);
        glScalef(0.55f, 0.55f, 0.55f);
        glLineWidth(5.0f);
        glBegin(GL_LINES);
            glColor3f(0.54f, 0.35f, 0.16f);
            glVertex3f(-0.71, -0.02f, 0.0f);
            glVertex3f(0.71, -0.02f, 0.0f);
        glEnd();
        for (float x = -0.7f; x < 0.74f; x += 0.04f)
        {
            glBegin(GL_LINES);
                glColor3f(0.54f, 0.35f, 0.16f);
                glVertex3f(x, -0.02f, 0.0f);
                glVertex3f(x, -0.10f, 0.0f);
            glEnd();
        }

        drawGroundFloor();
    }

    void drawUpperRoof(float pshXPosition, float pshYPosition) {
        // Top roof
        glBegin(GL_QUADS);
            glColor3f(0.54f, 0.35f, 0.16f);
            glVertex3f(0.53f, 0.35f, 0.0f);
            glVertex3f(0.63f, 0.27f, 0.0f);
            glVertex3f(-0.63f, 0.27f, 0.0f);
            glVertex3f(-0.53f, 0.35f, 0.0f);
        glEnd();

        drawSmallPillars();
        drawSmallwalls();

        glTranslatef(-0.37f, 0.0f, 0.0f);
        drawSmallPillars();
        drawSmallwalls();

        glTranslatef(-0.41f, 0.0f, 0.0f);
        drawSmallPillars();
        drawSmallwalls();

        glTranslatef(-0.39f, 0.0f, 0.0f);
        drawSmallPillars();

        // Roof below top
        glLoadIdentity();
        glTranslatef(pshXPosition, pshYPosition, 0.0f);
        glScalef(0.55f, 0.55f, 0.55f);
        glBegin(GL_QUADS);
            glColor3f(0.54f, 0.35f, 0.16f);
            glVertex3f(0.63f, 0.22f, 0.0f);
            glVertex3f(0.7f, 0.13f, 0.0f);
            glVertex3f(-0.7f, 0.13f, 0.0f);
            glVertex3f(-0.63f, 0.22f, 0.0f);
        glEnd();

        //triangular roof
        glLoadIdentity();
        glTranslatef(pshXPosition, pshYPosition, 0.0f);
        glScalef(0.55f, 0.55f, 0.55f);
        glBegin(GL_TRIANGLES);
            glColor3f(0.7f, 0.5f, 0.3f);
            glVertex3f(0.0f, 0.3f, 0.0f);
            glVertex3f(0.33f, 0.14f, 0.0f);
            glVertex3f(-0.33f, 0.14f, 0.0f);
        glEnd();

        // bottom of first floor
        glLineWidth(12.0f);
        glBegin(GL_LINES);
            glColor3f(0.7f, 0.5f, 0.3f);
            glVertex3f(-0.72f, -0.12f, 0.0f);
            glVertex3f(0.72f, -0.12f, 0.0f);
        glEnd();

        // left pillar of first floor
        glLineWidth(25.0f);
        glBegin(GL_LINES);
            glColor3f(0.4f, 0.2f, 0.1f);
            glVertex3f(-0.65f, 0.13f, 0.0f);
            glVertex3f(-0.65f, -0.10f, 0.0f);
        glEnd();

        // right pillar of first floor
        glLineWidth(25.0f);
        glBegin(GL_LINES);
            glColor3f(0.4f, 0.2f, 0.1f);
            glVertex3f(0.65f, 0.13f, 0.0f);
            glVertex3f(0.65f, -0.10f, 0.0f);
        glEnd();

        // first floor walls
        glBegin(GL_QUADS);
            glColor3f(0.99f, 0.94f, 0.7f);
            glVertex3f(0.65f, 0.13f, 0.0f);
            glVertex3f(0.65f, -0.10f, 0.0f);
            glVertex3f(-0.65f, -0.10f, 0.0f);
            glVertex3f(-0.65f, 0.13f, 0.0f);
        glEnd();

        // first floor windows
        glLineWidth(3.0f);
        glBegin(GL_LINE_LOOP);
            glColor3f(0.3f, 0.15f, 0.05f);
            glVertex3f(0.56f,  0.09f, 0.0f);
            glVertex3f(0.56f, -0.06f, 0.0f);
            glVertex3f(0.36f, -0.06f, 0.0f);
            glVertex3f(0.36f,  0.09f, 0.0f);

        glEnd();

        glBegin(GL_LINE_LOOP);
            glVertex3f(0.07f, 0.09f, 0.0f);
            glVertex3f(0.07f, -0.06f, 0.0f);
            glVertex3f(-0.09f, -0.06f, 0.0f);
            glVertex3f(-0.09f, 0.09f, 0.0f);
        glEnd();

        glBegin(GL_LINE_LOOP);
            glVertex3f(-0.37f, 0.09f, 0.0f);
            glVertex3f(-0.37f, -0.06f, 0.0f);
            glVertex3f(-0.57f, -0.06f, 0.0f);
            glVertex3f(-0.57f, 0.09f, 0.0f);
        glEnd();

        glBegin(GL_QUADS);
            glColor3f(0.85f, 0.85f, 0.85f);
            glVertex3f(0.56f, 0.09f, 0.0f);
            glVertex3f(0.56f, -0.06f, 0.0f);
            glVertex3f(0.36f, -0.06f, 0.0f);
            glVertex3f(0.36f, 0.09f, 0.0f);

            glVertex3f(0.07f, 0.09f, 0.0f);
            glVertex3f(0.07f, -0.06f, 0.0f);
            glVertex3f(-0.09f, -0.06f, 0.0f);
            glVertex3f(-0.09f, 0.09f, 0.0f);

            glVertex3f(-0.37f, 0.09f, 0.0f);
            glVertex3f(-0.37f, -0.06f, 0.0f);
            glVertex3f(-0.57f, -0.06f, 0.0f);
            glVertex3f(-0.57f, 0.09f, 0.0f);
        glEnd();

        drawBigPillars();

        glTranslatef(-0.12f, 0.0f, 0.0f);
        drawBigPillars();

        glTranslatef(-0.29f, 0.0f, 0.0f);
        drawBigPillars();

        glTranslatef(-0.12f, 0.0f, 0.0f);
        drawBigPillars();

        drawFirstFloorRailings(pshXPosition, pshYPosition);
    }

    void drawBirds(void)
    {
        glColor3f(0.0f, 0.0f, 0.0f);

        glLineWidth(2.0f);

        // Bird 1
        glBegin(GL_LINE_STRIP);
            glVertex2f(0.45f, 0.78f);
            glVertex2f(0.50f, 0.82f);
            glVertex2f(0.55f, 0.78f);
        glEnd();

        glBegin(GL_LINE_STRIP);
            glVertex2f(0.55f, 0.78f);
            glVertex2f(0.60f, 0.82f);
            glVertex2f(0.65f, 0.78f);
        glEnd();

        // Bird 2
        glBegin(GL_LINE_STRIP);
            glVertex2f(0.15f, 0.78f);
            glVertex2f(0.20f, 0.82f);
            glVertex2f(0.25f, 0.78f);
        glEnd();

        glBegin(GL_LINE_STRIP);
            glVertex2f(0.25f, 0.78f);
            glVertex2f(0.30f, 0.82f);
            glVertex2f(0.35f, 0.78f);
        glEnd();

        // Bird 3
        glBegin(GL_LINE_STRIP);
        glVertex2f(-0.65f, 0.67f);
        glVertex2f(-0.6f, 0.7f);
        glVertex2f(-0.55f, 0.67f);
        glEnd();

        glBegin(GL_LINE_STRIP);
        glVertex2f(-0.55f, 0.67f);
        glVertex2f(-0.5f, 0.7f);
        glVertex2f(-0.45f, 0.67f);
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
                if (pshBIsFullScreen == false)
                {
                    glutFullScreen();
                    pshBIsFullScreen = true;
                }
                else
                {
                    glutLeaveFullScreen();
                    pshBIsFullScreen = false;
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

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        glTranslatef(pshXPosition, pshYPosition, 0.0f);

        glScalef(0.55f, 0.55f, 0.55f);

        drawUpperRoof(pshXPosition, pshYPosition);
        drawBirds();
        glutSwapBuffers();
    }

    void unInitialize(void)
    {
        // Code
    }
