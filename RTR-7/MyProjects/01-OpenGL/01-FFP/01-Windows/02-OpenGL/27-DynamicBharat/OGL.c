// Header Files
#include <windows.h> // Hi header file windows chi ahe
#include <stdio.h>   // For file I/O
#include <stdlib.h>  // for exit()
#include <math.h>

// OpenGL
#include <gl\GL.h> // SDK mazya include chya path madhe gl chya aat GL.h ahe
#include <gl\GLU.h>
#include "OGL.h"

// Link with OpenGL import library
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "GLU32.lib")
// song
#pragma comment(lib, "winmm.lib")

#define PI 3.14159265f

// MACROS
// 4X3
#define PSH_WIN_WIDTH 800
#define PSH_WIN_HEIGHT 600
#define SPEED 0.0002f

// PNG
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// Global Function Declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// Global Variable declaration
HWND psh_ghwnd = NULL;
// openGL
HDC ghdc = NULL;
HGLRC ghrc = NULL; // graphics library chya render context cha handle
BOOL bFullscreen = FALSE;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;
FILE *gpFile = NULL;

BOOL bActiveWindow = FALSE;
BOOL bEscapeKeyIsPressed = FALSE;

// Dynamic BHARAT
BOOL psh_bGrey = TRUE;

// B: left
GLfloat psh_x_B = -1.6f;
BOOL psh_B_fixed = FALSE;

// H : left top corner
GLfloat psh_x_H = -1.6f;
GLfloat psh_y_H = 1.6f;
BOOL psh_H_fixed = FALSE;

// A : left bottom corner
GLfloat psh_x_A1 = -1.6f;
GLfloat psh_y_A1 = -1.6f;
BOOL psh_A1_fixed = FALSE;

// R : right top corner
GLfloat psh_x_R = 1.6f;
GLfloat psh_y_R = 1.6f;
BOOL psh_R_fixed = FALSE;

// second A : right bottom corner
GLfloat psh_x_A2 = 1.6f;
GLfloat psh_y_A2 = -1.6f;
BOOL psh_A2_fixed = FALSE;

// T : right
GLfloat psh_x_T = 1.6f;
BOOL psh_T_fixed = FALSE;

// planes
GLfloat psh_planeOffsetX = -0.80f;

// Top plane
GLfloat psh_topPlaneY = 0.95f;
GLfloat psh_topPlaneX = -1.30f;
GLfloat psh_topPlaneRotation = 0.0f;

// Bottom plane
GLfloat psh_bottomPlaneY = -0.85f;
GLfloat psh_bottomPlaneX = -1.30f;
GLfloat psh_bottomPlaneRotation = 0.0f;

// Curve t
GLfloat psh_curveT = 0.0f; // curve kiti motha ahe te start = 0 and end = 1
GLfloat psh_exitCurveT = 0.0f;

// for rotation
GLfloat psh_prevTopPlaneX = -1.30f;
GLfloat psh_prevTopPlaneY = 0.95f;

GLfloat psh_prevBottomPlaneX = -1.30f;
GLfloat psh_prevBottomPlaneY = -0.95f;

// Color
BOOL psh_B_Color = FALSE;
BOOL psh_H_Color = FALSE;
BOOL psh_A1_Color = FALSE;
BOOL psh_R_Color = FALSE;
BOOL psh_A2_Color = FALSE;
BOOL psh_T_Color = FALSE;

// camera
GLfloat psh_cameraZ = -2.0f;
BOOL psh_startZoom = FALSE;
BOOL psh_showScene2 = FALSE;
GLfloat psh_bgImageCameraZ = -20.0f;

// sky texture
GLuint psh_sky;
GLuint psh_bgImage;

// plane points structure
typedef struct
{
    GLfloat x, y;
} Point;

Point psh_topPt[4] = {
    {-1.30, 0.95},
    {-1.15, 0.55},
    {-0.95, 0.20},
    {-0.70, 0.20}};

Point psh_bottomPt[4] = {
    {-1.30, -0.75},
    {-1.15, -0.40},
    {-0.95, -0.10},
    {-0.70, -0.10}};

Point psh_topExitPt[4] =
    {
        {0.70f, 0.20f}, // start
        {1.00f, 0.20f}, // control
        {1.30f, 0.60f}, // control
        {1.60f, 1.20f}  // exit
};

Point psh_bottomExitPt[4] =
    {
        {0.70f, -0.10f},
        {1.00f, -0.10f},
        {1.30f, -0.50f},
        {1.60f, -1.20f}};

// Entry Point Function
// HINSTANCE -> HANDLE
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    // Function declarations
    int initialize(void); // je pn render karaych ahe tyach rendering ethe honar ahe
    void render(void);    // draw / display / render,
    void update(void);    //
    void unInitialize(void);

    // Variable Declarations
    // Create logfile
    gpFile = fopen("Log.txt", "w");

    if (gpFile == NULL)
    {
        MessageBox(NULL, TEXT("Log file creation failed"), TEXT("ERROR"), MB_OK);
        exit(0);
    }
    else
    {
        fprintf(gpFile, "PSH: Program started successfully !!!\n");
    }

    WNDCLASSEX wndclass;
    HWND hwnd = NULL;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR7_PSH");

    // game loop
    // Variable declaration
    BOOL bDone = FALSE;

    // Code
    // 1: WNDCLASSEX Structure Initialization
    wndclass.cbSize = sizeof(WNDCLASSEX);                // Added newly cb-count of bytes (byte size)
    wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC; // CS -> class style CS_HREDRAW= hexadecimal(2) and CS_VREDRAW =  hexadecimal(1)
    wndclass.cbClsExtra = 0;
    wndclass.cbWndExtra = 0;
    wndclass.lpfnWndProc = WndProc;
    wndclass.hInstance = hInstance;
    wndclass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));
    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndclass.lpszClassName = szAppName;
    wndclass.lpszMenuName = NULL;
    wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON)); // Added newly

    // 2: Register Above WNDCLASS
    RegisterClassEx(&wndclass); // return value = atom (such a string which is immutable )

    // Centering
    // Farashi chi width
    int pshScreenWidth = GetSystemMetrics(SM_CXSCREEN); // SM_CXSCREEN:=> MACRO Screen chi width de , c is count
    // Farashi chi height
    int pshScreenHeight = GetSystemMetrics(SM_CYSCREEN); // SM_CYSCREEN:=> MACRO Screen chi height de

    // 3: Create the Window
    hwnd = CreateWindowEx(
        WS_EX_APPWINDOW,
        szAppName,
        TEXT("PRANALI HIRVE: RTR7-131-PranaliSudamHirve/RTR-7/MyProjects/01-OpenGL/01-FFP/01-Windows/02-OpenGL/27-DynamicBharat"),
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE,
        pshScreenWidth / 2 - PSH_WIN_WIDTH / 2,   // x-coordinate, screen
        pshScreenHeight / 2 - PSH_WIN_HEIGHT / 2, // y-coordinate
        PSH_WIN_WIDTH,                            // width, rumalachi width
        PSH_WIN_HEIGHT,                           // height, rumalachi height
        NULL,
        NULL,
        hInstance,
        NULL);

    // Set global window handle
    psh_ghwnd = hwnd;

    // Call
    int iResult = initialize();
    if (iResult != 0)
    {
        fprintf(gpFile, "PSH: WinMain(): initialize():  function failed\n");
        DestroyWindow(hwnd); // OS send me WM_DESTROY
        hwnd = NULL;
    }
    else
    {
        fprintf(gpFile, "PSH: WinMain(): initialize():  function Succedded\n");
    }

    // Show Window
    ShowWindow(hwnd, iCmdShow);

    // Update the window to paint its backgound
    UpdateWindow(hwnd);

    SetForegroundWindow(hwnd); // window front la aanto

    SetForegroundWindow(hwnd);

    SetFocus(hwnd);

    PlaySound(TEXT("./DynamicBharat.wav"), NULL, SND_FILENAME | SND_ASYNC);

    // Game Loop
    while (bDone == FALSE)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                bDone = TRUE;
            }
            else
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else
        {
            if (bActiveWindow == TRUE)
            {
                if (bEscapeKeyIsPressed == TRUE)
                {
                    bDone = TRUE;
                }

                // Render
                render();
                update();
            }
        }
    }

    // unInitialize
    unInitialize();

    return ((int)msg.wParam);
}

// Declarator (Function Implementation)
LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    // Function declarations
    void resize(int, int); // width , height
    void unInitialize(void);

    void ToggleFullscreen(void);

    // Code
    switch (iMsg)
    {
    case WM_DESTROY:
        PostQuitMessage(131);
        break;
    case WM_CREATE:
        memset(&wpPrev, 0, sizeof(WINDOWPLACEMENT));
        wpPrev.length = sizeof(WINDOWPLACEMENT);
        break;
    case WM_SETFOCUS:
        bActiveWindow = TRUE;
        break;
    case WM_KILLFOCUS:
        bActiveWindow = FALSE;
        break;
    case WM_SIZE:
        resize(LOWORD(lParam), HIWORD(lParam));
        break;
    case WM_KEYDOWN:
        switch (wParam)
        {
        case VK_ESCAPE:
            bEscapeKeyIsPressed = TRUE;
            break;
        default:
            break;
        }
        break;
    case WM_CHAR:
        switch (wParam)
        {
        case 'F':
        case 'f':
            if (bFullscreen == FALSE)
            {
                ToggleFullscreen();
                bFullscreen = TRUE;
            }
            else
            {
                ToggleFullscreen();
                bFullscreen = FALSE;
            }

            // ToggleFullscreen(); <- short code of above
            // bFullscreen = !bFullscreen;

            break;

        default:
            break;
        }
        break;
    // case WM_RBUTTONDOWN:
    //     bEscapeKeyIsPressed = TRUE;
    // break;
    case WM_CLOSE:
        unInitialize();
        break;
    default:
        break;
    }
    return (DefWindowProc(hwnd, iMsg, wParam, lParam));
}

void ToggleFullscreen(void)
{
    // Variable declaration
    MONITORINFO mi;
    // Code
    // second setp
    if (bFullscreen == FALSE)
    {
        // Get current window style
        dwStyle = GetWindowLong(psh_ghwnd, GWL_STYLE);
        if (dwStyle & WS_OVERLAPPEDWINDOW)
        {
            memset(&mi, 0, sizeof(MONITORINFO));
            mi.cbSize = sizeof(MONITORINFO);
            if (GetWindowPlacement(psh_ghwnd, &wpPrev) && GetMonitorInfo(MonitorFromWindow(psh_ghwnd, MONITORINFOF_PRIMARY), &mi))
            {
                SetWindowLong(psh_ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
                SetWindowPos(psh_ghwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, (mi.rcMonitor.right - mi.rcMonitor.left), (mi.rcMonitor.bottom - mi.rcMonitor.top), SWP_NOZORDER | SWP_NOZORDER | SWP_FRAMECHANGED);
            }
        }
        ShowCursor(FALSE);
    }
    else
    {
        SetWindowLong(psh_ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
        SetWindowPlacement(psh_ghwnd, &wpPrev);
        SetWindowPos(psh_ghwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_NOZORDER | SWP_FRAMECHANGED);
        ShowCursor(TRUE);
    }
}

int initialize(void)
{
    // Function declarations
    void resize(int, int);
    void printGLInfo(void);
    BOOL loadGLTexture(GLuint *, TCHAR[]);

    // Variable declarations
    PIXELFORMATDESCRIPTOR pfd;
    int iPixelFormatIndex;

    // Code
    memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));
    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.nVersion = 1; // Convensional
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cRedBits = 8;
    pfd.cBlueBits = 8;
    pfd.cAlphaBits = 8;
    pfd.cDepthBits = 32; // 2^32 => enable the depth

    ghdc = GetDC(psh_ghwnd);

    if (ghdc == NULL)
    {
        return (-1);
    }

    iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);
    if (iPixelFormatIndex == 0)
    {
        return (-2);
    }

    if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
    {
        return (-3);
    }

    ghrc = wglCreateContext(ghdc);
    if (ghrc == NULL)
    {
        return (-4);
    }

    if (wglMakeCurrent(ghdc, ghrc) == FALSE)
    {
        return (-5);
    }

    // print opengl info
    printGLInfo();

    // Enable Depth
    glShadeModel(GL_SMOOTH); // color detana smooth thev
    glClearDepth(1.0f);      // Mazya depth buffer madhlya saglya(bit chya) values 1 kr
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL); // LEQUAL -> less than equal to
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

    // Choose screen clearing color as blue
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f); // blue

    if (loadGLTexture(&psh_sky, "sky.png") == 0)
    {
        fprintf(gpFile, "failed to load sky.png !!!\n");
        return -3;
    }

    if (loadGLTexture(&psh_bgImage, "bgImage.png") == 0)
    {
        fprintf(gpFile, "failed to load bgImage.png !!!\n");
        return -4;
    }

    // Enable texturing
    glEnable(GL_TEXTURE_2D);

    // Enable blending
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    resize(PSH_WIN_WIDTH, PSH_WIN_HEIGHT);

    return (0);
}

void printGLInfo(void)
{
    // Code
    fprintf(gpFile, "OpenGL Vendor: %s\n", glGetString(GL_VENDOR));
    fprintf(gpFile, "OpenGL Renderer: %s\n", glGetString(GL_RENDERER)); // Driver chi identity
    fprintf(gpFile, "OpenGL Version: %s\n", glGetString(GL_VERSION));
}

// LoadGLTexture for png file
BOOL loadGLTexture(GLuint *psh_texture, const char *imageFilePath)
{
    // Variable declarations
    //  HBITMAP hBitMap = NULL;
    //  BITMAP bmp;

    int width, height, components;

    // code
    // stbi_set_flip_vertically_on_load(TRUE);
    unsigned char *data = stbi_load(imageFilePath, &width, &height, &components, 0);
    if (!data)
    {
        fprintf(gpFile, "failed to load image !!!\n");
        stbi_image_free(data);
    }
    else
    {
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        glGenTextures(1, psh_texture);
        glBindTexture(GL_TEXTURE_2D, *psh_texture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

        if (components == 3)
        {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        }
        else if (components == 4)
        {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        }
        glBindTexture(GL_TEXTURE_2D, 0);

        stbi_image_free(data);
        return (TRUE);
    }
}

void resize(int width, int height)
{
    // Code
    if (height <= 0)
    {
        height = 1; // in future while calculating perspective we need to divide with 2
    }

    glViewport(0, 0, (GLsizei)width, (GLsizei)height);
    glMatrixMode(GL_PROJECTION); // OpenGL function
    glLoadIdentity();

    // Perspective Projection - Js dista ts
    gluPerspective(
        45.0f, // fovy (degrees as it is angle (field of view))
        (GLfloat)width / (GLfloat)height,
        0.1f, // near to eye
        100.0f);
}

void render() // disply
{
    // Function declaration
    void drawB(void);
    void drawH(void);
    void drawA(void);
    void drawR(void);
    void drawA2(void);
    void drawT(void);
    void drawPlane(void);

    // Code
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);

    if (psh_showScene2 == FALSE)
    {

        glLoadIdentity();
        glTranslatef(0.0f, 0.0f, -3.0f); // Matrix madhe value aaly ani triangle disla

        glBindTexture(GL_TEXTURE_2D, psh_sky);
        glBegin(GL_QUADS);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(5.5f, -5.5f, -4.0f);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(-5.5f, -5.5f, -4.0f);
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(-5.5f, 5.5f, -4.0f);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(5.5f, 5.5f, -4.0f);
        glEnd();
        glBindTexture(GL_TEXTURE_2D, 0);

        glLoadIdentity();
        glTranslatef(0.0f, -0.05f, psh_cameraZ);

        // B is always drawn
        glPushMatrix();
        glTranslatef(psh_x_B, 0.0f, 0.0f);
        if (psh_B_Color == FALSE)
        {
            glColor3f(0.5f, 0.5f, 0.5f);
        }
        drawB();
        glPopMatrix();

        // each next letter is drawn only after the previous one is fixed
        if (psh_B_fixed == TRUE)
        {
            glPushMatrix();
            glTranslatef(psh_x_H, psh_y_H, 0.0f);
            if (psh_H_Color == FALSE)
            {
                glColor3f(0.5f, 0.5f, 0.5f);
            }
            drawH();
            glPopMatrix();
        }

        if (psh_H_fixed == TRUE)
        {
            glPushMatrix();
            glTranslatef(psh_x_A1, psh_y_A1, 0.0f);
            if (psh_A1_Color == FALSE)
            {
                glColor3f(0.5f, 0.5f, 0.5f);
            }
            drawA();
            glPopMatrix();
        }

        if (psh_A1_fixed == TRUE)
        {
            glPushMatrix();
            glTranslatef(psh_x_R, psh_y_R, 0.0f);
            if (psh_R_Color == FALSE)
            {
                glColor3f(0.5f, 0.5f, 0.5f);
            }
            drawR();
            glPopMatrix();
        }

        if (psh_R_fixed == TRUE)
        {
            glPushMatrix();
            glTranslatef(0.48f + psh_x_A2, psh_y_A2, 0.0f); // 0.48 = normal place of second A
            if (psh_A2_Color == FALSE)
            {
                glColor3f(0.5f, 0.5f, 0.5f);
            }
            drawA2();
            glPopMatrix();
        }

        if (psh_A2_fixed == TRUE)
        {
            glPushMatrix();
            glTranslatef(psh_x_T, 0.0f, 0.0f);
            if (psh_T_Color == FALSE)
            {
                glColor3f(0.5f, 0.5f, 0.5f);
            }
            drawT();
            glPopMatrix();
        }

        if (psh_T_fixed == TRUE)
        {
            // top plane : orange flame
            glPushMatrix();
            // glTranslatef(-0.95f, 0.20f, 0.0f);
            glTranslatef(psh_topPlaneX, psh_topPlaneY, 0.0f);
            glScalef(0.25f, 0.25f, 0.25f);
            glRotatef(psh_topPlaneRotation, 0.0f, 0.0f, 1.0f);
            drawPlane();
            glPopMatrix();

            // middle plane : white flame
            glPushMatrix();
            //    glTranslatef(-0.85f, 0.05f, 0.0f);
            glTranslatef(-0.85f + psh_planeOffsetX, 0.05f, 0.0f);
            glScalef(0.25f, 0.25f, 0.25f);
            drawPlane();
            glPopMatrix();

            // bottom plane : green flame
            glPushMatrix();
            //    glTranslatef(-0.95f, -0.10f, 0.0f);
            glTranslatef(psh_bottomPlaneX, psh_bottomPlaneY, 0.0f);
            glScalef(0.25f, 0.25f, 0.25f);
            glRotatef(psh_bottomPlaneRotation, 0.0f, 0.0f, 1.0f);
            drawPlane();
            glPopMatrix();
        }
    }
    else if (psh_showScene2 == TRUE)
    {
        glLoadIdentity();
        glTranslatef(0.0f, 0.0f, psh_bgImageCameraZ);
        glBindTexture(GL_TEXTURE_2D, psh_bgImage);
        glBegin(GL_QUADS);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(5.5f, -5.5f, -5.5f);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(-5.5f, -5.5f, -5.5f);
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(-5.5f, 5.5f, -5.5f);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(5.5f, 5.5f, -5.5f);
        glEnd();
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    // Do double buffering
    SwapBuffers(ghdc);
}

void drawB(void)
{
    // first top
    glBegin(GL_POLYGON);
    if (psh_B_Color == TRUE)
    {
        glColor3f(1.0f, 0.41f, 0.13f);
    }
    glVertex3f(-0.7f, 0.2f, 0.0f);
    glVertex3f(-0.51f, 0.2f, 0.0f);
    if (psh_B_Color == TRUE)
    {
        glColor3f(1.0f, 0.59f, 0.40f);
    }
    glVertex3f(-0.49f, 0.16f, 0.0f);
    glVertex3f(-0.7f, 0.16f, 0.0f);
    glEnd();

    // second left part
    glBegin(GL_POLYGON);
    if (psh_B_Color == TRUE)
    {
        glColor3f(1.0f, 0.59f, 0.40f);
    }
    glVertex3f(-0.7f, 0.16f, 0.0f);
    glVertex3f(-0.63f, 0.16f, 0.0f);
    if (psh_B_Color == TRUE)
    {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glVertex3f(-0.63f, 0.07f, 0.0f);
    glVertex3f(-0.7f, 0.07f, 0.0f);
    glEnd();

    // second right side upper
    glBegin(GL_POLYGON);
    if (psh_B_Color == TRUE)
    {
        glColor3f(1.0f, 0.59f, 0.40f);
    }
    glVertex3f(-0.49f, 0.16f, 0.0f);
    glVertex3f(-0.56f, 0.16f, 0.0f);
    if (psh_B_Color == TRUE)
    {
        glColor3f(1.0f, 0.77f, 0.66f);
    }
    glVertex3f(-0.55f, 0.12f, 0.0f);
    glVertex3f(-0.48f, 0.12f, 0.0f);
    glEnd();

    // second right side lower
    glBegin(GL_POLYGON);
    if (psh_B_Color == TRUE)
    {
        glColor3f(1.0f, 0.77f, 0.66f);
    }
    glVertex3f(-0.48f, 0.12f, 0.0f);
    glVertex3f(-0.55f, 0.12f, 0.0f);
    if (psh_B_Color == TRUE)
    {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glVertex3f(-0.56f, 0.07f, 0.0f);
    glVertex3f(-0.49f, 0.07f, 0.0f);
    glEnd();

    // Third (middle section)
    glBegin(GL_POLYGON);
    if (psh_B_Color == TRUE)
    {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glVertex3f(-0.7f, 0.07f, 0.0f);
    glVertex3f(-0.49f, 0.07f, 0.0f);
    glVertex3f(-0.49f, 0.03f, 0.0f);
    glVertex3f(-0.7f, 0.03f, 0.0f);
    glEnd();

    // Fourth (second last)
    // left side
    glBegin(GL_POLYGON);
    if (psh_B_Color == TRUE)
    {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glVertex3f(-0.7f, 0.03f, 0.0f);
    glVertex3f(-0.63f, 0.03f, 0.0f);
    if (psh_B_Color == TRUE)
    {
        glColor3f(0.32f, 0.60f, 0.46f);
    }
    glVertex3f(-0.63f, -0.06f, 0.0f);
    glVertex3f(-0.7f, -0.06f, 0.0f);
    glEnd();

    // right side upper
    glBegin(GL_POLYGON);
    if (psh_B_Color == TRUE)
    {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glVertex3f(-0.49f, 0.03f, 0.0f);
    glVertex3f(-0.56f, 0.03f, 0.0f);
    if (psh_B_Color == TRUE)
    {
        glColor3f(0.70f, 0.82f, 0.76f);
    }
    glVertex3f(-0.55f, -0.01f, 0.0f);
    glVertex3f(-0.48f, -0.01f, 0.0f);
    glEnd();

    // right side lower
    glBegin(GL_POLYGON);
    if (psh_B_Color == TRUE)
    {
        glColor3f(0.70f, 0.82f, 0.76f);
    }
    glVertex3f(-0.48f, -0.01f, 0.0f);
    glVertex3f(-0.55f, -0.01f, 0.0f);
    if (psh_B_Color == TRUE)
    {
        glColor3f(0.32f, 0.60f, 0.46f);
    }
    glVertex3f(-0.56f, -0.06f, 0.0f);
    glVertex3f(-0.49f, -0.06f, 0.0f);
    glEnd();

    // last bottom bar
    glBegin(GL_POLYGON);
    if (psh_B_Color == TRUE)
    {
        glColor3f(0.32f, 0.60f, 0.46f);
    }
    glVertex3f(-0.7f, -0.06f, 0.0f);
    glVertex3f(-0.49f, -0.06f, 0.0f);
    if (psh_B_Color == TRUE)
    {
        glColor3f(0.02f, 0.42f, 0.0f);
    }
    glVertex3f(-0.50f, -0.1f, 0.0f);
    glVertex3f(-0.7f, -0.1f, 0.0f);
    glEnd();
}

void drawH(void)
{
    // first upper left side
    glBegin(GL_POLYGON);
    if (psh_H_Color == TRUE)
        glColor3f(1.0f, 0.41f, 0.13f);
    glVertex3f(-0.46f, 0.2f, 0.0f);
    glVertex3f(-0.39f, 0.2f, 0.0f);
    if (psh_H_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.39f, 0.07f, 0.0f);
    glVertex3f(-0.46f, 0.07f, 0.0f);
    glEnd();

    // first upper right side
    glBegin(GL_POLYGON);
    if (psh_H_Color == TRUE)
        glColor3f(1.0f, 0.41f, 0.13f);
    glVertex3f(-0.31f, 0.2f, 0.0f);
    glVertex3f(-0.24f, 0.2f, 0.0f);
    if (psh_H_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.24f, 0.07f, 0.0f);
    glVertex3f(-0.31f, 0.07f, 0.0f);
    glEnd();

    // middle
    glBegin(GL_POLYGON);
    if (psh_H_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.46f, 0.07f, 0.0f);
    glVertex3f(-0.24f, 0.07f, 0.0f);
    glVertex3f(-0.24f, 0.03f, 0.0f);
    glVertex3f(-0.46f, 0.03f, 0.0f);
    glEnd();

    // third left
    glBegin(GL_POLYGON);
    if (psh_H_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.46f, 0.03f, 0.0f);
    glVertex3f(-0.39f, 0.03f, 0.0f);
    if (psh_H_Color == TRUE)
        glColor3f(0.02f, 0.42f, 0.22f);
    glVertex3f(-0.39f, -0.1f, 0.0f);
    glVertex3f(-0.46f, -0.1f, 0.0f);
    glEnd();

    // third right
    glBegin(GL_POLYGON);
    if (psh_H_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.31f, 0.03f, 0.0f);
    glVertex3f(-0.24f, 0.03f, 0.0f);
    if (psh_H_Color == TRUE)
        glColor3f(0.02f, 0.42f, 0.22f);
    glVertex3f(-0.24f, -0.1f, 0.0f);
    glVertex3f(-0.31f, -0.1f, 0.0f);
    glEnd();
}

void drawA(void)
{
    // first top bar
    glBegin(GL_POLYGON);
    if (psh_A1_Color == TRUE)
        glColor3f(1.0f, 0.41f, 0.13f);
    glVertex3f(-0.18f, 0.2f, 0.0f);
    glVertex3f(-0.04f, 0.2f, 0.0f);
    if (psh_A1_Color == TRUE)
        glColor3f(1.0f, 0.59f, 0.40f);
    glVertex3f(-0.03f, 0.16f, 0.0f);
    glVertex3f(-0.19f, 0.16f, 0.0f);
    glEnd();

    // second left side
    glBegin(GL_POLYGON);
    if (psh_A1_Color == TRUE)
        glColor3f(1.0f, 0.59f, 0.40f);
    glVertex3f(-0.19f, 0.16f, 0.0f);
    glVertex3f(-0.13f, 0.16f, 0.0f);
    if (psh_A1_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.15f, 0.07f, 0.0f);
    glVertex3f(-0.22f, 0.07f, 0.0f);
    glEnd();

    // second right side
    glBegin(GL_POLYGON);
    if (psh_A1_Color == TRUE)
        glColor3f(1.0f, 0.59f, 0.40f);
    glVertex3f(-0.09f, 0.16f, 0.0f);
    glVertex3f(-0.03f, 0.16f, 0.0f);
    if (psh_A1_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(0.0f, 0.07f, 0.0f);
    glVertex3f(-0.07f, 0.07f, 0.0f);
    glEnd();

    // middle part
    glBegin(GL_POLYGON);
    if (psh_A1_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.22f, 0.07f, 0.0f);
    glVertex3f(0.0f, 0.07f, 0.0f);
    glVertex3f(0.0f, 0.03f, 0.0f);
    glVertex3f(-0.22f, 0.03f, 0.0f);
    glEnd();

    // center bar
    glBegin(GL_POLYGON);
    if (psh_A1_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.15f, 0.03f, 0.0f);
    glVertex3f(-0.07f, 0.03f, 0.0f);
    if (psh_A1_Color == TRUE)
        glColor3f(0.85f, 0.91f, 0.88f);
    glVertex3f(-0.07f, 0.01f, 0.0f);
    glVertex3f(-0.15f, 0.01f, 0.0f);
    glEnd();

    // bottom left side
    glBegin(GL_POLYGON);
    if (psh_A1_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.22f, 0.03f, 0.0f);
    glVertex3f(-0.15f, 0.03f, 0.0f);
    if (psh_A1_Color == TRUE)
        glColor3f(0.02f, 0.42f, 0.22f);
    glVertex3f(-0.15f, -0.1f, 0.0f);
    glVertex3f(-0.22f, -0.1f, 0.0f);
    glEnd();

    // bottom right side
    glBegin(GL_POLYGON);
    if (psh_A1_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.07f, 0.03f, 0.0f);
    glVertex3f(0.0f, 0.03f, 0.0f);
    if (psh_A1_Color == TRUE)
        glColor3f(0.02f, 0.42f, 0.22f);
    glVertex3f(0.0f, -0.1f, 0.0f);
    glVertex3f(-0.07f, -0.1f, 0.0f);
    glEnd();
}

void drawA2(void)
{
    // first top bar
    glBegin(GL_POLYGON);
    if (psh_A2_Color == TRUE)
        glColor3f(1.0f, 0.41f, 0.13f);
    glVertex3f(-0.18f, 0.2f, 0.0f);
    glVertex3f(-0.04f, 0.2f, 0.0f);
    if (psh_A2_Color == TRUE)
        glColor3f(1.0f, 0.59f, 0.40f);
    glVertex3f(-0.03f, 0.16f, 0.0f);
    glVertex3f(-0.19f, 0.16f, 0.0f);
    glEnd();

    // second left side
    glBegin(GL_POLYGON);
    if (psh_A2_Color == TRUE)
        glColor3f(1.0f, 0.59f, 0.40f);
    glVertex3f(-0.19f, 0.16f, 0.0f);
    glVertex3f(-0.13f, 0.16f, 0.0f);
    if (psh_A2_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.15f, 0.07f, 0.0f);
    glVertex3f(-0.22f, 0.07f, 0.0f);
    glEnd();

    // second right side
    glBegin(GL_POLYGON);
    if (psh_A2_Color == TRUE)
        glColor3f(1.0f, 0.59f, 0.40f);
    glVertex3f(-0.09f, 0.16f, 0.0f);
    glVertex3f(-0.03f, 0.16f, 0.0f);
    if (psh_A2_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(0.0f, 0.07f, 0.0f);
    glVertex3f(-0.07f, 0.07f, 0.0f);
    glEnd();

    // middle part
    glBegin(GL_POLYGON);
    if (psh_A2_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.22f, 0.07f, 0.0f);
    glVertex3f(0.0f, 0.07f, 0.0f);
    glVertex3f(0.0f, 0.03f, 0.0f);
    glVertex3f(-0.22f, 0.03f, 0.0f);
    glEnd();

    // center bar
    glBegin(GL_POLYGON);
    if (psh_A2_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.15f, 0.03f, 0.0f);
    glVertex3f(-0.07f, 0.03f, 0.0f);
    if (psh_A2_Color == TRUE)
        glColor3f(0.85f, 0.91f, 0.88f);
    glVertex3f(-0.07f, 0.01f, 0.0f);
    glVertex3f(-0.15f, 0.01f, 0.0f);
    glEnd();

    // bottom left side
    glBegin(GL_POLYGON);
    if (psh_A2_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.22f, 0.03f, 0.0f);
    glVertex3f(-0.15f, 0.03f, 0.0f);
    if (psh_A2_Color == TRUE)
        glColor3f(0.02f, 0.42f, 0.22f);
    glVertex3f(-0.15f, -0.1f, 0.0f);
    glVertex3f(-0.22f, -0.1f, 0.0f);
    glEnd();

    // bottom right side
    glBegin(GL_POLYGON);
    if (psh_A2_Color == TRUE)
        glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.07f, 0.03f, 0.0f);
    glVertex3f(0.0f, 0.03f, 0.0f);
    if (psh_A2_Color == TRUE)
        glColor3f(0.02f, 0.42f, 0.22f);
    glVertex3f(0.0f, -0.1f, 0.0f);
    glVertex3f(-0.07f, -0.1f, 0.0f);
    glEnd();
}

void drawR(void)
{
    // first top bar
    glBegin(GL_POLYGON);
    if (psh_R_Color == TRUE)
    {
        glColor3f(1.0f, 0.41f, 0.13f);
    }
    glVertex3f(0.02f, 0.2f, 0.0f);
    glVertex3f(0.21f, 0.2f, 0.0f);
    if (psh_R_Color == TRUE)
    {
        glColor3f(1.0f, 0.59f, 0.40f);
    }
    glVertex3f(0.23f, 0.16f, 0.0f);
    glVertex3f(0.02f, 0.16f, 0.0f);
    glEnd();

    // second left side
    glBegin(GL_POLYGON);
    if (psh_R_Color == TRUE)
    {
        glColor3f(1.0f, 0.59f, 0.40f);
    }
    glVertex3f(0.02f, 0.16f, 0.0f);
    glVertex3f(0.09f, 0.16f, 0.0f);
    if (psh_R_Color == TRUE)
    {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glVertex3f(0.09f, 0.07f, 0.0f);
    glVertex3f(0.02f, 0.07f, 0.0f);
    glEnd();

    // second right side upper
    glBegin(GL_POLYGON);
    if (psh_R_Color == TRUE)
    {
        glColor3f(1.0f, 0.59f, 0.40f);
    }
    glVertex3f(0.23f, 0.16f, 0.0f);
    glVertex3f(0.16f, 0.16f, 0.0f);
    if (psh_R_Color == TRUE)
    {
        glColor3f(1.0f, 0.77f, 0.66f);
    }
    glVertex3f(0.18f, 0.12f, 0.0f);
    glVertex3f(0.24f, 0.12f, 0.0f);
    glEnd();

    // second right side lower
    glBegin(GL_POLYGON);
    if (psh_R_Color == TRUE)
    {
        glColor3f(1.0f, 0.77f, 0.66f);
    }
    glVertex3f(0.24f, 0.12f, 0.0f);
    glVertex3f(0.18f, 0.12f, 0.0f);
    if (psh_R_Color == TRUE)
    {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glVertex3f(0.16f, 0.07f, 0.0f);
    glVertex3f(0.24f, 0.07f, 0.0f);
    glEnd();

    // middle
    glBegin(GL_POLYGON);
    if (psh_R_Color == TRUE)
    {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glVertex3f(0.02f, 0.07f, 0.0f);
    glVertex3f(0.24f, 0.07f, 0.0f);
    glVertex3f(0.20f, 0.03f, 0.0f);
    glVertex3f(0.02f, 0.03f, 0.0f);
    glEnd();

    // bottom left side
    glBegin(GL_POLYGON);
    if (psh_R_Color == TRUE)
    {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glVertex3f(0.02f, 0.03f, 0.0f);
    glVertex3f(0.09f, 0.03f, 0.0f);
    if (psh_R_Color == TRUE)
    {
        glColor3f(0.02f, 0.42f, 0.22f);
    }
    glVertex3f(0.09f, -0.1f, 0.0f);
    glVertex3f(0.02f, -0.1f, 0.0f);
    glEnd();

    // bottom right side
    glBegin(GL_POLYGON);
    if (psh_R_Color == TRUE)
    {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glVertex3f(0.14f, 0.03f, 0.0f);
    glVertex3f(0.20f, 0.03f, 0.0f);
    if (psh_R_Color == TRUE)
    {
        glColor3f(0.02f, 0.42f, 0.22f);
    }
    glVertex3f(0.24f, -0.1f, 0.0f);
    glVertex3f(0.18f, -0.1f, 0.0f);
    glEnd();
}

void drawT(void)
{
    // saffron - top bar
    glBegin(GL_POLYGON);
    if (psh_T_Color == TRUE)
    {
        glColor3f(1.0f, 0.41f, 0.13f);
    }
    glVertex3f(0.5f, 0.2f, 0.0f);
    glVertex3f(0.7f, 0.2f, 0.0f);
    if (psh_T_Color == TRUE)
    {
        glColor3f(1.0f, 0.59f, 0.40f);
    }
    glVertex3f(0.7f, 0.16f, 0.0f);
    glVertex3f(0.5f, 0.16f, 0.0f);
    glEnd();

    // saffron - side
    glBegin(GL_POLYGON);
    if (psh_T_Color == TRUE)
    {
        glColor3f(1.0f, 0.59f, 0.40f);
    }
    glVertex3f(0.566f, 0.16f, 0.0f);
    glVertex3f(0.634f, 0.16f, 0.0f);
    if (psh_T_Color == TRUE)
    {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glVertex3f(0.634f, 0.07f, 0.0f);
    glVertex3f(0.566f, 0.07f, 0.0f);
    glEnd();

    // white - middle
    glBegin(GL_POLYGON);
    if (psh_T_Color == TRUE)
    {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glVertex3f(0.566f, 0.07f, 0.0f);
    glVertex3f(0.634f, 0.07f, 0.0f);
    glVertex3f(0.634f, 0.03f, 0.0f);
    glVertex3f(0.566f, 0.03f, 0.0f);
    glEnd();

    // green - side
    glBegin(GL_POLYGON);
    if (psh_T_Color == TRUE)
    {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glVertex3f(0.566f, 0.03f, 0.0f);
    glVertex3f(0.634f, 0.03f, 0.0f);
    if (psh_T_Color == TRUE)
    {
        glColor3f(0.02f, 0.42f, 0.22f);
    }
    glVertex3f(0.634f, -0.1f, 0.0f);
    glVertex3f(0.566f, -0.1f, 0.0f);
    glEnd();
}

void drawFlameShape(void)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(-0.32f, 0.0f, 0.0f);
    glVertex3f(-0.32f, 0.04f, 0.0f);
    glVertex3f(-0.39f, 0.04f, 0.0f);
    glVertex3f(-0.42f, 0.02f, 0.0f);
    glVertex3f(-0.45f, 0.03f, 0.0f);
    glVertex3f(-0.52f, 0.0f, 0.0f);
    glVertex3f(-0.45f, -0.03f, 0.0f);
    glVertex3f(-0.42f, -0.02f, 0.0f);
    glVertex3f(-0.39f, -0.04f, 0.0f);
    glVertex3f(-0.32f, -0.04f, 0.0f);
    glEnd();
}

void drawFlame(void)
{
    // outer layer
    glColor3f(1.0f, 0.5f, 0.0f);
    drawFlameShape();

    // middle layer
    glPushMatrix();
    // glTranslatef(-0.32f, 0.0f, 0.0f);
    glScalef(0.7f, 0.6f, 1.0f);
    // glTranslatef(0.32f, 0.0f, 0.0f);
    glColor3f(1.0f, 0.75f, 0.5f);
    drawFlameShape();
    glPopMatrix();

    // inner layer
    glPushMatrix();
    // glTranslatef(-0.32f, 0.0f, 0.0f);
    glScalef(0.4f, 0.3f, 1.0f);
    // glTranslatef(0.32f, 0.0f, 0.0f);
    glColor3f(1.0f, 1.0f, 0.8f);
    drawFlameShape();
    glPopMatrix();
}

void drawPlane(void)
{
    // flame
    drawFlame();

    // missiles
    // upper
    glBegin(GL_POLYGON);
    glColor3f(0.66f, 0.69f, 0.74f);
    glVertex3f(-0.03f, 0.12f, 0.0f);
    glVertex3f(0.08f, 0.12f, 0.0f);
    glVertex3f(0.08f, 0.1f, 0.0f);
    glVertex3f(-0.01f, 0.09f, 0.0f);
    glEnd();

    // lower
    glBegin(GL_POLYGON);
    glColor3f(0.66f, 0.69f, 0.74f);
    glVertex3f(-0.03f, -0.12f, 0.0f);
    glVertex3f(0.08f, -0.12f, 0.0f);
    glVertex3f(0.08f, -0.1f, 0.0f);
    glVertex3f(-0.01f, -0.1f, 0.0f);
    glEnd();

    // tail wings
    // upper light (light grey)
    glBegin(GL_POLYGON);
    glColor3f(0.66f, 0.69f, 0.74f);
    glVertex3f(-0.34f, 0.14f, 0.0f);
    glVertex3f(-0.29f, 0.14f, 0.0f);
    glVertex3f(-0.23f, 0.05f, 0.0f);
    glVertex3f(-0.26f, 0.05f, 0.0f);
    glVertex3f(-0.29f, 0.05f, 0.0f);
    glEnd();

    // lower light
    glBegin(GL_POLYGON);
    glColor3f(0.66f, 0.69f, 0.74f);
    glVertex3f(-0.34f, -0.14f, 0.0f);
    glVertex3f(-0.29f, -0.14f, 0.0f);
    glVertex3f(-0.23f, -0.05f, 0.0f);
    glVertex3f(-0.26f, -0.05f, 0.0f);
    glVertex3f(-0.29f, -0.05f, 0.0f);
    glEnd();

    //  body
    // wings chi magchi baju
    glBegin(GL_POLYGON);
    glColor3f(0.66f, 0.69f, 0.74f);
    glVertex3f(-0.26f, 0.05f, 0.0f);
    glVertex3f(-0.23f, 0.06f, 0.0f);
    glVertex3f(-0.14f, 0.07f, 0.0f);
    glVertex3f(-0.14f, -0.07f, 0.0f);
    glVertex3f(-0.23f, -0.06f, 0.0f);
    glVertex3f(-0.26f, -0.05f, 0.0f);
    glEnd();

    // triangles (upper, lower)
    glBegin(GL_POLYGON);
    glColor3f(0.38f, 0.41f, 0.47f);
    glVertex3f(-0.29f, 0.15f, 0.0f);
    glVertex3f(-0.18f, 0.06f, 0.0f);
    glVertex3f(-0.23f, 0.06f, 0.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.38f, 0.41f, 0.47f);
    glVertex3f(-0.29f, -0.15f, 0.0f);
    glVertex3f(-0.18f, -0.06f, 0.0f);
    glVertex3f(-0.23f, -0.06f, 0.0f);
    glEnd();

    // middle body
    glBegin(GL_POLYGON);
    glColor3f(0.66f, 0.69f, 0.74f);
    glVertex3f(-0.14f, 0.07f, 0.0f);
    glVertex3f(0.02f, 0.05f, 0.0f);
    glVertex3f(0.02f, -0.05f, 0.0f);
    glVertex3f(-0.14f, -0.07f, 0.0f);
    glEnd();

    // front body
    glBegin(GL_POLYGON);
    glColor3f(0.66f, 0.69f, 0.74f);
    glVertex3f(0.02f, 0.05f, 0.0f);
    glVertex3f(0.25f, 0.05f, 0.0f);
    glVertex3f(0.37f, 0.03f, 0.0f);
    glVertex3f(0.37f, -0.03f, 0.0f);
    glVertex3f(0.25f, -0.05f, 0.0f);
    glVertex3f(0.02f, -0.05f, 0.0f);
    glEnd();

    // upper wing
    glBegin(GL_POLYGON);
    glColor3f(0.66f, 0.69f, 0.74f);
    glVertex3f(-0.23f, 0.23f, 0.0f);
    glVertex3f(-0.18f, 0.23f, 0.0f);
    glVertex3f(-0.19f, 0.21f, 0.0f);
    glVertex3f(-0.22f, 0.21f, 0.0f);
    glEnd();

    // upper wing
    glBegin(GL_POLYGON);
    glColor3f(0.66f, 0.69f, 0.74f);
    glVertex3f(-0.19f, 0.21f, 0.0f);
    glVertex3f(-0.18f, 0.23f, 0.0f);
    glVertex3f(0.02f, 0.05f, 0.0f);
    glVertex3f(-0.07f, 0.05f, 0.0f);
    glVertex3f(-0.14f, 0.07f, 0.0f);
    glEnd();

    // upper wing
    glBegin(GL_POLYGON);
    glColor3f(0.38f, 0.41f, 0.47f);
    glVertex3f(-0.22f, 0.21f, 0.0f);
    glVertex3f(-0.19f, 0.21f, 0.0f);
    glVertex3f(-0.14f, 0.07f, 0.0f);
    glVertex3f(-0.17f, 0.06f, 0.0f);
    glEnd();

    // upper wing
    glBegin(GL_POLYGON);
    glColor3f(0.38f, 0.41f, 0.47f);
    glVertex3f(-0.18f, 0.23f, 0.0f);
    glVertex3f(-0.14f, 0.23f, 0.0f);
    glVertex3f(0.04f, 0.05f, 0.0f);
    glVertex3f(0.02f, 0.05f, 0.0f);
    glEnd();

    // lower wing
    glBegin(GL_POLYGON);
    glColor3f(0.66f, 0.69f, 0.74f);
    glVertex3f(-0.23f, -0.23f, 0.0f);
    glVertex3f(-0.18f, -0.23f, 0.0f);
    glVertex3f(-0.19f, -0.21f, 0.0f);
    glVertex3f(-0.22f, -0.21f, 0.0f);
    glEnd();

    // lower wing
    glBegin(GL_POLYGON);
    glColor3f(0.66f, 0.69f, 0.74f);
    glVertex3f(-0.19f, -0.21f, 0.0f);
    glVertex3f(-0.18f, -0.23f, 0.0f);
    glVertex3f(0.02f, -0.05f, 0.0f);
    glVertex3f(-0.07f, -0.05f, 0.0f);
    glVertex3f(-0.14f, -0.07f, 0.0f);
    glEnd();

    // lower wing
    glBegin(GL_POLYGON);
    glColor3f(0.38f, 0.41f, 0.47f);
    glVertex3f(-0.22f, -0.21f, 0.0f);
    glVertex3f(-0.19f, -0.21f, 0.0f);
    glVertex3f(-0.14f, -0.07f, 0.0f);
    glVertex3f(-0.17f, -0.06f, 0.0f);
    glEnd();

    // lower wing
    glBegin(GL_POLYGON);
    glColor3f(0.38f, 0.41f, 0.47f);
    glVertex3f(-0.18f, -0.23f, 0.0f);
    glVertex3f(-0.14f, -0.23f, 0.0f);
    glVertex3f(0.04f, -0.05f, 0.0f);
    glVertex3f(0.02f, -0.05f, 0.0f);
    glEnd();

    // upper panel
    glBegin(GL_POLYGON);
    glColor3f(0.38f, 0.41f, 0.47f);
    glVertex3f(-0.14f, 0.07f, 0.0f);
    glVertex3f(-0.07f, 0.05f, 0.0f);
    glVertex3f(-0.05f, 0.03f, 0.0f);
    glVertex3f(-0.14f, 0.03f, 0.0f);
    glEnd();

    // lower panel
    glBegin(GL_POLYGON);
    glColor3f(0.38f, 0.41f, 0.47f);
    glVertex3f(-0.14f, -0.07f, 0.0f);
    glVertex3f(-0.07f, -0.05f, 0.0f);
    glVertex3f(-0.05f, -0.03f, 0.0f);
    glVertex3f(-0.14f, -0.03f, 0.0f);
    glEnd();

    // centre strip
    glBegin(GL_POLYGON);
    glColor3f(0.50f, 0.53f, 0.59f);
    glVertex3f(-0.05f, 0.03f, 0.0f);
    glVertex3f(-0.01f, 0.02f, 0.0f);
    glVertex3f(-0.01f, -0.02f, 0.0f);
    glVertex3f(-0.05f, -0.03f, 0.0f);
    glEnd();

    // centre strip (second part)
    glBegin(GL_POLYGON);
    glColor3f(0.50f, 0.53f, 0.59f);
    glVertex3f(-0.01f, 0.02f, 0.0f);
    glVertex3f(0.12f, 0.02f, 0.0f);
    glVertex3f(0.12f, -0.02f, 0.0f);
    glVertex3f(-0.01f, -0.02f, 0.0f);
    glEnd();

    // back half
    glBegin(GL_POLYGON);
    glColor3f(0.55f, 0.78f, 0.97f);
    glVertex3f(0.10f, 0.01f, 0.0f);
    glVertex3f(0.12f, 0.02f, 0.0f);
    glVertex3f(0.16f, 0.03f, 0.0f);
    glVertex3f(0.22f, 0.03f, 0.0f);
    glVertex3f(0.22f, -0.03f, 0.0f);
    glVertex3f(0.16f, -0.03f, 0.0f);
    glVertex3f(0.12f, -0.02f, 0.0f);
    glVertex3f(0.10f, -0.01f, 0.0f);
    glEnd();

    // front half
    glBegin(GL_POLYGON);
    glColor3f(0.62f, 0.82f, 0.98f);
    glVertex3f(0.22f, 0.03f, 0.0f);
    glVertex3f(0.25f, 0.03f, 0.0f);
    glVertex3f(0.31f, 0.01f, 0.0f);
    glVertex3f(0.31f, -0.01f, 0.0f);
    glVertex3f(0.25f, -0.03f, 0.0f);
    glVertex3f(0.22f, -0.03f, 0.0f);
    glEnd();

    // line between the two glass parts
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.22f, 0.03f, 0.0f);
    glVertex3f(0.22f, -0.03f, 0.0f);
    glEnd();

    // front
    glBegin(GL_POLYGON);
    glColor3f(0.50f, 0.53f, 0.59f);
    glVertex3f(0.31f, 0.01f, 0.0f);
    glVertex3f(0.37f, 0.01f, 0.0f);
    glVertex3f(0.37f, -0.01f, 0.0f);
    glVertex3f(0.31f, -0.01f, 0.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.30f, 0.32f, 0.38f);
    glVertex3f(0.37f, 0.03f, 0.0f);
    glVertex3f(0.53f, 0.0f, 0.0f);
    glVertex3f(0.37f, -0.03f, 0.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.22f, 0.23f, 0.27f);
    glVertex3f(-0.32f, 0.05f, 0.0f);
    glVertex3f(-0.26f, 0.05f, 0.0f);
    glVertex3f(-0.26f, -0.05f, 0.0f);
    glVertex3f(-0.32f, -0.05f, 0.0f);
    glEnd();
}

void update()
{
    // Code
    // B
    if (psh_B_fixed == FALSE)
    {
        psh_x_B += SPEED;

        if (psh_x_B >= 0.0f)
        {
            psh_x_B = 0.0f;
            psh_B_fixed = TRUE;
        }
    }

    // 2: H starts only after B is fixed (left top -> centre)
    if (psh_B_fixed == TRUE && psh_H_fixed == FALSE)
    {
        psh_x_H += SPEED; // right
        psh_y_H -= SPEED; // down

        if (psh_x_H >= 0.0f)
        {
            psh_x_H = 0.0f;
            psh_y_H = 0.0f;
            psh_H_fixed = TRUE;
        }
    }

    // 3: first A starts after H is fixed (left bottom -> centre)
    if (psh_H_fixed == TRUE && psh_A1_fixed == FALSE)
    {
        psh_x_A1 += SPEED; // right
        psh_y_A1 += SPEED; // up

        if (psh_x_A1 >= 0.0f)
        {
            psh_x_A1 = 0.0f;
            psh_y_A1 = 0.0f;
            psh_A1_fixed = TRUE;
        }
    }

    // 4: R starts after first A is fixed (right top -> centre)
    if (psh_A1_fixed == TRUE && psh_R_fixed == FALSE)
    {
        psh_x_R -= SPEED; // left
        psh_y_R -= SPEED; // down

        if (psh_x_R <= 0.0f)
        {
            psh_x_R = 0.0f;
            psh_y_R = 0.0f;
            psh_R_fixed = TRUE;
        }
    }

    // second A
    if (psh_R_fixed == TRUE && psh_A2_fixed == FALSE)
    {
        psh_x_A2 -= SPEED; // left
        psh_y_A2 += SPEED; // up

        if (psh_x_A2 <= 0.0f)
        {
            psh_x_A2 = 0.0f;
            psh_y_A2 = 0.0f;
            psh_A2_fixed = TRUE;
        }
    }

    // T
    if (psh_A2_fixed == TRUE && psh_T_fixed == FALSE)
    {
        psh_x_T -= SPEED;

        if (psh_x_T <= 0.0f)
        {
            psh_x_T = 0.0f;
            psh_T_fixed = TRUE;
        }
    }

    if (psh_T_fixed == TRUE)
    {
        psh_planeOffsetX += SPEED;
        if (psh_curveT < 1.0f)
        {
            psh_curveT += 0.0002f;

            if (psh_curveT > 1.0f)
            {
                psh_curveT = 1.0f;
            }

            psh_topPlaneX =
                (1 - psh_curveT) * (1 - psh_curveT) * (1 - psh_curveT) * psh_topPt[0].x +
                3 * (1 - psh_curveT) * (1 - psh_curveT) * psh_curveT * psh_topPt[1].x +
                3 * (1 - psh_curveT) * psh_curveT * psh_curveT * psh_topPt[2].x +
                psh_curveT * psh_curveT * psh_curveT * psh_topPt[3].x;

            psh_topPlaneY =
                (1 - psh_curveT) * (1 - psh_curveT) * (1 - psh_curveT) * psh_topPt[0].y +
                3 * (1 - psh_curveT) * (1 - psh_curveT) * psh_curveT * psh_topPt[1].y +
                3 * (1 - psh_curveT) * psh_curveT * psh_curveT * psh_topPt[2].y +
                psh_curveT * psh_curveT * psh_curveT * psh_topPt[3].y;

            float dx = psh_topPlaneX - psh_prevTopPlaneX;
            float dy = psh_topPlaneY - psh_prevTopPlaneY;

            psh_topPlaneRotation = atan2f(dy, dx) * 180.0f / PI;

            psh_prevTopPlaneX = psh_topPlaneX;
            psh_prevTopPlaneY = psh_topPlaneY;

            psh_bottomPlaneX =
                (1 - psh_curveT) * (1 - psh_curveT) * (1 - psh_curveT) * psh_bottomPt[0].x +
                3 * (1 - psh_curveT) * (1 - psh_curveT) * psh_curveT * psh_bottomPt[1].x +
                3 * (1 - psh_curveT) * psh_curveT * psh_curveT * psh_bottomPt[2].x +
                psh_curveT * psh_curveT * psh_curveT * psh_bottomPt[3].x;

            psh_bottomPlaneY =
                (1 - psh_curveT) * (1 - psh_curveT) * (1 - psh_curveT) * psh_bottomPt[0].y +
                3 * (1 - psh_curveT) * (1 - psh_curveT) * psh_curveT * psh_bottomPt[1].y +
                3 * (1 - psh_curveT) * psh_curveT * psh_curveT * psh_bottomPt[2].y +
                psh_curveT * psh_curveT * psh_curveT * psh_bottomPt[3].y;

            dx = psh_bottomPlaneX - psh_prevBottomPlaneX;
            dy = psh_bottomPlaneY - psh_prevBottomPlaneY;

            psh_bottomPlaneRotation = atan2f(dy, dx) * 180.0f / PI;

            psh_prevBottomPlaneX = psh_bottomPlaneX;
            psh_prevBottomPlaneY = psh_bottomPlaneY;
        }
        else if (psh_curveT >= 1.0f)
        {
            if (psh_topPlaneX <= 0.7f && psh_bottomPlaneX <= 0.7f)
            {
                psh_topPlaneX = psh_topPlaneX + SPEED;
                psh_bottomPlaneX = psh_bottomPlaneX + SPEED;
            }
            else if (psh_topPlaneX >= 0.7f && psh_bottomPlaneX >= 0.7f && psh_exitCurveT < 1.0f)
            {
                psh_exitCurveT += 0.0002f;

                if (psh_exitCurveT >= 1.0f)
                {
                    psh_exitCurveT = 1.0f;
                    psh_startZoom = TRUE;
                }

                psh_topPlaneX =
                    (1 - psh_exitCurveT) * (1 - psh_exitCurveT) * (1 - psh_exitCurveT) * psh_topExitPt[0].x +
                    3 * (1 - psh_exitCurveT) * (1 - psh_exitCurveT) * psh_exitCurveT * psh_topExitPt[1].x +
                    3 * (1 - psh_exitCurveT) * psh_exitCurveT * psh_exitCurveT * psh_topExitPt[2].x +
                    psh_exitCurveT * psh_exitCurveT * psh_exitCurveT * psh_topExitPt[3].x;

                psh_topPlaneY =
                    (1 - psh_exitCurveT) * (1 - psh_exitCurveT) * (1 - psh_exitCurveT) * psh_topExitPt[0].y +
                    3 * (1 - psh_exitCurveT) * (1 - psh_exitCurveT) * psh_exitCurveT * psh_topExitPt[1].y +
                    3 * (1 - psh_exitCurveT) * psh_exitCurveT * psh_exitCurveT * psh_topExitPt[2].y +
                    psh_exitCurveT * psh_exitCurveT * psh_exitCurveT * psh_topExitPt[3].y;

                float dx = psh_topPlaneX - psh_prevTopPlaneX;
                float dy = psh_topPlaneY - psh_prevTopPlaneY;

                psh_topPlaneRotation = atan2f(dy, dx) * 180.0f / PI;

                psh_prevTopPlaneX = psh_topPlaneX;
                psh_prevTopPlaneY = psh_topPlaneY;

                psh_bottomPlaneX =
                    (1 - psh_exitCurveT) * (1 - psh_exitCurveT) * (1 - psh_exitCurveT) * psh_bottomExitPt[0].x +
                    3 * (1 - psh_exitCurveT) * (1 - psh_exitCurveT) * psh_exitCurveT * psh_bottomExitPt[1].x +
                    3 * (1 - psh_exitCurveT) * psh_exitCurveT * psh_exitCurveT * psh_bottomExitPt[2].x +
                    psh_exitCurveT * psh_exitCurveT * psh_exitCurveT * psh_bottomExitPt[3].x;

                psh_bottomPlaneY =
                    (1 - psh_exitCurveT) * (1 - psh_exitCurveT) * (1 - psh_exitCurveT) * psh_bottomExitPt[0].y +
                    3 * (1 - psh_exitCurveT) * (1 - psh_exitCurveT) * psh_exitCurveT * psh_bottomExitPt[1].y +
                    3 * (1 - psh_exitCurveT) * psh_exitCurveT * psh_exitCurveT * psh_bottomExitPt[2].y +
                    psh_exitCurveT * psh_exitCurveT * psh_exitCurveT * psh_bottomExitPt[3].y;

                dx = psh_bottomPlaneX - psh_prevBottomPlaneX;
                dy = psh_bottomPlaneY - psh_prevBottomPlaneY;

                psh_bottomPlaneRotation = atan2f(dy, dx) * 180.0f / PI;

                psh_prevBottomPlaneX = psh_bottomPlaneX;
                psh_prevBottomPlaneY = psh_bottomPlaneY;
            }
        }
    }
    if (psh_bottomPlaneX >= -0.45f)
        psh_B_Color = TRUE;

    if (psh_bottomPlaneX >= -0.18f)
        psh_H_Color = TRUE;

    if (psh_bottomPlaneX >= 0.12f)
        psh_A1_Color = TRUE;

    if (psh_bottomPlaneX >= 0.42f)
        psh_R_Color = TRUE;

    if (psh_bottomPlaneX >= 0.6f)
        psh_A2_Color = TRUE;

    if (psh_bottomPlaneX >= 0.8f)
        psh_T_Color = TRUE;

    if (psh_startZoom == TRUE)
    {
        if (psh_cameraZ <= 2.0f)
        {
            psh_cameraZ += SPEED;
            if (psh_cameraZ >= 2.0f)
            {
                psh_cameraZ = 2.0f;
                psh_showScene2 = TRUE;
            }
        }
    }

    if (psh_showScene2 == TRUE)
    {
        if (psh_bgImageCameraZ < -3.0f)
        {
            psh_bgImageCameraZ += 0.0005f;
        }
        else
        {
            psh_bgImageCameraZ = -3.0f;
        }
    }
}

void unInitialize()
{
    // Code
    // if exiting in fullcreen first restore then proceed
    if (bFullscreen == TRUE)
    {
        ToggleFullscreen();
        bFullscreen = FALSE;
    }

    // Destroy window
    // First check the current context and if it is then un make it

    if (wglGetCurrentContext() == ghrc)
    {
        wglMakeCurrent(NULL, NULL);
    }

    // Now destroy the rendering context
    if (ghrc)
    {
        wglDeleteContext(ghrc);
        ghrc = NULL;
    }

    // release the device context
    if (ghdc)
    {
        ReleaseDC(psh_ghwnd, ghdc);
        ghdc = NULL;
    }

    if (psh_ghwnd)
    {
        DestroyWindow(psh_ghwnd);
        psh_ghwnd = NULL;
    }

    // close of file
    if (gpFile)
    {
        fprintf(gpFile, "PSH: Program terminated successfully!!!\n");
        fclose(gpFile);
        gpFile = NULL;
    }
}
