/* OpenGL through opengl32.dll (Mesa's, on the CPU): the way a small old game uses it. Prints checks, then spins a cube until its window is closed.
     x86_64-w64-mingw32-gcc -O2 -static tools/dev/gltest.c -o build/dev/td-gl/Programs/gltest/gltest.exe -lopengl32 -lgdi32      (i686-...: 32-bit)
   with Mesa's opengl32.dll beside it. "gltest check" stops after the checks. */
#include <windows.h>
#include <GL/gl.h>
#include <GL/glext.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
static int pass, fail, width, height, sized, closed;
static void ok(const char *what, int good){ printf("%s %s\n", good ? "ok  " : "FAIL", what); good ? pass++ : fail++; fflush(stdout); }
static LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l){
  if(m == WM_SIZE){ width = LOWORD(l); height = HIWORD(l); sized = 1; }
  if(m == WM_CLOSE){ closed = 1; return 0; }
  return DefWindowProcA(h, m, w, l);
}
static void pump(void){ MSG m; while(PeekMessageA(&m, 0, 0, 0, PM_REMOVE)){ TranslateMessage(&m); DispatchMessageA(&m); } }
static int near3(const unsigned char *p, int r, int g, int b){ return abs(p[0] - r) < 4 && abs(p[1] - g) < 4 && abs(p[2] - b) < 4; }
static void persp(double zn, double zf){ double t = zn * 0.5, a = height ? (double)width / height : 1; glMatrixMode(GL_PROJECTION); glLoadIdentity(); glFrustum(-t * a, t * a, -t, t, zn, zf); glMatrixMode(GL_MODELVIEW); glLoadIdentity(); }
static void cube(void){
  static const float n[6][3] = {{0,0,1},{0,0,-1},{1,0,0},{-1,0,0},{0,1,0},{0,-1,0}}, c[6][3] = {{1,.3f,.3f},{.3f,1,.3f},{.3f,.5f,1},{1,1,.3f},{1,.3f,1},{.3f,1,1}};
  static const float u[4][2] = {{-1,-1},{1,-1},{1,1},{-1,1}};
  glBegin(GL_QUADS);
  for(int f = 0; f < 6; f++){ glColor3fv(c[f]); glNormal3fv(n[f]);
    for(int i = 0; i < 4; i++){ float a = u[i][0], b = u[i][1], s = n[f][0] + n[f][1] + n[f][2]; glTexCoord2f((a + 1) / 2, (b + 1) / 2);
      if(n[f][2]) glVertex3f(a * s, b, s); else if(n[f][0]) glVertex3f(s, b, -a * s); else glVertex3f(a, s, -b * s); } }
  glEnd();
}
int main(int argc, char **argv){
  WNDCLASSA wc = {0}; wc.style = CS_OWNDC; wc.lpfnWndProc = proc; wc.hInstance = GetModuleHandleA(0); wc.lpszClassName = "gltest"; wc.hCursor = LoadCursorA(0, (char *)IDC_ARROW); RegisterClassA(&wc);
  HWND h = CreateWindowExA(0, "gltest", "OpenGL test", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 60, 40, 660, 520, 0, 0, wc.hInstance, 0); pump();
  HDC dc = GetDC(h); ok("WindowFromDC", WindowFromDC(dc) == h); ok("no pixel format at first", GetPixelFormat(dc) == 0);
  PIXELFORMATDESCRIPTOR p = {sizeof p, 1, PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER, PFD_TYPE_RGBA, 32, .cDepthBits = 24, .cStencilBits = 8}, q = {0};
  int f = ChoosePixelFormat(dc, &p); ok("ChoosePixelFormat", f > 0);
  ok("DescribePixelFormat", DescribePixelFormat(dc, f, sizeof q, &q) >= f && (q.dwFlags & PFD_SUPPORT_OPENGL) && (q.dwFlags & PFD_DOUBLEBUFFER) && q.cDepthBits >= 24);
  ok("SetPixelFormat", SetPixelFormat(dc, f, &p)); ok("GetPixelFormat", GetPixelFormat(dc) == f); ok("the format cannot change", SetPixelFormat(dc, f, &p) && !SetPixelFormat(dc, f == 1 ? 2 : 1, &p));
  HGLRC rc = wglCreateContext(dc); ok("wglCreateContext", rc != 0); ok("wglMakeCurrent", wglMakeCurrent(dc, rc)); ok("wglGetCurrentContext", wglGetCurrentContext() == rc && wglGetCurrentDC() == dc);
  if(!rc){ printf("%d passed, %d failed\n", pass, fail); return 1; }
  printf("%s, OpenGL %s\n", (const char *)glGetString(GL_RENDERER), (const char *)glGetString(GL_VERSION)); fflush(stdout);
  unsigned char px[4]; glClearColor(1, 0.5f, 0, 1); glClear(GL_COLOR_BUFFER_BIT); glReadPixels(20, 20, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px); ok("glClear and glReadPixels", near3(px, 255, 128, 0));
  ok("SwapBuffers", SwapBuffers(dc)); GdiFlush(); COLORREF c = GetPixel(dc, 30, 30); ok("the picture is in the window", abs(GetRValue(c) - 255) < 4 && abs(GetGValue(c) - 128) < 4 && GetBValue(c) < 4);
  PFNGLCREATESHADERPROC cs = (void *)wglGetProcAddress("glCreateShader"); PFNGLSHADERSOURCEPROC ss = (void *)wglGetProcAddress("glShaderSource"); PFNGLCOMPILESHADERPROC co = (void *)wglGetProcAddress("glCompileShader");
  PFNGLCREATEPROGRAMPROC cp = (void *)wglGetProcAddress("glCreateProgram"); PFNGLATTACHSHADERPROC as = (void *)wglGetProcAddress("glAttachShader"); PFNGLLINKPROGRAMPROC lp = (void *)wglGetProcAddress("glLinkProgram");
  PFNGLUSEPROGRAMPROC up = (void *)wglGetProcAddress("glUseProgram"); PFNGLGETPROGRAMIVPROC gp = (void *)wglGetProcAddress("glGetProgramiv"); ok("wglGetProcAddress", cs && ss && co && cp && as && lp && up && gp);
  if(up){ const char *v = "void main(){ gl_Position = gl_Vertex; }", *fr = "void main(){ gl_FragColor = vec4(fract(gl_FragCoord.x / 64.0), 0.25, 0.75, 1.0); }"; GLuint a = cs(GL_VERTEX_SHADER), b = cs(GL_FRAGMENT_SHADER), g = cp(); GLint linked = 0;
    ss(a, 1, &v, 0); co(a); ss(b, 1, &fr, 0); co(b); as(g, a); as(g, b); lp(g); gp(g, GL_LINK_STATUS, &linked); ok("a shader program links", linked);
    up(g); glRectf(-1, -1, 1, 1); glReadPixels(32, 100, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px); ok("the shader draws", near3(px, 129, 64, 191)); up(0); }
  sized = 0; SetWindowPos(h, 0, 0, 0, 500, 400, SWP_NOMOVE | SWP_NOZORDER); pump(); RECT r; GetClientRect(h, &r); ok("WM_SIZE after a resize", sized && width == r.right && height == r.bottom);
  glViewport(0, 0, width, height); glClearColor(0, 1, 0, 1); glClear(GL_COLOR_BUFFER_BIT); SwapBuffers(dc); GdiFlush(); c = GetPixel(dc, width - 3, height - 3); ok("the picture fits the new size", GetGValue(c) > 250 && GetRValue(c) < 4);
  ok("no OpenGL error", glGetError() == GL_NO_ERROR);
  static unsigned tex[64 * 64]; for(int i = 0; i < 64 * 64; i++) tex[i] = ((i / 8 + i / 512) & 1) ? 0xFFFFFFFF : 0xFFB0B0B0;
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 64, 64, 0, GL_RGBA, GL_UNSIGNED_BYTE, tex); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  SetWindowPos(h, 0, 0, 0, 660, 520, SWP_NOMOVE | SWP_NOZORDER); pump();
  glEnable(GL_DEPTH_TEST); glEnable(GL_LIGHTING); glEnable(GL_LIGHT0); glEnable(GL_COLOR_MATERIAL); glEnable(GL_TEXTURE_2D); glClearColor(.08f, .1f, .16f, 1);
  int check = argc > 1 && !strcmp(argv[1], "check"), frames = 0, all = 0; DWORD t0 = GetTickCount(), start = t0;
  while(!closed && !(check && GetTickCount() - start > 5000)){
    pump(); glViewport(0, 0, width, height); persp(1, 50); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); float a = (GetTickCount() - start) * 0.05f;
    glTranslatef(0, 0, -5); glRotatef(a, 1, 0, 0); glRotatef(a * 1.7f, 0, 1, 0); cube(); SwapBuffers(dc); frames++; all++;
    DWORD now = GetTickCount(); if(now - t0 >= 1000){ char s[80]; sprintf(s, "OpenGL test: %d frames a second", (int)(frames * 1000 / (now - t0))); SetWindowTextA(h, s); if(check) printf("%s\n", s); fflush(stdout); frames = 0; t0 = now; }
  }
  ok("frames were drawn", all > 1 && glGetError() == GL_NO_ERROR);
  ok("wglDeleteContext", wglMakeCurrent(0, 0) && wglDeleteContext(rc)); DestroyWindow(h);
  printf("%d passed, %d failed\n", pass, fail); return fail != 0;
}
