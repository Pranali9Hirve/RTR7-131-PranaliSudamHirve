// Header Files
#include<windows.h> // Hi header file windows chi ahe
#include<stdio.h> // For file I/O
#include<stdlib.h> // for exit()

// OpenGL
#include<gl\GL.h> // SDK mazya include chya path madhe gl chya aat GL.h ahe
#include<gl\GLU.h>
#include "OGL.h"

// Link with OpenGL import library
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "GLU32.lib")
// #include <gl\glaux.h>         // Header File For The GLaux Library

// MACROS
// 4X3
#define PSH_WIN_WIDTH 800
#define PSH_WIN_HEIGHT 600
#define MAX_PARTICLES   1000        // Number Of Particles To Create ( NEW )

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

GLfloat pshAngleCube = 0.0f;

//Partical engine

BOOL keys[256];
BOOL rainbow = TRUE;
BOOL sp;
BOOL rp;
float slowdown=5.0f;          // Slow Down Particles
float xspeed;             // Base X Speed (To Allow Keyboard Direction Of Tail)
float yspeed;             // Base Y Speed (To Allow Keyboard Direction Of Tail)
float zoom=-40.0f;            // Used To Zoom Out

GLuint  loop;               // Misc Loop Variable
GLuint  col = 0;                // Current Color Selection
GLuint  delay;              // Rainbow Effect Delay
GLuint  texture[1];         // Storage For Our Particle Texture

typedef struct                      // Create A Structure For Particle
{
    BOOL    active;                 // Active (Yes/No)
    float   life;                   // Particle Life
    float   fade;                   // Fade Speed
    float   r;                  // Red Value
    float   g;                  // Green Value
    float   b;                  // Blue Value
    float   x;                  // X Position
    float   y;                  // Y Position
    float   z;                  // Z Position
    float   xi;                 // X Direction
    float   yi;                 // Y Direction
    float   zi;                 // Z Direction
    float   xg;                 // X Gravity
    float   yg;                 // Y Gravity
    float   zg;                 // Z Gravity
}
particles;                      // Particles Structure

particles particle[MAX_PARTICLES];          // Particle Array (Room For Particle Info)

static GLfloat colors[12][3]=               // Rainbow Of Colors
{
    {1.0f,0.5f,0.5f},{1.0f,0.75f,0.5f},{1.0f,1.0f,0.5f},{0.75f,1.0f,0.5f},
    {0.5f,1.0f,0.5f},{0.5f,1.0f,0.75f},{0.5f,1.0f,1.0f},{0.5f,0.75f,1.0f},
    {0.5f,0.5f,1.0f},{0.75f,0.5f,1.0f},{1.0f,0.5f,1.0f},{1.0f,0.5f,0.75f}
};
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
    hwnd = CreateWindowEx(
        WS_EX_APPWINDOW,
        szAppName,
        TEXT("PRANALI HIRVE: RTR7-131-PranaliSudamHirve/RTR-7/MyProjects/01-OpenGL/01-FFP/01-Windows/02-OpenGL/07-3DRotation//02-TwoShapes/01-BlackAndWhite/01-SingleShape/02-Cube"),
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
    
    return((int)msg.wParam);
}

// Declarator (Function Implementation)
LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    // Function declarations
    void resize(int, int); // width , height
    void unInitialize(void);

    void ToggleFullscreen(void);
   
    // Code
    switch(iMsg)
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
            switch(wParam)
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
    return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}

void ToggleFullscreen(void)
{
    // Variable declaration
    MONITORINFO mi;
    // Code
    //second setp
    if (bFullscreen == FALSE)
    {
        // Get current window style
        dwStyle = GetWindowLong(psh_ghwnd, GWL_STYLE);
        if (dwStyle & WS_OVERLAPPEDWINDOW )
        {
            memset(&mi, 0, sizeof(MONITORINFO));
            mi.cbSize = sizeof(MONITORINFO);
            if (GetWindowPlacement(psh_ghwnd, &wpPrev) && GetMonitorInfo(MonitorFromWindow(psh_ghwnd, MONITORINFOF_PRIMARY), &mi))
            {
                SetWindowLong(psh_ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
                SetWindowPos(psh_ghwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, (mi.rcMonitor.right - mi.rcMonitor.left), (mi.rcMonitor.bottom - mi.rcMonitor.top), SWP_NOZORDER |
                SWP_NOZORDER | SWP_FRAMECHANGED);
                
            }

        }
        ShowCursor(FALSE);
    }
    else
    {
        SetWindowLong(psh_ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
        SetWindowPlacement(psh_ghwnd, &wpPrev);
        SetWindowPos(psh_ghwnd, HWND_TOP, 0 ,0 ,0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_NOZORDER | SWP_FRAMECHANGED );
        ShowCursor(TRUE);
    }
}

int initialize(void)
{
    // Function declarations
    void resize(int, int);
    void printGLInfo(void);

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

    ghdc = GetDC(psh_ghwnd);

    if (ghdc == NULL)
    {
        return(-1);
    }

    iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);
    if (iPixelFormatIndex == 0)
    {
        return(-2);
    }

    if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
    {
        return(-3);
    }

    ghrc = wglCreateContext(ghdc);
    if (ghrc == NULL)
    {
        return(-4);
    }

    if (wglMakeCurrent(ghdc, ghrc) == FALSE)
    {
        return(-5);
    }

    // print opengl info
    printGLInfo();

    // Enable Depth
    glShadeModel(GL_SMOOTH); // color detana smooth thev
    glClearDepth(1.0f); // Mazya depth buffer madhlya saglya(bit chya) values 1 kr 
    glDisable(GL_DEPTH_TEST); 
    glDepthFunc(GL_LEQUAL); //LEQUAL -> less than equal to
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

glEnable(GL_BLEND);                         // Enable Blending
glBlendFunc(GL_SRC_ALPHA,GL_ONE);                   // Type Of Blending To Perform
glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);

glClearColor(0.0f,0.0f,0.0f,0.0f);                  // Black Background
 
    for (loop=0;loop<MAX_PARTICLES;loop++)                   // Initialize All The Textures
    {
        particle[loop].active=TRUE;                 // Make All The Particles Active
        particle[loop].life=1.0f;                   // Give All The Particles Full Life
        particle[loop].fade=(float)(rand()%100)/1000.0f+0.003f;       // Random Fade Speed
        particle[loop].r=colors[loop*(12/MAX_PARTICLES)][0];        // Select Red Rainbow Color
        particle[loop].g=colors[loop*(12/MAX_PARTICLES)][1];        // Select Red Rainbow Color
        particle[loop].b=colors[loop*(12/MAX_PARTICLES)][2];        // Select Red Rainbow Color
        particle[loop].xi=(float)((rand()%50)-26.0f)*10.0f;       // Random Speed On X Axis
        particle[loop].yi=(float)((rand()%50)-25.0f)*10.0f;       // Random Speed On Y Axis
        particle[loop].zi=(float)((rand()%50)-25.0f)*10.0f;       // Random Speed On Z Axis
        particle[loop].xg=0.0f;                     // Set Horizontal Pull To Zero
        particle[loop].yg=-0.8f;                    // Set Vertical Pull Downward
        particle[loop].zg=0.0f;                     // Set Pull On Z Axis To Zero
    }

    resize(PSH_WIN_WIDTH, PSH_WIN_HEIGHT);

    return(0);
}

void printGLInfo(void)
{
    // Code
    fprintf(gpFile, "OpenGL Vendor: %s\n", glGetString(GL_VENDOR));
    fprintf(gpFile, "OpenGL Renderer: %s\n", glGetString(GL_RENDERER)); // Driver chi identity
    fprintf(gpFile, "OpenGL Version: %s\n", glGetString(GL_VERSION));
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

void render() // disply
{
    // Code
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT); //bepth buffer clear kr with 1.0f
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    // glTranslatef(-1.5f, 0.0f, -6.0f); // Matrix madhe value aaly ani triangle disla
    // glRotatef(pshAngleCube, 1.0f, 0.0f, 0.0f);
    // glRotatef(pshAngleCube, 0.0f, 1.0f, 0.0f);
    // glRotatef(pshAngleCube, 0.0f, 0.0f, 1.0f);

    // // Cube:  front red, right green, back blue, left cyan, top magenta , bottom yellow
    // glMatrixMode(GL_MODELVIEW); // Optional
    // glLoadIdentity(); // Compulsory
    // glTranslatef(0.0f, 0.0f, -6.0f);
    // glScalef(0.75f, 0.75f, 0.75f); // cube la saglya bajune 0.25f ne small kr
    // glRotatef(pshAngleCube, 1.0f, 0.0f, 0.0f);
    // glRotatef(pshAngleCube, 0.0f, 1.0f, 0.0f);
    // glRotatef(pshAngleCube, 0.0f, 0.0f, 1.0f);

    // glBegin(GL_QUADS);
    //     glColor3f(1.0f, 1.0f, 1.0f);
    //     glVertex3f(1.0f, 1.0f, 1.0f);
    //     glVertex3f(-1.0f, 1.0f, 1.0f);
    //     glVertex3f(-1.0f, -1.0f, 1.0f);
    //     glVertex3f(1.0f, -1.0f, 1.0f);

    //     // Right
    //     glVertex3f(1.0f,  1.0f, -1.0f);
    //     glVertex3f(1.0f,  1.0f,  1.0f);
    //     glVertex3f(1.0f, -1.0f,  1.0f);
    //     glVertex3f(1.0f, -1.0f, -1.0f);

    //     // B
    //     glVertex3f(1.0f,  1.0f, -1.0f);
    //     glVertex3f(-1.0f,  1.0f, -1.0f);
    //     glVertex3f(-1.0f, -1.0f, -1.0f);
    //     glVertex3f(1.0f, -1.0f, -1.0f);

    //     // Left
    //     glVertex3f(-1.0f,  1.0f,  1.0f);
    //     glVertex3f(-1.0f,  1.0f, -1.0f);
    //     glVertex3f(-1.0f, -1.0f, -1.0f);
    //     glVertex3f(-1.0f, -1.0f, 1.0f);

    //     // top				 
    //     glVertex3f(1.0f,  1.0f, -1.0f);	
    //     glVertex3f(-1.0f,  1.0f, -1.0f);	
    //     glVertex3f(-1.0f,  1.0f,  1.0f);
    //     glVertex3f(1.0f,  1.0f,  1.0f);
						 
	//     // bottom	        
    //     glVertex3f(1.0f, -1.0f,  1.0f);
    //     glVertex3f(-1.0f, -1.0f,  1.0f);
    //     glVertex3f(-1.0f, -1.0f, -1.0f);
    //     glVertex3f(1.0f, -1.0f, -1.0f);

    // glEnd();

    for (loop = 0; loop < MAX_PARTICLES; loop++) // Loop Through All The Particles
    {
        if (particle[loop].active) // If The Particle Is Active
        {
            float x = particle[loop].x;        // Grab Our Particle X Position
            float y = particle[loop].y;        // Grab Our Particle Y Position
            float z = particle[loop].z + zoom; // Particle Z Pos + Zoom
            // Draw The Particle Using Our RGB Values, Fade The Particle Based On It's Life
            glColor4f(particle[loop].r, particle[loop].g, particle[loop].b, particle[loop].life);
            glBegin(GL_TRIANGLE_STRIP);        // Build Quad From A Triangle Strip
                glVertex3f(x + 0.5f, y + 0.5f, z); // Top Right
                glVertex3f(x - 0.5f, y + 0.5f, z); // Top Left
                glVertex3f(x + 0.5f, y - 0.5f, z); // Bottom Right
                glVertex3f(x - 0.5f, y - 0.5f, z); // Bottom Left
            glEnd();                           // Done Building Triangle Strip

            particle[loop].x += particle[loop].xi / (slowdown * 1000); // Move On The X Axis By X Speed
            particle[loop].y += particle[loop].yi / (slowdown * 1000); // Move On The Y Axis By Y Speed
            particle[loop].z += particle[loop].zi / (slowdown * 1000); // Move On The Z Axis By Z Speed

            particle[loop].xi += particle[loop].xg; // Take Pull On X Axis Into Account
            particle[loop].yi += particle[loop].yg; // Take Pull On Y Axis Into Account
            particle[loop].zi += particle[loop].zg; // Take Pull On Z Axis Into Account

            particle[loop].life -= particle[loop].fade; // Reduce Particles Life By 'Fade'
            if (particle[loop].life < 0.0f)             // If Particle Is Burned Out
            {
                particle[loop].life = 1.0f;                                     // Give It New Life
                particle[loop].fade = (float)(rand() % 100) / 1000.0f + 0.003f; // Random Fade Value
                particle[loop].x = 0.0f;                                        // Center On X Axis
                particle[loop].y = 0.0f;                                        // Center On Y Axis
                particle[loop].z = 0.0f;                                        // Center On Z Axis
                particle[loop].xi = xspeed + (float)((rand() % 60) - 32.0f);    // X Axis Speed And Direction
                particle[loop].yi = yspeed + (float)((rand() % 60) - 30.0f);    // Y Axis Speed And Direction
                particle[loop].zi = (float)((rand() % 60) - 30.0f);             // Z Axis Speed And Direction
                particle[loop].r = colors[col][0];                              // Select Red From Color Table
                particle[loop].g = colors[col][1];                              // Select Green From Color Table
                particle[loop].b = colors[col][2];                              // Select Blue From Color Table
            }
            // If Number Pad 8 And Y Gravity Is Less Than 1.5 Increase Pull Upwards
            if (keys[VK_NUMPAD8] && (particle[loop].yg < 1.5f))
                particle[loop].yg += 0.01f;

            // If Number Pad 2 And Y Gravity Is Greater Than -1.5 Increase Pull Downwards
            if (keys[VK_NUMPAD2] && (particle[loop].yg > -1.5f))
                particle[loop].yg -= 0.01f;

            // If Number Pad 6 And X Gravity Is Less Than 1.5 Increase Pull Right
            if (keys[VK_NUMPAD6] && (particle[loop].xg < 1.5f))
                particle[loop].xg += 0.01f;

            // If Number Pad 4 And X Gravity Is Greater Than -1.5 Increase Pull Left
            if (keys[VK_NUMPAD4] && (particle[loop].xg > -1.5f))
                particle[loop].xg -= 0.01f;
            if (keys[VK_TAB]) // Tab Key Causes A Burst
            {
                particle[loop].x = 0.0f;                                    // Center On X Axis
                particle[loop].y = 0.0f;                                    // Center On Y Axis
                particle[loop].z = 0.0f;                                    // Center On Z Axis
                particle[loop].xi = (float)((rand() % 50) - 26.0f) * 10.0f; // Random Speed On X Axis
                particle[loop].yi = (float)((rand() % 50) - 25.0f) * 10.0f; // Random Speed On Y Axis
                particle[loop].zi = (float)((rand() % 50) - 25.0f) * 10.0f; // Random Speed On Z Axis
            }
        }
    }

    // Do double buffering
    SwapBuffers(ghdc);
}

void update()
{
    // Code
    pshAngleCube = pshAngleCube + 0.1f;
    if (pshAngleCube >= 360.0f)
    {
        pshAngleCube = 0.0f;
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
