#ifndef _CGL_INTERNAL_H_
#define _CGL_INTERNAL_H_

#include <OpenGL/OpenGL.h>
#include <CoreGraphics/CoreGraphicsPrivate.h>
#include <CoreFoundation/CFDictionary.h>
#include <CoreFoundation/CFString.h>

#ifdef __cplusplus
extern "C" {
#endif

// Posted to CoreFoundation's local notification center, on the swapping thread,
// after CGLFlushDrawable() has swapped a surface made by CGLGetWindow(),
// CGLGetWindowForContext() or CGLGetWindowWithAlpha(). The object is the native
// window the surface was made for. A window-system backend that has to do work
// after a swap observes it, so a client that swaps a surface through CGL directly
// instead of -[NSOpenGLContext flushBuffer] is presenteed too.
#define kCGLWindowDidSwapNotification CFSTR("CGLWindowDidSwapNotification")

typedef void *CGLWindowRef;

CGL_EXPORT CGLError CGLRegisterNativeDisplay(void *native_display);

CGL_EXPORT CGLWindowRef CGLGetWindow(void *native_window);
CGL_EXPORT CGLWindowRef CGLGetWindowForContext(CGLContextObj context, void *native_window);
CGL_EXPORT CGLWindowRef CGLGetWindowWithAlpha(void *native_window, unsigned long visual_id);
CGL_EXPORT CGLError CGLRegisterNativeDisplayForPlatform(void *native_display, unsigned int platform);
// A context drawn into a window surface.
CGL_EXPORT CGLError CGLCreateContextForWindow(CGLWindowRef window, CGLContextObj *resultp);
// Refresh rate of the output the context presents on, in millihertz.
CGL_EXPORT CGLError CGLSetDrawableRefreshRate(CGLContextObj context, uint32_t millihertz);
CGL_EXPORT void CGLDestroyWindow(CGLWindowRef window);

CGL_EXPORT CGLError CGLContextMakeCurrentAndAttachToWindow(CGLContextObj context, CGLWindowRef window);
CGLError CGLSetSurface(CGLContextObj gl, CGSConnectionID cid, CGSWindowID wid, CGSSurfaceID sid);
CGLContextObj CGWindowContextCreate(CGSConnectionID cid, CGSWindowID wid, CFDictionaryRef options);

#ifdef __cplusplus
}
#endif

#endif /* _CGL_INTERNAL_H_ */
