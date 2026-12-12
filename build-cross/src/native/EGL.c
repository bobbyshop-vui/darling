#include <elfcalls.h>
extern struct elf_calls* _elfcalls;

extern const char __elfname[];

#ifdef __x86_64__
#define WRAPGEN_RESOLVER __attribute__((preserve_all))
#else
#define WRAPGEN_RESOLVER
#endif

static void* lib_handle;
static void open_library(void) {
	if (!lib_handle)
		lib_handle = _elfcalls->dlopen_fatal(__elfname);
}

#if defined(__arm64__)
struct lazy_symbol { void* address; const char* name; };

__attribute__((visibility("hidden"), used))
void* __elf_lazy_resolve(struct lazy_symbol* symbol) {
	if (!symbol->address) {
		open_library();
		symbol->address = _elfcalls->dlsym_fatal(lib_handle, symbol->name);
	}
	return symbol->address;
}

__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_common\n___elf_lazy_common:\n\tldr x17, [x16]\n\tcbz x17, 1f\n\tbr x17\n1:\tstp x29, x30, [sp, #-16]!\n\tmov x29, sp\n\tsub sp, sp, #208\n\tstp x0, x1, [sp]\n\tstp x2, x3, [sp, #16]\n\tstp x4, x5, [sp, #32]\n\tstp x6, x7, [sp, #48]\n\tstp x8, xzr, [sp, #64]\n\tstp q0, q1, [sp, #80]\n\tstp q2, q3, [sp, #112]\n\tstp q4, q5, [sp, #144]\n\tstp q6, q7, [sp, #176]\n\tmov x0, x16\n\tbl ___elf_lazy_resolve\n\tmov x17, x0\n\tldp x0, x1, [sp]\n\tldp x2, x3, [sp, #16]\n\tldp x4, x5, [sp, #32]\n\tldp x6, x7, [sp, #48]\n\tldr x8, [sp, #64]\n\tldp q0, q1, [sp, #80]\n\tldp q2, q3, [sp, #112]\n\tldp q4, q5, [sp, #144]\n\tldp q6, q7, [sp, #176]\n\tmov sp, x29\n\tldp x29, x30, [sp], #16\n\tbr x17\n");
#endif

#if defined(__ppc__)
struct lazy_symbol { void* address; const char* name; };

__attribute__((visibility("hidden"), used))
void* __elf_lazy_resolve(struct lazy_symbol* symbol) {
	if (!symbol->address) {
		open_library();
		symbol->address = _elfcalls->dlsym_fatal(lib_handle, symbol->name);
	}
	return symbol->address;
}

__asm__(".text\n.align 2\n.private_extern ___elf_lazy_common\n___elf_lazy_common:\n\tlwz r12, 0(r11)\n\tcmpwi r12, 0\n\tbeq Lelf_lazy_resolve\n\tmtctr r12\n\tbctr\nLelf_lazy_resolve:\n\tmflr r0\n\tstw r0, 8(r1)\n\tstwu r1, -192(r1)\n\tstw r3, 56(r1)\n\tstw r4, 60(r1)\n\tstw r5, 64(r1)\n\tstw r6, 68(r1)\n\tstw r7, 72(r1)\n\tstw r8, 76(r1)\n\tstw r9, 80(r1)\n\tstw r10, 84(r1)\n\tstfd f1, 88(r1)\n\tstfd f2, 96(r1)\n\tstfd f3, 104(r1)\n\tstfd f4, 112(r1)\n\tstfd f5, 120(r1)\n\tstfd f6, 128(r1)\n\tstfd f7, 136(r1)\n\tstfd f8, 144(r1)\n\tstfd f9, 152(r1)\n\tstfd f10, 160(r1)\n\tstfd f11, 168(r1)\n\tstfd f12, 176(r1)\n\tstfd f13, 184(r1)\n\tmr r3, r11\n\tbl ___elf_lazy_resolve\n\tmr r12, r3\n\tlwz r3, 56(r1)\n\tlwz r4, 60(r1)\n\tlwz r5, 64(r1)\n\tlwz r6, 68(r1)\n\tlwz r7, 72(r1)\n\tlwz r8, 76(r1)\n\tlwz r9, 80(r1)\n\tlwz r10, 84(r1)\n\tlfd f1, 88(r1)\n\tlfd f2, 96(r1)\n\tlfd f3, 104(r1)\n\tlfd f4, 112(r1)\n\tlfd f5, 120(r1)\n\tlfd f6, 128(r1)\n\tlfd f7, 136(r1)\n\tlfd f8, 144(r1)\n\tlfd f9, 152(r1)\n\tlfd f10, 160(r1)\n\tlfd f11, 168(r1)\n\tlfd f12, 176(r1)\n\tlfd f13, 184(r1)\n\taddi r1, r1, 192\n\tlwz r0, 8(r1)\n\tmtlr r0\n\tmtctr r12\n\tbctr\n");
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglBindAPI = { 0, "eglBindAPI" };
extern void __elf_lazy_eglBindAPI(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglBindAPI\n___elf_lazy_eglBindAPI:\n\tadrp x16, ___elf_lazy_symbol_eglBindAPI@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglBindAPI@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglBindAPI = { 0, "eglBindAPI" };
__asm__(".text\n.align 2\n.globl _eglBindAPI\n_eglBindAPI:\n\tmflr r0\n\tbcl 20, 31, LeglBindAPI$pb\nLeglBindAPI$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglBindAPI-LeglBindAPI$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglBindAPI-LeglBindAPI$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglBindAPI() {
	__asm__(".symbol_resolver _eglBindAPI");
#if defined(__arm64__)
	return __elf_lazy_eglBindAPI;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglBindAPI");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglBindTexImage = { 0, "eglBindTexImage" };
extern void __elf_lazy_eglBindTexImage(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglBindTexImage\n___elf_lazy_eglBindTexImage:\n\tadrp x16, ___elf_lazy_symbol_eglBindTexImage@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglBindTexImage@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglBindTexImage = { 0, "eglBindTexImage" };
__asm__(".text\n.align 2\n.globl _eglBindTexImage\n_eglBindTexImage:\n\tmflr r0\n\tbcl 20, 31, LeglBindTexImage$pb\nLeglBindTexImage$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglBindTexImage-LeglBindTexImage$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglBindTexImage-LeglBindTexImage$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglBindTexImage() {
	__asm__(".symbol_resolver _eglBindTexImage");
#if defined(__arm64__)
	return __elf_lazy_eglBindTexImage;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglBindTexImage");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglChooseConfig = { 0, "eglChooseConfig" };
extern void __elf_lazy_eglChooseConfig(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglChooseConfig\n___elf_lazy_eglChooseConfig:\n\tadrp x16, ___elf_lazy_symbol_eglChooseConfig@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglChooseConfig@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglChooseConfig = { 0, "eglChooseConfig" };
__asm__(".text\n.align 2\n.globl _eglChooseConfig\n_eglChooseConfig:\n\tmflr r0\n\tbcl 20, 31, LeglChooseConfig$pb\nLeglChooseConfig$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglChooseConfig-LeglChooseConfig$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglChooseConfig-LeglChooseConfig$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglChooseConfig() {
	__asm__(".symbol_resolver _eglChooseConfig");
#if defined(__arm64__)
	return __elf_lazy_eglChooseConfig;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglChooseConfig");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglClientWaitSync = { 0, "eglClientWaitSync" };
extern void __elf_lazy_eglClientWaitSync(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglClientWaitSync\n___elf_lazy_eglClientWaitSync:\n\tadrp x16, ___elf_lazy_symbol_eglClientWaitSync@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglClientWaitSync@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglClientWaitSync = { 0, "eglClientWaitSync" };
__asm__(".text\n.align 2\n.globl _eglClientWaitSync\n_eglClientWaitSync:\n\tmflr r0\n\tbcl 20, 31, LeglClientWaitSync$pb\nLeglClientWaitSync$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglClientWaitSync-LeglClientWaitSync$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglClientWaitSync-LeglClientWaitSync$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglClientWaitSync() {
	__asm__(".symbol_resolver _eglClientWaitSync");
#if defined(__arm64__)
	return __elf_lazy_eglClientWaitSync;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglClientWaitSync");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCopyBuffers = { 0, "eglCopyBuffers" };
extern void __elf_lazy_eglCopyBuffers(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglCopyBuffers\n___elf_lazy_eglCopyBuffers:\n\tadrp x16, ___elf_lazy_symbol_eglCopyBuffers@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglCopyBuffers@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCopyBuffers = { 0, "eglCopyBuffers" };
__asm__(".text\n.align 2\n.globl _eglCopyBuffers\n_eglCopyBuffers:\n\tmflr r0\n\tbcl 20, 31, LeglCopyBuffers$pb\nLeglCopyBuffers$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglCopyBuffers-LeglCopyBuffers$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglCopyBuffers-LeglCopyBuffers$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglCopyBuffers() {
	__asm__(".symbol_resolver _eglCopyBuffers");
#if defined(__arm64__)
	return __elf_lazy_eglCopyBuffers;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglCopyBuffers");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreateContext = { 0, "eglCreateContext" };
extern void __elf_lazy_eglCreateContext(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglCreateContext\n___elf_lazy_eglCreateContext:\n\tadrp x16, ___elf_lazy_symbol_eglCreateContext@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglCreateContext@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreateContext = { 0, "eglCreateContext" };
__asm__(".text\n.align 2\n.globl _eglCreateContext\n_eglCreateContext:\n\tmflr r0\n\tbcl 20, 31, LeglCreateContext$pb\nLeglCreateContext$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglCreateContext-LeglCreateContext$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglCreateContext-LeglCreateContext$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglCreateContext() {
	__asm__(".symbol_resolver _eglCreateContext");
#if defined(__arm64__)
	return __elf_lazy_eglCreateContext;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglCreateContext");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreateImage = { 0, "eglCreateImage" };
extern void __elf_lazy_eglCreateImage(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglCreateImage\n___elf_lazy_eglCreateImage:\n\tadrp x16, ___elf_lazy_symbol_eglCreateImage@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglCreateImage@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreateImage = { 0, "eglCreateImage" };
__asm__(".text\n.align 2\n.globl _eglCreateImage\n_eglCreateImage:\n\tmflr r0\n\tbcl 20, 31, LeglCreateImage$pb\nLeglCreateImage$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglCreateImage-LeglCreateImage$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglCreateImage-LeglCreateImage$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglCreateImage() {
	__asm__(".symbol_resolver _eglCreateImage");
#if defined(__arm64__)
	return __elf_lazy_eglCreateImage;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglCreateImage");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreatePbufferFromClientBuffer = { 0, "eglCreatePbufferFromClientBuffer" };
extern void __elf_lazy_eglCreatePbufferFromClientBuffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglCreatePbufferFromClientBuffer\n___elf_lazy_eglCreatePbufferFromClientBuffer:\n\tadrp x16, ___elf_lazy_symbol_eglCreatePbufferFromClientBuffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglCreatePbufferFromClientBuffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreatePbufferFromClientBuffer = { 0, "eglCreatePbufferFromClientBuffer" };
__asm__(".text\n.align 2\n.globl _eglCreatePbufferFromClientBuffer\n_eglCreatePbufferFromClientBuffer:\n\tmflr r0\n\tbcl 20, 31, LeglCreatePbufferFromClientBuffer$pb\nLeglCreatePbufferFromClientBuffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglCreatePbufferFromClientBuffer-LeglCreatePbufferFromClientBuffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglCreatePbufferFromClientBuffer-LeglCreatePbufferFromClientBuffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglCreatePbufferFromClientBuffer() {
	__asm__(".symbol_resolver _eglCreatePbufferFromClientBuffer");
#if defined(__arm64__)
	return __elf_lazy_eglCreatePbufferFromClientBuffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglCreatePbufferFromClientBuffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreatePbufferSurface = { 0, "eglCreatePbufferSurface" };
extern void __elf_lazy_eglCreatePbufferSurface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglCreatePbufferSurface\n___elf_lazy_eglCreatePbufferSurface:\n\tadrp x16, ___elf_lazy_symbol_eglCreatePbufferSurface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglCreatePbufferSurface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreatePbufferSurface = { 0, "eglCreatePbufferSurface" };
__asm__(".text\n.align 2\n.globl _eglCreatePbufferSurface\n_eglCreatePbufferSurface:\n\tmflr r0\n\tbcl 20, 31, LeglCreatePbufferSurface$pb\nLeglCreatePbufferSurface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglCreatePbufferSurface-LeglCreatePbufferSurface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglCreatePbufferSurface-LeglCreatePbufferSurface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglCreatePbufferSurface() {
	__asm__(".symbol_resolver _eglCreatePbufferSurface");
#if defined(__arm64__)
	return __elf_lazy_eglCreatePbufferSurface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglCreatePbufferSurface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreatePixmapSurface = { 0, "eglCreatePixmapSurface" };
extern void __elf_lazy_eglCreatePixmapSurface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglCreatePixmapSurface\n___elf_lazy_eglCreatePixmapSurface:\n\tadrp x16, ___elf_lazy_symbol_eglCreatePixmapSurface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglCreatePixmapSurface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreatePixmapSurface = { 0, "eglCreatePixmapSurface" };
__asm__(".text\n.align 2\n.globl _eglCreatePixmapSurface\n_eglCreatePixmapSurface:\n\tmflr r0\n\tbcl 20, 31, LeglCreatePixmapSurface$pb\nLeglCreatePixmapSurface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglCreatePixmapSurface-LeglCreatePixmapSurface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglCreatePixmapSurface-LeglCreatePixmapSurface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglCreatePixmapSurface() {
	__asm__(".symbol_resolver _eglCreatePixmapSurface");
#if defined(__arm64__)
	return __elf_lazy_eglCreatePixmapSurface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglCreatePixmapSurface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreatePlatformPixmapSurface = { 0, "eglCreatePlatformPixmapSurface" };
extern void __elf_lazy_eglCreatePlatformPixmapSurface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglCreatePlatformPixmapSurface\n___elf_lazy_eglCreatePlatformPixmapSurface:\n\tadrp x16, ___elf_lazy_symbol_eglCreatePlatformPixmapSurface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglCreatePlatformPixmapSurface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreatePlatformPixmapSurface = { 0, "eglCreatePlatformPixmapSurface" };
__asm__(".text\n.align 2\n.globl _eglCreatePlatformPixmapSurface\n_eglCreatePlatformPixmapSurface:\n\tmflr r0\n\tbcl 20, 31, LeglCreatePlatformPixmapSurface$pb\nLeglCreatePlatformPixmapSurface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglCreatePlatformPixmapSurface-LeglCreatePlatformPixmapSurface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglCreatePlatformPixmapSurface-LeglCreatePlatformPixmapSurface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglCreatePlatformPixmapSurface() {
	__asm__(".symbol_resolver _eglCreatePlatformPixmapSurface");
#if defined(__arm64__)
	return __elf_lazy_eglCreatePlatformPixmapSurface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglCreatePlatformPixmapSurface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreatePlatformWindowSurface = { 0, "eglCreatePlatformWindowSurface" };
extern void __elf_lazy_eglCreatePlatformWindowSurface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglCreatePlatformWindowSurface\n___elf_lazy_eglCreatePlatformWindowSurface:\n\tadrp x16, ___elf_lazy_symbol_eglCreatePlatformWindowSurface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglCreatePlatformWindowSurface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreatePlatformWindowSurface = { 0, "eglCreatePlatformWindowSurface" };
__asm__(".text\n.align 2\n.globl _eglCreatePlatformWindowSurface\n_eglCreatePlatformWindowSurface:\n\tmflr r0\n\tbcl 20, 31, LeglCreatePlatformWindowSurface$pb\nLeglCreatePlatformWindowSurface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglCreatePlatformWindowSurface-LeglCreatePlatformWindowSurface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglCreatePlatformWindowSurface-LeglCreatePlatformWindowSurface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglCreatePlatformWindowSurface() {
	__asm__(".symbol_resolver _eglCreatePlatformWindowSurface");
#if defined(__arm64__)
	return __elf_lazy_eglCreatePlatformWindowSurface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglCreatePlatformWindowSurface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreateSync = { 0, "eglCreateSync" };
extern void __elf_lazy_eglCreateSync(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglCreateSync\n___elf_lazy_eglCreateSync:\n\tadrp x16, ___elf_lazy_symbol_eglCreateSync@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglCreateSync@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreateSync = { 0, "eglCreateSync" };
__asm__(".text\n.align 2\n.globl _eglCreateSync\n_eglCreateSync:\n\tmflr r0\n\tbcl 20, 31, LeglCreateSync$pb\nLeglCreateSync$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglCreateSync-LeglCreateSync$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglCreateSync-LeglCreateSync$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglCreateSync() {
	__asm__(".symbol_resolver _eglCreateSync");
#if defined(__arm64__)
	return __elf_lazy_eglCreateSync;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglCreateSync");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreateWindowSurface = { 0, "eglCreateWindowSurface" };
extern void __elf_lazy_eglCreateWindowSurface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglCreateWindowSurface\n___elf_lazy_eglCreateWindowSurface:\n\tadrp x16, ___elf_lazy_symbol_eglCreateWindowSurface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglCreateWindowSurface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglCreateWindowSurface = { 0, "eglCreateWindowSurface" };
__asm__(".text\n.align 2\n.globl _eglCreateWindowSurface\n_eglCreateWindowSurface:\n\tmflr r0\n\tbcl 20, 31, LeglCreateWindowSurface$pb\nLeglCreateWindowSurface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglCreateWindowSurface-LeglCreateWindowSurface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglCreateWindowSurface-LeglCreateWindowSurface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglCreateWindowSurface() {
	__asm__(".symbol_resolver _eglCreateWindowSurface");
#if defined(__arm64__)
	return __elf_lazy_eglCreateWindowSurface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglCreateWindowSurface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglDestroyContext = { 0, "eglDestroyContext" };
extern void __elf_lazy_eglDestroyContext(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglDestroyContext\n___elf_lazy_eglDestroyContext:\n\tadrp x16, ___elf_lazy_symbol_eglDestroyContext@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglDestroyContext@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglDestroyContext = { 0, "eglDestroyContext" };
__asm__(".text\n.align 2\n.globl _eglDestroyContext\n_eglDestroyContext:\n\tmflr r0\n\tbcl 20, 31, LeglDestroyContext$pb\nLeglDestroyContext$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglDestroyContext-LeglDestroyContext$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglDestroyContext-LeglDestroyContext$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglDestroyContext() {
	__asm__(".symbol_resolver _eglDestroyContext");
#if defined(__arm64__)
	return __elf_lazy_eglDestroyContext;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglDestroyContext");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglDestroyImage = { 0, "eglDestroyImage" };
extern void __elf_lazy_eglDestroyImage(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglDestroyImage\n___elf_lazy_eglDestroyImage:\n\tadrp x16, ___elf_lazy_symbol_eglDestroyImage@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglDestroyImage@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglDestroyImage = { 0, "eglDestroyImage" };
__asm__(".text\n.align 2\n.globl _eglDestroyImage\n_eglDestroyImage:\n\tmflr r0\n\tbcl 20, 31, LeglDestroyImage$pb\nLeglDestroyImage$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglDestroyImage-LeglDestroyImage$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglDestroyImage-LeglDestroyImage$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglDestroyImage() {
	__asm__(".symbol_resolver _eglDestroyImage");
#if defined(__arm64__)
	return __elf_lazy_eglDestroyImage;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglDestroyImage");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglDestroySurface = { 0, "eglDestroySurface" };
extern void __elf_lazy_eglDestroySurface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglDestroySurface\n___elf_lazy_eglDestroySurface:\n\tadrp x16, ___elf_lazy_symbol_eglDestroySurface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglDestroySurface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglDestroySurface = { 0, "eglDestroySurface" };
__asm__(".text\n.align 2\n.globl _eglDestroySurface\n_eglDestroySurface:\n\tmflr r0\n\tbcl 20, 31, LeglDestroySurface$pb\nLeglDestroySurface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglDestroySurface-LeglDestroySurface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglDestroySurface-LeglDestroySurface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglDestroySurface() {
	__asm__(".symbol_resolver _eglDestroySurface");
#if defined(__arm64__)
	return __elf_lazy_eglDestroySurface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglDestroySurface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglDestroySync = { 0, "eglDestroySync" };
extern void __elf_lazy_eglDestroySync(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglDestroySync\n___elf_lazy_eglDestroySync:\n\tadrp x16, ___elf_lazy_symbol_eglDestroySync@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglDestroySync@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglDestroySync = { 0, "eglDestroySync" };
__asm__(".text\n.align 2\n.globl _eglDestroySync\n_eglDestroySync:\n\tmflr r0\n\tbcl 20, 31, LeglDestroySync$pb\nLeglDestroySync$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglDestroySync-LeglDestroySync$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglDestroySync-LeglDestroySync$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglDestroySync() {
	__asm__(".symbol_resolver _eglDestroySync");
#if defined(__arm64__)
	return __elf_lazy_eglDestroySync;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglDestroySync");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetConfigAttrib = { 0, "eglGetConfigAttrib" };
extern void __elf_lazy_eglGetConfigAttrib(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglGetConfigAttrib\n___elf_lazy_eglGetConfigAttrib:\n\tadrp x16, ___elf_lazy_symbol_eglGetConfigAttrib@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglGetConfigAttrib@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetConfigAttrib = { 0, "eglGetConfigAttrib" };
__asm__(".text\n.align 2\n.globl _eglGetConfigAttrib\n_eglGetConfigAttrib:\n\tmflr r0\n\tbcl 20, 31, LeglGetConfigAttrib$pb\nLeglGetConfigAttrib$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglGetConfigAttrib-LeglGetConfigAttrib$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglGetConfigAttrib-LeglGetConfigAttrib$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglGetConfigAttrib() {
	__asm__(".symbol_resolver _eglGetConfigAttrib");
#if defined(__arm64__)
	return __elf_lazy_eglGetConfigAttrib;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglGetConfigAttrib");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetConfigs = { 0, "eglGetConfigs" };
extern void __elf_lazy_eglGetConfigs(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglGetConfigs\n___elf_lazy_eglGetConfigs:\n\tadrp x16, ___elf_lazy_symbol_eglGetConfigs@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglGetConfigs@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetConfigs = { 0, "eglGetConfigs" };
__asm__(".text\n.align 2\n.globl _eglGetConfigs\n_eglGetConfigs:\n\tmflr r0\n\tbcl 20, 31, LeglGetConfigs$pb\nLeglGetConfigs$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglGetConfigs-LeglGetConfigs$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglGetConfigs-LeglGetConfigs$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglGetConfigs() {
	__asm__(".symbol_resolver _eglGetConfigs");
#if defined(__arm64__)
	return __elf_lazy_eglGetConfigs;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglGetConfigs");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetCurrentContext = { 0, "eglGetCurrentContext" };
extern void __elf_lazy_eglGetCurrentContext(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglGetCurrentContext\n___elf_lazy_eglGetCurrentContext:\n\tadrp x16, ___elf_lazy_symbol_eglGetCurrentContext@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglGetCurrentContext@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetCurrentContext = { 0, "eglGetCurrentContext" };
__asm__(".text\n.align 2\n.globl _eglGetCurrentContext\n_eglGetCurrentContext:\n\tmflr r0\n\tbcl 20, 31, LeglGetCurrentContext$pb\nLeglGetCurrentContext$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglGetCurrentContext-LeglGetCurrentContext$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglGetCurrentContext-LeglGetCurrentContext$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglGetCurrentContext() {
	__asm__(".symbol_resolver _eglGetCurrentContext");
#if defined(__arm64__)
	return __elf_lazy_eglGetCurrentContext;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglGetCurrentContext");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetCurrentDisplay = { 0, "eglGetCurrentDisplay" };
extern void __elf_lazy_eglGetCurrentDisplay(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglGetCurrentDisplay\n___elf_lazy_eglGetCurrentDisplay:\n\tadrp x16, ___elf_lazy_symbol_eglGetCurrentDisplay@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglGetCurrentDisplay@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetCurrentDisplay = { 0, "eglGetCurrentDisplay" };
__asm__(".text\n.align 2\n.globl _eglGetCurrentDisplay\n_eglGetCurrentDisplay:\n\tmflr r0\n\tbcl 20, 31, LeglGetCurrentDisplay$pb\nLeglGetCurrentDisplay$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglGetCurrentDisplay-LeglGetCurrentDisplay$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglGetCurrentDisplay-LeglGetCurrentDisplay$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglGetCurrentDisplay() {
	__asm__(".symbol_resolver _eglGetCurrentDisplay");
#if defined(__arm64__)
	return __elf_lazy_eglGetCurrentDisplay;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglGetCurrentDisplay");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetCurrentSurface = { 0, "eglGetCurrentSurface" };
extern void __elf_lazy_eglGetCurrentSurface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglGetCurrentSurface\n___elf_lazy_eglGetCurrentSurface:\n\tadrp x16, ___elf_lazy_symbol_eglGetCurrentSurface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglGetCurrentSurface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetCurrentSurface = { 0, "eglGetCurrentSurface" };
__asm__(".text\n.align 2\n.globl _eglGetCurrentSurface\n_eglGetCurrentSurface:\n\tmflr r0\n\tbcl 20, 31, LeglGetCurrentSurface$pb\nLeglGetCurrentSurface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglGetCurrentSurface-LeglGetCurrentSurface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglGetCurrentSurface-LeglGetCurrentSurface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglGetCurrentSurface() {
	__asm__(".symbol_resolver _eglGetCurrentSurface");
#if defined(__arm64__)
	return __elf_lazy_eglGetCurrentSurface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglGetCurrentSurface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetDisplay = { 0, "eglGetDisplay" };
extern void __elf_lazy_eglGetDisplay(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglGetDisplay\n___elf_lazy_eglGetDisplay:\n\tadrp x16, ___elf_lazy_symbol_eglGetDisplay@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglGetDisplay@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetDisplay = { 0, "eglGetDisplay" };
__asm__(".text\n.align 2\n.globl _eglGetDisplay\n_eglGetDisplay:\n\tmflr r0\n\tbcl 20, 31, LeglGetDisplay$pb\nLeglGetDisplay$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglGetDisplay-LeglGetDisplay$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglGetDisplay-LeglGetDisplay$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglGetDisplay() {
	__asm__(".symbol_resolver _eglGetDisplay");
#if defined(__arm64__)
	return __elf_lazy_eglGetDisplay;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglGetDisplay");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetError = { 0, "eglGetError" };
extern void __elf_lazy_eglGetError(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglGetError\n___elf_lazy_eglGetError:\n\tadrp x16, ___elf_lazy_symbol_eglGetError@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglGetError@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetError = { 0, "eglGetError" };
__asm__(".text\n.align 2\n.globl _eglGetError\n_eglGetError:\n\tmflr r0\n\tbcl 20, 31, LeglGetError$pb\nLeglGetError$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglGetError-LeglGetError$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglGetError-LeglGetError$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglGetError() {
	__asm__(".symbol_resolver _eglGetError");
#if defined(__arm64__)
	return __elf_lazy_eglGetError;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglGetError");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetPlatformDisplay = { 0, "eglGetPlatformDisplay" };
extern void __elf_lazy_eglGetPlatformDisplay(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglGetPlatformDisplay\n___elf_lazy_eglGetPlatformDisplay:\n\tadrp x16, ___elf_lazy_symbol_eglGetPlatformDisplay@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglGetPlatformDisplay@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetPlatformDisplay = { 0, "eglGetPlatformDisplay" };
__asm__(".text\n.align 2\n.globl _eglGetPlatformDisplay\n_eglGetPlatformDisplay:\n\tmflr r0\n\tbcl 20, 31, LeglGetPlatformDisplay$pb\nLeglGetPlatformDisplay$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglGetPlatformDisplay-LeglGetPlatformDisplay$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglGetPlatformDisplay-LeglGetPlatformDisplay$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglGetPlatformDisplay() {
	__asm__(".symbol_resolver _eglGetPlatformDisplay");
#if defined(__arm64__)
	return __elf_lazy_eglGetPlatformDisplay;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglGetPlatformDisplay");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetProcAddress = { 0, "eglGetProcAddress" };
extern void __elf_lazy_eglGetProcAddress(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglGetProcAddress\n___elf_lazy_eglGetProcAddress:\n\tadrp x16, ___elf_lazy_symbol_eglGetProcAddress@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglGetProcAddress@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetProcAddress = { 0, "eglGetProcAddress" };
__asm__(".text\n.align 2\n.globl _eglGetProcAddress\n_eglGetProcAddress:\n\tmflr r0\n\tbcl 20, 31, LeglGetProcAddress$pb\nLeglGetProcAddress$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglGetProcAddress-LeglGetProcAddress$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglGetProcAddress-LeglGetProcAddress$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglGetProcAddress() {
	__asm__(".symbol_resolver _eglGetProcAddress");
#if defined(__arm64__)
	return __elf_lazy_eglGetProcAddress;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglGetProcAddress");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetSyncAttrib = { 0, "eglGetSyncAttrib" };
extern void __elf_lazy_eglGetSyncAttrib(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglGetSyncAttrib\n___elf_lazy_eglGetSyncAttrib:\n\tadrp x16, ___elf_lazy_symbol_eglGetSyncAttrib@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglGetSyncAttrib@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglGetSyncAttrib = { 0, "eglGetSyncAttrib" };
__asm__(".text\n.align 2\n.globl _eglGetSyncAttrib\n_eglGetSyncAttrib:\n\tmflr r0\n\tbcl 20, 31, LeglGetSyncAttrib$pb\nLeglGetSyncAttrib$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglGetSyncAttrib-LeglGetSyncAttrib$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglGetSyncAttrib-LeglGetSyncAttrib$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglGetSyncAttrib() {
	__asm__(".symbol_resolver _eglGetSyncAttrib");
#if defined(__arm64__)
	return __elf_lazy_eglGetSyncAttrib;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglGetSyncAttrib");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglInitialize = { 0, "eglInitialize" };
extern void __elf_lazy_eglInitialize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglInitialize\n___elf_lazy_eglInitialize:\n\tadrp x16, ___elf_lazy_symbol_eglInitialize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglInitialize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglInitialize = { 0, "eglInitialize" };
__asm__(".text\n.align 2\n.globl _eglInitialize\n_eglInitialize:\n\tmflr r0\n\tbcl 20, 31, LeglInitialize$pb\nLeglInitialize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglInitialize-LeglInitialize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglInitialize-LeglInitialize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglInitialize() {
	__asm__(".symbol_resolver _eglInitialize");
#if defined(__arm64__)
	return __elf_lazy_eglInitialize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglInitialize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglMakeCurrent = { 0, "eglMakeCurrent" };
extern void __elf_lazy_eglMakeCurrent(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglMakeCurrent\n___elf_lazy_eglMakeCurrent:\n\tadrp x16, ___elf_lazy_symbol_eglMakeCurrent@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglMakeCurrent@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglMakeCurrent = { 0, "eglMakeCurrent" };
__asm__(".text\n.align 2\n.globl _eglMakeCurrent\n_eglMakeCurrent:\n\tmflr r0\n\tbcl 20, 31, LeglMakeCurrent$pb\nLeglMakeCurrent$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglMakeCurrent-LeglMakeCurrent$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglMakeCurrent-LeglMakeCurrent$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglMakeCurrent() {
	__asm__(".symbol_resolver _eglMakeCurrent");
#if defined(__arm64__)
	return __elf_lazy_eglMakeCurrent;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglMakeCurrent");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglQueryAPI = { 0, "eglQueryAPI" };
extern void __elf_lazy_eglQueryAPI(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglQueryAPI\n___elf_lazy_eglQueryAPI:\n\tadrp x16, ___elf_lazy_symbol_eglQueryAPI@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglQueryAPI@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglQueryAPI = { 0, "eglQueryAPI" };
__asm__(".text\n.align 2\n.globl _eglQueryAPI\n_eglQueryAPI:\n\tmflr r0\n\tbcl 20, 31, LeglQueryAPI$pb\nLeglQueryAPI$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglQueryAPI-LeglQueryAPI$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglQueryAPI-LeglQueryAPI$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglQueryAPI() {
	__asm__(".symbol_resolver _eglQueryAPI");
#if defined(__arm64__)
	return __elf_lazy_eglQueryAPI;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglQueryAPI");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglQueryContext = { 0, "eglQueryContext" };
extern void __elf_lazy_eglQueryContext(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglQueryContext\n___elf_lazy_eglQueryContext:\n\tadrp x16, ___elf_lazy_symbol_eglQueryContext@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglQueryContext@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglQueryContext = { 0, "eglQueryContext" };
__asm__(".text\n.align 2\n.globl _eglQueryContext\n_eglQueryContext:\n\tmflr r0\n\tbcl 20, 31, LeglQueryContext$pb\nLeglQueryContext$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglQueryContext-LeglQueryContext$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglQueryContext-LeglQueryContext$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglQueryContext() {
	__asm__(".symbol_resolver _eglQueryContext");
#if defined(__arm64__)
	return __elf_lazy_eglQueryContext;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglQueryContext");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglQueryString = { 0, "eglQueryString" };
extern void __elf_lazy_eglQueryString(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglQueryString\n___elf_lazy_eglQueryString:\n\tadrp x16, ___elf_lazy_symbol_eglQueryString@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglQueryString@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglQueryString = { 0, "eglQueryString" };
__asm__(".text\n.align 2\n.globl _eglQueryString\n_eglQueryString:\n\tmflr r0\n\tbcl 20, 31, LeglQueryString$pb\nLeglQueryString$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglQueryString-LeglQueryString$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglQueryString-LeglQueryString$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglQueryString() {
	__asm__(".symbol_resolver _eglQueryString");
#if defined(__arm64__)
	return __elf_lazy_eglQueryString;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglQueryString");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglQuerySurface = { 0, "eglQuerySurface" };
extern void __elf_lazy_eglQuerySurface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglQuerySurface\n___elf_lazy_eglQuerySurface:\n\tadrp x16, ___elf_lazy_symbol_eglQuerySurface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglQuerySurface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglQuerySurface = { 0, "eglQuerySurface" };
__asm__(".text\n.align 2\n.globl _eglQuerySurface\n_eglQuerySurface:\n\tmflr r0\n\tbcl 20, 31, LeglQuerySurface$pb\nLeglQuerySurface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglQuerySurface-LeglQuerySurface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglQuerySurface-LeglQuerySurface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglQuerySurface() {
	__asm__(".symbol_resolver _eglQuerySurface");
#if defined(__arm64__)
	return __elf_lazy_eglQuerySurface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglQuerySurface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglReleaseTexImage = { 0, "eglReleaseTexImage" };
extern void __elf_lazy_eglReleaseTexImage(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglReleaseTexImage\n___elf_lazy_eglReleaseTexImage:\n\tadrp x16, ___elf_lazy_symbol_eglReleaseTexImage@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglReleaseTexImage@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglReleaseTexImage = { 0, "eglReleaseTexImage" };
__asm__(".text\n.align 2\n.globl _eglReleaseTexImage\n_eglReleaseTexImage:\n\tmflr r0\n\tbcl 20, 31, LeglReleaseTexImage$pb\nLeglReleaseTexImage$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglReleaseTexImage-LeglReleaseTexImage$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglReleaseTexImage-LeglReleaseTexImage$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglReleaseTexImage() {
	__asm__(".symbol_resolver _eglReleaseTexImage");
#if defined(__arm64__)
	return __elf_lazy_eglReleaseTexImage;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglReleaseTexImage");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglReleaseThread = { 0, "eglReleaseThread" };
extern void __elf_lazy_eglReleaseThread(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglReleaseThread\n___elf_lazy_eglReleaseThread:\n\tadrp x16, ___elf_lazy_symbol_eglReleaseThread@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglReleaseThread@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglReleaseThread = { 0, "eglReleaseThread" };
__asm__(".text\n.align 2\n.globl _eglReleaseThread\n_eglReleaseThread:\n\tmflr r0\n\tbcl 20, 31, LeglReleaseThread$pb\nLeglReleaseThread$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglReleaseThread-LeglReleaseThread$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglReleaseThread-LeglReleaseThread$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglReleaseThread() {
	__asm__(".symbol_resolver _eglReleaseThread");
#if defined(__arm64__)
	return __elf_lazy_eglReleaseThread;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglReleaseThread");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglSurfaceAttrib = { 0, "eglSurfaceAttrib" };
extern void __elf_lazy_eglSurfaceAttrib(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglSurfaceAttrib\n___elf_lazy_eglSurfaceAttrib:\n\tadrp x16, ___elf_lazy_symbol_eglSurfaceAttrib@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglSurfaceAttrib@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglSurfaceAttrib = { 0, "eglSurfaceAttrib" };
__asm__(".text\n.align 2\n.globl _eglSurfaceAttrib\n_eglSurfaceAttrib:\n\tmflr r0\n\tbcl 20, 31, LeglSurfaceAttrib$pb\nLeglSurfaceAttrib$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglSurfaceAttrib-LeglSurfaceAttrib$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglSurfaceAttrib-LeglSurfaceAttrib$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglSurfaceAttrib() {
	__asm__(".symbol_resolver _eglSurfaceAttrib");
#if defined(__arm64__)
	return __elf_lazy_eglSurfaceAttrib;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglSurfaceAttrib");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglSwapBuffers = { 0, "eglSwapBuffers" };
extern void __elf_lazy_eglSwapBuffers(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglSwapBuffers\n___elf_lazy_eglSwapBuffers:\n\tadrp x16, ___elf_lazy_symbol_eglSwapBuffers@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglSwapBuffers@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglSwapBuffers = { 0, "eglSwapBuffers" };
__asm__(".text\n.align 2\n.globl _eglSwapBuffers\n_eglSwapBuffers:\n\tmflr r0\n\tbcl 20, 31, LeglSwapBuffers$pb\nLeglSwapBuffers$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglSwapBuffers-LeglSwapBuffers$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglSwapBuffers-LeglSwapBuffers$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglSwapBuffers() {
	__asm__(".symbol_resolver _eglSwapBuffers");
#if defined(__arm64__)
	return __elf_lazy_eglSwapBuffers;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglSwapBuffers");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglSwapInterval = { 0, "eglSwapInterval" };
extern void __elf_lazy_eglSwapInterval(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglSwapInterval\n___elf_lazy_eglSwapInterval:\n\tadrp x16, ___elf_lazy_symbol_eglSwapInterval@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglSwapInterval@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglSwapInterval = { 0, "eglSwapInterval" };
__asm__(".text\n.align 2\n.globl _eglSwapInterval\n_eglSwapInterval:\n\tmflr r0\n\tbcl 20, 31, LeglSwapInterval$pb\nLeglSwapInterval$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglSwapInterval-LeglSwapInterval$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglSwapInterval-LeglSwapInterval$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglSwapInterval() {
	__asm__(".symbol_resolver _eglSwapInterval");
#if defined(__arm64__)
	return __elf_lazy_eglSwapInterval;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglSwapInterval");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglTerminate = { 0, "eglTerminate" };
extern void __elf_lazy_eglTerminate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglTerminate\n___elf_lazy_eglTerminate:\n\tadrp x16, ___elf_lazy_symbol_eglTerminate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglTerminate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglTerminate = { 0, "eglTerminate" };
__asm__(".text\n.align 2\n.globl _eglTerminate\n_eglTerminate:\n\tmflr r0\n\tbcl 20, 31, LeglTerminate$pb\nLeglTerminate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglTerminate-LeglTerminate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglTerminate-LeglTerminate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglTerminate() {
	__asm__(".symbol_resolver _eglTerminate");
#if defined(__arm64__)
	return __elf_lazy_eglTerminate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglTerminate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglWaitClient = { 0, "eglWaitClient" };
extern void __elf_lazy_eglWaitClient(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglWaitClient\n___elf_lazy_eglWaitClient:\n\tadrp x16, ___elf_lazy_symbol_eglWaitClient@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglWaitClient@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglWaitClient = { 0, "eglWaitClient" };
__asm__(".text\n.align 2\n.globl _eglWaitClient\n_eglWaitClient:\n\tmflr r0\n\tbcl 20, 31, LeglWaitClient$pb\nLeglWaitClient$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglWaitClient-LeglWaitClient$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglWaitClient-LeglWaitClient$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglWaitClient() {
	__asm__(".symbol_resolver _eglWaitClient");
#if defined(__arm64__)
	return __elf_lazy_eglWaitClient;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglWaitClient");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglWaitGL = { 0, "eglWaitGL" };
extern void __elf_lazy_eglWaitGL(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglWaitGL\n___elf_lazy_eglWaitGL:\n\tadrp x16, ___elf_lazy_symbol_eglWaitGL@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglWaitGL@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglWaitGL = { 0, "eglWaitGL" };
__asm__(".text\n.align 2\n.globl _eglWaitGL\n_eglWaitGL:\n\tmflr r0\n\tbcl 20, 31, LeglWaitGL$pb\nLeglWaitGL$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglWaitGL-LeglWaitGL$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglWaitGL-LeglWaitGL$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglWaitGL() {
	__asm__(".symbol_resolver _eglWaitGL");
#if defined(__arm64__)
	return __elf_lazy_eglWaitGL;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglWaitGL");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglWaitNative = { 0, "eglWaitNative" };
extern void __elf_lazy_eglWaitNative(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglWaitNative\n___elf_lazy_eglWaitNative:\n\tadrp x16, ___elf_lazy_symbol_eglWaitNative@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglWaitNative@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglWaitNative = { 0, "eglWaitNative" };
__asm__(".text\n.align 2\n.globl _eglWaitNative\n_eglWaitNative:\n\tmflr r0\n\tbcl 20, 31, LeglWaitNative$pb\nLeglWaitNative$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglWaitNative-LeglWaitNative$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglWaitNative-LeglWaitNative$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglWaitNative() {
	__asm__(".symbol_resolver _eglWaitNative");
#if defined(__arm64__)
	return __elf_lazy_eglWaitNative;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglWaitNative");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglWaitSync = { 0, "eglWaitSync" };
extern void __elf_lazy_eglWaitSync(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_eglWaitSync\n___elf_lazy_eglWaitSync:\n\tadrp x16, ___elf_lazy_symbol_eglWaitSync@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_eglWaitSync@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_eglWaitSync = { 0, "eglWaitSync" };
__asm__(".text\n.align 2\n.globl _eglWaitSync\n_eglWaitSync:\n\tmflr r0\n\tbcl 20, 31, LeglWaitSync$pb\nLeglWaitSync$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_eglWaitSync-LeglWaitSync$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_eglWaitSync-LeglWaitSync$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* eglWaitSync() {
	__asm__(".symbol_resolver _eglWaitSync");
#if defined(__arm64__)
	return __elf_lazy_eglWaitSync;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "eglWaitSync");
}
#endif

asm(".section __TEXT,__elfname\n.private_extern ___elfname\n___elfname: .asciz \"libEGL.so.1\"");
