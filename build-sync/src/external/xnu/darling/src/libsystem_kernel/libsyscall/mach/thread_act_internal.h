#if defined(__i386__)
#include "mach/thread_act-i386-_internal.h"
#elif defined(__x86_64__)
#include "mach/thread_act-x86_64-_internal.h"
#else
#error "no libsyscall-internal MIG header for this architecture"
#endif
