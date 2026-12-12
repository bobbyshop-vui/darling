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
struct lazy_symbol __elf_lazy_symbol_gluBeginCurve = { 0, "gluBeginCurve" };
extern void __elf_lazy_gluBeginCurve(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluBeginCurve\n___elf_lazy_gluBeginCurve:\n\tadrp x16, ___elf_lazy_symbol_gluBeginCurve@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluBeginCurve@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBeginCurve = { 0, "gluBeginCurve" };
__asm__(".text\n.align 2\n.globl _gluBeginCurve\n_gluBeginCurve:\n\tmflr r0\n\tbcl 20, 31, LgluBeginCurve$pb\nLgluBeginCurve$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluBeginCurve-LgluBeginCurve$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluBeginCurve-LgluBeginCurve$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluBeginCurve() {
	__asm__(".symbol_resolver _gluBeginCurve");
#if defined(__arm64__)
	return __elf_lazy_gluBeginCurve;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluBeginCurve");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBeginPolygon = { 0, "gluBeginPolygon" };
extern void __elf_lazy_gluBeginPolygon(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluBeginPolygon\n___elf_lazy_gluBeginPolygon:\n\tadrp x16, ___elf_lazy_symbol_gluBeginPolygon@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluBeginPolygon@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBeginPolygon = { 0, "gluBeginPolygon" };
__asm__(".text\n.align 2\n.globl _gluBeginPolygon\n_gluBeginPolygon:\n\tmflr r0\n\tbcl 20, 31, LgluBeginPolygon$pb\nLgluBeginPolygon$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluBeginPolygon-LgluBeginPolygon$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluBeginPolygon-LgluBeginPolygon$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluBeginPolygon() {
	__asm__(".symbol_resolver _gluBeginPolygon");
#if defined(__arm64__)
	return __elf_lazy_gluBeginPolygon;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluBeginPolygon");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBeginSurface = { 0, "gluBeginSurface" };
extern void __elf_lazy_gluBeginSurface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluBeginSurface\n___elf_lazy_gluBeginSurface:\n\tadrp x16, ___elf_lazy_symbol_gluBeginSurface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluBeginSurface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBeginSurface = { 0, "gluBeginSurface" };
__asm__(".text\n.align 2\n.globl _gluBeginSurface\n_gluBeginSurface:\n\tmflr r0\n\tbcl 20, 31, LgluBeginSurface$pb\nLgluBeginSurface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluBeginSurface-LgluBeginSurface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluBeginSurface-LgluBeginSurface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluBeginSurface() {
	__asm__(".symbol_resolver _gluBeginSurface");
#if defined(__arm64__)
	return __elf_lazy_gluBeginSurface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluBeginSurface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBeginTrim = { 0, "gluBeginTrim" };
extern void __elf_lazy_gluBeginTrim(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluBeginTrim\n___elf_lazy_gluBeginTrim:\n\tadrp x16, ___elf_lazy_symbol_gluBeginTrim@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluBeginTrim@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBeginTrim = { 0, "gluBeginTrim" };
__asm__(".text\n.align 2\n.globl _gluBeginTrim\n_gluBeginTrim:\n\tmflr r0\n\tbcl 20, 31, LgluBeginTrim$pb\nLgluBeginTrim$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluBeginTrim-LgluBeginTrim$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluBeginTrim-LgluBeginTrim$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluBeginTrim() {
	__asm__(".symbol_resolver _gluBeginTrim");
#if defined(__arm64__)
	return __elf_lazy_gluBeginTrim;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluBeginTrim");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBuild1DMipmapLevels = { 0, "gluBuild1DMipmapLevels" };
extern void __elf_lazy_gluBuild1DMipmapLevels(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluBuild1DMipmapLevels\n___elf_lazy_gluBuild1DMipmapLevels:\n\tadrp x16, ___elf_lazy_symbol_gluBuild1DMipmapLevels@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluBuild1DMipmapLevels@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBuild1DMipmapLevels = { 0, "gluBuild1DMipmapLevels" };
__asm__(".text\n.align 2\n.globl _gluBuild1DMipmapLevels\n_gluBuild1DMipmapLevels:\n\tmflr r0\n\tbcl 20, 31, LgluBuild1DMipmapLevels$pb\nLgluBuild1DMipmapLevels$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluBuild1DMipmapLevels-LgluBuild1DMipmapLevels$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluBuild1DMipmapLevels-LgluBuild1DMipmapLevels$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluBuild1DMipmapLevels() {
	__asm__(".symbol_resolver _gluBuild1DMipmapLevels");
#if defined(__arm64__)
	return __elf_lazy_gluBuild1DMipmapLevels;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluBuild1DMipmapLevels");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBuild1DMipmaps = { 0, "gluBuild1DMipmaps" };
extern void __elf_lazy_gluBuild1DMipmaps(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluBuild1DMipmaps\n___elf_lazy_gluBuild1DMipmaps:\n\tadrp x16, ___elf_lazy_symbol_gluBuild1DMipmaps@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluBuild1DMipmaps@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBuild1DMipmaps = { 0, "gluBuild1DMipmaps" };
__asm__(".text\n.align 2\n.globl _gluBuild1DMipmaps\n_gluBuild1DMipmaps:\n\tmflr r0\n\tbcl 20, 31, LgluBuild1DMipmaps$pb\nLgluBuild1DMipmaps$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluBuild1DMipmaps-LgluBuild1DMipmaps$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluBuild1DMipmaps-LgluBuild1DMipmaps$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluBuild1DMipmaps() {
	__asm__(".symbol_resolver _gluBuild1DMipmaps");
#if defined(__arm64__)
	return __elf_lazy_gluBuild1DMipmaps;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluBuild1DMipmaps");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBuild2DMipmapLevels = { 0, "gluBuild2DMipmapLevels" };
extern void __elf_lazy_gluBuild2DMipmapLevels(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluBuild2DMipmapLevels\n___elf_lazy_gluBuild2DMipmapLevels:\n\tadrp x16, ___elf_lazy_symbol_gluBuild2DMipmapLevels@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluBuild2DMipmapLevels@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBuild2DMipmapLevels = { 0, "gluBuild2DMipmapLevels" };
__asm__(".text\n.align 2\n.globl _gluBuild2DMipmapLevels\n_gluBuild2DMipmapLevels:\n\tmflr r0\n\tbcl 20, 31, LgluBuild2DMipmapLevels$pb\nLgluBuild2DMipmapLevels$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluBuild2DMipmapLevels-LgluBuild2DMipmapLevels$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluBuild2DMipmapLevels-LgluBuild2DMipmapLevels$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluBuild2DMipmapLevels() {
	__asm__(".symbol_resolver _gluBuild2DMipmapLevels");
#if defined(__arm64__)
	return __elf_lazy_gluBuild2DMipmapLevels;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluBuild2DMipmapLevels");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBuild2DMipmaps = { 0, "gluBuild2DMipmaps" };
extern void __elf_lazy_gluBuild2DMipmaps(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluBuild2DMipmaps\n___elf_lazy_gluBuild2DMipmaps:\n\tadrp x16, ___elf_lazy_symbol_gluBuild2DMipmaps@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluBuild2DMipmaps@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBuild2DMipmaps = { 0, "gluBuild2DMipmaps" };
__asm__(".text\n.align 2\n.globl _gluBuild2DMipmaps\n_gluBuild2DMipmaps:\n\tmflr r0\n\tbcl 20, 31, LgluBuild2DMipmaps$pb\nLgluBuild2DMipmaps$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluBuild2DMipmaps-LgluBuild2DMipmaps$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluBuild2DMipmaps-LgluBuild2DMipmaps$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluBuild2DMipmaps() {
	__asm__(".symbol_resolver _gluBuild2DMipmaps");
#if defined(__arm64__)
	return __elf_lazy_gluBuild2DMipmaps;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluBuild2DMipmaps");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBuild3DMipmapLevels = { 0, "gluBuild3DMipmapLevels" };
extern void __elf_lazy_gluBuild3DMipmapLevels(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluBuild3DMipmapLevels\n___elf_lazy_gluBuild3DMipmapLevels:\n\tadrp x16, ___elf_lazy_symbol_gluBuild3DMipmapLevels@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluBuild3DMipmapLevels@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBuild3DMipmapLevels = { 0, "gluBuild3DMipmapLevels" };
__asm__(".text\n.align 2\n.globl _gluBuild3DMipmapLevels\n_gluBuild3DMipmapLevels:\n\tmflr r0\n\tbcl 20, 31, LgluBuild3DMipmapLevels$pb\nLgluBuild3DMipmapLevels$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluBuild3DMipmapLevels-LgluBuild3DMipmapLevels$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluBuild3DMipmapLevels-LgluBuild3DMipmapLevels$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluBuild3DMipmapLevels() {
	__asm__(".symbol_resolver _gluBuild3DMipmapLevels");
#if defined(__arm64__)
	return __elf_lazy_gluBuild3DMipmapLevels;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluBuild3DMipmapLevels");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBuild3DMipmaps = { 0, "gluBuild3DMipmaps" };
extern void __elf_lazy_gluBuild3DMipmaps(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluBuild3DMipmaps\n___elf_lazy_gluBuild3DMipmaps:\n\tadrp x16, ___elf_lazy_symbol_gluBuild3DMipmaps@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluBuild3DMipmaps@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluBuild3DMipmaps = { 0, "gluBuild3DMipmaps" };
__asm__(".text\n.align 2\n.globl _gluBuild3DMipmaps\n_gluBuild3DMipmaps:\n\tmflr r0\n\tbcl 20, 31, LgluBuild3DMipmaps$pb\nLgluBuild3DMipmaps$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluBuild3DMipmaps-LgluBuild3DMipmaps$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluBuild3DMipmaps-LgluBuild3DMipmaps$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluBuild3DMipmaps() {
	__asm__(".symbol_resolver _gluBuild3DMipmaps");
#if defined(__arm64__)
	return __elf_lazy_gluBuild3DMipmaps;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluBuild3DMipmaps");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluCheckExtension = { 0, "gluCheckExtension" };
extern void __elf_lazy_gluCheckExtension(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluCheckExtension\n___elf_lazy_gluCheckExtension:\n\tadrp x16, ___elf_lazy_symbol_gluCheckExtension@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluCheckExtension@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluCheckExtension = { 0, "gluCheckExtension" };
__asm__(".text\n.align 2\n.globl _gluCheckExtension\n_gluCheckExtension:\n\tmflr r0\n\tbcl 20, 31, LgluCheckExtension$pb\nLgluCheckExtension$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluCheckExtension-LgluCheckExtension$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluCheckExtension-LgluCheckExtension$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluCheckExtension() {
	__asm__(".symbol_resolver _gluCheckExtension");
#if defined(__arm64__)
	return __elf_lazy_gluCheckExtension;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluCheckExtension");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluCylinder = { 0, "gluCylinder" };
extern void __elf_lazy_gluCylinder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluCylinder\n___elf_lazy_gluCylinder:\n\tadrp x16, ___elf_lazy_symbol_gluCylinder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluCylinder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluCylinder = { 0, "gluCylinder" };
__asm__(".text\n.align 2\n.globl _gluCylinder\n_gluCylinder:\n\tmflr r0\n\tbcl 20, 31, LgluCylinder$pb\nLgluCylinder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluCylinder-LgluCylinder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluCylinder-LgluCylinder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluCylinder() {
	__asm__(".symbol_resolver _gluCylinder");
#if defined(__arm64__)
	return __elf_lazy_gluCylinder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluCylinder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluDeleteNurbsRenderer = { 0, "gluDeleteNurbsRenderer" };
extern void __elf_lazy_gluDeleteNurbsRenderer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluDeleteNurbsRenderer\n___elf_lazy_gluDeleteNurbsRenderer:\n\tadrp x16, ___elf_lazy_symbol_gluDeleteNurbsRenderer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluDeleteNurbsRenderer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluDeleteNurbsRenderer = { 0, "gluDeleteNurbsRenderer" };
__asm__(".text\n.align 2\n.globl _gluDeleteNurbsRenderer\n_gluDeleteNurbsRenderer:\n\tmflr r0\n\tbcl 20, 31, LgluDeleteNurbsRenderer$pb\nLgluDeleteNurbsRenderer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluDeleteNurbsRenderer-LgluDeleteNurbsRenderer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluDeleteNurbsRenderer-LgluDeleteNurbsRenderer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluDeleteNurbsRenderer() {
	__asm__(".symbol_resolver _gluDeleteNurbsRenderer");
#if defined(__arm64__)
	return __elf_lazy_gluDeleteNurbsRenderer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluDeleteNurbsRenderer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluDeleteQuadric = { 0, "gluDeleteQuadric" };
extern void __elf_lazy_gluDeleteQuadric(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluDeleteQuadric\n___elf_lazy_gluDeleteQuadric:\n\tadrp x16, ___elf_lazy_symbol_gluDeleteQuadric@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluDeleteQuadric@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluDeleteQuadric = { 0, "gluDeleteQuadric" };
__asm__(".text\n.align 2\n.globl _gluDeleteQuadric\n_gluDeleteQuadric:\n\tmflr r0\n\tbcl 20, 31, LgluDeleteQuadric$pb\nLgluDeleteQuadric$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluDeleteQuadric-LgluDeleteQuadric$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluDeleteQuadric-LgluDeleteQuadric$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluDeleteQuadric() {
	__asm__(".symbol_resolver _gluDeleteQuadric");
#if defined(__arm64__)
	return __elf_lazy_gluDeleteQuadric;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluDeleteQuadric");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluDeleteTess = { 0, "gluDeleteTess" };
extern void __elf_lazy_gluDeleteTess(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluDeleteTess\n___elf_lazy_gluDeleteTess:\n\tadrp x16, ___elf_lazy_symbol_gluDeleteTess@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluDeleteTess@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluDeleteTess = { 0, "gluDeleteTess" };
__asm__(".text\n.align 2\n.globl _gluDeleteTess\n_gluDeleteTess:\n\tmflr r0\n\tbcl 20, 31, LgluDeleteTess$pb\nLgluDeleteTess$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluDeleteTess-LgluDeleteTess$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluDeleteTess-LgluDeleteTess$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluDeleteTess() {
	__asm__(".symbol_resolver _gluDeleteTess");
#if defined(__arm64__)
	return __elf_lazy_gluDeleteTess;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluDeleteTess");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluDisk = { 0, "gluDisk" };
extern void __elf_lazy_gluDisk(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluDisk\n___elf_lazy_gluDisk:\n\tadrp x16, ___elf_lazy_symbol_gluDisk@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluDisk@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluDisk = { 0, "gluDisk" };
__asm__(".text\n.align 2\n.globl _gluDisk\n_gluDisk:\n\tmflr r0\n\tbcl 20, 31, LgluDisk$pb\nLgluDisk$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluDisk-LgluDisk$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluDisk-LgluDisk$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluDisk() {
	__asm__(".symbol_resolver _gluDisk");
#if defined(__arm64__)
	return __elf_lazy_gluDisk;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluDisk");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluEndCurve = { 0, "gluEndCurve" };
extern void __elf_lazy_gluEndCurve(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluEndCurve\n___elf_lazy_gluEndCurve:\n\tadrp x16, ___elf_lazy_symbol_gluEndCurve@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluEndCurve@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluEndCurve = { 0, "gluEndCurve" };
__asm__(".text\n.align 2\n.globl _gluEndCurve\n_gluEndCurve:\n\tmflr r0\n\tbcl 20, 31, LgluEndCurve$pb\nLgluEndCurve$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluEndCurve-LgluEndCurve$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluEndCurve-LgluEndCurve$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluEndCurve() {
	__asm__(".symbol_resolver _gluEndCurve");
#if defined(__arm64__)
	return __elf_lazy_gluEndCurve;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluEndCurve");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluEndPolygon = { 0, "gluEndPolygon" };
extern void __elf_lazy_gluEndPolygon(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluEndPolygon\n___elf_lazy_gluEndPolygon:\n\tadrp x16, ___elf_lazy_symbol_gluEndPolygon@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluEndPolygon@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluEndPolygon = { 0, "gluEndPolygon" };
__asm__(".text\n.align 2\n.globl _gluEndPolygon\n_gluEndPolygon:\n\tmflr r0\n\tbcl 20, 31, LgluEndPolygon$pb\nLgluEndPolygon$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluEndPolygon-LgluEndPolygon$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluEndPolygon-LgluEndPolygon$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluEndPolygon() {
	__asm__(".symbol_resolver _gluEndPolygon");
#if defined(__arm64__)
	return __elf_lazy_gluEndPolygon;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluEndPolygon");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluEndSurface = { 0, "gluEndSurface" };
extern void __elf_lazy_gluEndSurface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluEndSurface\n___elf_lazy_gluEndSurface:\n\tadrp x16, ___elf_lazy_symbol_gluEndSurface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluEndSurface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluEndSurface = { 0, "gluEndSurface" };
__asm__(".text\n.align 2\n.globl _gluEndSurface\n_gluEndSurface:\n\tmflr r0\n\tbcl 20, 31, LgluEndSurface$pb\nLgluEndSurface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluEndSurface-LgluEndSurface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluEndSurface-LgluEndSurface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluEndSurface() {
	__asm__(".symbol_resolver _gluEndSurface");
#if defined(__arm64__)
	return __elf_lazy_gluEndSurface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluEndSurface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluEndTrim = { 0, "gluEndTrim" };
extern void __elf_lazy_gluEndTrim(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluEndTrim\n___elf_lazy_gluEndTrim:\n\tadrp x16, ___elf_lazy_symbol_gluEndTrim@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluEndTrim@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluEndTrim = { 0, "gluEndTrim" };
__asm__(".text\n.align 2\n.globl _gluEndTrim\n_gluEndTrim:\n\tmflr r0\n\tbcl 20, 31, LgluEndTrim$pb\nLgluEndTrim$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluEndTrim-LgluEndTrim$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluEndTrim-LgluEndTrim$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluEndTrim() {
	__asm__(".symbol_resolver _gluEndTrim");
#if defined(__arm64__)
	return __elf_lazy_gluEndTrim;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluEndTrim");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluErrorString = { 0, "gluErrorString" };
extern void __elf_lazy_gluErrorString(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluErrorString\n___elf_lazy_gluErrorString:\n\tadrp x16, ___elf_lazy_symbol_gluErrorString@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluErrorString@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluErrorString = { 0, "gluErrorString" };
__asm__(".text\n.align 2\n.globl _gluErrorString\n_gluErrorString:\n\tmflr r0\n\tbcl 20, 31, LgluErrorString$pb\nLgluErrorString$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluErrorString-LgluErrorString$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluErrorString-LgluErrorString$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluErrorString() {
	__asm__(".symbol_resolver _gluErrorString");
#if defined(__arm64__)
	return __elf_lazy_gluErrorString;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluErrorString");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluGetNurbsProperty = { 0, "gluGetNurbsProperty" };
extern void __elf_lazy_gluGetNurbsProperty(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluGetNurbsProperty\n___elf_lazy_gluGetNurbsProperty:\n\tadrp x16, ___elf_lazy_symbol_gluGetNurbsProperty@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluGetNurbsProperty@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluGetNurbsProperty = { 0, "gluGetNurbsProperty" };
__asm__(".text\n.align 2\n.globl _gluGetNurbsProperty\n_gluGetNurbsProperty:\n\tmflr r0\n\tbcl 20, 31, LgluGetNurbsProperty$pb\nLgluGetNurbsProperty$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluGetNurbsProperty-LgluGetNurbsProperty$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluGetNurbsProperty-LgluGetNurbsProperty$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluGetNurbsProperty() {
	__asm__(".symbol_resolver _gluGetNurbsProperty");
#if defined(__arm64__)
	return __elf_lazy_gluGetNurbsProperty;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluGetNurbsProperty");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluGetString = { 0, "gluGetString" };
extern void __elf_lazy_gluGetString(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluGetString\n___elf_lazy_gluGetString:\n\tadrp x16, ___elf_lazy_symbol_gluGetString@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluGetString@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluGetString = { 0, "gluGetString" };
__asm__(".text\n.align 2\n.globl _gluGetString\n_gluGetString:\n\tmflr r0\n\tbcl 20, 31, LgluGetString$pb\nLgluGetString$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluGetString-LgluGetString$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluGetString-LgluGetString$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluGetString() {
	__asm__(".symbol_resolver _gluGetString");
#if defined(__arm64__)
	return __elf_lazy_gluGetString;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluGetString");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluGetTessProperty = { 0, "gluGetTessProperty" };
extern void __elf_lazy_gluGetTessProperty(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluGetTessProperty\n___elf_lazy_gluGetTessProperty:\n\tadrp x16, ___elf_lazy_symbol_gluGetTessProperty@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluGetTessProperty@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluGetTessProperty = { 0, "gluGetTessProperty" };
__asm__(".text\n.align 2\n.globl _gluGetTessProperty\n_gluGetTessProperty:\n\tmflr r0\n\tbcl 20, 31, LgluGetTessProperty$pb\nLgluGetTessProperty$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluGetTessProperty-LgluGetTessProperty$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluGetTessProperty-LgluGetTessProperty$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluGetTessProperty() {
	__asm__(".symbol_resolver _gluGetTessProperty");
#if defined(__arm64__)
	return __elf_lazy_gluGetTessProperty;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluGetTessProperty");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluLoadSamplingMatrices = { 0, "gluLoadSamplingMatrices" };
extern void __elf_lazy_gluLoadSamplingMatrices(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluLoadSamplingMatrices\n___elf_lazy_gluLoadSamplingMatrices:\n\tadrp x16, ___elf_lazy_symbol_gluLoadSamplingMatrices@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluLoadSamplingMatrices@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluLoadSamplingMatrices = { 0, "gluLoadSamplingMatrices" };
__asm__(".text\n.align 2\n.globl _gluLoadSamplingMatrices\n_gluLoadSamplingMatrices:\n\tmflr r0\n\tbcl 20, 31, LgluLoadSamplingMatrices$pb\nLgluLoadSamplingMatrices$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluLoadSamplingMatrices-LgluLoadSamplingMatrices$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluLoadSamplingMatrices-LgluLoadSamplingMatrices$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluLoadSamplingMatrices() {
	__asm__(".symbol_resolver _gluLoadSamplingMatrices");
#if defined(__arm64__)
	return __elf_lazy_gluLoadSamplingMatrices;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluLoadSamplingMatrices");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluLookAt = { 0, "gluLookAt" };
extern void __elf_lazy_gluLookAt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluLookAt\n___elf_lazy_gluLookAt:\n\tadrp x16, ___elf_lazy_symbol_gluLookAt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluLookAt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluLookAt = { 0, "gluLookAt" };
__asm__(".text\n.align 2\n.globl _gluLookAt\n_gluLookAt:\n\tmflr r0\n\tbcl 20, 31, LgluLookAt$pb\nLgluLookAt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluLookAt-LgluLookAt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluLookAt-LgluLookAt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluLookAt() {
	__asm__(".symbol_resolver _gluLookAt");
#if defined(__arm64__)
	return __elf_lazy_gluLookAt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluLookAt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNewNurbsRenderer = { 0, "gluNewNurbsRenderer" };
extern void __elf_lazy_gluNewNurbsRenderer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluNewNurbsRenderer\n___elf_lazy_gluNewNurbsRenderer:\n\tadrp x16, ___elf_lazy_symbol_gluNewNurbsRenderer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluNewNurbsRenderer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNewNurbsRenderer = { 0, "gluNewNurbsRenderer" };
__asm__(".text\n.align 2\n.globl _gluNewNurbsRenderer\n_gluNewNurbsRenderer:\n\tmflr r0\n\tbcl 20, 31, LgluNewNurbsRenderer$pb\nLgluNewNurbsRenderer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluNewNurbsRenderer-LgluNewNurbsRenderer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluNewNurbsRenderer-LgluNewNurbsRenderer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluNewNurbsRenderer() {
	__asm__(".symbol_resolver _gluNewNurbsRenderer");
#if defined(__arm64__)
	return __elf_lazy_gluNewNurbsRenderer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluNewNurbsRenderer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNewQuadric = { 0, "gluNewQuadric" };
extern void __elf_lazy_gluNewQuadric(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluNewQuadric\n___elf_lazy_gluNewQuadric:\n\tadrp x16, ___elf_lazy_symbol_gluNewQuadric@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluNewQuadric@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNewQuadric = { 0, "gluNewQuadric" };
__asm__(".text\n.align 2\n.globl _gluNewQuadric\n_gluNewQuadric:\n\tmflr r0\n\tbcl 20, 31, LgluNewQuadric$pb\nLgluNewQuadric$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluNewQuadric-LgluNewQuadric$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluNewQuadric-LgluNewQuadric$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluNewQuadric() {
	__asm__(".symbol_resolver _gluNewQuadric");
#if defined(__arm64__)
	return __elf_lazy_gluNewQuadric;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluNewQuadric");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNewTess = { 0, "gluNewTess" };
extern void __elf_lazy_gluNewTess(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluNewTess\n___elf_lazy_gluNewTess:\n\tadrp x16, ___elf_lazy_symbol_gluNewTess@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluNewTess@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNewTess = { 0, "gluNewTess" };
__asm__(".text\n.align 2\n.globl _gluNewTess\n_gluNewTess:\n\tmflr r0\n\tbcl 20, 31, LgluNewTess$pb\nLgluNewTess$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluNewTess-LgluNewTess$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluNewTess-LgluNewTess$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluNewTess() {
	__asm__(".symbol_resolver _gluNewTess");
#if defined(__arm64__)
	return __elf_lazy_gluNewTess;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluNewTess");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNextContour = { 0, "gluNextContour" };
extern void __elf_lazy_gluNextContour(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluNextContour\n___elf_lazy_gluNextContour:\n\tadrp x16, ___elf_lazy_symbol_gluNextContour@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluNextContour@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNextContour = { 0, "gluNextContour" };
__asm__(".text\n.align 2\n.globl _gluNextContour\n_gluNextContour:\n\tmflr r0\n\tbcl 20, 31, LgluNextContour$pb\nLgluNextContour$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluNextContour-LgluNextContour$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluNextContour-LgluNextContour$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluNextContour() {
	__asm__(".symbol_resolver _gluNextContour");
#if defined(__arm64__)
	return __elf_lazy_gluNextContour;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluNextContour");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNurbsCallback = { 0, "gluNurbsCallback" };
extern void __elf_lazy_gluNurbsCallback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluNurbsCallback\n___elf_lazy_gluNurbsCallback:\n\tadrp x16, ___elf_lazy_symbol_gluNurbsCallback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluNurbsCallback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNurbsCallback = { 0, "gluNurbsCallback" };
__asm__(".text\n.align 2\n.globl _gluNurbsCallback\n_gluNurbsCallback:\n\tmflr r0\n\tbcl 20, 31, LgluNurbsCallback$pb\nLgluNurbsCallback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluNurbsCallback-LgluNurbsCallback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluNurbsCallback-LgluNurbsCallback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluNurbsCallback() {
	__asm__(".symbol_resolver _gluNurbsCallback");
#if defined(__arm64__)
	return __elf_lazy_gluNurbsCallback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluNurbsCallback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNurbsCallbackData = { 0, "gluNurbsCallbackData" };
extern void __elf_lazy_gluNurbsCallbackData(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluNurbsCallbackData\n___elf_lazy_gluNurbsCallbackData:\n\tadrp x16, ___elf_lazy_symbol_gluNurbsCallbackData@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluNurbsCallbackData@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNurbsCallbackData = { 0, "gluNurbsCallbackData" };
__asm__(".text\n.align 2\n.globl _gluNurbsCallbackData\n_gluNurbsCallbackData:\n\tmflr r0\n\tbcl 20, 31, LgluNurbsCallbackData$pb\nLgluNurbsCallbackData$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluNurbsCallbackData-LgluNurbsCallbackData$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluNurbsCallbackData-LgluNurbsCallbackData$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluNurbsCallbackData() {
	__asm__(".symbol_resolver _gluNurbsCallbackData");
#if defined(__arm64__)
	return __elf_lazy_gluNurbsCallbackData;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluNurbsCallbackData");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNurbsCallbackDataEXT = { 0, "gluNurbsCallbackDataEXT" };
extern void __elf_lazy_gluNurbsCallbackDataEXT(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluNurbsCallbackDataEXT\n___elf_lazy_gluNurbsCallbackDataEXT:\n\tadrp x16, ___elf_lazy_symbol_gluNurbsCallbackDataEXT@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluNurbsCallbackDataEXT@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNurbsCallbackDataEXT = { 0, "gluNurbsCallbackDataEXT" };
__asm__(".text\n.align 2\n.globl _gluNurbsCallbackDataEXT\n_gluNurbsCallbackDataEXT:\n\tmflr r0\n\tbcl 20, 31, LgluNurbsCallbackDataEXT$pb\nLgluNurbsCallbackDataEXT$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluNurbsCallbackDataEXT-LgluNurbsCallbackDataEXT$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluNurbsCallbackDataEXT-LgluNurbsCallbackDataEXT$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluNurbsCallbackDataEXT() {
	__asm__(".symbol_resolver _gluNurbsCallbackDataEXT");
#if defined(__arm64__)
	return __elf_lazy_gluNurbsCallbackDataEXT;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluNurbsCallbackDataEXT");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNurbsCurve = { 0, "gluNurbsCurve" };
extern void __elf_lazy_gluNurbsCurve(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluNurbsCurve\n___elf_lazy_gluNurbsCurve:\n\tadrp x16, ___elf_lazy_symbol_gluNurbsCurve@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluNurbsCurve@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNurbsCurve = { 0, "gluNurbsCurve" };
__asm__(".text\n.align 2\n.globl _gluNurbsCurve\n_gluNurbsCurve:\n\tmflr r0\n\tbcl 20, 31, LgluNurbsCurve$pb\nLgluNurbsCurve$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluNurbsCurve-LgluNurbsCurve$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluNurbsCurve-LgluNurbsCurve$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluNurbsCurve() {
	__asm__(".symbol_resolver _gluNurbsCurve");
#if defined(__arm64__)
	return __elf_lazy_gluNurbsCurve;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluNurbsCurve");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNurbsProperty = { 0, "gluNurbsProperty" };
extern void __elf_lazy_gluNurbsProperty(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluNurbsProperty\n___elf_lazy_gluNurbsProperty:\n\tadrp x16, ___elf_lazy_symbol_gluNurbsProperty@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluNurbsProperty@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNurbsProperty = { 0, "gluNurbsProperty" };
__asm__(".text\n.align 2\n.globl _gluNurbsProperty\n_gluNurbsProperty:\n\tmflr r0\n\tbcl 20, 31, LgluNurbsProperty$pb\nLgluNurbsProperty$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluNurbsProperty-LgluNurbsProperty$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluNurbsProperty-LgluNurbsProperty$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluNurbsProperty() {
	__asm__(".symbol_resolver _gluNurbsProperty");
#if defined(__arm64__)
	return __elf_lazy_gluNurbsProperty;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluNurbsProperty");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNurbsSurface = { 0, "gluNurbsSurface" };
extern void __elf_lazy_gluNurbsSurface(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluNurbsSurface\n___elf_lazy_gluNurbsSurface:\n\tadrp x16, ___elf_lazy_symbol_gluNurbsSurface@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluNurbsSurface@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluNurbsSurface = { 0, "gluNurbsSurface" };
__asm__(".text\n.align 2\n.globl _gluNurbsSurface\n_gluNurbsSurface:\n\tmflr r0\n\tbcl 20, 31, LgluNurbsSurface$pb\nLgluNurbsSurface$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluNurbsSurface-LgluNurbsSurface$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluNurbsSurface-LgluNurbsSurface$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluNurbsSurface() {
	__asm__(".symbol_resolver _gluNurbsSurface");
#if defined(__arm64__)
	return __elf_lazy_gluNurbsSurface;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluNurbsSurface");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluOrtho2D = { 0, "gluOrtho2D" };
extern void __elf_lazy_gluOrtho2D(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluOrtho2D\n___elf_lazy_gluOrtho2D:\n\tadrp x16, ___elf_lazy_symbol_gluOrtho2D@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluOrtho2D@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluOrtho2D = { 0, "gluOrtho2D" };
__asm__(".text\n.align 2\n.globl _gluOrtho2D\n_gluOrtho2D:\n\tmflr r0\n\tbcl 20, 31, LgluOrtho2D$pb\nLgluOrtho2D$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluOrtho2D-LgluOrtho2D$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluOrtho2D-LgluOrtho2D$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluOrtho2D() {
	__asm__(".symbol_resolver _gluOrtho2D");
#if defined(__arm64__)
	return __elf_lazy_gluOrtho2D;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluOrtho2D");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluPartialDisk = { 0, "gluPartialDisk" };
extern void __elf_lazy_gluPartialDisk(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluPartialDisk\n___elf_lazy_gluPartialDisk:\n\tadrp x16, ___elf_lazy_symbol_gluPartialDisk@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluPartialDisk@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluPartialDisk = { 0, "gluPartialDisk" };
__asm__(".text\n.align 2\n.globl _gluPartialDisk\n_gluPartialDisk:\n\tmflr r0\n\tbcl 20, 31, LgluPartialDisk$pb\nLgluPartialDisk$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluPartialDisk-LgluPartialDisk$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluPartialDisk-LgluPartialDisk$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluPartialDisk() {
	__asm__(".symbol_resolver _gluPartialDisk");
#if defined(__arm64__)
	return __elf_lazy_gluPartialDisk;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluPartialDisk");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluPerspective = { 0, "gluPerspective" };
extern void __elf_lazy_gluPerspective(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluPerspective\n___elf_lazy_gluPerspective:\n\tadrp x16, ___elf_lazy_symbol_gluPerspective@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluPerspective@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluPerspective = { 0, "gluPerspective" };
__asm__(".text\n.align 2\n.globl _gluPerspective\n_gluPerspective:\n\tmflr r0\n\tbcl 20, 31, LgluPerspective$pb\nLgluPerspective$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluPerspective-LgluPerspective$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluPerspective-LgluPerspective$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluPerspective() {
	__asm__(".symbol_resolver _gluPerspective");
#if defined(__arm64__)
	return __elf_lazy_gluPerspective;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluPerspective");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluPickMatrix = { 0, "gluPickMatrix" };
extern void __elf_lazy_gluPickMatrix(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluPickMatrix\n___elf_lazy_gluPickMatrix:\n\tadrp x16, ___elf_lazy_symbol_gluPickMatrix@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluPickMatrix@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluPickMatrix = { 0, "gluPickMatrix" };
__asm__(".text\n.align 2\n.globl _gluPickMatrix\n_gluPickMatrix:\n\tmflr r0\n\tbcl 20, 31, LgluPickMatrix$pb\nLgluPickMatrix$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluPickMatrix-LgluPickMatrix$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluPickMatrix-LgluPickMatrix$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluPickMatrix() {
	__asm__(".symbol_resolver _gluPickMatrix");
#if defined(__arm64__)
	return __elf_lazy_gluPickMatrix;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluPickMatrix");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluProject = { 0, "gluProject" };
extern void __elf_lazy_gluProject(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluProject\n___elf_lazy_gluProject:\n\tadrp x16, ___elf_lazy_symbol_gluProject@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluProject@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluProject = { 0, "gluProject" };
__asm__(".text\n.align 2\n.globl _gluProject\n_gluProject:\n\tmflr r0\n\tbcl 20, 31, LgluProject$pb\nLgluProject$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluProject-LgluProject$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluProject-LgluProject$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluProject() {
	__asm__(".symbol_resolver _gluProject");
#if defined(__arm64__)
	return __elf_lazy_gluProject;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluProject");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluPwlCurve = { 0, "gluPwlCurve" };
extern void __elf_lazy_gluPwlCurve(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluPwlCurve\n___elf_lazy_gluPwlCurve:\n\tadrp x16, ___elf_lazy_symbol_gluPwlCurve@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluPwlCurve@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluPwlCurve = { 0, "gluPwlCurve" };
__asm__(".text\n.align 2\n.globl _gluPwlCurve\n_gluPwlCurve:\n\tmflr r0\n\tbcl 20, 31, LgluPwlCurve$pb\nLgluPwlCurve$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluPwlCurve-LgluPwlCurve$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluPwlCurve-LgluPwlCurve$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluPwlCurve() {
	__asm__(".symbol_resolver _gluPwlCurve");
#if defined(__arm64__)
	return __elf_lazy_gluPwlCurve;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluPwlCurve");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluQuadricCallback = { 0, "gluQuadricCallback" };
extern void __elf_lazy_gluQuadricCallback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluQuadricCallback\n___elf_lazy_gluQuadricCallback:\n\tadrp x16, ___elf_lazy_symbol_gluQuadricCallback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluQuadricCallback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluQuadricCallback = { 0, "gluQuadricCallback" };
__asm__(".text\n.align 2\n.globl _gluQuadricCallback\n_gluQuadricCallback:\n\tmflr r0\n\tbcl 20, 31, LgluQuadricCallback$pb\nLgluQuadricCallback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluQuadricCallback-LgluQuadricCallback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluQuadricCallback-LgluQuadricCallback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluQuadricCallback() {
	__asm__(".symbol_resolver _gluQuadricCallback");
#if defined(__arm64__)
	return __elf_lazy_gluQuadricCallback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluQuadricCallback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluQuadricDrawStyle = { 0, "gluQuadricDrawStyle" };
extern void __elf_lazy_gluQuadricDrawStyle(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluQuadricDrawStyle\n___elf_lazy_gluQuadricDrawStyle:\n\tadrp x16, ___elf_lazy_symbol_gluQuadricDrawStyle@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluQuadricDrawStyle@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluQuadricDrawStyle = { 0, "gluQuadricDrawStyle" };
__asm__(".text\n.align 2\n.globl _gluQuadricDrawStyle\n_gluQuadricDrawStyle:\n\tmflr r0\n\tbcl 20, 31, LgluQuadricDrawStyle$pb\nLgluQuadricDrawStyle$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluQuadricDrawStyle-LgluQuadricDrawStyle$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluQuadricDrawStyle-LgluQuadricDrawStyle$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluQuadricDrawStyle() {
	__asm__(".symbol_resolver _gluQuadricDrawStyle");
#if defined(__arm64__)
	return __elf_lazy_gluQuadricDrawStyle;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluQuadricDrawStyle");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluQuadricNormals = { 0, "gluQuadricNormals" };
extern void __elf_lazy_gluQuadricNormals(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluQuadricNormals\n___elf_lazy_gluQuadricNormals:\n\tadrp x16, ___elf_lazy_symbol_gluQuadricNormals@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluQuadricNormals@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluQuadricNormals = { 0, "gluQuadricNormals" };
__asm__(".text\n.align 2\n.globl _gluQuadricNormals\n_gluQuadricNormals:\n\tmflr r0\n\tbcl 20, 31, LgluQuadricNormals$pb\nLgluQuadricNormals$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluQuadricNormals-LgluQuadricNormals$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluQuadricNormals-LgluQuadricNormals$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluQuadricNormals() {
	__asm__(".symbol_resolver _gluQuadricNormals");
#if defined(__arm64__)
	return __elf_lazy_gluQuadricNormals;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluQuadricNormals");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluQuadricOrientation = { 0, "gluQuadricOrientation" };
extern void __elf_lazy_gluQuadricOrientation(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluQuadricOrientation\n___elf_lazy_gluQuadricOrientation:\n\tadrp x16, ___elf_lazy_symbol_gluQuadricOrientation@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluQuadricOrientation@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluQuadricOrientation = { 0, "gluQuadricOrientation" };
__asm__(".text\n.align 2\n.globl _gluQuadricOrientation\n_gluQuadricOrientation:\n\tmflr r0\n\tbcl 20, 31, LgluQuadricOrientation$pb\nLgluQuadricOrientation$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluQuadricOrientation-LgluQuadricOrientation$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluQuadricOrientation-LgluQuadricOrientation$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluQuadricOrientation() {
	__asm__(".symbol_resolver _gluQuadricOrientation");
#if defined(__arm64__)
	return __elf_lazy_gluQuadricOrientation;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluQuadricOrientation");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluQuadricTexture = { 0, "gluQuadricTexture" };
extern void __elf_lazy_gluQuadricTexture(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluQuadricTexture\n___elf_lazy_gluQuadricTexture:\n\tadrp x16, ___elf_lazy_symbol_gluQuadricTexture@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluQuadricTexture@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluQuadricTexture = { 0, "gluQuadricTexture" };
__asm__(".text\n.align 2\n.globl _gluQuadricTexture\n_gluQuadricTexture:\n\tmflr r0\n\tbcl 20, 31, LgluQuadricTexture$pb\nLgluQuadricTexture$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluQuadricTexture-LgluQuadricTexture$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluQuadricTexture-LgluQuadricTexture$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluQuadricTexture() {
	__asm__(".symbol_resolver _gluQuadricTexture");
#if defined(__arm64__)
	return __elf_lazy_gluQuadricTexture;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluQuadricTexture");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluScaleImage = { 0, "gluScaleImage" };
extern void __elf_lazy_gluScaleImage(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluScaleImage\n___elf_lazy_gluScaleImage:\n\tadrp x16, ___elf_lazy_symbol_gluScaleImage@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluScaleImage@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluScaleImage = { 0, "gluScaleImage" };
__asm__(".text\n.align 2\n.globl _gluScaleImage\n_gluScaleImage:\n\tmflr r0\n\tbcl 20, 31, LgluScaleImage$pb\nLgluScaleImage$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluScaleImage-LgluScaleImage$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluScaleImage-LgluScaleImage$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluScaleImage() {
	__asm__(".symbol_resolver _gluScaleImage");
#if defined(__arm64__)
	return __elf_lazy_gluScaleImage;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluScaleImage");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluSphere = { 0, "gluSphere" };
extern void __elf_lazy_gluSphere(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluSphere\n___elf_lazy_gluSphere:\n\tadrp x16, ___elf_lazy_symbol_gluSphere@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluSphere@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluSphere = { 0, "gluSphere" };
__asm__(".text\n.align 2\n.globl _gluSphere\n_gluSphere:\n\tmflr r0\n\tbcl 20, 31, LgluSphere$pb\nLgluSphere$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluSphere-LgluSphere$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluSphere-LgluSphere$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluSphere() {
	__asm__(".symbol_resolver _gluSphere");
#if defined(__arm64__)
	return __elf_lazy_gluSphere;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluSphere");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessBeginContour = { 0, "gluTessBeginContour" };
extern void __elf_lazy_gluTessBeginContour(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluTessBeginContour\n___elf_lazy_gluTessBeginContour:\n\tadrp x16, ___elf_lazy_symbol_gluTessBeginContour@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluTessBeginContour@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessBeginContour = { 0, "gluTessBeginContour" };
__asm__(".text\n.align 2\n.globl _gluTessBeginContour\n_gluTessBeginContour:\n\tmflr r0\n\tbcl 20, 31, LgluTessBeginContour$pb\nLgluTessBeginContour$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluTessBeginContour-LgluTessBeginContour$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluTessBeginContour-LgluTessBeginContour$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluTessBeginContour() {
	__asm__(".symbol_resolver _gluTessBeginContour");
#if defined(__arm64__)
	return __elf_lazy_gluTessBeginContour;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluTessBeginContour");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessBeginPolygon = { 0, "gluTessBeginPolygon" };
extern void __elf_lazy_gluTessBeginPolygon(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluTessBeginPolygon\n___elf_lazy_gluTessBeginPolygon:\n\tadrp x16, ___elf_lazy_symbol_gluTessBeginPolygon@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluTessBeginPolygon@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessBeginPolygon = { 0, "gluTessBeginPolygon" };
__asm__(".text\n.align 2\n.globl _gluTessBeginPolygon\n_gluTessBeginPolygon:\n\tmflr r0\n\tbcl 20, 31, LgluTessBeginPolygon$pb\nLgluTessBeginPolygon$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluTessBeginPolygon-LgluTessBeginPolygon$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluTessBeginPolygon-LgluTessBeginPolygon$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluTessBeginPolygon() {
	__asm__(".symbol_resolver _gluTessBeginPolygon");
#if defined(__arm64__)
	return __elf_lazy_gluTessBeginPolygon;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluTessBeginPolygon");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessCallback = { 0, "gluTessCallback" };
extern void __elf_lazy_gluTessCallback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluTessCallback\n___elf_lazy_gluTessCallback:\n\tadrp x16, ___elf_lazy_symbol_gluTessCallback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluTessCallback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessCallback = { 0, "gluTessCallback" };
__asm__(".text\n.align 2\n.globl _gluTessCallback\n_gluTessCallback:\n\tmflr r0\n\tbcl 20, 31, LgluTessCallback$pb\nLgluTessCallback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluTessCallback-LgluTessCallback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluTessCallback-LgluTessCallback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluTessCallback() {
	__asm__(".symbol_resolver _gluTessCallback");
#if defined(__arm64__)
	return __elf_lazy_gluTessCallback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluTessCallback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessEndContour = { 0, "gluTessEndContour" };
extern void __elf_lazy_gluTessEndContour(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluTessEndContour\n___elf_lazy_gluTessEndContour:\n\tadrp x16, ___elf_lazy_symbol_gluTessEndContour@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluTessEndContour@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessEndContour = { 0, "gluTessEndContour" };
__asm__(".text\n.align 2\n.globl _gluTessEndContour\n_gluTessEndContour:\n\tmflr r0\n\tbcl 20, 31, LgluTessEndContour$pb\nLgluTessEndContour$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluTessEndContour-LgluTessEndContour$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluTessEndContour-LgluTessEndContour$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluTessEndContour() {
	__asm__(".symbol_resolver _gluTessEndContour");
#if defined(__arm64__)
	return __elf_lazy_gluTessEndContour;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluTessEndContour");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessEndPolygon = { 0, "gluTessEndPolygon" };
extern void __elf_lazy_gluTessEndPolygon(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluTessEndPolygon\n___elf_lazy_gluTessEndPolygon:\n\tadrp x16, ___elf_lazy_symbol_gluTessEndPolygon@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluTessEndPolygon@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessEndPolygon = { 0, "gluTessEndPolygon" };
__asm__(".text\n.align 2\n.globl _gluTessEndPolygon\n_gluTessEndPolygon:\n\tmflr r0\n\tbcl 20, 31, LgluTessEndPolygon$pb\nLgluTessEndPolygon$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluTessEndPolygon-LgluTessEndPolygon$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluTessEndPolygon-LgluTessEndPolygon$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluTessEndPolygon() {
	__asm__(".symbol_resolver _gluTessEndPolygon");
#if defined(__arm64__)
	return __elf_lazy_gluTessEndPolygon;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluTessEndPolygon");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessNormal = { 0, "gluTessNormal" };
extern void __elf_lazy_gluTessNormal(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluTessNormal\n___elf_lazy_gluTessNormal:\n\tadrp x16, ___elf_lazy_symbol_gluTessNormal@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluTessNormal@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessNormal = { 0, "gluTessNormal" };
__asm__(".text\n.align 2\n.globl _gluTessNormal\n_gluTessNormal:\n\tmflr r0\n\tbcl 20, 31, LgluTessNormal$pb\nLgluTessNormal$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluTessNormal-LgluTessNormal$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluTessNormal-LgluTessNormal$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluTessNormal() {
	__asm__(".symbol_resolver _gluTessNormal");
#if defined(__arm64__)
	return __elf_lazy_gluTessNormal;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluTessNormal");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessProperty = { 0, "gluTessProperty" };
extern void __elf_lazy_gluTessProperty(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluTessProperty\n___elf_lazy_gluTessProperty:\n\tadrp x16, ___elf_lazy_symbol_gluTessProperty@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluTessProperty@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessProperty = { 0, "gluTessProperty" };
__asm__(".text\n.align 2\n.globl _gluTessProperty\n_gluTessProperty:\n\tmflr r0\n\tbcl 20, 31, LgluTessProperty$pb\nLgluTessProperty$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluTessProperty-LgluTessProperty$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluTessProperty-LgluTessProperty$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluTessProperty() {
	__asm__(".symbol_resolver _gluTessProperty");
#if defined(__arm64__)
	return __elf_lazy_gluTessProperty;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluTessProperty");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessVertex = { 0, "gluTessVertex" };
extern void __elf_lazy_gluTessVertex(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluTessVertex\n___elf_lazy_gluTessVertex:\n\tadrp x16, ___elf_lazy_symbol_gluTessVertex@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluTessVertex@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluTessVertex = { 0, "gluTessVertex" };
__asm__(".text\n.align 2\n.globl _gluTessVertex\n_gluTessVertex:\n\tmflr r0\n\tbcl 20, 31, LgluTessVertex$pb\nLgluTessVertex$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluTessVertex-LgluTessVertex$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluTessVertex-LgluTessVertex$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluTessVertex() {
	__asm__(".symbol_resolver _gluTessVertex");
#if defined(__arm64__)
	return __elf_lazy_gluTessVertex;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluTessVertex");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluUnProject = { 0, "gluUnProject" };
extern void __elf_lazy_gluUnProject(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluUnProject\n___elf_lazy_gluUnProject:\n\tadrp x16, ___elf_lazy_symbol_gluUnProject@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluUnProject@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluUnProject = { 0, "gluUnProject" };
__asm__(".text\n.align 2\n.globl _gluUnProject\n_gluUnProject:\n\tmflr r0\n\tbcl 20, 31, LgluUnProject$pb\nLgluUnProject$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluUnProject-LgluUnProject$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluUnProject-LgluUnProject$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluUnProject() {
	__asm__(".symbol_resolver _gluUnProject");
#if defined(__arm64__)
	return __elf_lazy_gluUnProject;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluUnProject");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluUnProject4 = { 0, "gluUnProject4" };
extern void __elf_lazy_gluUnProject4(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_gluUnProject4\n___elf_lazy_gluUnProject4:\n\tadrp x16, ___elf_lazy_symbol_gluUnProject4@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_gluUnProject4@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_gluUnProject4 = { 0, "gluUnProject4" };
__asm__(".text\n.align 2\n.globl _gluUnProject4\n_gluUnProject4:\n\tmflr r0\n\tbcl 20, 31, LgluUnProject4$pb\nLgluUnProject4$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_gluUnProject4-LgluUnProject4$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_gluUnProject4-LgluUnProject4$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* gluUnProject4() {
	__asm__(".symbol_resolver _gluUnProject4");
#if defined(__arm64__)
	return __elf_lazy_gluUnProject4;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "gluUnProject4");
}
#endif

asm(".section __TEXT,__elfname\n.private_extern ___elfname\n___elfname: .asciz \"libGLU.so.1\"");
