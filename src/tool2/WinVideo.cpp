#include "Common.h"
#include "Video.h"
#include "WinMain.h"

static HDC hdc;
static HGLRC hrc;
static Matrix cameraMatrix;

static void myPixelFormatSetupFunction(HDC hDC)
{
	PIXELFORMATDESCRIPTOR pfd = { 
		sizeof(PIXELFORMATDESCRIPTOR),    // size of this pfd 
			1,                                // version number 
			PFD_DRAW_TO_WINDOW |              // support window 
			PFD_SUPPORT_OPENGL |              // support OpenGL 
			PFD_DOUBLEBUFFER,                 // double buffered 
			PFD_TYPE_RGBA,                    // RGBA type 
			24,                               // 24-bit color depth 
			0, 0, 0, 0, 0, 0,                 // color bits ignored 
			0,                                // no alpha buffer 
			0,                                // shift bit ignored 
			0,                                // no accumulation buffer 
			0, 0, 0, 0,                       // accum bits ignored 
			32,                               // 32-bit z-buffer     
			0,                                // no stencil buffer 
			0,                                // no auxiliary buffer 
			PFD_MAIN_PLANE,                   // main layer 
			0,                                // reserved 
			0, 0, 0                           // layer masks ignored 
	}; 
	int  iPixelFormat; 
	
	// get the device context's best, available pixel format match 
	iPixelFormat = ChoosePixelFormat(hDC, &pfd); 
	
	// make that match the device context's current pixel format 
	SetPixelFormat(hDC, iPixelFormat, &pfd); 
}

static void ExamineMatrix(void)
{
	float mat[16];
	int mode, req;
	glGetIntegerv(GL_MATRIX_MODE, &mode);
	if (mode == GL_PROJECTION)
		req = GL_PROJECTION_MATRIX;
	else
		req = GL_MODELVIEW_MATRIX;
	glGetFloatv(req, mat);
}

void Video::Init(void)
{

	hdc = GetDC(mainWnd);

	// set an appropriate pixel format  
	myPixelFormatSetupFunction(hdc); 

	// if we can create a rendering context ...  
	HGLRC hglrc = wglCreateContext( hdc );
	if (hglrc) { 
		
		// try to make it the thread's current rendering context 
		BOOL bHaveCurrentRC = wglMakeCurrent(hdc, hglrc) ;
		hrc = hglrc;
		
	}

	int width  = 320;
	int height = 240;
	GLdouble gldAspect;

	glMatrixMode( GL_PROJECTION );
	glLoadIdentity();

//	glViewport(0, 0, width, height);
	if (false)
	{
		glOrtho(-50.0, 50.0, -50.0, 50.0, -1.0, 1.0);
	}
	else
	{
//		gluPerspective(60, (float)width/height, 1.5, 100);
		gldAspect = (GLdouble) width/(GLdouble)height;
		gluPerspective( 30.0, gldAspect, 6.0, 100.0 );
	}
	glViewport( (GLsizei)0,(GLsizei)0, (GLsizei)width, (GLsizei)height );
	glClearColor (0.0, 0.0, 0.0, 0.0);
	glShadeModel (GL_FLAT);
	wglMakeCurrent( NULL, NULL );

	ReleaseDC( mainWnd, hdc );

	cameraMatrix = Matrix::I;


}

void Video::Clean(void)
{
	// local variables 
//	HGLRC    hglrc; 
//	HDC      hdc ; 

/*	// if the thread has a current rendering context ... 
	if(hglrc = wglGetCurrentContext()) { 
		
		// obtain its associated device context 
		hdc = wglGetCurrentDC() ; 
		
		// make the rendering context not current 
		wglMakeCurrent(NULL, NULL) ; 
		
		// release the device context 
		ReleaseDC (mainWnd, hdc) ; 
		
		// delete the rendering context 
		wglDeleteContext(hglrc); 
	} 
*/

	if(hrc) { 
		// delete the rendering context 
		wglDeleteContext(hrc); 
	} 
}

static void Mat2GLMat(float *glMat, Matrix &mat)
{
	glMat[0*4+0] = mat.right.x;
	glMat[1*4+0] = mat.right.y;
	glMat[2*4+0] = mat.right.z;
	glMat[3*4+0] = 0;
	glMat[0*4+1] = mat.up.x;
	glMat[1*4+1] = mat.up.y;
	glMat[2*4+1] = mat.up.z;
	glMat[3*4+1] = 0;
	glMat[0*4+2] = mat.front.x;
	glMat[1*4+2] = mat.front.y;
	glMat[2*4+2] = mat.front.z;
	glMat[3*4+2] = 0;
	glMat[0*4+3] = mat.pos.x;
	glMat[1*4+3] = mat.pos.y;
	glMat[2*4+3] = mat.pos.z;
	glMat[3*4+3] = 1;
}

void Video::BeginFrame(void)
{
	static GLfloat theta=0.0f;

	theta += 0.1f;
	if( theta>360.0f ) theta = theta-360.0f;

	hdc = GetDC(mainWnd);
//	HDC hdc= wglGetCurrentDC();
//	HGLRC hrc = wglGetCurrentContext();

	wglMakeCurrent( hdc, hrc );
	glClearDepth(1.0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity( );
	glPushMatrix();
	ExamineMatrix();
	Vector target = cameraMatrix.pos + cameraMatrix.front * 10;
//	gluLookAt(
//		cameraMatrix.pos.x, cameraMatrix.pos.y, cameraMatrix.pos.z,
//		target.x, target.y, target.z,
//		cameraMatrix.up.x, cameraMatrix.up.y, cameraMatrix.up.z);

	glTranslatef( 0.0f, 0.0f, -60.0f );
	glRotatef( -70.0f, 1.0f, 0.0f, 0.0f );
	glRotatef( theta, 0.0f, 0.0f, 1.0f );

}

void Video::EndFrame(void)
{
//	HDC hdc= wglGetCurrentDC();
	
	glPopMatrix();
	ExamineMatrix();
    glFlush();
	SwapBuffers( hdc );
	wglMakeCurrent( NULL, NULL );
	ReleaseDC( mainWnd, hdc );

}

void Video::PushMatrix(Matrix &m)
{
	glPushMatrix();
	float glMat[16];
	Mat2GLMat(glMat, m);
	glMultMatrixf(glMat);
}

void Video::PopMatrix(void)
{
	glPopMatrix();
}

void Video::SetCameraMatrix(Matrix const &m)
{
	cameraMatrix = m;
}
