// Header Files
#include<windows.h> // Hi header file windows chi ahe
#include<stdio.h> // For file I/O
#include<stdlib.h> // for exit()
#include<math.h>

// OpenGL
#include<gl\GL.h> // SDK mazya include chya path madhe gl chya aat GL.h ahe
#include<gl\GLU.h>
#include "OGL.h"

// Link with OpenGL import library
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "GLU32.lib")

// MACROS
// 4X3
#define PSH_WIN_WIDTH 1200
#define PSH_WIN_HEIGHT 600

// Global Function Declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// Global Variable declaration
HWND pshGhwnd = NULL;
// openGL
HDC pshGhdc = NULL;
HGLRC pshGhrc = NULL; // graphics library chya render context cha handle
BOOL pshBFullscreen = FALSE;
DWORD pshDwStyle;
WINDOWPLACEMENT pshWpPrev;
FILE *pshGpFile = NULL;

BOOL pshBActiveWindow = FALSE;
BOOL pshBEscapeKeyIsPressed = FALSE;

// Entry Point Function
// HINSTANCE -> HANDLE
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    // Function declarations
    int initialize(void); // je pn render karaych ahe tyach rendering ethe honar ahe
    void render(void); // draw / display / render, 
    void update(void); // 
    void unInitialize(void);

    // Variable Declarations
    // Create logfile
    pshGpFile = fopen("Log.txt", "w");

    if (pshGpFile == NULL)
    {
        MessageBox(NULL, TEXT("Log file creation failed"), TEXT("ERROR"), MB_OK);
        exit(0);
    }
    else
    {
        fprintf(pshGpFile, "PSH: Program started successfully !!!\n");
    }

    WNDCLASSEX wndclass;
    HWND pshHwnd = NULL;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR7_PSH");

    // game loop
    // Variable declaration
    BOOL bDone = FALSE;

    // Code
    // 1: WNDCLASSEX Structure Initialization
    wndclass.cbSize = sizeof(WNDCLASSEX); // Added newly cb-count of bytes (byte size)
    wndclass.style = CS_HREDRAW|CS_VREDRAW|CS_OWNDC; // CS -> class style CS_HREDRAW= hexadecimal(2) and CS_VREDRAW =  hexadecimal(1)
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
    pshHwnd = CreateWindowEx(
        WS_EX_APPWINDOW,
        szAppName,
        TEXT("PRANALI HIRVE: The Pranali Hirve"),
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE,
        pshScreenWidth/2 - PSH_WIN_WIDTH/2, // x-coordinate, screen 
        pshScreenHeight/2 - PSH_WIN_HEIGHT/2, // y-coordinate
        PSH_WIN_WIDTH, // width, rumalachi width
        PSH_WIN_HEIGHT, // height, rumalachi height
        NULL,
        NULL,
        hInstance,
        NULL);

    
    // Set global window handle
    pshGhwnd = pshHwnd;

    // Call 
    int iResult = initialize();
    if (iResult != 0)
    {
        fprintf(pshGpFile, "PSH: WinMain(): initialize():  function failed\n");
        DestroyWindow(pshHwnd); // OS send me WM_DESTROY
        pshHwnd = NULL;
    }
    else
    {
        fprintf(pshGpFile, "PSH: WinMain(): initialize():  function Succedded\n");
    }

    // Show Window
    ShowWindow(pshHwnd, iCmdShow);

    // Update the window to paint its backgound
    UpdateWindow(pshHwnd);

    SetForegroundWindow(pshHwnd); // window front la aanto

    SetForegroundWindow(pshHwnd);

    SetFocus(pshHwnd);


    // Game Loop
    while(bDone == FALSE)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE ))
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
            if (pshBActiveWindow == TRUE)
            {
                if (pshBEscapeKeyIsPressed == TRUE)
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
    
    return((int)msg.wParam);
}

// Declarator (Function Implementation)
LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    // Function declarations
    void resize(int, int); // width , height
    void unInitialize(void);

    void ToggleFullscreen(void);
    void DrawGirl();
   
    // Code
    switch(iMsg)
    {
        case WM_DESTROY:
            PostQuitMessage(131);
            break;
        case WM_CREATE:
            memset(&pshWpPrev, 0, sizeof(WINDOWPLACEMENT));
            pshWpPrev.length = sizeof(WINDOWPLACEMENT);
            break;
        case WM_SETFOCUS:
            pshBActiveWindow = TRUE;
            break;
        case WM_KILLFOCUS:
            pshBActiveWindow = FALSE;
            break;
        case WM_SIZE:
            resize(LOWORD(lParam), HIWORD(lParam));
            break;
        case WM_KEYDOWN:
            switch(wParam)
            {
                case VK_ESCAPE:
                    pshBEscapeKeyIsPressed = TRUE;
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
                    if (pshBFullscreen == FALSE)
                    {
                        ToggleFullscreen();
                        pshBFullscreen = TRUE;
                    }
                    else
                    {
                        ToggleFullscreen();
                        pshBFullscreen = FALSE;
                    }

                    // ToggleFullscreen(); <- short code of above
                    // pshBFullscreen = !pshBFullscreen;

                    break;
                
                default:
                    break;
            }
            break;
        // case WM_RBUTTONDOWN:
        //     pshBEscapeKeyIsPressed = TRUE;
        // break;
        case WM_CLOSE:
            unInitialize();
            break;
        default:
            break; 
    }
    return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}

void ToggleFullscreen(void)
{
    // Variable declaration
    MONITORINFO mi;
    // Code
    //second setp
    if (pshBFullscreen == FALSE)
    {
        // Get current window style
        pshDwStyle = GetWindowLong(pshGhwnd, GWL_STYLE);
        if (pshDwStyle & WS_OVERLAPPEDWINDOW )
        {
            memset(&mi, 0, sizeof(MONITORINFO));
            mi.cbSize = sizeof(MONITORINFO);
            if (GetWindowPlacement(pshGhwnd, &pshWpPrev) && GetMonitorInfo(MonitorFromWindow(pshGhwnd, MONITORINFOF_PRIMARY), &mi))
            {
                SetWindowLong(pshGhwnd, GWL_STYLE, pshDwStyle & ~WS_OVERLAPPEDWINDOW);
                SetWindowPos(pshGhwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, (mi.rcMonitor.right - mi.rcMonitor.left), (mi.rcMonitor.bottom - mi.rcMonitor.top), SWP_NOZORDER |
                SWP_NOZORDER | SWP_FRAMECHANGED);
                
            }

        }
        ShowCursor(FALSE);
    }
    else
    {
        SetWindowLong(pshGhwnd, GWL_STYLE, pshDwStyle | WS_OVERLAPPEDWINDOW);
        SetWindowPlacement(pshGhwnd, &pshWpPrev);
        SetWindowPos(pshGhwnd, HWND_TOP, 0 ,0 ,0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_NOZORDER | SWP_FRAMECHANGED );
        ShowCursor(TRUE);
    }
}

int initialize(void)
{
    // Function declarations
    void resize(int, int);

    // Variable declarations
    PIXELFORMATDESCRIPTOR pfd;
    int iPixelFormatIndex;

    // Code
    memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));
    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.nVersion = 1; //Convensional
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cRedBits = 8;
    pfd.cBlueBits = 8;
    pfd.cAlphaBits = 8;
    pfd.cDepthBits = 32; // 2^32 => enable the depth

    pshGhdc = GetDC(pshGhwnd);

    if (pshGhdc == NULL)
    {
        return(-1);
    }

    iPixelFormatIndex = ChoosePixelFormat(pshGhdc, &pfd);
    if (iPixelFormatIndex == 0)
    {
        return(-2);
    }

    if (SetPixelFormat(pshGhdc, iPixelFormatIndex, &pfd) == FALSE)
    {
        return(-3);
    }

    pshGhrc = wglCreateContext(pshGhdc);
    if (pshGhrc == NULL)
    {
        return(-4);
    }

    if (wglMakeCurrent(pshGhdc, pshGhrc) == FALSE)
    {
        return(-5);
    }

    // Enable Depth
    glShadeModel(GL_SMOOTH); // color detana smooth thev
    glClearDepth(1.0f); // Mazya depth buffer madhlya saglya(bit chya) values 1 kr 
    glEnable(GL_DEPTH_TEST); 
    glDepthFunc(GL_LEQUAL); //LEQUAL -> less than equal to
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

    // Choose screen clearing color as blue
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // blue
    resize(PSH_WIN_WIDTH, PSH_WIN_HEIGHT);

    return(0);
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
        45.0f, //fovy (degrees as it is angle (field of view))
        (GLfloat)width/(GLfloat)height,
        0.1f, // near to eye
        100.0f
    ); 
}

void DrawGirl()
{

    // Skirt
    glBegin(GL_QUADS);

        glColor3f(0.62f, 0.70f, 0.30f); 
        glVertex3f(0.1f, 0.0f, 0.0f);

        glColor3f(0.30f, 0.40f, 0.12f); 
        glVertex3f(0.3f, -0.7f, 0.0f);

        glColor3f(0.24f, 0.34f, 0.10f); 
        glVertex3f(-0.3f, -0.7f, 0.0f);

        glColor3f(0.58f, 0.66f, 0.28f);
        glVertex3f(-0.1f, 0.0f, 0.0f);

        // Belt
        glColor3f(0.65f, 0.55f, 0.12f);        
        glVertex3f(0.1f, 0.05f, 0.0f); 
        glVertex3f(0.1f, 0.0f, 0.0f); 
        glVertex3f(-0.1f, 0.0f, 0.0f); 
        glVertex3f(-0.1f, 0.05f, 0.0f);

        // Top
        

    glEnd();



    // Hairs

    // Face
    // glColor3f(0.82f, 0.65f, 0.50f);
    // glBegin(GL_QUADS);

    //     glVertex3f(0.27f, 0.63f, 0.0f);
    //     glVertex3f(0.27f, 0.54f, 0.0f);
    //     glVertex3f(-0.03f, 0.54f, 0.0f);
    //     glVertex3f(-0.03f, 0.63f, 0.0f);

    // glEnd();

    // glBegin(GL_TRIANGLE_FAN);

    //     glVertex2f(0.12f, 0.54f);

    //     for (int i = 0; i <= 180; i++)
    //     {
    //         float a = (180.0f + i) * 3.1415926f / 180.0f;

    //         float x = (0.15f * cos(a));
    //         float y = (0.15f * sin(a));

    //         glVertex2f(0.12f + x, 0.54f + y);
    //     }

    // glEnd();

    // // Neck
    // glBegin(GL_QUADS);

    //     glVertex3f(0.17f,  0.40f, 0.0f);
    //     glVertex3f(0.17f,  0.34f, 0.0f);
    //     glVertex3f(0.07f,  0.34f, 0.0f);
    //     glVertex3f(0.07f, 0.40f, 0.0f);

    // glEnd();
    
}

void render() // disply
{
    // Code
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT); //depth buffer clear kr with 1.0f
    // Pyramid
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -3.0f); 
    DrawGirl();

    // Do double buffering
    SwapBuffers(pshGhdc);
}

void update()
{
    // Code
}

void unInitialize()
{
    // Code
    // if exiting in fullcreen first restore then proceed
    if (pshBFullscreen == TRUE)
    {
        ToggleFullscreen();
        pshBFullscreen = FALSE;
    }

    // Destroy window
    // First check the current context and if it is then un make it

    if (wglGetCurrentContext() == pshGhrc)
    {
        wglMakeCurrent(NULL, NULL);
    }

    // Now destroy the rendering context
    if (pshGhrc)
    {
        wglDeleteContext(pshGhrc);
        pshGhrc = NULL;
    }

    // release the device context
    if (pshGhdc)
    {
        ReleaseDC(pshGhwnd, pshGhdc);
        pshGhdc = NULL;
    }

    if (pshGhwnd)
    {
        DestroyWindow(pshGhwnd);
        pshGhwnd = NULL;
    }

    // close of file
    if (pshGpFile)
    {
        fprintf(pshGpFile, "PSH: Program terminated successfully!!!\n");
        fclose(pshGpFile);
        pshGpFile = NULL;
    }
}
