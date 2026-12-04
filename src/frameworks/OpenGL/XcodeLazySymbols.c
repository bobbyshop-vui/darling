#include <OpenGL/OpenGL.h>
#include <OpenGL/CGLInternal.h>

/* These CGL entry points require window-server or IOSurface state that is not
 * exposed by Darling's current CGL context implementation. */

GLboolean CGLAreContextsShared(CGLContextObj first, CGLContextObj second)
{
	return first != NULL && first == second;
}

void CGLRestoreDispatch(CGLContextObj context)
{
	(void) context;
}

void CGLSelectDispatchBounded(CGLContextObj context, void *dispatch, GLint size)
{
	(void) context;
	(void) dispatch;
	(void) size;
}

void CGLSelectDispatchFunction(CGLContextObj context, void *function, GLint functionID)
{
	(void) context;
	(void) function;
	(void) functionID;
}

void glFlushRenderAPPLE(void)
{
	glFlush();
}

void *CGLBackDispatch(CGLContextObj context)
{
	(void) context;
	return NULL;
}

void *CGLFrontDispatch(CGLContextObj context)
{
	(void) context;
	return NULL;
}
