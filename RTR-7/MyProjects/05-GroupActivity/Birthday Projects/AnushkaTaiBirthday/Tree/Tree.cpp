#include<GL/freeglut.h>
#include<math.h>

#define VALUE_FROM_PERCENT(complete_value, percent) ((complete_value * percent) / 100)

int main(int argc, char* argv[])
{
    // Function Declaration
    void initialize(void);
    void uninitialize(void);
    void display(void);
    void psh_draw_zadacha_top(float, float);
    void psh_draw_khod(float, float);
    void psh_draw_dagad(float, float);

    // Code
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGBA);
    glutInitWindowSize(1920, 1200);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Pranali: Pranali Sudam Hirve");

    initialize();

    glutDisplayFunc(display);

    glutMainLoop();

    // Flow should not come here
    return(0);
}

void initialize(void)
{
    // Code
    glClearColor(0.88f, 0.98f, 0.99f, 1.0f);
}

void psh_draw_zadacha_top(float psh_x_pos, float psh_y_pos)
{
    int psh_percent = 70;

    // Top Triangle
    glColor3f(0.00f, 0.25f, 0.13f);
    // Right
    glBegin(GL_TRIANGLES);

        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((1.0f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.2f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.1f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    glColor3f(0.00f, 0.42f, 0.17f);

    // Middle
    glBegin(GL_TRIANGLES);

        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((1.0f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.15f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    glColor3f(0.24f, 0.67f, 0.36f);
    glBegin(GL_TRIANGLES);

        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((1.0f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.15f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    glColor3f(0.16f, 0.57f, 0.29f);
    // Left
    glBegin(GL_TRIANGLES);

        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((1.0f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.2f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.15f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    // ***** Second Part ******
    // Right
    glColor3f(0.00f, 0.25f, 0.13f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((0.15f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.3f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.33f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.25f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.3f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.12f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    // Middle
    glColor3f(0.00f, 0.42f, 0.17f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((0.12f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.25f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.3f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.35f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    // Middle
    glColor3f(0.24f, 0.67f, 0.36f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.35f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.25f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.3f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.12f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    // Left
    glColor3f(0.16f, 0.57f, 0.29f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((-0.12f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.25f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.3f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.3f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.33f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.15f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    // ***** Third Part ******
    // Right
    glColor3f(0.00f, 0.25f, 0.13f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((0.25f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.3f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.4f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.32f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.21f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.31f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    // Middle
    glColor3f(0.00f, 0.42f, 0.17f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((0.21f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.31f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.32f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);
        // glVertex3f(VALUE_FROM_PERCENT((0.2f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.056f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.35f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    // Middle
    glColor3f(0.24f, 0.67f, 0.36f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.5f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.32f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.21f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.31f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    // Left
    glColor3f(0.16f, 0.57f, 0.29f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((-0.25f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.3f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.4f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.32f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.21f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.31f + psh_y_pos), psh_percent), 0.0f);
    
    glEnd();

    // ***** Fourth Part ******
    // Right
    glColor3f(0.00f, 0.25f, 0.13f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((0.32f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.5f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.15f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.4f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.18f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.28f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    // Middle
    glColor3f(0.00f, 0.42f, 0.17f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((0.28f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.4f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.18f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.15f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    // Middle
    glColor3f(0.24f, 0.67f, 0.36f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.15f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.4f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.18f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.28f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    // Left
    glColor3f(0.16f, 0.57f, 0.29f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((-0.32f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.5f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.15f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.4f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.18f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.28f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((0.1f + psh_y_pos), psh_percent), 0.0f);
    
    glEnd();

    // ***** Fifth Part ******
    // Right
    glColor3f(0.00f, 0.25f, 0.13f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((0.43f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.17f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.6f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.35f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.5f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.38f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.4f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.18f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    // Middle
    glColor3f(0.00f, 0.42f, 0.17f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((0.4f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.18f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.5f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.38f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.35f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.15f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    // Middle
    glColor3f(0.24f, 0.67f, 0.36f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.15f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.35f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.5f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.38f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.4f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.18f + psh_y_pos), psh_percent), 0.0f);

    glEnd();

    // Left
    glColor3f(0.16f, 0.57f, 0.29f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((-0.4f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.18f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.5f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.38f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.6f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.35f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.43f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.17f + psh_y_pos), psh_percent), 0.0f);
    
    glEnd();

}

void psh_draw_khod(float psh_x_pos, float psh_y_pos)
{
    // Variable Declaration
    int psh_percent = 70;

    // Left
    glColor3f(0.24f, 0.14f, 0.06f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((0.05f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.35f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.1f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.82f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.85f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.35f + psh_y_pos), psh_percent), 0.0f);
    
    glEnd();

    // Right
    glColor3f(0.36f, 0.23f, 0.12f);
    glBegin(GL_QUADS);

        glVertex3f(VALUE_FROM_PERCENT((-0.05f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.35f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((-0.1f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.82f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.85f + psh_y_pos), psh_percent), 0.0f);
        glVertex3f(VALUE_FROM_PERCENT((0.0f + psh_x_pos), psh_percent), VALUE_FROM_PERCENT((-0.35f + psh_y_pos), psh_percent), 0.0f);
    
    glEnd();
}

void display(void)
{
    // Code
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    psh_draw_zadacha_top(0.0f, 0.0f);
    psh_draw_khod(0.0f, 0.0f);

    glutSwapBuffers();
}
