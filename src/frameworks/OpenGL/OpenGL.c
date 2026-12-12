#include <stdlib.h>
#include <string.h>
#include <stdio.h>  // for fprintf(stderr, "unimplemented")

#include <pthread.h>

#include <OpenGL/OpenGL.h>
#include <OpenGL/CGLInternal.h>
#include <CoreFoundation/CFDictionary.h>
#include <CoreFoundation/CFNotificationCenter.h>
#include <pthread.h>

// Try to get the right (generic) type definitions.
// In particular, we really want EGLNativeDisplayType to be void *,
// not int as it is if __APPLE__ is defined.
#undef APPLE
#undef __APPLE__

#define __unix__
#define EGL_NO_X11

#include <EGL/egl.h>

#define APPLE
#define __APPLE__

static EGLDisplay display;

// Host Mesa creates its shader cache under $MESA_SHADER_CACHE_DIR, $XDG_CACHE_HOME or
// $HOME/.cache. Inside Darling the host environment's HOME is the macOS one (/Users/...), which
// does not exist on the host, so Mesa would print "Failed to create /Users for shader cache".
// Point Mesa at the host user's real cache directory, or disable the cache if there is none.
#include <elfcalls.h>
extern const struct elf_calls* _elfcalls;

static void darlingPrepareMesaShaderCache(void) {
	const struct elf_calls* ec = _elfcalls;
	if (!ec || !ec->dlsym_fatal) return;
	char* (*h_getenv)(const char*) = (char* (*)(const char*)) ec->dlsym(NULL, "getenv");
	int (*h_setenv)(const char*, const char*, int) = (int (*)(const char*, const char*, int)) ec->dlsym(NULL, "setenv");
	int (*h_access)(const char*, int) = (int (*)(const char*, int)) ec->dlsym(NULL, "access");
	unsigned (*h_getuid)(void) = (unsigned (*)(void)) ec->dlsym(NULL, "getuid");
	void* (*h_getpwuid)(unsigned) = (void* (*)(unsigned)) ec->dlsym(NULL, "getpwuid");
	if (!h_getenv || !h_setenv || !h_access) return;
	if (h_getenv("MESA_SHADER_CACHE_DIR") || h_getenv("XDG_CACHE_HOME") || h_getenv("MESA_SHADER_CACHE_DISABLE")) return;

	char path[1024];
	const char* home = NULL;
	if (h_getpwuid && h_getuid) {
		// struct passwd: pw_name, pw_passwd, pw_uid, pw_gid, pw_gecos, pw_dir, ...
		void* pw = h_getpwuid(h_getuid());
		if (pw) home = *(const char**) ((char*) pw + 3 * sizeof(void*) + 2 * sizeof(unsigned)); // pw_dir: 32 on x86_64, 20 on i386
	}
	if (home && home[0] == '/' && strlen(home) < sizeof(path) - 8) {
		snprintf(path, sizeof(path), "%s/.cache", home);
		if (h_access(path, 2 /* W_OK */) == 0) {
			h_setenv("XDG_CACHE_HOME", path, 0);
			return;
		}
	}
	h_setenv("MESA_SHADER_CACHE_DISABLE", "true", 0);
}

__attribute__((constructor))
static void _CGLInitMesaCache(void) {
	darlingPrepareMesaShaderCache();
}

// The native display handed to us by the windowing backend is always an X11
// Display*. eglGetDisplay() lets Mesa pick the platform from EGL_PLATFORM or the
// session type, so on a Wayland session it treats the Display* as a wl_display
// and crashes. Ask for the X11 platform explicitly.
#ifndef EGL_PLATFORM_X11_KHR
#define EGL_PLATFORM_X11_KHR 0x31D5
#endif

typedef EGLDisplay (*_CGLGetPlatformDisplayFn)(EGLenum platform, void *native_display, const EGLint *attrib_list);

static EGLDisplay _CGLGetX11Display(void *native_display)
{
    _CGLGetPlatformDisplayFn fn = (_CGLGetPlatformDisplayFn) eglGetProcAddress("eglGetPlatformDisplay");
    if (fn == NULL)
        fn = (_CGLGetPlatformDisplayFn) eglGetProcAddress("eglGetPlatformDisplayEXT");
    if (fn != NULL) {
        EGLDisplay d = fn(EGL_PLATFORM_X11_KHR, native_display, NULL);
        if (d != EGL_NO_DISPLAY)
            return d;
    }
    return eglGetDisplay(native_display);
}

static EGLConfig config;
static int num_config;

static EGLint const attribute_list[] = {
    EGL_RED_SIZE, 1,
    EGL_GREEN_SIZE, 1,
    EGL_BLUE_SIZE, 1,
    EGL_NONE
};

struct _CGLDisplay
{
    EGLDisplay display;
    EGLConfig config;
    int num_config;
};

static CFMutableDictionaryRef g_displays;
static pthread_mutex_t g_displaysMutex = PTHREAD_MUTEX_INITIALIZER;

struct _CGLContextObj {
    GLuint retain_count;
    pthread_mutex_t lock;
    EGLContext egl_context;
    EGLSurface egl_surface;
    // EGL has no function for getting the current swap interval,
    // so we need to save the last set value. The default is 1.
    int swap_interval;
    // Refresh rate of the output the drawable is on, in millihertz, when a caller named one.
    // EGL paces swaps by frames, so this is kept for a backend that paces in software.
    uint32_t refresh_millihertz;
};

struct _CGLPixelFormatObj {
    GLuint retain_count;
    CGLPixelFormatAttribute *attributes;
};

static inline int attribute_has_argument(CGLPixelFormatAttribute attr) {
    switch (attr) {
    case kCGLPFAAuxBuffers:
    case kCGLPFAColorSize:
    case kCGLPFAAlphaSize:
    case kCGLPFADepthSize:
    case kCGLPFAStencilSize:
    case kCGLPFAAccumSize:
    case kCGLPFARendererID:
    case kCGLPFADisplayMask:
        return 1;
    default:
        return 0;
   }
}

__attribute__((constructor))
static void _CGLInitialize(void)
{
    g_displays = CFDictionaryCreateMutable(NULL, 0, NULL, NULL);
}

static int attributes_count(const CGLPixelFormatAttribute *attrs) {
    int result;
    for (result = 0; attrs[result] != 0; result++) {
        if (attribute_has_argument(attrs[result])) {
            result++;
        }
    }
    return result;
}

CGLError CGLRegisterNativeDisplay(void *native_display) {

    display = _CGLGetX11Display(native_display);

    if (display == EGL_NO_DISPLAY) {
        return kCGLBadConnection;
    }

    eglInitialize(display, NULL, NULL);
    eglChooseConfig(display, attribute_list, &config, 1, &num_config);

    eglBindAPI(EGL_OPENGL_API);

    return kCGLNoError;
}

static struct _CGLDisplay* getCGLDisplay(CGSConnectionID cid)
{
    struct _CGLDisplay* rv;

    pthread_mutex_lock(&g_displaysMutex);
    rv = (struct _CGLDisplay*) CFDictionaryGetValue(g_displays, (const void*)(unsigned long) cid);
    pthread_mutex_unlock(&g_displaysMutex);

    if (!rv)
    {
        EGLDisplay disp = _CGLGetX11Display(_CGSNativeDisplay(cid));
        if (disp == EGL_NO_DISPLAY)
            return NULL;

        rv = (struct _CGLDisplay*) malloc(sizeof(*rv));
        rv->display = disp;

        eglInitialize(rv->display, NULL, NULL);
        eglChooseConfig(rv->display, attribute_list, &rv->config, 1, &rv->num_config);

        eglBindAPI(EGL_OPENGL_API);

        pthread_mutex_lock(&g_displaysMutex);
        CFDictionaryAddValue(g_displays, (const void*)(unsigned long) cid, rv);
        pthread_mutex_unlock(&g_displaysMutex);
    }

    return rv;
}

CGLError CGLSetSurface(CGLContextObj gl, CGSConnectionID cid, CGSWindowID wid, CGSSurfaceID sid)
{
    struct _CGLDisplay* disp = getCGLDisplay(cid);
    if (!disp)
        return kCGLBadConnection;

    EGLNativeWindowType window;
    if (sid)
        window = (EGLNativeWindowType) _CGSNativeWindowForSurfaceID(cid, wid, sid);
    else
        window = (EGLNativeWindowType) _CGSNativeWindowForID(cid, wid);

    if (!window)
        return kCGLBadWindow;

    gl->egl_surface = eglCreateWindowSurface(disp->display, disp->config, window, NULL);
    if (gl->egl_surface == EGL_NO_SURFACE)
        return kCGLBadState;
    return kCGLNoError;
}

// A window surface remembers the native window it was made for, so that a swap
// can tell whoever presents that window that a frame is ready. The handle stays
// allocated after CGLDestroyWindow(): a context may still name it, and finding the
// handle destroyed is how the swap below knows to do nothing.
struct _CGLWindow {
    EGLSurface surface;
    void *native_window;
    int destroyed;
    struct _CGLWindow *next;
};

static pthread_mutex_t g_windowsMutex = PTHREAD_MUTEX_INITIALIZER;
static struct _CGLWindow *g_windows;

static struct _CGLWindow *windowForHandle(CGLWindowRef handle) {
    struct _CGLWindow *window = handle;
    return window != NULL && window->surface != EGL_NO_SURFACE ? window : NULL;
}

static struct _CGLWindow *liveWindowForSurface(EGLSurface surface) {
    struct _CGLWindow *window = NULL;
    pthread_mutex_lock(&g_windowsMutex);
    for (struct _CGLWindow *candidate = g_windows; candidate != NULL; candidate = candidate->next) {
        if (candidate->surface == surface) {
            window = candidate->destroyed ? NULL : candidate;
            break;
        }
    }
    pthread_mutex_unlock(&g_windowsMutex);
    return window;
}

static CGLWindowRef createWindow(EGLDisplay owner, EGLConfig config, void *native_window) {
    if (!native_window || owner == EGL_NO_DISPLAY || config == NULL)
        return NULL;

    EGLSurface surface = eglCreateWindowSurface(owner, config, (EGLNativeWindowType) native_window, NULL);
    if (surface == EGL_NO_SURFACE)
        return NULL;

    struct _CGLWindow *window = calloc(1, sizeof(*window));
    if (!window) {
        eglDestroySurface(owner, surface);
        return NULL;
    }
    window->surface = surface;
    window->native_window = native_window;

    pthread_mutex_lock(&g_windowsMutex);
    window->next = g_windows;
    g_windows = window;
    pthread_mutex_unlock(&g_windowsMutex);

    return window;
}

// Tells the window system backend above this framework that the native window has a
// new frame: it observes the notification and presents it. Posted on the swapping
// thread, with the native window handle as the object.
static void postWindowDidSwap(EGLSurface surface) {
    struct _CGLWindow *window = liveWindowForSurface(surface);
    if (!window)
        return;
    CFNotificationCenterPostNotification(CFNotificationCenterGetLocalCenter(),
        kCGLWindowDidSwapNotification, window->native_window, NULL, true);
}

// EGL needs a configuration with an alpha channel for a transparent window. Channels
// of one bit only say "there is one"; the depth is the window system's to choose.
static EGLConfig alphaConfig(void) {
    static EGLint const alpha_attributes[] = {
        EGL_RED_SIZE, 1,
        EGL_GREEN_SIZE, 1,
        EGL_BLUE_SIZE, 1,
        EGL_ALPHA_SIZE, 1,
        EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT,
        EGL_NONE
    };
    static EGLConfig chosen;
    static int have_chosen;

    if (!have_chosen) {
        EGLint num_config = 0;
        if (display != EGL_NO_DISPLAY &&
            eglChooseConfig(display, alpha_attributes, &chosen, 1, &num_config) && num_config > 0)
            have_chosen = 1;
        else
            return NULL;
    }
    return chosen;
}

CGLWindowRef CGLGetWindow(void *native_window) {
    return createWindow(display, config, native_window);
}

CGLWindowRef CGLGetWindowForContext(CGLContextObj context, void *native_window) {
    if (!context)
        return NULL;
    return createWindow(display, config, native_window);
}

CGLWindowRef CGLGetWindowWithAlpha(void *native_window, unsigned long visual_id) {
    EGLConfig config = alphaConfig();
    if (!config)
        return NULL;

    // A specific visual keeps the surface's format in step with the window's, when
    // the window backend names one; otherwise the chosen configuration stands.
    if (visual_id != 0) {
        EGLint num_config = 0, visual = 0;
        if (display != EGL_NO_DISPLAY &&
            eglGetConfigAttrib(display, config, EGL_NATIVE_VISUAL_ID, &visual) == EGL_TRUE &&
            (unsigned long) visual != visual_id)
            return NULL;
        (void) num_config;
    }
    return createWindow(display, config, native_window);
}

// A native display of a named platform (Wayland's wl_display, X11's Display), for a window
// backend that is not the X11 one the plain registration assumes.
CGLError CGLRegisterNativeDisplayForPlatform(void *native_display, unsigned int platform) {
    _CGLGetPlatformDisplayFn getPlatformDisplay =
        (_CGLGetPlatformDisplayFn) eglGetProcAddress("eglGetPlatformDisplay");
    if (getPlatformDisplay == NULL || native_display == NULL)
        return kCGLBadConnection;

    EGLDisplay proven = getPlatformDisplay((EGLenum) platform, native_display, NULL);
    if (proven == EGL_NO_DISPLAY)
        return kCGLBadConnection;

    display = proven;
    if (!eglInitialize(display, NULL, NULL))
        return kCGLBadConnection;
    eglChooseConfig(display, attribute_list, &config, 1, &num_config);
    eglBindAPI(EGL_OPENGL_API);
    return kCGLNoError;
}

// A context drawn into a window surface, made current on the calling thread.
CGLError CGLCreateContextForWindow(CGLWindowRef handle, CGLContextObj *resultp) {
    if (resultp != NULL)
        *resultp = NULL;

    struct _CGLWindow *window = windowForHandle(handle);
    if (window == NULL)
        return kCGLBadDrawable;

    CGLContextObj context = NULL;
    CGLError result = CGLCreateContext(NULL, NULL, &context);
    if (result != kCGLNoError || context == NULL)
        return result != kCGLNoError ? result : kCGLBadContext;

    context->egl_surface = window->surface;
    if (resultp != NULL)
        *resultp = context;
    return kCGLNoError;
}

// The refresh rate of the output the context presents on. EGL paces swaps by frames, not by
// time, so the rate is only remembered; a backend that paces in software can read it.
CGLError CGLSetDrawableRefreshRate(CGLContextObj context, uint32_t millihertz) {
    if (context == NULL)
        return kCGLBadContext;
    context->refresh_millihertz = millihertz;
    return kCGLNoError;
}

CGL_EXPORT void CGLDestroyWindow(CGLWindowRef handle) {
    struct _CGLWindow *window = windowForHandle(handle);
    if (!window)
        return;

    pthread_mutex_lock(&g_windowsMutex);
    window->destroyed = 1;
    pthread_mutex_unlock(&g_windowsMutex);

    eglDestroySurface(display, window->surface);
}

CGL_EXPORT CGLError CGLContextMakeCurrentAndAttachToWindow(CGLContextObj context, CGLWindowRef handle) {
    struct _CGLWindow *window = windowForHandle(handle);
    if (!context)
        return kCGLBadContext;
    if (!window)
        return kCGLBadState;
    context->egl_surface = window->surface;
    return CGLSetCurrentContext(context);
}

static pthread_key_t current_context_key;

static void make_key() {
    pthread_key_create(&current_context_key, NULL);
}

static pthread_key_t get_current_context_key() {
    static pthread_once_t key_once = PTHREAD_ONCE_INIT;
    pthread_once(&key_once, make_key);
    return current_context_key;
}

CGLContextObj CGLGetCurrentContext(void) {
    pthread_key_t key = get_current_context_key();
    return pthread_getspecific(key);
}

CGLError CGLSetCurrentContext(CGLContextObj context) {
    pthread_key_t key = get_current_context_key();
    pthread_setspecific(key, context);

    if (context != NULL) {
        EGLSurface surface = context->egl_surface;
        eglMakeCurrent(display, surface, surface, context->egl_context);
    } else {
        eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    }

    return kCGLNoError; // FIXME
}

CGLError CGLSetFullScreen(CGLContextObj ctx) {
    printf("STUB: CGLSetFullScreen\n");

    return kCGLNoError;
}

CGLError CGLChoosePixelFormat(
    const CGLPixelFormatAttribute *attrs,
    CGLPixelFormatObj *result,
    GLint *number_of_screens
) {
    CGLPixelFormatObj format = malloc(sizeof(struct _CGLPixelFormatObj));
    int count = attributes_count(attrs);

    format->retain_count = 1;
    format->attributes = malloc(sizeof(CGLPixelFormatAttribute) * count);
    for (int i = 0; i < count; i++) {
        format->attributes[i] = attrs[i];
    }

    *result = format;
    *number_of_screens = 1;

    return kCGLNoError;
}

CGLError CGLClearDrawable(CGLContextObj ctx)
{
    if (!ctx)
        return kCGLBadContext;
    // The drawable is detached, not destroyed: a later swap of this context has
    // nothing to present until another drawable is attached.
    ctx->egl_surface = EGL_NO_SURFACE;
    return kCGLNoError;
}

CGLError CGLDescribePixelFormat(
    CGLPixelFormatObj format,
    GLint sreen_num,
    CGLPixelFormatAttribute attr,
    GLint *value
) {
    for (int i = 0; format->attributes[i] != 0; i++) {
        int has_arg = attribute_has_argument(format->attributes[i]);

        if (format->attributes[i] == attr) {
            if (has_arg) {
                *value = format->attributes[i + 1];
            } else {
                *value = 1;
            }
            return kCGLNoError;
        }

        if (has_arg) {
            i++;
        }
    }

    *value = 0;
    return kCGLNoError;
}

CGLPixelFormatObj CGLRetainPixelFormat(CGLPixelFormatObj format) {
    if (format == NULL) {
        return NULL;
    }

    format->retain_count++;
    return format;
}

void CGLReleasePixelFormat(CGLPixelFormatObj format) {
    if (format == NULL) {
        return;
    }

    format->retain_count--;

    if (format->retain_count == 0) {
        free(format->attributes);
        free(format);
    }
}

CGLError CGLDestroyPixelFormat(CGLPixelFormatObj pixelFormat) {
    CGLReleasePixelFormat(pixelFormat);
    return kCGLNoError;
}

GLuint CGLGetPixelFormatRetainCount(CGLPixelFormatObj pixelFormat) {
    return pixelFormat->retain_count;
}

CGLError CGLCreateContext(CGLPixelFormatObj pixelFormat, CGLContextObj share, CGLContextObj *resultp) {

    EGLContext egl_share = EGL_NO_CONTEXT;
    if (share != NULL) {
        egl_share = share->egl_context;
    }
    EGLContext egl_context = eglCreateContext(display, config, egl_share, NULL);

    if (egl_context == EGL_NO_CONTEXT) {
        return kCGLBadContext;
    }

    CGLContextObj context = malloc(sizeof(struct _CGLContextObj));

    context->retain_count = 1;
    pthread_mutex_init(&(context->lock), NULL);
    context->egl_context = egl_context;
    context->egl_surface = NULL;
    context->swap_interval = 1;
    context->refresh_millihertz = 0;

    *resultp = context;

    return kCGLNoError;
}

CGLContextObj CGLRetainContext(CGLContextObj context) {
    if (context == NULL) {
        return NULL;
    }

    context->retain_count++;
    return context;
}

void CGLReleaseContext(CGLContextObj context) {
    if (context == NULL) {
        return;
    }

    context->retain_count--;

    if (context->retain_count != 0) {
        return;
    }

    if (CGLGetCurrentContext() == context) {
        CGLSetCurrentContext(NULL);
    }

    pthread_mutex_destroy(&(context->lock));

    eglDestroyContext(display, context->egl_context);

    free(context);
}

GLuint CGLGetContextRetainCount(CGLContextObj context) {
    if (context == NULL) {
        return 0;
    }

    return context->retain_count;
}

CGLError CGLDestroyContext(CGLContextObj context) {
    CGLReleaseContext(context);

    return kCGLNoError;
}

CGLError CGLLockContext(CGLContextObj context) {
    pthread_mutex_lock(&(context->lock));
    return kCGLNoError;
}

CGLError CGLUnlockContext(CGLContextObj context) {
    pthread_mutex_unlock(&(context->lock));
    return kCGLNoError;
}

CGLError CGLFlushDrawable(CGLContextObj context) {
    if (!context)
        return kCGLBadContext;

    EGLSurface surface = context->egl_surface;
    if (surface == EGL_NO_SURFACE || surface == NULL)
        return kCGLNoError;

    // A surface that was destroyed since it was attached has nothing to show.
    struct _CGLWindow *window = liveWindowForSurface(surface);
    if (window != NULL && window->destroyed)
        return kCGLNoError;

    eglSwapBuffers(display, surface);
    postWindowDidSwap(surface);
    return kCGLNoError;
}

CGLError CGLSetParameter(CGLContextObj context, CGLContextParameter parameter, const GLint *value) {
    if (!value)
        return kCGLBadAddress;

    if (parameter == kCGLCPSwapInterval)
    {
        GLint v = *value;
        EGLBoolean success = eglSwapInterval(display, v);
        if (success)
            context->swap_interval = v;
        return success ? kCGLNoError : kCGLBadValue;
    }
    fprintf(stderr, "CGLSetParameter unimplemented for parameter %d\n", parameter);
    return kCGLNoError;
}

CGLError CGLGetParameter(CGLContextObj context, CGLContextParameter parameter, GLint *value) {
    if (!value)
        return kCGLBadAddress;

    if (parameter == kCGLCPSwapInterval)
    {
        *value = context->swap_interval;
        return kCGLNoError;
    }
    fprintf(stderr, "CGLGetParameter unimplemented for parameter %d\n", parameter);
    return kCGLNoError;
}

CGLError CGLDescribeRenderer(CGLRendererInfoObj rend, long rend_num, CGLRendererProperty prop, long *value) {
    return kCGLNoError;
}

CGLError CGLQueryRendererInfo(unsigned long display_mask, CGLRendererInfoObj *rend, long *nrend) {
    return kCGLNoError;
}

CGLError CGLDestroyRendererInfo(CGLRendererInfoObj rend) {
    return kCGLNoError;
}

void CGLEnable(CGLContextObj ctx, CGLContextParameter param) {
    (void) ctx;
    (void) param;
}

void CGLDisable(CGLContextObj ctx, CGLContextParameter param) {
    (void) ctx;
    (void) param;
}