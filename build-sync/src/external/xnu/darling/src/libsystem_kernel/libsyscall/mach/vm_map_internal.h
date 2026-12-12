#if defined(__i386__)
#include "mach/vm_map-i386-_internal.h"
#elif defined(__x86_64__)
#include "mach/vm_map-x86_64-_internal.h"
#else
#error "no libsyscall-internal MIG header for this architecture"
#endif
