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
struct lazy_symbol __elf_lazy_symbol_TIFFAccessTagMethods = { 0, "TIFFAccessTagMethods" };
extern void __elf_lazy_TIFFAccessTagMethods(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFAccessTagMethods\n___elf_lazy_TIFFAccessTagMethods:\n\tadrp x16, ___elf_lazy_symbol_TIFFAccessTagMethods@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFAccessTagMethods@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFAccessTagMethods = { 0, "TIFFAccessTagMethods" };
__asm__(".text\n.align 2\n.globl _TIFFAccessTagMethods\n_TIFFAccessTagMethods:\n\tmflr r0\n\tbcl 20, 31, LTIFFAccessTagMethods$pb\nLTIFFAccessTagMethods$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFAccessTagMethods-LTIFFAccessTagMethods$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFAccessTagMethods-LTIFFAccessTagMethods$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFAccessTagMethods() {
	__asm__(".symbol_resolver _TIFFAccessTagMethods");
#if defined(__arm64__)
	return __elf_lazy_TIFFAccessTagMethods;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFAccessTagMethods");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCIELabToRGBInit = { 0, "TIFFCIELabToRGBInit" };
extern void __elf_lazy_TIFFCIELabToRGBInit(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFCIELabToRGBInit\n___elf_lazy_TIFFCIELabToRGBInit:\n\tadrp x16, ___elf_lazy_symbol_TIFFCIELabToRGBInit@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFCIELabToRGBInit@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCIELabToRGBInit = { 0, "TIFFCIELabToRGBInit" };
__asm__(".text\n.align 2\n.globl _TIFFCIELabToRGBInit\n_TIFFCIELabToRGBInit:\n\tmflr r0\n\tbcl 20, 31, LTIFFCIELabToRGBInit$pb\nLTIFFCIELabToRGBInit$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFCIELabToRGBInit-LTIFFCIELabToRGBInit$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFCIELabToRGBInit-LTIFFCIELabToRGBInit$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFCIELabToRGBInit() {
	__asm__(".symbol_resolver _TIFFCIELabToRGBInit");
#if defined(__arm64__)
	return __elf_lazy_TIFFCIELabToRGBInit;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFCIELabToRGBInit");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCIELabToXYZ = { 0, "TIFFCIELabToXYZ" };
extern void __elf_lazy_TIFFCIELabToXYZ(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFCIELabToXYZ\n___elf_lazy_TIFFCIELabToXYZ:\n\tadrp x16, ___elf_lazy_symbol_TIFFCIELabToXYZ@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFCIELabToXYZ@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCIELabToXYZ = { 0, "TIFFCIELabToXYZ" };
__asm__(".text\n.align 2\n.globl _TIFFCIELabToXYZ\n_TIFFCIELabToXYZ:\n\tmflr r0\n\tbcl 20, 31, LTIFFCIELabToXYZ$pb\nLTIFFCIELabToXYZ$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFCIELabToXYZ-LTIFFCIELabToXYZ$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFCIELabToXYZ-LTIFFCIELabToXYZ$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFCIELabToXYZ() {
	__asm__(".symbol_resolver _TIFFCIELabToXYZ");
#if defined(__arm64__)
	return __elf_lazy_TIFFCIELabToXYZ;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFCIELabToXYZ");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCheckTile = { 0, "TIFFCheckTile" };
extern void __elf_lazy_TIFFCheckTile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFCheckTile\n___elf_lazy_TIFFCheckTile:\n\tadrp x16, ___elf_lazy_symbol_TIFFCheckTile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFCheckTile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCheckTile = { 0, "TIFFCheckTile" };
__asm__(".text\n.align 2\n.globl _TIFFCheckTile\n_TIFFCheckTile:\n\tmflr r0\n\tbcl 20, 31, LTIFFCheckTile$pb\nLTIFFCheckTile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFCheckTile-LTIFFCheckTile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFCheckTile-LTIFFCheckTile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFCheckTile() {
	__asm__(".symbol_resolver _TIFFCheckTile");
#if defined(__arm64__)
	return __elf_lazy_TIFFCheckTile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFCheckTile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCheckpointDirectory = { 0, "TIFFCheckpointDirectory" };
extern void __elf_lazy_TIFFCheckpointDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFCheckpointDirectory\n___elf_lazy_TIFFCheckpointDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFCheckpointDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFCheckpointDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCheckpointDirectory = { 0, "TIFFCheckpointDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFCheckpointDirectory\n_TIFFCheckpointDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFCheckpointDirectory$pb\nLTIFFCheckpointDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFCheckpointDirectory-LTIFFCheckpointDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFCheckpointDirectory-LTIFFCheckpointDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFCheckpointDirectory() {
	__asm__(".symbol_resolver _TIFFCheckpointDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFCheckpointDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFCheckpointDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCleanup = { 0, "TIFFCleanup" };
extern void __elf_lazy_TIFFCleanup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFCleanup\n___elf_lazy_TIFFCleanup:\n\tadrp x16, ___elf_lazy_symbol_TIFFCleanup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFCleanup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCleanup = { 0, "TIFFCleanup" };
__asm__(".text\n.align 2\n.globl _TIFFCleanup\n_TIFFCleanup:\n\tmflr r0\n\tbcl 20, 31, LTIFFCleanup$pb\nLTIFFCleanup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFCleanup-LTIFFCleanup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFCleanup-LTIFFCleanup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFCleanup() {
	__asm__(".symbol_resolver _TIFFCleanup");
#if defined(__arm64__)
	return __elf_lazy_TIFFCleanup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFCleanup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFClientOpen = { 0, "TIFFClientOpen" };
extern void __elf_lazy_TIFFClientOpen(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFClientOpen\n___elf_lazy_TIFFClientOpen:\n\tadrp x16, ___elf_lazy_symbol_TIFFClientOpen@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFClientOpen@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFClientOpen = { 0, "TIFFClientOpen" };
__asm__(".text\n.align 2\n.globl _TIFFClientOpen\n_TIFFClientOpen:\n\tmflr r0\n\tbcl 20, 31, LTIFFClientOpen$pb\nLTIFFClientOpen$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFClientOpen-LTIFFClientOpen$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFClientOpen-LTIFFClientOpen$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFClientOpen() {
	__asm__(".symbol_resolver _TIFFClientOpen");
#if defined(__arm64__)
	return __elf_lazy_TIFFClientOpen;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFClientOpen");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFClientOpenExt = { 0, "TIFFClientOpenExt" };
extern void __elf_lazy_TIFFClientOpenExt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFClientOpenExt\n___elf_lazy_TIFFClientOpenExt:\n\tadrp x16, ___elf_lazy_symbol_TIFFClientOpenExt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFClientOpenExt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFClientOpenExt = { 0, "TIFFClientOpenExt" };
__asm__(".text\n.align 2\n.globl _TIFFClientOpenExt\n_TIFFClientOpenExt:\n\tmflr r0\n\tbcl 20, 31, LTIFFClientOpenExt$pb\nLTIFFClientOpenExt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFClientOpenExt-LTIFFClientOpenExt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFClientOpenExt-LTIFFClientOpenExt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFClientOpenExt() {
	__asm__(".symbol_resolver _TIFFClientOpenExt");
#if defined(__arm64__)
	return __elf_lazy_TIFFClientOpenExt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFClientOpenExt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFClientdata = { 0, "TIFFClientdata" };
extern void __elf_lazy_TIFFClientdata(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFClientdata\n___elf_lazy_TIFFClientdata:\n\tadrp x16, ___elf_lazy_symbol_TIFFClientdata@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFClientdata@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFClientdata = { 0, "TIFFClientdata" };
__asm__(".text\n.align 2\n.globl _TIFFClientdata\n_TIFFClientdata:\n\tmflr r0\n\tbcl 20, 31, LTIFFClientdata$pb\nLTIFFClientdata$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFClientdata-LTIFFClientdata$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFClientdata-LTIFFClientdata$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFClientdata() {
	__asm__(".symbol_resolver _TIFFClientdata");
#if defined(__arm64__)
	return __elf_lazy_TIFFClientdata;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFClientdata");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFClose = { 0, "TIFFClose" };
extern void __elf_lazy_TIFFClose(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFClose\n___elf_lazy_TIFFClose:\n\tadrp x16, ___elf_lazy_symbol_TIFFClose@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFClose@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFClose = { 0, "TIFFClose" };
__asm__(".text\n.align 2\n.globl _TIFFClose\n_TIFFClose:\n\tmflr r0\n\tbcl 20, 31, LTIFFClose$pb\nLTIFFClose$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFClose-LTIFFClose$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFClose-LTIFFClose$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFClose() {
	__asm__(".symbol_resolver _TIFFClose");
#if defined(__arm64__)
	return __elf_lazy_TIFFClose;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFClose");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFComputeStrip = { 0, "TIFFComputeStrip" };
extern void __elf_lazy_TIFFComputeStrip(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFComputeStrip\n___elf_lazy_TIFFComputeStrip:\n\tadrp x16, ___elf_lazy_symbol_TIFFComputeStrip@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFComputeStrip@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFComputeStrip = { 0, "TIFFComputeStrip" };
__asm__(".text\n.align 2\n.globl _TIFFComputeStrip\n_TIFFComputeStrip:\n\tmflr r0\n\tbcl 20, 31, LTIFFComputeStrip$pb\nLTIFFComputeStrip$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFComputeStrip-LTIFFComputeStrip$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFComputeStrip-LTIFFComputeStrip$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFComputeStrip() {
	__asm__(".symbol_resolver _TIFFComputeStrip");
#if defined(__arm64__)
	return __elf_lazy_TIFFComputeStrip;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFComputeStrip");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFComputeTile = { 0, "TIFFComputeTile" };
extern void __elf_lazy_TIFFComputeTile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFComputeTile\n___elf_lazy_TIFFComputeTile:\n\tadrp x16, ___elf_lazy_symbol_TIFFComputeTile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFComputeTile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFComputeTile = { 0, "TIFFComputeTile" };
__asm__(".text\n.align 2\n.globl _TIFFComputeTile\n_TIFFComputeTile:\n\tmflr r0\n\tbcl 20, 31, LTIFFComputeTile$pb\nLTIFFComputeTile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFComputeTile-LTIFFComputeTile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFComputeTile-LTIFFComputeTile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFComputeTile() {
	__asm__(".symbol_resolver _TIFFComputeTile");
#if defined(__arm64__)
	return __elf_lazy_TIFFComputeTile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFComputeTile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCreateCustomDirectory = { 0, "TIFFCreateCustomDirectory" };
extern void __elf_lazy_TIFFCreateCustomDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFCreateCustomDirectory\n___elf_lazy_TIFFCreateCustomDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFCreateCustomDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFCreateCustomDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCreateCustomDirectory = { 0, "TIFFCreateCustomDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFCreateCustomDirectory\n_TIFFCreateCustomDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFCreateCustomDirectory$pb\nLTIFFCreateCustomDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFCreateCustomDirectory-LTIFFCreateCustomDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFCreateCustomDirectory-LTIFFCreateCustomDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFCreateCustomDirectory() {
	__asm__(".symbol_resolver _TIFFCreateCustomDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFCreateCustomDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFCreateCustomDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCreateDirectory = { 0, "TIFFCreateDirectory" };
extern void __elf_lazy_TIFFCreateDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFCreateDirectory\n___elf_lazy_TIFFCreateDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFCreateDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFCreateDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCreateDirectory = { 0, "TIFFCreateDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFCreateDirectory\n_TIFFCreateDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFCreateDirectory$pb\nLTIFFCreateDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFCreateDirectory-LTIFFCreateDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFCreateDirectory-LTIFFCreateDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFCreateDirectory() {
	__asm__(".symbol_resolver _TIFFCreateDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFCreateDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFCreateDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCreateEXIFDirectory = { 0, "TIFFCreateEXIFDirectory" };
extern void __elf_lazy_TIFFCreateEXIFDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFCreateEXIFDirectory\n___elf_lazy_TIFFCreateEXIFDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFCreateEXIFDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFCreateEXIFDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCreateEXIFDirectory = { 0, "TIFFCreateEXIFDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFCreateEXIFDirectory\n_TIFFCreateEXIFDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFCreateEXIFDirectory$pb\nLTIFFCreateEXIFDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFCreateEXIFDirectory-LTIFFCreateEXIFDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFCreateEXIFDirectory-LTIFFCreateEXIFDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFCreateEXIFDirectory() {
	__asm__(".symbol_resolver _TIFFCreateEXIFDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFCreateEXIFDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFCreateEXIFDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCreateGPSDirectory = { 0, "TIFFCreateGPSDirectory" };
extern void __elf_lazy_TIFFCreateGPSDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFCreateGPSDirectory\n___elf_lazy_TIFFCreateGPSDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFCreateGPSDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFCreateGPSDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCreateGPSDirectory = { 0, "TIFFCreateGPSDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFCreateGPSDirectory\n_TIFFCreateGPSDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFCreateGPSDirectory$pb\nLTIFFCreateGPSDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFCreateGPSDirectory-LTIFFCreateGPSDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFCreateGPSDirectory-LTIFFCreateGPSDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFCreateGPSDirectory() {
	__asm__(".symbol_resolver _TIFFCreateGPSDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFCreateGPSDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFCreateGPSDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCurrentDirOffset = { 0, "TIFFCurrentDirOffset" };
extern void __elf_lazy_TIFFCurrentDirOffset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFCurrentDirOffset\n___elf_lazy_TIFFCurrentDirOffset:\n\tadrp x16, ___elf_lazy_symbol_TIFFCurrentDirOffset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFCurrentDirOffset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCurrentDirOffset = { 0, "TIFFCurrentDirOffset" };
__asm__(".text\n.align 2\n.globl _TIFFCurrentDirOffset\n_TIFFCurrentDirOffset:\n\tmflr r0\n\tbcl 20, 31, LTIFFCurrentDirOffset$pb\nLTIFFCurrentDirOffset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFCurrentDirOffset-LTIFFCurrentDirOffset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFCurrentDirOffset-LTIFFCurrentDirOffset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFCurrentDirOffset() {
	__asm__(".symbol_resolver _TIFFCurrentDirOffset");
#if defined(__arm64__)
	return __elf_lazy_TIFFCurrentDirOffset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFCurrentDirOffset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCurrentDirectory = { 0, "TIFFCurrentDirectory" };
extern void __elf_lazy_TIFFCurrentDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFCurrentDirectory\n___elf_lazy_TIFFCurrentDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFCurrentDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFCurrentDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCurrentDirectory = { 0, "TIFFCurrentDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFCurrentDirectory\n_TIFFCurrentDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFCurrentDirectory$pb\nLTIFFCurrentDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFCurrentDirectory-LTIFFCurrentDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFCurrentDirectory-LTIFFCurrentDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFCurrentDirectory() {
	__asm__(".symbol_resolver _TIFFCurrentDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFCurrentDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFCurrentDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCurrentRow = { 0, "TIFFCurrentRow" };
extern void __elf_lazy_TIFFCurrentRow(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFCurrentRow\n___elf_lazy_TIFFCurrentRow:\n\tadrp x16, ___elf_lazy_symbol_TIFFCurrentRow@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFCurrentRow@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCurrentRow = { 0, "TIFFCurrentRow" };
__asm__(".text\n.align 2\n.globl _TIFFCurrentRow\n_TIFFCurrentRow:\n\tmflr r0\n\tbcl 20, 31, LTIFFCurrentRow$pb\nLTIFFCurrentRow$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFCurrentRow-LTIFFCurrentRow$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFCurrentRow-LTIFFCurrentRow$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFCurrentRow() {
	__asm__(".symbol_resolver _TIFFCurrentRow");
#if defined(__arm64__)
	return __elf_lazy_TIFFCurrentRow;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFCurrentRow");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCurrentStrip = { 0, "TIFFCurrentStrip" };
extern void __elf_lazy_TIFFCurrentStrip(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFCurrentStrip\n___elf_lazy_TIFFCurrentStrip:\n\tadrp x16, ___elf_lazy_symbol_TIFFCurrentStrip@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFCurrentStrip@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCurrentStrip = { 0, "TIFFCurrentStrip" };
__asm__(".text\n.align 2\n.globl _TIFFCurrentStrip\n_TIFFCurrentStrip:\n\tmflr r0\n\tbcl 20, 31, LTIFFCurrentStrip$pb\nLTIFFCurrentStrip$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFCurrentStrip-LTIFFCurrentStrip$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFCurrentStrip-LTIFFCurrentStrip$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFCurrentStrip() {
	__asm__(".symbol_resolver _TIFFCurrentStrip");
#if defined(__arm64__)
	return __elf_lazy_TIFFCurrentStrip;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFCurrentStrip");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCurrentTile = { 0, "TIFFCurrentTile" };
extern void __elf_lazy_TIFFCurrentTile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFCurrentTile\n___elf_lazy_TIFFCurrentTile:\n\tadrp x16, ___elf_lazy_symbol_TIFFCurrentTile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFCurrentTile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFCurrentTile = { 0, "TIFFCurrentTile" };
__asm__(".text\n.align 2\n.globl _TIFFCurrentTile\n_TIFFCurrentTile:\n\tmflr r0\n\tbcl 20, 31, LTIFFCurrentTile$pb\nLTIFFCurrentTile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFCurrentTile-LTIFFCurrentTile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFCurrentTile-LTIFFCurrentTile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFCurrentTile() {
	__asm__(".symbol_resolver _TIFFCurrentTile");
#if defined(__arm64__)
	return __elf_lazy_TIFFCurrentTile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFCurrentTile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFDataWidth = { 0, "TIFFDataWidth" };
extern void __elf_lazy_TIFFDataWidth(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFDataWidth\n___elf_lazy_TIFFDataWidth:\n\tadrp x16, ___elf_lazy_symbol_TIFFDataWidth@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFDataWidth@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFDataWidth = { 0, "TIFFDataWidth" };
__asm__(".text\n.align 2\n.globl _TIFFDataWidth\n_TIFFDataWidth:\n\tmflr r0\n\tbcl 20, 31, LTIFFDataWidth$pb\nLTIFFDataWidth$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFDataWidth-LTIFFDataWidth$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFDataWidth-LTIFFDataWidth$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFDataWidth() {
	__asm__(".symbol_resolver _TIFFDataWidth");
#if defined(__arm64__)
	return __elf_lazy_TIFFDataWidth;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFDataWidth");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFDefaultStripSize = { 0, "TIFFDefaultStripSize" };
extern void __elf_lazy_TIFFDefaultStripSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFDefaultStripSize\n___elf_lazy_TIFFDefaultStripSize:\n\tadrp x16, ___elf_lazy_symbol_TIFFDefaultStripSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFDefaultStripSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFDefaultStripSize = { 0, "TIFFDefaultStripSize" };
__asm__(".text\n.align 2\n.globl _TIFFDefaultStripSize\n_TIFFDefaultStripSize:\n\tmflr r0\n\tbcl 20, 31, LTIFFDefaultStripSize$pb\nLTIFFDefaultStripSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFDefaultStripSize-LTIFFDefaultStripSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFDefaultStripSize-LTIFFDefaultStripSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFDefaultStripSize() {
	__asm__(".symbol_resolver _TIFFDefaultStripSize");
#if defined(__arm64__)
	return __elf_lazy_TIFFDefaultStripSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFDefaultStripSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFDefaultTileSize = { 0, "TIFFDefaultTileSize" };
extern void __elf_lazy_TIFFDefaultTileSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFDefaultTileSize\n___elf_lazy_TIFFDefaultTileSize:\n\tadrp x16, ___elf_lazy_symbol_TIFFDefaultTileSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFDefaultTileSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFDefaultTileSize = { 0, "TIFFDefaultTileSize" };
__asm__(".text\n.align 2\n.globl _TIFFDefaultTileSize\n_TIFFDefaultTileSize:\n\tmflr r0\n\tbcl 20, 31, LTIFFDefaultTileSize$pb\nLTIFFDefaultTileSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFDefaultTileSize-LTIFFDefaultTileSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFDefaultTileSize-LTIFFDefaultTileSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFDefaultTileSize() {
	__asm__(".symbol_resolver _TIFFDefaultTileSize");
#if defined(__arm64__)
	return __elf_lazy_TIFFDefaultTileSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFDefaultTileSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFDeferStrileArrayWriting = { 0, "TIFFDeferStrileArrayWriting" };
extern void __elf_lazy_TIFFDeferStrileArrayWriting(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFDeferStrileArrayWriting\n___elf_lazy_TIFFDeferStrileArrayWriting:\n\tadrp x16, ___elf_lazy_symbol_TIFFDeferStrileArrayWriting@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFDeferStrileArrayWriting@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFDeferStrileArrayWriting = { 0, "TIFFDeferStrileArrayWriting" };
__asm__(".text\n.align 2\n.globl _TIFFDeferStrileArrayWriting\n_TIFFDeferStrileArrayWriting:\n\tmflr r0\n\tbcl 20, 31, LTIFFDeferStrileArrayWriting$pb\nLTIFFDeferStrileArrayWriting$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFDeferStrileArrayWriting-LTIFFDeferStrileArrayWriting$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFDeferStrileArrayWriting-LTIFFDeferStrileArrayWriting$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFDeferStrileArrayWriting() {
	__asm__(".symbol_resolver _TIFFDeferStrileArrayWriting");
#if defined(__arm64__)
	return __elf_lazy_TIFFDeferStrileArrayWriting;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFDeferStrileArrayWriting");
}
#endif

#warning "wrapgen: 'TIFFError' from libtiff.so.6 is variadic. A guest caller passes arguments in a different layout than the host expects and the call will crash. Call it through a hand-written shim that does not forward the variadic tail, or avoid it."
#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFError = { 0, "TIFFError" };
extern void __elf_lazy_TIFFError(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFError\n___elf_lazy_TIFFError:\n\tadrp x16, ___elf_lazy_symbol_TIFFError@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFError@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFError = { 0, "TIFFError" };
__asm__(".text\n.align 2\n.globl _TIFFError\n_TIFFError:\n\tmflr r0\n\tbcl 20, 31, LTIFFError$pb\nLTIFFError$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFError-LTIFFError$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFError-LTIFFError$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFError() {
	__asm__(".symbol_resolver _TIFFError");
#if defined(__arm64__)
	return __elf_lazy_TIFFError;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFError");
}
#endif

#warning "wrapgen: 'TIFFErrorExt' from libtiff.so.6 is variadic. A guest caller passes arguments in a different layout than the host expects and the call will crash. Call it through a hand-written shim that does not forward the variadic tail, or avoid it."
#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFErrorExt = { 0, "TIFFErrorExt" };
extern void __elf_lazy_TIFFErrorExt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFErrorExt\n___elf_lazy_TIFFErrorExt:\n\tadrp x16, ___elf_lazy_symbol_TIFFErrorExt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFErrorExt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFErrorExt = { 0, "TIFFErrorExt" };
__asm__(".text\n.align 2\n.globl _TIFFErrorExt\n_TIFFErrorExt:\n\tmflr r0\n\tbcl 20, 31, LTIFFErrorExt$pb\nLTIFFErrorExt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFErrorExt-LTIFFErrorExt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFErrorExt-LTIFFErrorExt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFErrorExt() {
	__asm__(".symbol_resolver _TIFFErrorExt");
#if defined(__arm64__)
	return __elf_lazy_TIFFErrorExt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFErrorExt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFErrorExtR = { 0, "TIFFErrorExtR" };
extern void __elf_lazy_TIFFErrorExtR(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFErrorExtR\n___elf_lazy_TIFFErrorExtR:\n\tadrp x16, ___elf_lazy_symbol_TIFFErrorExtR@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFErrorExtR@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFErrorExtR = { 0, "TIFFErrorExtR" };
__asm__(".text\n.align 2\n.globl _TIFFErrorExtR\n_TIFFErrorExtR:\n\tmflr r0\n\tbcl 20, 31, LTIFFErrorExtR$pb\nLTIFFErrorExtR$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFErrorExtR-LTIFFErrorExtR$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFErrorExtR-LTIFFErrorExtR$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFErrorExtR() {
	__asm__(".symbol_resolver _TIFFErrorExtR");
#if defined(__arm64__)
	return __elf_lazy_TIFFErrorExtR;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFErrorExtR");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFdOpen = { 0, "TIFFFdOpen" };
extern void __elf_lazy_TIFFFdOpen(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFdOpen\n___elf_lazy_TIFFFdOpen:\n\tadrp x16, ___elf_lazy_symbol_TIFFFdOpen@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFdOpen@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFdOpen = { 0, "TIFFFdOpen" };
__asm__(".text\n.align 2\n.globl _TIFFFdOpen\n_TIFFFdOpen:\n\tmflr r0\n\tbcl 20, 31, LTIFFFdOpen$pb\nLTIFFFdOpen$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFdOpen-LTIFFFdOpen$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFdOpen-LTIFFFdOpen$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFdOpen() {
	__asm__(".symbol_resolver _TIFFFdOpen");
#if defined(__arm64__)
	return __elf_lazy_TIFFFdOpen;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFdOpen");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFdOpenExt = { 0, "TIFFFdOpenExt" };
extern void __elf_lazy_TIFFFdOpenExt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFdOpenExt\n___elf_lazy_TIFFFdOpenExt:\n\tadrp x16, ___elf_lazy_symbol_TIFFFdOpenExt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFdOpenExt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFdOpenExt = { 0, "TIFFFdOpenExt" };
__asm__(".text\n.align 2\n.globl _TIFFFdOpenExt\n_TIFFFdOpenExt:\n\tmflr r0\n\tbcl 20, 31, LTIFFFdOpenExt$pb\nLTIFFFdOpenExt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFdOpenExt-LTIFFFdOpenExt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFdOpenExt-LTIFFFdOpenExt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFdOpenExt() {
	__asm__(".symbol_resolver _TIFFFdOpenExt");
#if defined(__arm64__)
	return __elf_lazy_TIFFFdOpenExt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFdOpenExt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldDataType = { 0, "TIFFFieldDataType" };
extern void __elf_lazy_TIFFFieldDataType(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFieldDataType\n___elf_lazy_TIFFFieldDataType:\n\tadrp x16, ___elf_lazy_symbol_TIFFFieldDataType@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFieldDataType@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldDataType = { 0, "TIFFFieldDataType" };
__asm__(".text\n.align 2\n.globl _TIFFFieldDataType\n_TIFFFieldDataType:\n\tmflr r0\n\tbcl 20, 31, LTIFFFieldDataType$pb\nLTIFFFieldDataType$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFieldDataType-LTIFFFieldDataType$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFieldDataType-LTIFFFieldDataType$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFieldDataType() {
	__asm__(".symbol_resolver _TIFFFieldDataType");
#if defined(__arm64__)
	return __elf_lazy_TIFFFieldDataType;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFieldDataType");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldIsAnonymous = { 0, "TIFFFieldIsAnonymous" };
extern void __elf_lazy_TIFFFieldIsAnonymous(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFieldIsAnonymous\n___elf_lazy_TIFFFieldIsAnonymous:\n\tadrp x16, ___elf_lazy_symbol_TIFFFieldIsAnonymous@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFieldIsAnonymous@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldIsAnonymous = { 0, "TIFFFieldIsAnonymous" };
__asm__(".text\n.align 2\n.globl _TIFFFieldIsAnonymous\n_TIFFFieldIsAnonymous:\n\tmflr r0\n\tbcl 20, 31, LTIFFFieldIsAnonymous$pb\nLTIFFFieldIsAnonymous$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFieldIsAnonymous-LTIFFFieldIsAnonymous$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFieldIsAnonymous-LTIFFFieldIsAnonymous$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFieldIsAnonymous() {
	__asm__(".symbol_resolver _TIFFFieldIsAnonymous");
#if defined(__arm64__)
	return __elf_lazy_TIFFFieldIsAnonymous;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFieldIsAnonymous");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldName = { 0, "TIFFFieldName" };
extern void __elf_lazy_TIFFFieldName(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFieldName\n___elf_lazy_TIFFFieldName:\n\tadrp x16, ___elf_lazy_symbol_TIFFFieldName@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFieldName@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldName = { 0, "TIFFFieldName" };
__asm__(".text\n.align 2\n.globl _TIFFFieldName\n_TIFFFieldName:\n\tmflr r0\n\tbcl 20, 31, LTIFFFieldName$pb\nLTIFFFieldName$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFieldName-LTIFFFieldName$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFieldName-LTIFFFieldName$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFieldName() {
	__asm__(".symbol_resolver _TIFFFieldName");
#if defined(__arm64__)
	return __elf_lazy_TIFFFieldName;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFieldName");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldPassCount = { 0, "TIFFFieldPassCount" };
extern void __elf_lazy_TIFFFieldPassCount(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFieldPassCount\n___elf_lazy_TIFFFieldPassCount:\n\tadrp x16, ___elf_lazy_symbol_TIFFFieldPassCount@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFieldPassCount@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldPassCount = { 0, "TIFFFieldPassCount" };
__asm__(".text\n.align 2\n.globl _TIFFFieldPassCount\n_TIFFFieldPassCount:\n\tmflr r0\n\tbcl 20, 31, LTIFFFieldPassCount$pb\nLTIFFFieldPassCount$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFieldPassCount-LTIFFFieldPassCount$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFieldPassCount-LTIFFFieldPassCount$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFieldPassCount() {
	__asm__(".symbol_resolver _TIFFFieldPassCount");
#if defined(__arm64__)
	return __elf_lazy_TIFFFieldPassCount;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFieldPassCount");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldReadCount = { 0, "TIFFFieldReadCount" };
extern void __elf_lazy_TIFFFieldReadCount(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFieldReadCount\n___elf_lazy_TIFFFieldReadCount:\n\tadrp x16, ___elf_lazy_symbol_TIFFFieldReadCount@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFieldReadCount@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldReadCount = { 0, "TIFFFieldReadCount" };
__asm__(".text\n.align 2\n.globl _TIFFFieldReadCount\n_TIFFFieldReadCount:\n\tmflr r0\n\tbcl 20, 31, LTIFFFieldReadCount$pb\nLTIFFFieldReadCount$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFieldReadCount-LTIFFFieldReadCount$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFieldReadCount-LTIFFFieldReadCount$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFieldReadCount() {
	__asm__(".symbol_resolver _TIFFFieldReadCount");
#if defined(__arm64__)
	return __elf_lazy_TIFFFieldReadCount;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFieldReadCount");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldSetGetCountSize = { 0, "TIFFFieldSetGetCountSize" };
extern void __elf_lazy_TIFFFieldSetGetCountSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFieldSetGetCountSize\n___elf_lazy_TIFFFieldSetGetCountSize:\n\tadrp x16, ___elf_lazy_symbol_TIFFFieldSetGetCountSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFieldSetGetCountSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldSetGetCountSize = { 0, "TIFFFieldSetGetCountSize" };
__asm__(".text\n.align 2\n.globl _TIFFFieldSetGetCountSize\n_TIFFFieldSetGetCountSize:\n\tmflr r0\n\tbcl 20, 31, LTIFFFieldSetGetCountSize$pb\nLTIFFFieldSetGetCountSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFieldSetGetCountSize-LTIFFFieldSetGetCountSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFieldSetGetCountSize-LTIFFFieldSetGetCountSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFieldSetGetCountSize() {
	__asm__(".symbol_resolver _TIFFFieldSetGetCountSize");
#if defined(__arm64__)
	return __elf_lazy_TIFFFieldSetGetCountSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFieldSetGetCountSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldSetGetSize = { 0, "TIFFFieldSetGetSize" };
extern void __elf_lazy_TIFFFieldSetGetSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFieldSetGetSize\n___elf_lazy_TIFFFieldSetGetSize:\n\tadrp x16, ___elf_lazy_symbol_TIFFFieldSetGetSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFieldSetGetSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldSetGetSize = { 0, "TIFFFieldSetGetSize" };
__asm__(".text\n.align 2\n.globl _TIFFFieldSetGetSize\n_TIFFFieldSetGetSize:\n\tmflr r0\n\tbcl 20, 31, LTIFFFieldSetGetSize$pb\nLTIFFFieldSetGetSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFieldSetGetSize-LTIFFFieldSetGetSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFieldSetGetSize-LTIFFFieldSetGetSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFieldSetGetSize() {
	__asm__(".symbol_resolver _TIFFFieldSetGetSize");
#if defined(__arm64__)
	return __elf_lazy_TIFFFieldSetGetSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFieldSetGetSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldTag = { 0, "TIFFFieldTag" };
extern void __elf_lazy_TIFFFieldTag(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFieldTag\n___elf_lazy_TIFFFieldTag:\n\tadrp x16, ___elf_lazy_symbol_TIFFFieldTag@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFieldTag@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldTag = { 0, "TIFFFieldTag" };
__asm__(".text\n.align 2\n.globl _TIFFFieldTag\n_TIFFFieldTag:\n\tmflr r0\n\tbcl 20, 31, LTIFFFieldTag$pb\nLTIFFFieldTag$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFieldTag-LTIFFFieldTag$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFieldTag-LTIFFFieldTag$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFieldTag() {
	__asm__(".symbol_resolver _TIFFFieldTag");
#if defined(__arm64__)
	return __elf_lazy_TIFFFieldTag;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFieldTag");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldWithName = { 0, "TIFFFieldWithName" };
extern void __elf_lazy_TIFFFieldWithName(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFieldWithName\n___elf_lazy_TIFFFieldWithName:\n\tadrp x16, ___elf_lazy_symbol_TIFFFieldWithName@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFieldWithName@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldWithName = { 0, "TIFFFieldWithName" };
__asm__(".text\n.align 2\n.globl _TIFFFieldWithName\n_TIFFFieldWithName:\n\tmflr r0\n\tbcl 20, 31, LTIFFFieldWithName$pb\nLTIFFFieldWithName$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFieldWithName-LTIFFFieldWithName$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFieldWithName-LTIFFFieldWithName$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFieldWithName() {
	__asm__(".symbol_resolver _TIFFFieldWithName");
#if defined(__arm64__)
	return __elf_lazy_TIFFFieldWithName;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFieldWithName");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldWithTag = { 0, "TIFFFieldWithTag" };
extern void __elf_lazy_TIFFFieldWithTag(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFieldWithTag\n___elf_lazy_TIFFFieldWithTag:\n\tadrp x16, ___elf_lazy_symbol_TIFFFieldWithTag@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFieldWithTag@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldWithTag = { 0, "TIFFFieldWithTag" };
__asm__(".text\n.align 2\n.globl _TIFFFieldWithTag\n_TIFFFieldWithTag:\n\tmflr r0\n\tbcl 20, 31, LTIFFFieldWithTag$pb\nLTIFFFieldWithTag$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFieldWithTag-LTIFFFieldWithTag$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFieldWithTag-LTIFFFieldWithTag$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFieldWithTag() {
	__asm__(".symbol_resolver _TIFFFieldWithTag");
#if defined(__arm64__)
	return __elf_lazy_TIFFFieldWithTag;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFieldWithTag");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldWriteCount = { 0, "TIFFFieldWriteCount" };
extern void __elf_lazy_TIFFFieldWriteCount(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFieldWriteCount\n___elf_lazy_TIFFFieldWriteCount:\n\tadrp x16, ___elf_lazy_symbol_TIFFFieldWriteCount@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFieldWriteCount@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFieldWriteCount = { 0, "TIFFFieldWriteCount" };
__asm__(".text\n.align 2\n.globl _TIFFFieldWriteCount\n_TIFFFieldWriteCount:\n\tmflr r0\n\tbcl 20, 31, LTIFFFieldWriteCount$pb\nLTIFFFieldWriteCount$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFieldWriteCount-LTIFFFieldWriteCount$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFieldWriteCount-LTIFFFieldWriteCount$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFieldWriteCount() {
	__asm__(".symbol_resolver _TIFFFieldWriteCount");
#if defined(__arm64__)
	return __elf_lazy_TIFFFieldWriteCount;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFieldWriteCount");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFileName = { 0, "TIFFFileName" };
extern void __elf_lazy_TIFFFileName(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFileName\n___elf_lazy_TIFFFileName:\n\tadrp x16, ___elf_lazy_symbol_TIFFFileName@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFileName@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFileName = { 0, "TIFFFileName" };
__asm__(".text\n.align 2\n.globl _TIFFFileName\n_TIFFFileName:\n\tmflr r0\n\tbcl 20, 31, LTIFFFileName$pb\nLTIFFFileName$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFileName-LTIFFFileName$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFileName-LTIFFFileName$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFileName() {
	__asm__(".symbol_resolver _TIFFFileName");
#if defined(__arm64__)
	return __elf_lazy_TIFFFileName;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFileName");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFileno = { 0, "TIFFFileno" };
extern void __elf_lazy_TIFFFileno(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFileno\n___elf_lazy_TIFFFileno:\n\tadrp x16, ___elf_lazy_symbol_TIFFFileno@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFileno@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFileno = { 0, "TIFFFileno" };
__asm__(".text\n.align 2\n.globl _TIFFFileno\n_TIFFFileno:\n\tmflr r0\n\tbcl 20, 31, LTIFFFileno$pb\nLTIFFFileno$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFileno-LTIFFFileno$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFileno-LTIFFFileno$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFileno() {
	__asm__(".symbol_resolver _TIFFFileno");
#if defined(__arm64__)
	return __elf_lazy_TIFFFileno;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFileno");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFindCODEC = { 0, "TIFFFindCODEC" };
extern void __elf_lazy_TIFFFindCODEC(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFindCODEC\n___elf_lazy_TIFFFindCODEC:\n\tadrp x16, ___elf_lazy_symbol_TIFFFindCODEC@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFindCODEC@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFindCODEC = { 0, "TIFFFindCODEC" };
__asm__(".text\n.align 2\n.globl _TIFFFindCODEC\n_TIFFFindCODEC:\n\tmflr r0\n\tbcl 20, 31, LTIFFFindCODEC$pb\nLTIFFFindCODEC$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFindCODEC-LTIFFFindCODEC$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFindCODEC-LTIFFFindCODEC$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFindCODEC() {
	__asm__(".symbol_resolver _TIFFFindCODEC");
#if defined(__arm64__)
	return __elf_lazy_TIFFFindCODEC;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFindCODEC");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFindField = { 0, "TIFFFindField" };
extern void __elf_lazy_TIFFFindField(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFindField\n___elf_lazy_TIFFFindField:\n\tadrp x16, ___elf_lazy_symbol_TIFFFindField@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFindField@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFindField = { 0, "TIFFFindField" };
__asm__(".text\n.align 2\n.globl _TIFFFindField\n_TIFFFindField:\n\tmflr r0\n\tbcl 20, 31, LTIFFFindField$pb\nLTIFFFindField$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFindField-LTIFFFindField$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFindField-LTIFFFindField$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFindField() {
	__asm__(".symbol_resolver _TIFFFindField");
#if defined(__arm64__)
	return __elf_lazy_TIFFFindField;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFindField");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFlush = { 0, "TIFFFlush" };
extern void __elf_lazy_TIFFFlush(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFlush\n___elf_lazy_TIFFFlush:\n\tadrp x16, ___elf_lazy_symbol_TIFFFlush@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFlush@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFlush = { 0, "TIFFFlush" };
__asm__(".text\n.align 2\n.globl _TIFFFlush\n_TIFFFlush:\n\tmflr r0\n\tbcl 20, 31, LTIFFFlush$pb\nLTIFFFlush$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFlush-LTIFFFlush$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFlush-LTIFFFlush$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFlush() {
	__asm__(".symbol_resolver _TIFFFlush");
#if defined(__arm64__)
	return __elf_lazy_TIFFFlush;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFlush");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFlushData = { 0, "TIFFFlushData" };
extern void __elf_lazy_TIFFFlushData(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFlushData\n___elf_lazy_TIFFFlushData:\n\tadrp x16, ___elf_lazy_symbol_TIFFFlushData@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFlushData@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFlushData = { 0, "TIFFFlushData" };
__asm__(".text\n.align 2\n.globl _TIFFFlushData\n_TIFFFlushData:\n\tmflr r0\n\tbcl 20, 31, LTIFFFlushData$pb\nLTIFFFlushData$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFlushData-LTIFFFlushData$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFlushData-LTIFFFlushData$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFlushData() {
	__asm__(".symbol_resolver _TIFFFlushData");
#if defined(__arm64__)
	return __elf_lazy_TIFFFlushData;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFlushData");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFForceStrileArrayWriting = { 0, "TIFFForceStrileArrayWriting" };
extern void __elf_lazy_TIFFForceStrileArrayWriting(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFForceStrileArrayWriting\n___elf_lazy_TIFFForceStrileArrayWriting:\n\tadrp x16, ___elf_lazy_symbol_TIFFForceStrileArrayWriting@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFForceStrileArrayWriting@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFForceStrileArrayWriting = { 0, "TIFFForceStrileArrayWriting" };
__asm__(".text\n.align 2\n.globl _TIFFForceStrileArrayWriting\n_TIFFForceStrileArrayWriting:\n\tmflr r0\n\tbcl 20, 31, LTIFFForceStrileArrayWriting$pb\nLTIFFForceStrileArrayWriting$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFForceStrileArrayWriting-LTIFFForceStrileArrayWriting$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFForceStrileArrayWriting-LTIFFForceStrileArrayWriting$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFForceStrileArrayWriting() {
	__asm__(".symbol_resolver _TIFFForceStrileArrayWriting");
#if defined(__arm64__)
	return __elf_lazy_TIFFForceStrileArrayWriting;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFForceStrileArrayWriting");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFreeDirectory = { 0, "TIFFFreeDirectory" };
extern void __elf_lazy_TIFFFreeDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFFreeDirectory\n___elf_lazy_TIFFFreeDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFFreeDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFFreeDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFFreeDirectory = { 0, "TIFFFreeDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFFreeDirectory\n_TIFFFreeDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFFreeDirectory$pb\nLTIFFFreeDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFFreeDirectory-LTIFFFreeDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFFreeDirectory-LTIFFFreeDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFFreeDirectory() {
	__asm__(".symbol_resolver _TIFFFreeDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFFreeDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFFreeDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetBitRevTable = { 0, "TIFFGetBitRevTable" };
extern void __elf_lazy_TIFFGetBitRevTable(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetBitRevTable\n___elf_lazy_TIFFGetBitRevTable:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetBitRevTable@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetBitRevTable@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetBitRevTable = { 0, "TIFFGetBitRevTable" };
__asm__(".text\n.align 2\n.globl _TIFFGetBitRevTable\n_TIFFGetBitRevTable:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetBitRevTable$pb\nLTIFFGetBitRevTable$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetBitRevTable-LTIFFGetBitRevTable$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetBitRevTable-LTIFFGetBitRevTable$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetBitRevTable() {
	__asm__(".symbol_resolver _TIFFGetBitRevTable");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetBitRevTable;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetBitRevTable");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetClientInfo = { 0, "TIFFGetClientInfo" };
extern void __elf_lazy_TIFFGetClientInfo(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetClientInfo\n___elf_lazy_TIFFGetClientInfo:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetClientInfo@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetClientInfo@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetClientInfo = { 0, "TIFFGetClientInfo" };
__asm__(".text\n.align 2\n.globl _TIFFGetClientInfo\n_TIFFGetClientInfo:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetClientInfo$pb\nLTIFFGetClientInfo$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetClientInfo-LTIFFGetClientInfo$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetClientInfo-LTIFFGetClientInfo$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetClientInfo() {
	__asm__(".symbol_resolver _TIFFGetClientInfo");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetClientInfo;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetClientInfo");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetCloseProc = { 0, "TIFFGetCloseProc" };
extern void __elf_lazy_TIFFGetCloseProc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetCloseProc\n___elf_lazy_TIFFGetCloseProc:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetCloseProc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetCloseProc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetCloseProc = { 0, "TIFFGetCloseProc" };
__asm__(".text\n.align 2\n.globl _TIFFGetCloseProc\n_TIFFGetCloseProc:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetCloseProc$pb\nLTIFFGetCloseProc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetCloseProc-LTIFFGetCloseProc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetCloseProc-LTIFFGetCloseProc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetCloseProc() {
	__asm__(".symbol_resolver _TIFFGetCloseProc");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetCloseProc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetCloseProc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetConfiguredCODECs = { 0, "TIFFGetConfiguredCODECs" };
extern void __elf_lazy_TIFFGetConfiguredCODECs(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetConfiguredCODECs\n___elf_lazy_TIFFGetConfiguredCODECs:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetConfiguredCODECs@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetConfiguredCODECs@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetConfiguredCODECs = { 0, "TIFFGetConfiguredCODECs" };
__asm__(".text\n.align 2\n.globl _TIFFGetConfiguredCODECs\n_TIFFGetConfiguredCODECs:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetConfiguredCODECs$pb\nLTIFFGetConfiguredCODECs$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetConfiguredCODECs-LTIFFGetConfiguredCODECs$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetConfiguredCODECs-LTIFFGetConfiguredCODECs$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetConfiguredCODECs() {
	__asm__(".symbol_resolver _TIFFGetConfiguredCODECs");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetConfiguredCODECs;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetConfiguredCODECs");
}
#endif

#warning "wrapgen: 'TIFFGetField' from libtiff.so.6 is variadic. A guest caller passes arguments in a different layout than the host expects and the call will crash. Call it through a hand-written shim that does not forward the variadic tail, or avoid it."
#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetField = { 0, "TIFFGetField" };
extern void __elf_lazy_TIFFGetField(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetField\n___elf_lazy_TIFFGetField:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetField@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetField@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetField = { 0, "TIFFGetField" };
__asm__(".text\n.align 2\n.globl _TIFFGetField\n_TIFFGetField:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetField$pb\nLTIFFGetField$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetField-LTIFFGetField$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetField-LTIFFGetField$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetField() {
	__asm__(".symbol_resolver _TIFFGetField");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetField;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetField");
}
#endif

#warning "wrapgen: 'TIFFGetFieldDefaulted' from libtiff.so.6 is variadic. A guest caller passes arguments in a different layout than the host expects and the call will crash. Call it through a hand-written shim that does not forward the variadic tail, or avoid it."
#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetFieldDefaulted = { 0, "TIFFGetFieldDefaulted" };
extern void __elf_lazy_TIFFGetFieldDefaulted(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetFieldDefaulted\n___elf_lazy_TIFFGetFieldDefaulted:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetFieldDefaulted@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetFieldDefaulted@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetFieldDefaulted = { 0, "TIFFGetFieldDefaulted" };
__asm__(".text\n.align 2\n.globl _TIFFGetFieldDefaulted\n_TIFFGetFieldDefaulted:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetFieldDefaulted$pb\nLTIFFGetFieldDefaulted$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetFieldDefaulted-LTIFFGetFieldDefaulted$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetFieldDefaulted-LTIFFGetFieldDefaulted$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetFieldDefaulted() {
	__asm__(".symbol_resolver _TIFFGetFieldDefaulted");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetFieldDefaulted;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetFieldDefaulted");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetMapFileProc = { 0, "TIFFGetMapFileProc" };
extern void __elf_lazy_TIFFGetMapFileProc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetMapFileProc\n___elf_lazy_TIFFGetMapFileProc:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetMapFileProc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetMapFileProc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetMapFileProc = { 0, "TIFFGetMapFileProc" };
__asm__(".text\n.align 2\n.globl _TIFFGetMapFileProc\n_TIFFGetMapFileProc:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetMapFileProc$pb\nLTIFFGetMapFileProc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetMapFileProc-LTIFFGetMapFileProc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetMapFileProc-LTIFFGetMapFileProc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetMapFileProc() {
	__asm__(".symbol_resolver _TIFFGetMapFileProc");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetMapFileProc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetMapFileProc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetMaxCompressionRatio = { 0, "TIFFGetMaxCompressionRatio" };
extern void __elf_lazy_TIFFGetMaxCompressionRatio(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetMaxCompressionRatio\n___elf_lazy_TIFFGetMaxCompressionRatio:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetMaxCompressionRatio@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetMaxCompressionRatio@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetMaxCompressionRatio = { 0, "TIFFGetMaxCompressionRatio" };
__asm__(".text\n.align 2\n.globl _TIFFGetMaxCompressionRatio\n_TIFFGetMaxCompressionRatio:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetMaxCompressionRatio$pb\nLTIFFGetMaxCompressionRatio$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetMaxCompressionRatio-LTIFFGetMaxCompressionRatio$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetMaxCompressionRatio-LTIFFGetMaxCompressionRatio$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetMaxCompressionRatio() {
	__asm__(".symbol_resolver _TIFFGetMaxCompressionRatio");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetMaxCompressionRatio;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetMaxCompressionRatio");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetMode = { 0, "TIFFGetMode" };
extern void __elf_lazy_TIFFGetMode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetMode\n___elf_lazy_TIFFGetMode:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetMode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetMode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetMode = { 0, "TIFFGetMode" };
__asm__(".text\n.align 2\n.globl _TIFFGetMode\n_TIFFGetMode:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetMode$pb\nLTIFFGetMode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetMode-LTIFFGetMode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetMode-LTIFFGetMode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetMode() {
	__asm__(".symbol_resolver _TIFFGetMode");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetMode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetMode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetReadProc = { 0, "TIFFGetReadProc" };
extern void __elf_lazy_TIFFGetReadProc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetReadProc\n___elf_lazy_TIFFGetReadProc:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetReadProc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetReadProc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetReadProc = { 0, "TIFFGetReadProc" };
__asm__(".text\n.align 2\n.globl _TIFFGetReadProc\n_TIFFGetReadProc:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetReadProc$pb\nLTIFFGetReadProc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetReadProc-LTIFFGetReadProc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetReadProc-LTIFFGetReadProc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetReadProc() {
	__asm__(".symbol_resolver _TIFFGetReadProc");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetReadProc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetReadProc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetSeekProc = { 0, "TIFFGetSeekProc" };
extern void __elf_lazy_TIFFGetSeekProc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetSeekProc\n___elf_lazy_TIFFGetSeekProc:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetSeekProc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetSeekProc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetSeekProc = { 0, "TIFFGetSeekProc" };
__asm__(".text\n.align 2\n.globl _TIFFGetSeekProc\n_TIFFGetSeekProc:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetSeekProc$pb\nLTIFFGetSeekProc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetSeekProc-LTIFFGetSeekProc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetSeekProc-LTIFFGetSeekProc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetSeekProc() {
	__asm__(".symbol_resolver _TIFFGetSeekProc");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetSeekProc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetSeekProc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetSizeProc = { 0, "TIFFGetSizeProc" };
extern void __elf_lazy_TIFFGetSizeProc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetSizeProc\n___elf_lazy_TIFFGetSizeProc:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetSizeProc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetSizeProc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetSizeProc = { 0, "TIFFGetSizeProc" };
__asm__(".text\n.align 2\n.globl _TIFFGetSizeProc\n_TIFFGetSizeProc:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetSizeProc$pb\nLTIFFGetSizeProc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetSizeProc-LTIFFGetSizeProc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetSizeProc-LTIFFGetSizeProc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetSizeProc() {
	__asm__(".symbol_resolver _TIFFGetSizeProc");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetSizeProc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetSizeProc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetStrileByteCount = { 0, "TIFFGetStrileByteCount" };
extern void __elf_lazy_TIFFGetStrileByteCount(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetStrileByteCount\n___elf_lazy_TIFFGetStrileByteCount:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetStrileByteCount@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetStrileByteCount@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetStrileByteCount = { 0, "TIFFGetStrileByteCount" };
__asm__(".text\n.align 2\n.globl _TIFFGetStrileByteCount\n_TIFFGetStrileByteCount:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetStrileByteCount$pb\nLTIFFGetStrileByteCount$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetStrileByteCount-LTIFFGetStrileByteCount$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetStrileByteCount-LTIFFGetStrileByteCount$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetStrileByteCount() {
	__asm__(".symbol_resolver _TIFFGetStrileByteCount");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetStrileByteCount;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetStrileByteCount");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetStrileByteCountWithErr = { 0, "TIFFGetStrileByteCountWithErr" };
extern void __elf_lazy_TIFFGetStrileByteCountWithErr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetStrileByteCountWithErr\n___elf_lazy_TIFFGetStrileByteCountWithErr:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetStrileByteCountWithErr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetStrileByteCountWithErr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetStrileByteCountWithErr = { 0, "TIFFGetStrileByteCountWithErr" };
__asm__(".text\n.align 2\n.globl _TIFFGetStrileByteCountWithErr\n_TIFFGetStrileByteCountWithErr:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetStrileByteCountWithErr$pb\nLTIFFGetStrileByteCountWithErr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetStrileByteCountWithErr-LTIFFGetStrileByteCountWithErr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetStrileByteCountWithErr-LTIFFGetStrileByteCountWithErr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetStrileByteCountWithErr() {
	__asm__(".symbol_resolver _TIFFGetStrileByteCountWithErr");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetStrileByteCountWithErr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetStrileByteCountWithErr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetStrileOffset = { 0, "TIFFGetStrileOffset" };
extern void __elf_lazy_TIFFGetStrileOffset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetStrileOffset\n___elf_lazy_TIFFGetStrileOffset:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetStrileOffset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetStrileOffset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetStrileOffset = { 0, "TIFFGetStrileOffset" };
__asm__(".text\n.align 2\n.globl _TIFFGetStrileOffset\n_TIFFGetStrileOffset:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetStrileOffset$pb\nLTIFFGetStrileOffset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetStrileOffset-LTIFFGetStrileOffset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetStrileOffset-LTIFFGetStrileOffset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetStrileOffset() {
	__asm__(".symbol_resolver _TIFFGetStrileOffset");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetStrileOffset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetStrileOffset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetStrileOffsetWithErr = { 0, "TIFFGetStrileOffsetWithErr" };
extern void __elf_lazy_TIFFGetStrileOffsetWithErr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetStrileOffsetWithErr\n___elf_lazy_TIFFGetStrileOffsetWithErr:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetStrileOffsetWithErr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetStrileOffsetWithErr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetStrileOffsetWithErr = { 0, "TIFFGetStrileOffsetWithErr" };
__asm__(".text\n.align 2\n.globl _TIFFGetStrileOffsetWithErr\n_TIFFGetStrileOffsetWithErr:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetStrileOffsetWithErr$pb\nLTIFFGetStrileOffsetWithErr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetStrileOffsetWithErr-LTIFFGetStrileOffsetWithErr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetStrileOffsetWithErr-LTIFFGetStrileOffsetWithErr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetStrileOffsetWithErr() {
	__asm__(".symbol_resolver _TIFFGetStrileOffsetWithErr");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetStrileOffsetWithErr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetStrileOffsetWithErr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetTagListCount = { 0, "TIFFGetTagListCount" };
extern void __elf_lazy_TIFFGetTagListCount(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetTagListCount\n___elf_lazy_TIFFGetTagListCount:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetTagListCount@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetTagListCount@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetTagListCount = { 0, "TIFFGetTagListCount" };
__asm__(".text\n.align 2\n.globl _TIFFGetTagListCount\n_TIFFGetTagListCount:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetTagListCount$pb\nLTIFFGetTagListCount$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetTagListCount-LTIFFGetTagListCount$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetTagListCount-LTIFFGetTagListCount$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetTagListCount() {
	__asm__(".symbol_resolver _TIFFGetTagListCount");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetTagListCount;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetTagListCount");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetTagListEntry = { 0, "TIFFGetTagListEntry" };
extern void __elf_lazy_TIFFGetTagListEntry(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetTagListEntry\n___elf_lazy_TIFFGetTagListEntry:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetTagListEntry@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetTagListEntry@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetTagListEntry = { 0, "TIFFGetTagListEntry" };
__asm__(".text\n.align 2\n.globl _TIFFGetTagListEntry\n_TIFFGetTagListEntry:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetTagListEntry$pb\nLTIFFGetTagListEntry$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetTagListEntry-LTIFFGetTagListEntry$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetTagListEntry-LTIFFGetTagListEntry$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetTagListEntry() {
	__asm__(".symbol_resolver _TIFFGetTagListEntry");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetTagListEntry;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetTagListEntry");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetUnmapFileProc = { 0, "TIFFGetUnmapFileProc" };
extern void __elf_lazy_TIFFGetUnmapFileProc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetUnmapFileProc\n___elf_lazy_TIFFGetUnmapFileProc:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetUnmapFileProc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetUnmapFileProc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetUnmapFileProc = { 0, "TIFFGetUnmapFileProc" };
__asm__(".text\n.align 2\n.globl _TIFFGetUnmapFileProc\n_TIFFGetUnmapFileProc:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetUnmapFileProc$pb\nLTIFFGetUnmapFileProc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetUnmapFileProc-LTIFFGetUnmapFileProc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetUnmapFileProc-LTIFFGetUnmapFileProc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetUnmapFileProc() {
	__asm__(".symbol_resolver _TIFFGetUnmapFileProc");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetUnmapFileProc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetUnmapFileProc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetVersion = { 0, "TIFFGetVersion" };
extern void __elf_lazy_TIFFGetVersion(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetVersion\n___elf_lazy_TIFFGetVersion:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetVersion@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetVersion@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetVersion = { 0, "TIFFGetVersion" };
__asm__(".text\n.align 2\n.globl _TIFFGetVersion\n_TIFFGetVersion:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetVersion$pb\nLTIFFGetVersion$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetVersion-LTIFFGetVersion$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetVersion-LTIFFGetVersion$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetVersion() {
	__asm__(".symbol_resolver _TIFFGetVersion");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetVersion;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetVersion");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetWriteProc = { 0, "TIFFGetWriteProc" };
extern void __elf_lazy_TIFFGetWriteProc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFGetWriteProc\n___elf_lazy_TIFFGetWriteProc:\n\tadrp x16, ___elf_lazy_symbol_TIFFGetWriteProc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFGetWriteProc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFGetWriteProc = { 0, "TIFFGetWriteProc" };
__asm__(".text\n.align 2\n.globl _TIFFGetWriteProc\n_TIFFGetWriteProc:\n\tmflr r0\n\tbcl 20, 31, LTIFFGetWriteProc$pb\nLTIFFGetWriteProc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFGetWriteProc-LTIFFGetWriteProc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFGetWriteProc-LTIFFGetWriteProc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFGetWriteProc() {
	__asm__(".symbol_resolver _TIFFGetWriteProc");
#if defined(__arm64__)
	return __elf_lazy_TIFFGetWriteProc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFGetWriteProc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFIsBigEndian = { 0, "TIFFIsBigEndian" };
extern void __elf_lazy_TIFFIsBigEndian(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFIsBigEndian\n___elf_lazy_TIFFIsBigEndian:\n\tadrp x16, ___elf_lazy_symbol_TIFFIsBigEndian@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFIsBigEndian@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFIsBigEndian = { 0, "TIFFIsBigEndian" };
__asm__(".text\n.align 2\n.globl _TIFFIsBigEndian\n_TIFFIsBigEndian:\n\tmflr r0\n\tbcl 20, 31, LTIFFIsBigEndian$pb\nLTIFFIsBigEndian$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFIsBigEndian-LTIFFIsBigEndian$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFIsBigEndian-LTIFFIsBigEndian$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFIsBigEndian() {
	__asm__(".symbol_resolver _TIFFIsBigEndian");
#if defined(__arm64__)
	return __elf_lazy_TIFFIsBigEndian;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFIsBigEndian");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFIsBigTIFF = { 0, "TIFFIsBigTIFF" };
extern void __elf_lazy_TIFFIsBigTIFF(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFIsBigTIFF\n___elf_lazy_TIFFIsBigTIFF:\n\tadrp x16, ___elf_lazy_symbol_TIFFIsBigTIFF@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFIsBigTIFF@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFIsBigTIFF = { 0, "TIFFIsBigTIFF" };
__asm__(".text\n.align 2\n.globl _TIFFIsBigTIFF\n_TIFFIsBigTIFF:\n\tmflr r0\n\tbcl 20, 31, LTIFFIsBigTIFF$pb\nLTIFFIsBigTIFF$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFIsBigTIFF-LTIFFIsBigTIFF$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFIsBigTIFF-LTIFFIsBigTIFF$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFIsBigTIFF() {
	__asm__(".symbol_resolver _TIFFIsBigTIFF");
#if defined(__arm64__)
	return __elf_lazy_TIFFIsBigTIFF;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFIsBigTIFF");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFIsByteSwapped = { 0, "TIFFIsByteSwapped" };
extern void __elf_lazy_TIFFIsByteSwapped(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFIsByteSwapped\n___elf_lazy_TIFFIsByteSwapped:\n\tadrp x16, ___elf_lazy_symbol_TIFFIsByteSwapped@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFIsByteSwapped@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFIsByteSwapped = { 0, "TIFFIsByteSwapped" };
__asm__(".text\n.align 2\n.globl _TIFFIsByteSwapped\n_TIFFIsByteSwapped:\n\tmflr r0\n\tbcl 20, 31, LTIFFIsByteSwapped$pb\nLTIFFIsByteSwapped$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFIsByteSwapped-LTIFFIsByteSwapped$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFIsByteSwapped-LTIFFIsByteSwapped$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFIsByteSwapped() {
	__asm__(".symbol_resolver _TIFFIsByteSwapped");
#if defined(__arm64__)
	return __elf_lazy_TIFFIsByteSwapped;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFIsByteSwapped");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFIsCODECConfigured = { 0, "TIFFIsCODECConfigured" };
extern void __elf_lazy_TIFFIsCODECConfigured(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFIsCODECConfigured\n___elf_lazy_TIFFIsCODECConfigured:\n\tadrp x16, ___elf_lazy_symbol_TIFFIsCODECConfigured@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFIsCODECConfigured@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFIsCODECConfigured = { 0, "TIFFIsCODECConfigured" };
__asm__(".text\n.align 2\n.globl _TIFFIsCODECConfigured\n_TIFFIsCODECConfigured:\n\tmflr r0\n\tbcl 20, 31, LTIFFIsCODECConfigured$pb\nLTIFFIsCODECConfigured$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFIsCODECConfigured-LTIFFIsCODECConfigured$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFIsCODECConfigured-LTIFFIsCODECConfigured$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFIsCODECConfigured() {
	__asm__(".symbol_resolver _TIFFIsCODECConfigured");
#if defined(__arm64__)
	return __elf_lazy_TIFFIsCODECConfigured;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFIsCODECConfigured");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFIsMSB2LSB = { 0, "TIFFIsMSB2LSB" };
extern void __elf_lazy_TIFFIsMSB2LSB(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFIsMSB2LSB\n___elf_lazy_TIFFIsMSB2LSB:\n\tadrp x16, ___elf_lazy_symbol_TIFFIsMSB2LSB@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFIsMSB2LSB@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFIsMSB2LSB = { 0, "TIFFIsMSB2LSB" };
__asm__(".text\n.align 2\n.globl _TIFFIsMSB2LSB\n_TIFFIsMSB2LSB:\n\tmflr r0\n\tbcl 20, 31, LTIFFIsMSB2LSB$pb\nLTIFFIsMSB2LSB$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFIsMSB2LSB-LTIFFIsMSB2LSB$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFIsMSB2LSB-LTIFFIsMSB2LSB$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFIsMSB2LSB() {
	__asm__(".symbol_resolver _TIFFIsMSB2LSB");
#if defined(__arm64__)
	return __elf_lazy_TIFFIsMSB2LSB;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFIsMSB2LSB");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFIsTiled = { 0, "TIFFIsTiled" };
extern void __elf_lazy_TIFFIsTiled(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFIsTiled\n___elf_lazy_TIFFIsTiled:\n\tadrp x16, ___elf_lazy_symbol_TIFFIsTiled@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFIsTiled@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFIsTiled = { 0, "TIFFIsTiled" };
__asm__(".text\n.align 2\n.globl _TIFFIsTiled\n_TIFFIsTiled:\n\tmflr r0\n\tbcl 20, 31, LTIFFIsTiled$pb\nLTIFFIsTiled$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFIsTiled-LTIFFIsTiled$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFIsTiled-LTIFFIsTiled$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFIsTiled() {
	__asm__(".symbol_resolver _TIFFIsTiled");
#if defined(__arm64__)
	return __elf_lazy_TIFFIsTiled;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFIsTiled");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFIsUpSampled = { 0, "TIFFIsUpSampled" };
extern void __elf_lazy_TIFFIsUpSampled(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFIsUpSampled\n___elf_lazy_TIFFIsUpSampled:\n\tadrp x16, ___elf_lazy_symbol_TIFFIsUpSampled@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFIsUpSampled@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFIsUpSampled = { 0, "TIFFIsUpSampled" };
__asm__(".text\n.align 2\n.globl _TIFFIsUpSampled\n_TIFFIsUpSampled:\n\tmflr r0\n\tbcl 20, 31, LTIFFIsUpSampled$pb\nLTIFFIsUpSampled$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFIsUpSampled-LTIFFIsUpSampled$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFIsUpSampled-LTIFFIsUpSampled$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFIsUpSampled() {
	__asm__(".symbol_resolver _TIFFIsUpSampled");
#if defined(__arm64__)
	return __elf_lazy_TIFFIsUpSampled;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFIsUpSampled");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFLastDirectory = { 0, "TIFFLastDirectory" };
extern void __elf_lazy_TIFFLastDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFLastDirectory\n___elf_lazy_TIFFLastDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFLastDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFLastDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFLastDirectory = { 0, "TIFFLastDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFLastDirectory\n_TIFFLastDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFLastDirectory$pb\nLTIFFLastDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFLastDirectory-LTIFFLastDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFLastDirectory-LTIFFLastDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFLastDirectory() {
	__asm__(".symbol_resolver _TIFFLastDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFLastDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFLastDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFMergeFieldInfo = { 0, "TIFFMergeFieldInfo" };
extern void __elf_lazy_TIFFMergeFieldInfo(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFMergeFieldInfo\n___elf_lazy_TIFFMergeFieldInfo:\n\tadrp x16, ___elf_lazy_symbol_TIFFMergeFieldInfo@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFMergeFieldInfo@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFMergeFieldInfo = { 0, "TIFFMergeFieldInfo" };
__asm__(".text\n.align 2\n.globl _TIFFMergeFieldInfo\n_TIFFMergeFieldInfo:\n\tmflr r0\n\tbcl 20, 31, LTIFFMergeFieldInfo$pb\nLTIFFMergeFieldInfo$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFMergeFieldInfo-LTIFFMergeFieldInfo$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFMergeFieldInfo-LTIFFMergeFieldInfo$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFMergeFieldInfo() {
	__asm__(".symbol_resolver _TIFFMergeFieldInfo");
#if defined(__arm64__)
	return __elf_lazy_TIFFMergeFieldInfo;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFMergeFieldInfo");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFNumberOfDirectories = { 0, "TIFFNumberOfDirectories" };
extern void __elf_lazy_TIFFNumberOfDirectories(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFNumberOfDirectories\n___elf_lazy_TIFFNumberOfDirectories:\n\tadrp x16, ___elf_lazy_symbol_TIFFNumberOfDirectories@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFNumberOfDirectories@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFNumberOfDirectories = { 0, "TIFFNumberOfDirectories" };
__asm__(".text\n.align 2\n.globl _TIFFNumberOfDirectories\n_TIFFNumberOfDirectories:\n\tmflr r0\n\tbcl 20, 31, LTIFFNumberOfDirectories$pb\nLTIFFNumberOfDirectories$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFNumberOfDirectories-LTIFFNumberOfDirectories$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFNumberOfDirectories-LTIFFNumberOfDirectories$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFNumberOfDirectories() {
	__asm__(".symbol_resolver _TIFFNumberOfDirectories");
#if defined(__arm64__)
	return __elf_lazy_TIFFNumberOfDirectories;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFNumberOfDirectories");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFNumberOfStrips = { 0, "TIFFNumberOfStrips" };
extern void __elf_lazy_TIFFNumberOfStrips(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFNumberOfStrips\n___elf_lazy_TIFFNumberOfStrips:\n\tadrp x16, ___elf_lazy_symbol_TIFFNumberOfStrips@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFNumberOfStrips@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFNumberOfStrips = { 0, "TIFFNumberOfStrips" };
__asm__(".text\n.align 2\n.globl _TIFFNumberOfStrips\n_TIFFNumberOfStrips:\n\tmflr r0\n\tbcl 20, 31, LTIFFNumberOfStrips$pb\nLTIFFNumberOfStrips$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFNumberOfStrips-LTIFFNumberOfStrips$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFNumberOfStrips-LTIFFNumberOfStrips$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFNumberOfStrips() {
	__asm__(".symbol_resolver _TIFFNumberOfStrips");
#if defined(__arm64__)
	return __elf_lazy_TIFFNumberOfStrips;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFNumberOfStrips");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFNumberOfTiles = { 0, "TIFFNumberOfTiles" };
extern void __elf_lazy_TIFFNumberOfTiles(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFNumberOfTiles\n___elf_lazy_TIFFNumberOfTiles:\n\tadrp x16, ___elf_lazy_symbol_TIFFNumberOfTiles@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFNumberOfTiles@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFNumberOfTiles = { 0, "TIFFNumberOfTiles" };
__asm__(".text\n.align 2\n.globl _TIFFNumberOfTiles\n_TIFFNumberOfTiles:\n\tmflr r0\n\tbcl 20, 31, LTIFFNumberOfTiles$pb\nLTIFFNumberOfTiles$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFNumberOfTiles-LTIFFNumberOfTiles$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFNumberOfTiles-LTIFFNumberOfTiles$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFNumberOfTiles() {
	__asm__(".symbol_resolver _TIFFNumberOfTiles");
#if defined(__arm64__)
	return __elf_lazy_TIFFNumberOfTiles;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFNumberOfTiles");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpen = { 0, "TIFFOpen" };
extern void __elf_lazy_TIFFOpen(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFOpen\n___elf_lazy_TIFFOpen:\n\tadrp x16, ___elf_lazy_symbol_TIFFOpen@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFOpen@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpen = { 0, "TIFFOpen" };
__asm__(".text\n.align 2\n.globl _TIFFOpen\n_TIFFOpen:\n\tmflr r0\n\tbcl 20, 31, LTIFFOpen$pb\nLTIFFOpen$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFOpen-LTIFFOpen$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFOpen-LTIFFOpen$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFOpen() {
	__asm__(".symbol_resolver _TIFFOpen");
#if defined(__arm64__)
	return __elf_lazy_TIFFOpen;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFOpen");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenExt = { 0, "TIFFOpenExt" };
extern void __elf_lazy_TIFFOpenExt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFOpenExt\n___elf_lazy_TIFFOpenExt:\n\tadrp x16, ___elf_lazy_symbol_TIFFOpenExt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFOpenExt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenExt = { 0, "TIFFOpenExt" };
__asm__(".text\n.align 2\n.globl _TIFFOpenExt\n_TIFFOpenExt:\n\tmflr r0\n\tbcl 20, 31, LTIFFOpenExt$pb\nLTIFFOpenExt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFOpenExt-LTIFFOpenExt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFOpenExt-LTIFFOpenExt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFOpenExt() {
	__asm__(".symbol_resolver _TIFFOpenExt");
#if defined(__arm64__)
	return __elf_lazy_TIFFOpenExt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFOpenExt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenOptionsAlloc = { 0, "TIFFOpenOptionsAlloc" };
extern void __elf_lazy_TIFFOpenOptionsAlloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFOpenOptionsAlloc\n___elf_lazy_TIFFOpenOptionsAlloc:\n\tadrp x16, ___elf_lazy_symbol_TIFFOpenOptionsAlloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFOpenOptionsAlloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenOptionsAlloc = { 0, "TIFFOpenOptionsAlloc" };
__asm__(".text\n.align 2\n.globl _TIFFOpenOptionsAlloc\n_TIFFOpenOptionsAlloc:\n\tmflr r0\n\tbcl 20, 31, LTIFFOpenOptionsAlloc$pb\nLTIFFOpenOptionsAlloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFOpenOptionsAlloc-LTIFFOpenOptionsAlloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFOpenOptionsAlloc-LTIFFOpenOptionsAlloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFOpenOptionsAlloc() {
	__asm__(".symbol_resolver _TIFFOpenOptionsAlloc");
#if defined(__arm64__)
	return __elf_lazy_TIFFOpenOptionsAlloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFOpenOptionsAlloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenOptionsFree = { 0, "TIFFOpenOptionsFree" };
extern void __elf_lazy_TIFFOpenOptionsFree(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFOpenOptionsFree\n___elf_lazy_TIFFOpenOptionsFree:\n\tadrp x16, ___elf_lazy_symbol_TIFFOpenOptionsFree@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFOpenOptionsFree@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenOptionsFree = { 0, "TIFFOpenOptionsFree" };
__asm__(".text\n.align 2\n.globl _TIFFOpenOptionsFree\n_TIFFOpenOptionsFree:\n\tmflr r0\n\tbcl 20, 31, LTIFFOpenOptionsFree$pb\nLTIFFOpenOptionsFree$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFOpenOptionsFree-LTIFFOpenOptionsFree$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFOpenOptionsFree-LTIFFOpenOptionsFree$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFOpenOptionsFree() {
	__asm__(".symbol_resolver _TIFFOpenOptionsFree");
#if defined(__arm64__)
	return __elf_lazy_TIFFOpenOptionsFree;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFOpenOptionsFree");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenOptionsSetErrorHandlerExtR = { 0, "TIFFOpenOptionsSetErrorHandlerExtR" };
extern void __elf_lazy_TIFFOpenOptionsSetErrorHandlerExtR(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFOpenOptionsSetErrorHandlerExtR\n___elf_lazy_TIFFOpenOptionsSetErrorHandlerExtR:\n\tadrp x16, ___elf_lazy_symbol_TIFFOpenOptionsSetErrorHandlerExtR@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFOpenOptionsSetErrorHandlerExtR@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenOptionsSetErrorHandlerExtR = { 0, "TIFFOpenOptionsSetErrorHandlerExtR" };
__asm__(".text\n.align 2\n.globl _TIFFOpenOptionsSetErrorHandlerExtR\n_TIFFOpenOptionsSetErrorHandlerExtR:\n\tmflr r0\n\tbcl 20, 31, LTIFFOpenOptionsSetErrorHandlerExtR$pb\nLTIFFOpenOptionsSetErrorHandlerExtR$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFOpenOptionsSetErrorHandlerExtR-LTIFFOpenOptionsSetErrorHandlerExtR$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFOpenOptionsSetErrorHandlerExtR-LTIFFOpenOptionsSetErrorHandlerExtR$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFOpenOptionsSetErrorHandlerExtR() {
	__asm__(".symbol_resolver _TIFFOpenOptionsSetErrorHandlerExtR");
#if defined(__arm64__)
	return __elf_lazy_TIFFOpenOptionsSetErrorHandlerExtR;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFOpenOptionsSetErrorHandlerExtR");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenOptionsSetMaxCumulatedMemAlloc = { 0, "TIFFOpenOptionsSetMaxCumulatedMemAlloc" };
extern void __elf_lazy_TIFFOpenOptionsSetMaxCumulatedMemAlloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFOpenOptionsSetMaxCumulatedMemAlloc\n___elf_lazy_TIFFOpenOptionsSetMaxCumulatedMemAlloc:\n\tadrp x16, ___elf_lazy_symbol_TIFFOpenOptionsSetMaxCumulatedMemAlloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFOpenOptionsSetMaxCumulatedMemAlloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenOptionsSetMaxCumulatedMemAlloc = { 0, "TIFFOpenOptionsSetMaxCumulatedMemAlloc" };
__asm__(".text\n.align 2\n.globl _TIFFOpenOptionsSetMaxCumulatedMemAlloc\n_TIFFOpenOptionsSetMaxCumulatedMemAlloc:\n\tmflr r0\n\tbcl 20, 31, LTIFFOpenOptionsSetMaxCumulatedMemAlloc$pb\nLTIFFOpenOptionsSetMaxCumulatedMemAlloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFOpenOptionsSetMaxCumulatedMemAlloc-LTIFFOpenOptionsSetMaxCumulatedMemAlloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFOpenOptionsSetMaxCumulatedMemAlloc-LTIFFOpenOptionsSetMaxCumulatedMemAlloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFOpenOptionsSetMaxCumulatedMemAlloc() {
	__asm__(".symbol_resolver _TIFFOpenOptionsSetMaxCumulatedMemAlloc");
#if defined(__arm64__)
	return __elf_lazy_TIFFOpenOptionsSetMaxCumulatedMemAlloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFOpenOptionsSetMaxCumulatedMemAlloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenOptionsSetMaxSingleMemAlloc = { 0, "TIFFOpenOptionsSetMaxSingleMemAlloc" };
extern void __elf_lazy_TIFFOpenOptionsSetMaxSingleMemAlloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFOpenOptionsSetMaxSingleMemAlloc\n___elf_lazy_TIFFOpenOptionsSetMaxSingleMemAlloc:\n\tadrp x16, ___elf_lazy_symbol_TIFFOpenOptionsSetMaxSingleMemAlloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFOpenOptionsSetMaxSingleMemAlloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenOptionsSetMaxSingleMemAlloc = { 0, "TIFFOpenOptionsSetMaxSingleMemAlloc" };
__asm__(".text\n.align 2\n.globl _TIFFOpenOptionsSetMaxSingleMemAlloc\n_TIFFOpenOptionsSetMaxSingleMemAlloc:\n\tmflr r0\n\tbcl 20, 31, LTIFFOpenOptionsSetMaxSingleMemAlloc$pb\nLTIFFOpenOptionsSetMaxSingleMemAlloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFOpenOptionsSetMaxSingleMemAlloc-LTIFFOpenOptionsSetMaxSingleMemAlloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFOpenOptionsSetMaxSingleMemAlloc-LTIFFOpenOptionsSetMaxSingleMemAlloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFOpenOptionsSetMaxSingleMemAlloc() {
	__asm__(".symbol_resolver _TIFFOpenOptionsSetMaxSingleMemAlloc");
#if defined(__arm64__)
	return __elf_lazy_TIFFOpenOptionsSetMaxSingleMemAlloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFOpenOptionsSetMaxSingleMemAlloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenOptionsSetWarnAboutUnknownTags = { 0, "TIFFOpenOptionsSetWarnAboutUnknownTags" };
extern void __elf_lazy_TIFFOpenOptionsSetWarnAboutUnknownTags(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFOpenOptionsSetWarnAboutUnknownTags\n___elf_lazy_TIFFOpenOptionsSetWarnAboutUnknownTags:\n\tadrp x16, ___elf_lazy_symbol_TIFFOpenOptionsSetWarnAboutUnknownTags@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFOpenOptionsSetWarnAboutUnknownTags@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenOptionsSetWarnAboutUnknownTags = { 0, "TIFFOpenOptionsSetWarnAboutUnknownTags" };
__asm__(".text\n.align 2\n.globl _TIFFOpenOptionsSetWarnAboutUnknownTags\n_TIFFOpenOptionsSetWarnAboutUnknownTags:\n\tmflr r0\n\tbcl 20, 31, LTIFFOpenOptionsSetWarnAboutUnknownTags$pb\nLTIFFOpenOptionsSetWarnAboutUnknownTags$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFOpenOptionsSetWarnAboutUnknownTags-LTIFFOpenOptionsSetWarnAboutUnknownTags$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFOpenOptionsSetWarnAboutUnknownTags-LTIFFOpenOptionsSetWarnAboutUnknownTags$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFOpenOptionsSetWarnAboutUnknownTags() {
	__asm__(".symbol_resolver _TIFFOpenOptionsSetWarnAboutUnknownTags");
#if defined(__arm64__)
	return __elf_lazy_TIFFOpenOptionsSetWarnAboutUnknownTags;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFOpenOptionsSetWarnAboutUnknownTags");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenOptionsSetWarningHandlerExtR = { 0, "TIFFOpenOptionsSetWarningHandlerExtR" };
extern void __elf_lazy_TIFFOpenOptionsSetWarningHandlerExtR(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFOpenOptionsSetWarningHandlerExtR\n___elf_lazy_TIFFOpenOptionsSetWarningHandlerExtR:\n\tadrp x16, ___elf_lazy_symbol_TIFFOpenOptionsSetWarningHandlerExtR@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFOpenOptionsSetWarningHandlerExtR@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFOpenOptionsSetWarningHandlerExtR = { 0, "TIFFOpenOptionsSetWarningHandlerExtR" };
__asm__(".text\n.align 2\n.globl _TIFFOpenOptionsSetWarningHandlerExtR\n_TIFFOpenOptionsSetWarningHandlerExtR:\n\tmflr r0\n\tbcl 20, 31, LTIFFOpenOptionsSetWarningHandlerExtR$pb\nLTIFFOpenOptionsSetWarningHandlerExtR$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFOpenOptionsSetWarningHandlerExtR-LTIFFOpenOptionsSetWarningHandlerExtR$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFOpenOptionsSetWarningHandlerExtR-LTIFFOpenOptionsSetWarningHandlerExtR$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFOpenOptionsSetWarningHandlerExtR() {
	__asm__(".symbol_resolver _TIFFOpenOptionsSetWarningHandlerExtR");
#if defined(__arm64__)
	return __elf_lazy_TIFFOpenOptionsSetWarningHandlerExtR;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFOpenOptionsSetWarningHandlerExtR");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFPrintDirectory = { 0, "TIFFPrintDirectory" };
extern void __elf_lazy_TIFFPrintDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFPrintDirectory\n___elf_lazy_TIFFPrintDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFPrintDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFPrintDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFPrintDirectory = { 0, "TIFFPrintDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFPrintDirectory\n_TIFFPrintDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFPrintDirectory$pb\nLTIFFPrintDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFPrintDirectory-LTIFFPrintDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFPrintDirectory-LTIFFPrintDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFPrintDirectory() {
	__asm__(".symbol_resolver _TIFFPrintDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFPrintDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFPrintDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRGBAImageBegin = { 0, "TIFFRGBAImageBegin" };
extern void __elf_lazy_TIFFRGBAImageBegin(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFRGBAImageBegin\n___elf_lazy_TIFFRGBAImageBegin:\n\tadrp x16, ___elf_lazy_symbol_TIFFRGBAImageBegin@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFRGBAImageBegin@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRGBAImageBegin = { 0, "TIFFRGBAImageBegin" };
__asm__(".text\n.align 2\n.globl _TIFFRGBAImageBegin\n_TIFFRGBAImageBegin:\n\tmflr r0\n\tbcl 20, 31, LTIFFRGBAImageBegin$pb\nLTIFFRGBAImageBegin$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFRGBAImageBegin-LTIFFRGBAImageBegin$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFRGBAImageBegin-LTIFFRGBAImageBegin$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFRGBAImageBegin() {
	__asm__(".symbol_resolver _TIFFRGBAImageBegin");
#if defined(__arm64__)
	return __elf_lazy_TIFFRGBAImageBegin;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFRGBAImageBegin");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRGBAImageEnd = { 0, "TIFFRGBAImageEnd" };
extern void __elf_lazy_TIFFRGBAImageEnd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFRGBAImageEnd\n___elf_lazy_TIFFRGBAImageEnd:\n\tadrp x16, ___elf_lazy_symbol_TIFFRGBAImageEnd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFRGBAImageEnd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRGBAImageEnd = { 0, "TIFFRGBAImageEnd" };
__asm__(".text\n.align 2\n.globl _TIFFRGBAImageEnd\n_TIFFRGBAImageEnd:\n\tmflr r0\n\tbcl 20, 31, LTIFFRGBAImageEnd$pb\nLTIFFRGBAImageEnd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFRGBAImageEnd-LTIFFRGBAImageEnd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFRGBAImageEnd-LTIFFRGBAImageEnd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFRGBAImageEnd() {
	__asm__(".symbol_resolver _TIFFRGBAImageEnd");
#if defined(__arm64__)
	return __elf_lazy_TIFFRGBAImageEnd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFRGBAImageEnd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRGBAImageGet = { 0, "TIFFRGBAImageGet" };
extern void __elf_lazy_TIFFRGBAImageGet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFRGBAImageGet\n___elf_lazy_TIFFRGBAImageGet:\n\tadrp x16, ___elf_lazy_symbol_TIFFRGBAImageGet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFRGBAImageGet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRGBAImageGet = { 0, "TIFFRGBAImageGet" };
__asm__(".text\n.align 2\n.globl _TIFFRGBAImageGet\n_TIFFRGBAImageGet:\n\tmflr r0\n\tbcl 20, 31, LTIFFRGBAImageGet$pb\nLTIFFRGBAImageGet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFRGBAImageGet-LTIFFRGBAImageGet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFRGBAImageGet-LTIFFRGBAImageGet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFRGBAImageGet() {
	__asm__(".symbol_resolver _TIFFRGBAImageGet");
#if defined(__arm64__)
	return __elf_lazy_TIFFRGBAImageGet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFRGBAImageGet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRGBAImageOK = { 0, "TIFFRGBAImageOK" };
extern void __elf_lazy_TIFFRGBAImageOK(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFRGBAImageOK\n___elf_lazy_TIFFRGBAImageOK:\n\tadrp x16, ___elf_lazy_symbol_TIFFRGBAImageOK@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFRGBAImageOK@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRGBAImageOK = { 0, "TIFFRGBAImageOK" };
__asm__(".text\n.align 2\n.globl _TIFFRGBAImageOK\n_TIFFRGBAImageOK:\n\tmflr r0\n\tbcl 20, 31, LTIFFRGBAImageOK$pb\nLTIFFRGBAImageOK$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFRGBAImageOK-LTIFFRGBAImageOK$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFRGBAImageOK-LTIFFRGBAImageOK$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFRGBAImageOK() {
	__asm__(".symbol_resolver _TIFFRGBAImageOK");
#if defined(__arm64__)
	return __elf_lazy_TIFFRGBAImageOK;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFRGBAImageOK");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRasterScanlineSize = { 0, "TIFFRasterScanlineSize" };
extern void __elf_lazy_TIFFRasterScanlineSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFRasterScanlineSize\n___elf_lazy_TIFFRasterScanlineSize:\n\tadrp x16, ___elf_lazy_symbol_TIFFRasterScanlineSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFRasterScanlineSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRasterScanlineSize = { 0, "TIFFRasterScanlineSize" };
__asm__(".text\n.align 2\n.globl _TIFFRasterScanlineSize\n_TIFFRasterScanlineSize:\n\tmflr r0\n\tbcl 20, 31, LTIFFRasterScanlineSize$pb\nLTIFFRasterScanlineSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFRasterScanlineSize-LTIFFRasterScanlineSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFRasterScanlineSize-LTIFFRasterScanlineSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFRasterScanlineSize() {
	__asm__(".symbol_resolver _TIFFRasterScanlineSize");
#if defined(__arm64__)
	return __elf_lazy_TIFFRasterScanlineSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFRasterScanlineSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRasterScanlineSize64 = { 0, "TIFFRasterScanlineSize64" };
extern void __elf_lazy_TIFFRasterScanlineSize64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFRasterScanlineSize64\n___elf_lazy_TIFFRasterScanlineSize64:\n\tadrp x16, ___elf_lazy_symbol_TIFFRasterScanlineSize64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFRasterScanlineSize64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRasterScanlineSize64 = { 0, "TIFFRasterScanlineSize64" };
__asm__(".text\n.align 2\n.globl _TIFFRasterScanlineSize64\n_TIFFRasterScanlineSize64:\n\tmflr r0\n\tbcl 20, 31, LTIFFRasterScanlineSize64$pb\nLTIFFRasterScanlineSize64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFRasterScanlineSize64-LTIFFRasterScanlineSize64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFRasterScanlineSize64-LTIFFRasterScanlineSize64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFRasterScanlineSize64() {
	__asm__(".symbol_resolver _TIFFRasterScanlineSize64");
#if defined(__arm64__)
	return __elf_lazy_TIFFRasterScanlineSize64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFRasterScanlineSize64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRawStripSize = { 0, "TIFFRawStripSize" };
extern void __elf_lazy_TIFFRawStripSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFRawStripSize\n___elf_lazy_TIFFRawStripSize:\n\tadrp x16, ___elf_lazy_symbol_TIFFRawStripSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFRawStripSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRawStripSize = { 0, "TIFFRawStripSize" };
__asm__(".text\n.align 2\n.globl _TIFFRawStripSize\n_TIFFRawStripSize:\n\tmflr r0\n\tbcl 20, 31, LTIFFRawStripSize$pb\nLTIFFRawStripSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFRawStripSize-LTIFFRawStripSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFRawStripSize-LTIFFRawStripSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFRawStripSize() {
	__asm__(".symbol_resolver _TIFFRawStripSize");
#if defined(__arm64__)
	return __elf_lazy_TIFFRawStripSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFRawStripSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRawStripSize64 = { 0, "TIFFRawStripSize64" };
extern void __elf_lazy_TIFFRawStripSize64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFRawStripSize64\n___elf_lazy_TIFFRawStripSize64:\n\tadrp x16, ___elf_lazy_symbol_TIFFRawStripSize64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFRawStripSize64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRawStripSize64 = { 0, "TIFFRawStripSize64" };
__asm__(".text\n.align 2\n.globl _TIFFRawStripSize64\n_TIFFRawStripSize64:\n\tmflr r0\n\tbcl 20, 31, LTIFFRawStripSize64$pb\nLTIFFRawStripSize64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFRawStripSize64-LTIFFRawStripSize64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFRawStripSize64-LTIFFRawStripSize64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFRawStripSize64() {
	__asm__(".symbol_resolver _TIFFRawStripSize64");
#if defined(__arm64__)
	return __elf_lazy_TIFFRawStripSize64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFRawStripSize64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadBufferSetup = { 0, "TIFFReadBufferSetup" };
extern void __elf_lazy_TIFFReadBufferSetup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadBufferSetup\n___elf_lazy_TIFFReadBufferSetup:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadBufferSetup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadBufferSetup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadBufferSetup = { 0, "TIFFReadBufferSetup" };
__asm__(".text\n.align 2\n.globl _TIFFReadBufferSetup\n_TIFFReadBufferSetup:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadBufferSetup$pb\nLTIFFReadBufferSetup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadBufferSetup-LTIFFReadBufferSetup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadBufferSetup-LTIFFReadBufferSetup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadBufferSetup() {
	__asm__(".symbol_resolver _TIFFReadBufferSetup");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadBufferSetup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadBufferSetup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadCustomDirectory = { 0, "TIFFReadCustomDirectory" };
extern void __elf_lazy_TIFFReadCustomDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadCustomDirectory\n___elf_lazy_TIFFReadCustomDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadCustomDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadCustomDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadCustomDirectory = { 0, "TIFFReadCustomDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFReadCustomDirectory\n_TIFFReadCustomDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadCustomDirectory$pb\nLTIFFReadCustomDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadCustomDirectory-LTIFFReadCustomDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadCustomDirectory-LTIFFReadCustomDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadCustomDirectory() {
	__asm__(".symbol_resolver _TIFFReadCustomDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadCustomDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadCustomDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadDirectory = { 0, "TIFFReadDirectory" };
extern void __elf_lazy_TIFFReadDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadDirectory\n___elf_lazy_TIFFReadDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadDirectory = { 0, "TIFFReadDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFReadDirectory\n_TIFFReadDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadDirectory$pb\nLTIFFReadDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadDirectory-LTIFFReadDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadDirectory-LTIFFReadDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadDirectory() {
	__asm__(".symbol_resolver _TIFFReadDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadEXIFDirectory = { 0, "TIFFReadEXIFDirectory" };
extern void __elf_lazy_TIFFReadEXIFDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadEXIFDirectory\n___elf_lazy_TIFFReadEXIFDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadEXIFDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadEXIFDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadEXIFDirectory = { 0, "TIFFReadEXIFDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFReadEXIFDirectory\n_TIFFReadEXIFDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadEXIFDirectory$pb\nLTIFFReadEXIFDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadEXIFDirectory-LTIFFReadEXIFDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadEXIFDirectory-LTIFFReadEXIFDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadEXIFDirectory() {
	__asm__(".symbol_resolver _TIFFReadEXIFDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadEXIFDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadEXIFDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadEncodedStrip = { 0, "TIFFReadEncodedStrip" };
extern void __elf_lazy_TIFFReadEncodedStrip(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadEncodedStrip\n___elf_lazy_TIFFReadEncodedStrip:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadEncodedStrip@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadEncodedStrip@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadEncodedStrip = { 0, "TIFFReadEncodedStrip" };
__asm__(".text\n.align 2\n.globl _TIFFReadEncodedStrip\n_TIFFReadEncodedStrip:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadEncodedStrip$pb\nLTIFFReadEncodedStrip$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadEncodedStrip-LTIFFReadEncodedStrip$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadEncodedStrip-LTIFFReadEncodedStrip$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadEncodedStrip() {
	__asm__(".symbol_resolver _TIFFReadEncodedStrip");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadEncodedStrip;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadEncodedStrip");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadEncodedTile = { 0, "TIFFReadEncodedTile" };
extern void __elf_lazy_TIFFReadEncodedTile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadEncodedTile\n___elf_lazy_TIFFReadEncodedTile:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadEncodedTile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadEncodedTile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadEncodedTile = { 0, "TIFFReadEncodedTile" };
__asm__(".text\n.align 2\n.globl _TIFFReadEncodedTile\n_TIFFReadEncodedTile:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadEncodedTile$pb\nLTIFFReadEncodedTile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadEncodedTile-LTIFFReadEncodedTile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadEncodedTile-LTIFFReadEncodedTile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadEncodedTile() {
	__asm__(".symbol_resolver _TIFFReadEncodedTile");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadEncodedTile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadEncodedTile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadFromUserBuffer = { 0, "TIFFReadFromUserBuffer" };
extern void __elf_lazy_TIFFReadFromUserBuffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadFromUserBuffer\n___elf_lazy_TIFFReadFromUserBuffer:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadFromUserBuffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadFromUserBuffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadFromUserBuffer = { 0, "TIFFReadFromUserBuffer" };
__asm__(".text\n.align 2\n.globl _TIFFReadFromUserBuffer\n_TIFFReadFromUserBuffer:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadFromUserBuffer$pb\nLTIFFReadFromUserBuffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadFromUserBuffer-LTIFFReadFromUserBuffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadFromUserBuffer-LTIFFReadFromUserBuffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadFromUserBuffer() {
	__asm__(".symbol_resolver _TIFFReadFromUserBuffer");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadFromUserBuffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadFromUserBuffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadGPSDirectory = { 0, "TIFFReadGPSDirectory" };
extern void __elf_lazy_TIFFReadGPSDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadGPSDirectory\n___elf_lazy_TIFFReadGPSDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadGPSDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadGPSDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadGPSDirectory = { 0, "TIFFReadGPSDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFReadGPSDirectory\n_TIFFReadGPSDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadGPSDirectory$pb\nLTIFFReadGPSDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadGPSDirectory-LTIFFReadGPSDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadGPSDirectory-LTIFFReadGPSDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadGPSDirectory() {
	__asm__(".symbol_resolver _TIFFReadGPSDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadGPSDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadGPSDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRGBAImage = { 0, "TIFFReadRGBAImage" };
extern void __elf_lazy_TIFFReadRGBAImage(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadRGBAImage\n___elf_lazy_TIFFReadRGBAImage:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadRGBAImage@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadRGBAImage@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRGBAImage = { 0, "TIFFReadRGBAImage" };
__asm__(".text\n.align 2\n.globl _TIFFReadRGBAImage\n_TIFFReadRGBAImage:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadRGBAImage$pb\nLTIFFReadRGBAImage$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadRGBAImage-LTIFFReadRGBAImage$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadRGBAImage-LTIFFReadRGBAImage$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadRGBAImage() {
	__asm__(".symbol_resolver _TIFFReadRGBAImage");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadRGBAImage;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadRGBAImage");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRGBAImageOriented = { 0, "TIFFReadRGBAImageOriented" };
extern void __elf_lazy_TIFFReadRGBAImageOriented(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadRGBAImageOriented\n___elf_lazy_TIFFReadRGBAImageOriented:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadRGBAImageOriented@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadRGBAImageOriented@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRGBAImageOriented = { 0, "TIFFReadRGBAImageOriented" };
__asm__(".text\n.align 2\n.globl _TIFFReadRGBAImageOriented\n_TIFFReadRGBAImageOriented:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadRGBAImageOriented$pb\nLTIFFReadRGBAImageOriented$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadRGBAImageOriented-LTIFFReadRGBAImageOriented$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadRGBAImageOriented-LTIFFReadRGBAImageOriented$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadRGBAImageOriented() {
	__asm__(".symbol_resolver _TIFFReadRGBAImageOriented");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadRGBAImageOriented;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadRGBAImageOriented");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRGBAStrip = { 0, "TIFFReadRGBAStrip" };
extern void __elf_lazy_TIFFReadRGBAStrip(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadRGBAStrip\n___elf_lazy_TIFFReadRGBAStrip:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadRGBAStrip@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadRGBAStrip@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRGBAStrip = { 0, "TIFFReadRGBAStrip" };
__asm__(".text\n.align 2\n.globl _TIFFReadRGBAStrip\n_TIFFReadRGBAStrip:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadRGBAStrip$pb\nLTIFFReadRGBAStrip$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadRGBAStrip-LTIFFReadRGBAStrip$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadRGBAStrip-LTIFFReadRGBAStrip$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadRGBAStrip() {
	__asm__(".symbol_resolver _TIFFReadRGBAStrip");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadRGBAStrip;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadRGBAStrip");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRGBAStripExt = { 0, "TIFFReadRGBAStripExt" };
extern void __elf_lazy_TIFFReadRGBAStripExt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadRGBAStripExt\n___elf_lazy_TIFFReadRGBAStripExt:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadRGBAStripExt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadRGBAStripExt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRGBAStripExt = { 0, "TIFFReadRGBAStripExt" };
__asm__(".text\n.align 2\n.globl _TIFFReadRGBAStripExt\n_TIFFReadRGBAStripExt:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadRGBAStripExt$pb\nLTIFFReadRGBAStripExt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadRGBAStripExt-LTIFFReadRGBAStripExt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadRGBAStripExt-LTIFFReadRGBAStripExt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadRGBAStripExt() {
	__asm__(".symbol_resolver _TIFFReadRGBAStripExt");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadRGBAStripExt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadRGBAStripExt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRGBATile = { 0, "TIFFReadRGBATile" };
extern void __elf_lazy_TIFFReadRGBATile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadRGBATile\n___elf_lazy_TIFFReadRGBATile:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadRGBATile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadRGBATile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRGBATile = { 0, "TIFFReadRGBATile" };
__asm__(".text\n.align 2\n.globl _TIFFReadRGBATile\n_TIFFReadRGBATile:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadRGBATile$pb\nLTIFFReadRGBATile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadRGBATile-LTIFFReadRGBATile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadRGBATile-LTIFFReadRGBATile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadRGBATile() {
	__asm__(".symbol_resolver _TIFFReadRGBATile");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadRGBATile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadRGBATile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRGBATileExt = { 0, "TIFFReadRGBATileExt" };
extern void __elf_lazy_TIFFReadRGBATileExt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadRGBATileExt\n___elf_lazy_TIFFReadRGBATileExt:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadRGBATileExt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadRGBATileExt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRGBATileExt = { 0, "TIFFReadRGBATileExt" };
__asm__(".text\n.align 2\n.globl _TIFFReadRGBATileExt\n_TIFFReadRGBATileExt:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadRGBATileExt$pb\nLTIFFReadRGBATileExt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadRGBATileExt-LTIFFReadRGBATileExt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadRGBATileExt-LTIFFReadRGBATileExt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadRGBATileExt() {
	__asm__(".symbol_resolver _TIFFReadRGBATileExt");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadRGBATileExt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadRGBATileExt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRawStrip = { 0, "TIFFReadRawStrip" };
extern void __elf_lazy_TIFFReadRawStrip(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadRawStrip\n___elf_lazy_TIFFReadRawStrip:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadRawStrip@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadRawStrip@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRawStrip = { 0, "TIFFReadRawStrip" };
__asm__(".text\n.align 2\n.globl _TIFFReadRawStrip\n_TIFFReadRawStrip:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadRawStrip$pb\nLTIFFReadRawStrip$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadRawStrip-LTIFFReadRawStrip$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadRawStrip-LTIFFReadRawStrip$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadRawStrip() {
	__asm__(".symbol_resolver _TIFFReadRawStrip");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadRawStrip;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadRawStrip");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRawTile = { 0, "TIFFReadRawTile" };
extern void __elf_lazy_TIFFReadRawTile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadRawTile\n___elf_lazy_TIFFReadRawTile:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadRawTile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadRawTile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadRawTile = { 0, "TIFFReadRawTile" };
__asm__(".text\n.align 2\n.globl _TIFFReadRawTile\n_TIFFReadRawTile:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadRawTile$pb\nLTIFFReadRawTile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadRawTile-LTIFFReadRawTile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadRawTile-LTIFFReadRawTile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadRawTile() {
	__asm__(".symbol_resolver _TIFFReadRawTile");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadRawTile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadRawTile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadScanline = { 0, "TIFFReadScanline" };
extern void __elf_lazy_TIFFReadScanline(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadScanline\n___elf_lazy_TIFFReadScanline:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadScanline@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadScanline@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadScanline = { 0, "TIFFReadScanline" };
__asm__(".text\n.align 2\n.globl _TIFFReadScanline\n_TIFFReadScanline:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadScanline$pb\nLTIFFReadScanline$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadScanline-LTIFFReadScanline$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadScanline-LTIFFReadScanline$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadScanline() {
	__asm__(".symbol_resolver _TIFFReadScanline");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadScanline;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadScanline");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadTile = { 0, "TIFFReadTile" };
extern void __elf_lazy_TIFFReadTile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReadTile\n___elf_lazy_TIFFReadTile:\n\tadrp x16, ___elf_lazy_symbol_TIFFReadTile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReadTile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReadTile = { 0, "TIFFReadTile" };
__asm__(".text\n.align 2\n.globl _TIFFReadTile\n_TIFFReadTile:\n\tmflr r0\n\tbcl 20, 31, LTIFFReadTile$pb\nLTIFFReadTile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReadTile-LTIFFReadTile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReadTile-LTIFFReadTile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReadTile() {
	__asm__(".symbol_resolver _TIFFReadTile");
#if defined(__arm64__)
	return __elf_lazy_TIFFReadTile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReadTile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRegisterCODEC = { 0, "TIFFRegisterCODEC" };
extern void __elf_lazy_TIFFRegisterCODEC(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFRegisterCODEC\n___elf_lazy_TIFFRegisterCODEC:\n\tadrp x16, ___elf_lazy_symbol_TIFFRegisterCODEC@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFRegisterCODEC@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRegisterCODEC = { 0, "TIFFRegisterCODEC" };
__asm__(".text\n.align 2\n.globl _TIFFRegisterCODEC\n_TIFFRegisterCODEC:\n\tmflr r0\n\tbcl 20, 31, LTIFFRegisterCODEC$pb\nLTIFFRegisterCODEC$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFRegisterCODEC-LTIFFRegisterCODEC$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFRegisterCODEC-LTIFFRegisterCODEC$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFRegisterCODEC() {
	__asm__(".symbol_resolver _TIFFRegisterCODEC");
#if defined(__arm64__)
	return __elf_lazy_TIFFRegisterCODEC;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFRegisterCODEC");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReverseBits = { 0, "TIFFReverseBits" };
extern void __elf_lazy_TIFFReverseBits(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFReverseBits\n___elf_lazy_TIFFReverseBits:\n\tadrp x16, ___elf_lazy_symbol_TIFFReverseBits@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFReverseBits@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFReverseBits = { 0, "TIFFReverseBits" };
__asm__(".text\n.align 2\n.globl _TIFFReverseBits\n_TIFFReverseBits:\n\tmflr r0\n\tbcl 20, 31, LTIFFReverseBits$pb\nLTIFFReverseBits$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFReverseBits-LTIFFReverseBits$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFReverseBits-LTIFFReverseBits$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFReverseBits() {
	__asm__(".symbol_resolver _TIFFReverseBits");
#if defined(__arm64__)
	return __elf_lazy_TIFFReverseBits;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFReverseBits");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRewriteDirectory = { 0, "TIFFRewriteDirectory" };
extern void __elf_lazy_TIFFRewriteDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFRewriteDirectory\n___elf_lazy_TIFFRewriteDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFRewriteDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFRewriteDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFRewriteDirectory = { 0, "TIFFRewriteDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFRewriteDirectory\n_TIFFRewriteDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFRewriteDirectory$pb\nLTIFFRewriteDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFRewriteDirectory-LTIFFRewriteDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFRewriteDirectory-LTIFFRewriteDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFRewriteDirectory() {
	__asm__(".symbol_resolver _TIFFRewriteDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFRewriteDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFRewriteDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFScanlineSize = { 0, "TIFFScanlineSize" };
extern void __elf_lazy_TIFFScanlineSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFScanlineSize\n___elf_lazy_TIFFScanlineSize:\n\tadrp x16, ___elf_lazy_symbol_TIFFScanlineSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFScanlineSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFScanlineSize = { 0, "TIFFScanlineSize" };
__asm__(".text\n.align 2\n.globl _TIFFScanlineSize\n_TIFFScanlineSize:\n\tmflr r0\n\tbcl 20, 31, LTIFFScanlineSize$pb\nLTIFFScanlineSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFScanlineSize-LTIFFScanlineSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFScanlineSize-LTIFFScanlineSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFScanlineSize() {
	__asm__(".symbol_resolver _TIFFScanlineSize");
#if defined(__arm64__)
	return __elf_lazy_TIFFScanlineSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFScanlineSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFScanlineSize64 = { 0, "TIFFScanlineSize64" };
extern void __elf_lazy_TIFFScanlineSize64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFScanlineSize64\n___elf_lazy_TIFFScanlineSize64:\n\tadrp x16, ___elf_lazy_symbol_TIFFScanlineSize64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFScanlineSize64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFScanlineSize64 = { 0, "TIFFScanlineSize64" };
__asm__(".text\n.align 2\n.globl _TIFFScanlineSize64\n_TIFFScanlineSize64:\n\tmflr r0\n\tbcl 20, 31, LTIFFScanlineSize64$pb\nLTIFFScanlineSize64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFScanlineSize64-LTIFFScanlineSize64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFScanlineSize64-LTIFFScanlineSize64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFScanlineSize64() {
	__asm__(".symbol_resolver _TIFFScanlineSize64");
#if defined(__arm64__)
	return __elf_lazy_TIFFScanlineSize64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFScanlineSize64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetClientInfo = { 0, "TIFFSetClientInfo" };
extern void __elf_lazy_TIFFSetClientInfo(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetClientInfo\n___elf_lazy_TIFFSetClientInfo:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetClientInfo@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetClientInfo@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetClientInfo = { 0, "TIFFSetClientInfo" };
__asm__(".text\n.align 2\n.globl _TIFFSetClientInfo\n_TIFFSetClientInfo:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetClientInfo$pb\nLTIFFSetClientInfo$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetClientInfo-LTIFFSetClientInfo$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetClientInfo-LTIFFSetClientInfo$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetClientInfo() {
	__asm__(".symbol_resolver _TIFFSetClientInfo");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetClientInfo;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetClientInfo");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetClientdata = { 0, "TIFFSetClientdata" };
extern void __elf_lazy_TIFFSetClientdata(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetClientdata\n___elf_lazy_TIFFSetClientdata:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetClientdata@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetClientdata@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetClientdata = { 0, "TIFFSetClientdata" };
__asm__(".text\n.align 2\n.globl _TIFFSetClientdata\n_TIFFSetClientdata:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetClientdata$pb\nLTIFFSetClientdata$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetClientdata-LTIFFSetClientdata$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetClientdata-LTIFFSetClientdata$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetClientdata() {
	__asm__(".symbol_resolver _TIFFSetClientdata");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetClientdata;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetClientdata");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetCompressionScheme = { 0, "TIFFSetCompressionScheme" };
extern void __elf_lazy_TIFFSetCompressionScheme(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetCompressionScheme\n___elf_lazy_TIFFSetCompressionScheme:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetCompressionScheme@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetCompressionScheme@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetCompressionScheme = { 0, "TIFFSetCompressionScheme" };
__asm__(".text\n.align 2\n.globl _TIFFSetCompressionScheme\n_TIFFSetCompressionScheme:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetCompressionScheme$pb\nLTIFFSetCompressionScheme$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetCompressionScheme-LTIFFSetCompressionScheme$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetCompressionScheme-LTIFFSetCompressionScheme$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetCompressionScheme() {
	__asm__(".symbol_resolver _TIFFSetCompressionScheme");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetCompressionScheme;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetCompressionScheme");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetDirectory = { 0, "TIFFSetDirectory" };
extern void __elf_lazy_TIFFSetDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetDirectory\n___elf_lazy_TIFFSetDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetDirectory = { 0, "TIFFSetDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFSetDirectory\n_TIFFSetDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetDirectory$pb\nLTIFFSetDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetDirectory-LTIFFSetDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetDirectory-LTIFFSetDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetDirectory() {
	__asm__(".symbol_resolver _TIFFSetDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetErrorHandler = { 0, "TIFFSetErrorHandler" };
extern void __elf_lazy_TIFFSetErrorHandler(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetErrorHandler\n___elf_lazy_TIFFSetErrorHandler:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetErrorHandler@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetErrorHandler@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetErrorHandler = { 0, "TIFFSetErrorHandler" };
__asm__(".text\n.align 2\n.globl _TIFFSetErrorHandler\n_TIFFSetErrorHandler:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetErrorHandler$pb\nLTIFFSetErrorHandler$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetErrorHandler-LTIFFSetErrorHandler$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetErrorHandler-LTIFFSetErrorHandler$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetErrorHandler() {
	__asm__(".symbol_resolver _TIFFSetErrorHandler");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetErrorHandler;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetErrorHandler");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetErrorHandlerExt = { 0, "TIFFSetErrorHandlerExt" };
extern void __elf_lazy_TIFFSetErrorHandlerExt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetErrorHandlerExt\n___elf_lazy_TIFFSetErrorHandlerExt:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetErrorHandlerExt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetErrorHandlerExt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetErrorHandlerExt = { 0, "TIFFSetErrorHandlerExt" };
__asm__(".text\n.align 2\n.globl _TIFFSetErrorHandlerExt\n_TIFFSetErrorHandlerExt:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetErrorHandlerExt$pb\nLTIFFSetErrorHandlerExt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetErrorHandlerExt-LTIFFSetErrorHandlerExt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetErrorHandlerExt-LTIFFSetErrorHandlerExt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetErrorHandlerExt() {
	__asm__(".symbol_resolver _TIFFSetErrorHandlerExt");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetErrorHandlerExt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetErrorHandlerExt");
}
#endif

#warning "wrapgen: 'TIFFSetField' from libtiff.so.6 is variadic. A guest caller passes arguments in a different layout than the host expects and the call will crash. Call it through a hand-written shim that does not forward the variadic tail, or avoid it."
#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetField = { 0, "TIFFSetField" };
extern void __elf_lazy_TIFFSetField(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetField\n___elf_lazy_TIFFSetField:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetField@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetField@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetField = { 0, "TIFFSetField" };
__asm__(".text\n.align 2\n.globl _TIFFSetField\n_TIFFSetField:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetField$pb\nLTIFFSetField$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetField-LTIFFSetField$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetField-LTIFFSetField$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetField() {
	__asm__(".symbol_resolver _TIFFSetField");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetField;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetField");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetFileName = { 0, "TIFFSetFileName" };
extern void __elf_lazy_TIFFSetFileName(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetFileName\n___elf_lazy_TIFFSetFileName:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetFileName@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetFileName@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetFileName = { 0, "TIFFSetFileName" };
__asm__(".text\n.align 2\n.globl _TIFFSetFileName\n_TIFFSetFileName:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetFileName$pb\nLTIFFSetFileName$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetFileName-LTIFFSetFileName$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetFileName-LTIFFSetFileName$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetFileName() {
	__asm__(".symbol_resolver _TIFFSetFileName");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetFileName;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetFileName");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetFileno = { 0, "TIFFSetFileno" };
extern void __elf_lazy_TIFFSetFileno(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetFileno\n___elf_lazy_TIFFSetFileno:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetFileno@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetFileno@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetFileno = { 0, "TIFFSetFileno" };
__asm__(".text\n.align 2\n.globl _TIFFSetFileno\n_TIFFSetFileno:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetFileno$pb\nLTIFFSetFileno$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetFileno-LTIFFSetFileno$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetFileno-LTIFFSetFileno$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetFileno() {
	__asm__(".symbol_resolver _TIFFSetFileno");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetFileno;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetFileno");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetMode = { 0, "TIFFSetMode" };
extern void __elf_lazy_TIFFSetMode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetMode\n___elf_lazy_TIFFSetMode:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetMode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetMode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetMode = { 0, "TIFFSetMode" };
__asm__(".text\n.align 2\n.globl _TIFFSetMode\n_TIFFSetMode:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetMode$pb\nLTIFFSetMode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetMode-LTIFFSetMode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetMode-LTIFFSetMode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetMode() {
	__asm__(".symbol_resolver _TIFFSetMode");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetMode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetMode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetSubDirectory = { 0, "TIFFSetSubDirectory" };
extern void __elf_lazy_TIFFSetSubDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetSubDirectory\n___elf_lazy_TIFFSetSubDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetSubDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetSubDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetSubDirectory = { 0, "TIFFSetSubDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFSetSubDirectory\n_TIFFSetSubDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetSubDirectory$pb\nLTIFFSetSubDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetSubDirectory-LTIFFSetSubDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetSubDirectory-LTIFFSetSubDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetSubDirectory() {
	__asm__(".symbol_resolver _TIFFSetSubDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetSubDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetSubDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetTagExtender = { 0, "TIFFSetTagExtender" };
extern void __elf_lazy_TIFFSetTagExtender(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetTagExtender\n___elf_lazy_TIFFSetTagExtender:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetTagExtender@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetTagExtender@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetTagExtender = { 0, "TIFFSetTagExtender" };
__asm__(".text\n.align 2\n.globl _TIFFSetTagExtender\n_TIFFSetTagExtender:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetTagExtender$pb\nLTIFFSetTagExtender$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetTagExtender-LTIFFSetTagExtender$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetTagExtender-LTIFFSetTagExtender$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetTagExtender() {
	__asm__(".symbol_resolver _TIFFSetTagExtender");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetTagExtender;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetTagExtender");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetWarningHandler = { 0, "TIFFSetWarningHandler" };
extern void __elf_lazy_TIFFSetWarningHandler(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetWarningHandler\n___elf_lazy_TIFFSetWarningHandler:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetWarningHandler@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetWarningHandler@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetWarningHandler = { 0, "TIFFSetWarningHandler" };
__asm__(".text\n.align 2\n.globl _TIFFSetWarningHandler\n_TIFFSetWarningHandler:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetWarningHandler$pb\nLTIFFSetWarningHandler$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetWarningHandler-LTIFFSetWarningHandler$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetWarningHandler-LTIFFSetWarningHandler$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetWarningHandler() {
	__asm__(".symbol_resolver _TIFFSetWarningHandler");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetWarningHandler;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetWarningHandler");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetWarningHandlerExt = { 0, "TIFFSetWarningHandlerExt" };
extern void __elf_lazy_TIFFSetWarningHandlerExt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetWarningHandlerExt\n___elf_lazy_TIFFSetWarningHandlerExt:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetWarningHandlerExt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetWarningHandlerExt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetWarningHandlerExt = { 0, "TIFFSetWarningHandlerExt" };
__asm__(".text\n.align 2\n.globl _TIFFSetWarningHandlerExt\n_TIFFSetWarningHandlerExt:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetWarningHandlerExt$pb\nLTIFFSetWarningHandlerExt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetWarningHandlerExt-LTIFFSetWarningHandlerExt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetWarningHandlerExt-LTIFFSetWarningHandlerExt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetWarningHandlerExt() {
	__asm__(".symbol_resolver _TIFFSetWarningHandlerExt");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetWarningHandlerExt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetWarningHandlerExt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetWriteOffset = { 0, "TIFFSetWriteOffset" };
extern void __elf_lazy_TIFFSetWriteOffset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetWriteOffset\n___elf_lazy_TIFFSetWriteOffset:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetWriteOffset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetWriteOffset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetWriteOffset = { 0, "TIFFSetWriteOffset" };
__asm__(".text\n.align 2\n.globl _TIFFSetWriteOffset\n_TIFFSetWriteOffset:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetWriteOffset$pb\nLTIFFSetWriteOffset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetWriteOffset-LTIFFSetWriteOffset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetWriteOffset-LTIFFSetWriteOffset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetWriteOffset() {
	__asm__(".symbol_resolver _TIFFSetWriteOffset");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetWriteOffset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetWriteOffset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetupStrips = { 0, "TIFFSetupStrips" };
extern void __elf_lazy_TIFFSetupStrips(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSetupStrips\n___elf_lazy_TIFFSetupStrips:\n\tadrp x16, ___elf_lazy_symbol_TIFFSetupStrips@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSetupStrips@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSetupStrips = { 0, "TIFFSetupStrips" };
__asm__(".text\n.align 2\n.globl _TIFFSetupStrips\n_TIFFSetupStrips:\n\tmflr r0\n\tbcl 20, 31, LTIFFSetupStrips$pb\nLTIFFSetupStrips$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSetupStrips-LTIFFSetupStrips$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSetupStrips-LTIFFSetupStrips$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSetupStrips() {
	__asm__(".symbol_resolver _TIFFSetupStrips");
#if defined(__arm64__)
	return __elf_lazy_TIFFSetupStrips;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSetupStrips");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFStripSize = { 0, "TIFFStripSize" };
extern void __elf_lazy_TIFFStripSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFStripSize\n___elf_lazy_TIFFStripSize:\n\tadrp x16, ___elf_lazy_symbol_TIFFStripSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFStripSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFStripSize = { 0, "TIFFStripSize" };
__asm__(".text\n.align 2\n.globl _TIFFStripSize\n_TIFFStripSize:\n\tmflr r0\n\tbcl 20, 31, LTIFFStripSize$pb\nLTIFFStripSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFStripSize-LTIFFStripSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFStripSize-LTIFFStripSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFStripSize() {
	__asm__(".symbol_resolver _TIFFStripSize");
#if defined(__arm64__)
	return __elf_lazy_TIFFStripSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFStripSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFStripSize64 = { 0, "TIFFStripSize64" };
extern void __elf_lazy_TIFFStripSize64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFStripSize64\n___elf_lazy_TIFFStripSize64:\n\tadrp x16, ___elf_lazy_symbol_TIFFStripSize64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFStripSize64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFStripSize64 = { 0, "TIFFStripSize64" };
__asm__(".text\n.align 2\n.globl _TIFFStripSize64\n_TIFFStripSize64:\n\tmflr r0\n\tbcl 20, 31, LTIFFStripSize64$pb\nLTIFFStripSize64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFStripSize64-LTIFFStripSize64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFStripSize64-LTIFFStripSize64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFStripSize64() {
	__asm__(".symbol_resolver _TIFFStripSize64");
#if defined(__arm64__)
	return __elf_lazy_TIFFStripSize64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFStripSize64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabArrayOfDouble = { 0, "TIFFSwabArrayOfDouble" };
extern void __elf_lazy_TIFFSwabArrayOfDouble(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSwabArrayOfDouble\n___elf_lazy_TIFFSwabArrayOfDouble:\n\tadrp x16, ___elf_lazy_symbol_TIFFSwabArrayOfDouble@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSwabArrayOfDouble@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabArrayOfDouble = { 0, "TIFFSwabArrayOfDouble" };
__asm__(".text\n.align 2\n.globl _TIFFSwabArrayOfDouble\n_TIFFSwabArrayOfDouble:\n\tmflr r0\n\tbcl 20, 31, LTIFFSwabArrayOfDouble$pb\nLTIFFSwabArrayOfDouble$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSwabArrayOfDouble-LTIFFSwabArrayOfDouble$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSwabArrayOfDouble-LTIFFSwabArrayOfDouble$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSwabArrayOfDouble() {
	__asm__(".symbol_resolver _TIFFSwabArrayOfDouble");
#if defined(__arm64__)
	return __elf_lazy_TIFFSwabArrayOfDouble;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSwabArrayOfDouble");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabArrayOfFloat = { 0, "TIFFSwabArrayOfFloat" };
extern void __elf_lazy_TIFFSwabArrayOfFloat(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSwabArrayOfFloat\n___elf_lazy_TIFFSwabArrayOfFloat:\n\tadrp x16, ___elf_lazy_symbol_TIFFSwabArrayOfFloat@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSwabArrayOfFloat@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabArrayOfFloat = { 0, "TIFFSwabArrayOfFloat" };
__asm__(".text\n.align 2\n.globl _TIFFSwabArrayOfFloat\n_TIFFSwabArrayOfFloat:\n\tmflr r0\n\tbcl 20, 31, LTIFFSwabArrayOfFloat$pb\nLTIFFSwabArrayOfFloat$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSwabArrayOfFloat-LTIFFSwabArrayOfFloat$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSwabArrayOfFloat-LTIFFSwabArrayOfFloat$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSwabArrayOfFloat() {
	__asm__(".symbol_resolver _TIFFSwabArrayOfFloat");
#if defined(__arm64__)
	return __elf_lazy_TIFFSwabArrayOfFloat;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSwabArrayOfFloat");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabArrayOfLong = { 0, "TIFFSwabArrayOfLong" };
extern void __elf_lazy_TIFFSwabArrayOfLong(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSwabArrayOfLong\n___elf_lazy_TIFFSwabArrayOfLong:\n\tadrp x16, ___elf_lazy_symbol_TIFFSwabArrayOfLong@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSwabArrayOfLong@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabArrayOfLong = { 0, "TIFFSwabArrayOfLong" };
__asm__(".text\n.align 2\n.globl _TIFFSwabArrayOfLong\n_TIFFSwabArrayOfLong:\n\tmflr r0\n\tbcl 20, 31, LTIFFSwabArrayOfLong$pb\nLTIFFSwabArrayOfLong$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSwabArrayOfLong-LTIFFSwabArrayOfLong$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSwabArrayOfLong-LTIFFSwabArrayOfLong$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSwabArrayOfLong() {
	__asm__(".symbol_resolver _TIFFSwabArrayOfLong");
#if defined(__arm64__)
	return __elf_lazy_TIFFSwabArrayOfLong;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSwabArrayOfLong");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabArrayOfLong8 = { 0, "TIFFSwabArrayOfLong8" };
extern void __elf_lazy_TIFFSwabArrayOfLong8(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSwabArrayOfLong8\n___elf_lazy_TIFFSwabArrayOfLong8:\n\tadrp x16, ___elf_lazy_symbol_TIFFSwabArrayOfLong8@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSwabArrayOfLong8@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabArrayOfLong8 = { 0, "TIFFSwabArrayOfLong8" };
__asm__(".text\n.align 2\n.globl _TIFFSwabArrayOfLong8\n_TIFFSwabArrayOfLong8:\n\tmflr r0\n\tbcl 20, 31, LTIFFSwabArrayOfLong8$pb\nLTIFFSwabArrayOfLong8$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSwabArrayOfLong8-LTIFFSwabArrayOfLong8$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSwabArrayOfLong8-LTIFFSwabArrayOfLong8$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSwabArrayOfLong8() {
	__asm__(".symbol_resolver _TIFFSwabArrayOfLong8");
#if defined(__arm64__)
	return __elf_lazy_TIFFSwabArrayOfLong8;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSwabArrayOfLong8");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabArrayOfShort = { 0, "TIFFSwabArrayOfShort" };
extern void __elf_lazy_TIFFSwabArrayOfShort(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSwabArrayOfShort\n___elf_lazy_TIFFSwabArrayOfShort:\n\tadrp x16, ___elf_lazy_symbol_TIFFSwabArrayOfShort@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSwabArrayOfShort@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabArrayOfShort = { 0, "TIFFSwabArrayOfShort" };
__asm__(".text\n.align 2\n.globl _TIFFSwabArrayOfShort\n_TIFFSwabArrayOfShort:\n\tmflr r0\n\tbcl 20, 31, LTIFFSwabArrayOfShort$pb\nLTIFFSwabArrayOfShort$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSwabArrayOfShort-LTIFFSwabArrayOfShort$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSwabArrayOfShort-LTIFFSwabArrayOfShort$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSwabArrayOfShort() {
	__asm__(".symbol_resolver _TIFFSwabArrayOfShort");
#if defined(__arm64__)
	return __elf_lazy_TIFFSwabArrayOfShort;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSwabArrayOfShort");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabArrayOfTriples = { 0, "TIFFSwabArrayOfTriples" };
extern void __elf_lazy_TIFFSwabArrayOfTriples(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSwabArrayOfTriples\n___elf_lazy_TIFFSwabArrayOfTriples:\n\tadrp x16, ___elf_lazy_symbol_TIFFSwabArrayOfTriples@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSwabArrayOfTriples@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabArrayOfTriples = { 0, "TIFFSwabArrayOfTriples" };
__asm__(".text\n.align 2\n.globl _TIFFSwabArrayOfTriples\n_TIFFSwabArrayOfTriples:\n\tmflr r0\n\tbcl 20, 31, LTIFFSwabArrayOfTriples$pb\nLTIFFSwabArrayOfTriples$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSwabArrayOfTriples-LTIFFSwabArrayOfTriples$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSwabArrayOfTriples-LTIFFSwabArrayOfTriples$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSwabArrayOfTriples() {
	__asm__(".symbol_resolver _TIFFSwabArrayOfTriples");
#if defined(__arm64__)
	return __elf_lazy_TIFFSwabArrayOfTriples;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSwabArrayOfTriples");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabDouble = { 0, "TIFFSwabDouble" };
extern void __elf_lazy_TIFFSwabDouble(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSwabDouble\n___elf_lazy_TIFFSwabDouble:\n\tadrp x16, ___elf_lazy_symbol_TIFFSwabDouble@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSwabDouble@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabDouble = { 0, "TIFFSwabDouble" };
__asm__(".text\n.align 2\n.globl _TIFFSwabDouble\n_TIFFSwabDouble:\n\tmflr r0\n\tbcl 20, 31, LTIFFSwabDouble$pb\nLTIFFSwabDouble$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSwabDouble-LTIFFSwabDouble$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSwabDouble-LTIFFSwabDouble$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSwabDouble() {
	__asm__(".symbol_resolver _TIFFSwabDouble");
#if defined(__arm64__)
	return __elf_lazy_TIFFSwabDouble;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSwabDouble");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabFloat = { 0, "TIFFSwabFloat" };
extern void __elf_lazy_TIFFSwabFloat(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSwabFloat\n___elf_lazy_TIFFSwabFloat:\n\tadrp x16, ___elf_lazy_symbol_TIFFSwabFloat@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSwabFloat@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabFloat = { 0, "TIFFSwabFloat" };
__asm__(".text\n.align 2\n.globl _TIFFSwabFloat\n_TIFFSwabFloat:\n\tmflr r0\n\tbcl 20, 31, LTIFFSwabFloat$pb\nLTIFFSwabFloat$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSwabFloat-LTIFFSwabFloat$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSwabFloat-LTIFFSwabFloat$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSwabFloat() {
	__asm__(".symbol_resolver _TIFFSwabFloat");
#if defined(__arm64__)
	return __elf_lazy_TIFFSwabFloat;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSwabFloat");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabLong = { 0, "TIFFSwabLong" };
extern void __elf_lazy_TIFFSwabLong(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSwabLong\n___elf_lazy_TIFFSwabLong:\n\tadrp x16, ___elf_lazy_symbol_TIFFSwabLong@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSwabLong@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabLong = { 0, "TIFFSwabLong" };
__asm__(".text\n.align 2\n.globl _TIFFSwabLong\n_TIFFSwabLong:\n\tmflr r0\n\tbcl 20, 31, LTIFFSwabLong$pb\nLTIFFSwabLong$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSwabLong-LTIFFSwabLong$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSwabLong-LTIFFSwabLong$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSwabLong() {
	__asm__(".symbol_resolver _TIFFSwabLong");
#if defined(__arm64__)
	return __elf_lazy_TIFFSwabLong;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSwabLong");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabLong8 = { 0, "TIFFSwabLong8" };
extern void __elf_lazy_TIFFSwabLong8(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSwabLong8\n___elf_lazy_TIFFSwabLong8:\n\tadrp x16, ___elf_lazy_symbol_TIFFSwabLong8@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSwabLong8@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabLong8 = { 0, "TIFFSwabLong8" };
__asm__(".text\n.align 2\n.globl _TIFFSwabLong8\n_TIFFSwabLong8:\n\tmflr r0\n\tbcl 20, 31, LTIFFSwabLong8$pb\nLTIFFSwabLong8$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSwabLong8-LTIFFSwabLong8$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSwabLong8-LTIFFSwabLong8$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSwabLong8() {
	__asm__(".symbol_resolver _TIFFSwabLong8");
#if defined(__arm64__)
	return __elf_lazy_TIFFSwabLong8;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSwabLong8");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabShort = { 0, "TIFFSwabShort" };
extern void __elf_lazy_TIFFSwabShort(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFSwabShort\n___elf_lazy_TIFFSwabShort:\n\tadrp x16, ___elf_lazy_symbol_TIFFSwabShort@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFSwabShort@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFSwabShort = { 0, "TIFFSwabShort" };
__asm__(".text\n.align 2\n.globl _TIFFSwabShort\n_TIFFSwabShort:\n\tmflr r0\n\tbcl 20, 31, LTIFFSwabShort$pb\nLTIFFSwabShort$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFSwabShort-LTIFFSwabShort$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFSwabShort-LTIFFSwabShort$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFSwabShort() {
	__asm__(".symbol_resolver _TIFFSwabShort");
#if defined(__arm64__)
	return __elf_lazy_TIFFSwabShort;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFSwabShort");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFTileRowSize = { 0, "TIFFTileRowSize" };
extern void __elf_lazy_TIFFTileRowSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFTileRowSize\n___elf_lazy_TIFFTileRowSize:\n\tadrp x16, ___elf_lazy_symbol_TIFFTileRowSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFTileRowSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFTileRowSize = { 0, "TIFFTileRowSize" };
__asm__(".text\n.align 2\n.globl _TIFFTileRowSize\n_TIFFTileRowSize:\n\tmflr r0\n\tbcl 20, 31, LTIFFTileRowSize$pb\nLTIFFTileRowSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFTileRowSize-LTIFFTileRowSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFTileRowSize-LTIFFTileRowSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFTileRowSize() {
	__asm__(".symbol_resolver _TIFFTileRowSize");
#if defined(__arm64__)
	return __elf_lazy_TIFFTileRowSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFTileRowSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFTileRowSize64 = { 0, "TIFFTileRowSize64" };
extern void __elf_lazy_TIFFTileRowSize64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFTileRowSize64\n___elf_lazy_TIFFTileRowSize64:\n\tadrp x16, ___elf_lazy_symbol_TIFFTileRowSize64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFTileRowSize64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFTileRowSize64 = { 0, "TIFFTileRowSize64" };
__asm__(".text\n.align 2\n.globl _TIFFTileRowSize64\n_TIFFTileRowSize64:\n\tmflr r0\n\tbcl 20, 31, LTIFFTileRowSize64$pb\nLTIFFTileRowSize64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFTileRowSize64-LTIFFTileRowSize64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFTileRowSize64-LTIFFTileRowSize64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFTileRowSize64() {
	__asm__(".symbol_resolver _TIFFTileRowSize64");
#if defined(__arm64__)
	return __elf_lazy_TIFFTileRowSize64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFTileRowSize64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFTileSize = { 0, "TIFFTileSize" };
extern void __elf_lazy_TIFFTileSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFTileSize\n___elf_lazy_TIFFTileSize:\n\tadrp x16, ___elf_lazy_symbol_TIFFTileSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFTileSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFTileSize = { 0, "TIFFTileSize" };
__asm__(".text\n.align 2\n.globl _TIFFTileSize\n_TIFFTileSize:\n\tmflr r0\n\tbcl 20, 31, LTIFFTileSize$pb\nLTIFFTileSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFTileSize-LTIFFTileSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFTileSize-LTIFFTileSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFTileSize() {
	__asm__(".symbol_resolver _TIFFTileSize");
#if defined(__arm64__)
	return __elf_lazy_TIFFTileSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFTileSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFTileSize64 = { 0, "TIFFTileSize64" };
extern void __elf_lazy_TIFFTileSize64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFTileSize64\n___elf_lazy_TIFFTileSize64:\n\tadrp x16, ___elf_lazy_symbol_TIFFTileSize64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFTileSize64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFTileSize64 = { 0, "TIFFTileSize64" };
__asm__(".text\n.align 2\n.globl _TIFFTileSize64\n_TIFFTileSize64:\n\tmflr r0\n\tbcl 20, 31, LTIFFTileSize64$pb\nLTIFFTileSize64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFTileSize64-LTIFFTileSize64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFTileSize64-LTIFFTileSize64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFTileSize64() {
	__asm__(".symbol_resolver _TIFFTileSize64");
#if defined(__arm64__)
	return __elf_lazy_TIFFTileSize64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFTileSize64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFUnRegisterCODEC = { 0, "TIFFUnRegisterCODEC" };
extern void __elf_lazy_TIFFUnRegisterCODEC(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFUnRegisterCODEC\n___elf_lazy_TIFFUnRegisterCODEC:\n\tadrp x16, ___elf_lazy_symbol_TIFFUnRegisterCODEC@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFUnRegisterCODEC@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFUnRegisterCODEC = { 0, "TIFFUnRegisterCODEC" };
__asm__(".text\n.align 2\n.globl _TIFFUnRegisterCODEC\n_TIFFUnRegisterCODEC:\n\tmflr r0\n\tbcl 20, 31, LTIFFUnRegisterCODEC$pb\nLTIFFUnRegisterCODEC$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFUnRegisterCODEC-LTIFFUnRegisterCODEC$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFUnRegisterCODEC-LTIFFUnRegisterCODEC$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFUnRegisterCODEC() {
	__asm__(".symbol_resolver _TIFFUnRegisterCODEC");
#if defined(__arm64__)
	return __elf_lazy_TIFFUnRegisterCODEC;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFUnRegisterCODEC");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFUnlinkDirectory = { 0, "TIFFUnlinkDirectory" };
extern void __elf_lazy_TIFFUnlinkDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFUnlinkDirectory\n___elf_lazy_TIFFUnlinkDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFUnlinkDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFUnlinkDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFUnlinkDirectory = { 0, "TIFFUnlinkDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFUnlinkDirectory\n_TIFFUnlinkDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFUnlinkDirectory$pb\nLTIFFUnlinkDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFUnlinkDirectory-LTIFFUnlinkDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFUnlinkDirectory-LTIFFUnlinkDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFUnlinkDirectory() {
	__asm__(".symbol_resolver _TIFFUnlinkDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFUnlinkDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFUnlinkDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFUnsetField = { 0, "TIFFUnsetField" };
extern void __elf_lazy_TIFFUnsetField(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFUnsetField\n___elf_lazy_TIFFUnsetField:\n\tadrp x16, ___elf_lazy_symbol_TIFFUnsetField@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFUnsetField@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFUnsetField = { 0, "TIFFUnsetField" };
__asm__(".text\n.align 2\n.globl _TIFFUnsetField\n_TIFFUnsetField:\n\tmflr r0\n\tbcl 20, 31, LTIFFUnsetField$pb\nLTIFFUnsetField$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFUnsetField-LTIFFUnsetField$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFUnsetField-LTIFFUnsetField$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFUnsetField() {
	__asm__(".symbol_resolver _TIFFUnsetField");
#if defined(__arm64__)
	return __elf_lazy_TIFFUnsetField;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFUnsetField");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFVGetField = { 0, "TIFFVGetField" };
extern void __elf_lazy_TIFFVGetField(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFVGetField\n___elf_lazy_TIFFVGetField:\n\tadrp x16, ___elf_lazy_symbol_TIFFVGetField@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFVGetField@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFVGetField = { 0, "TIFFVGetField" };
__asm__(".text\n.align 2\n.globl _TIFFVGetField\n_TIFFVGetField:\n\tmflr r0\n\tbcl 20, 31, LTIFFVGetField$pb\nLTIFFVGetField$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFVGetField-LTIFFVGetField$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFVGetField-LTIFFVGetField$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFVGetField() {
	__asm__(".symbol_resolver _TIFFVGetField");
#if defined(__arm64__)
	return __elf_lazy_TIFFVGetField;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFVGetField");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFVGetFieldDefaulted = { 0, "TIFFVGetFieldDefaulted" };
extern void __elf_lazy_TIFFVGetFieldDefaulted(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFVGetFieldDefaulted\n___elf_lazy_TIFFVGetFieldDefaulted:\n\tadrp x16, ___elf_lazy_symbol_TIFFVGetFieldDefaulted@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFVGetFieldDefaulted@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFVGetFieldDefaulted = { 0, "TIFFVGetFieldDefaulted" };
__asm__(".text\n.align 2\n.globl _TIFFVGetFieldDefaulted\n_TIFFVGetFieldDefaulted:\n\tmflr r0\n\tbcl 20, 31, LTIFFVGetFieldDefaulted$pb\nLTIFFVGetFieldDefaulted$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFVGetFieldDefaulted-LTIFFVGetFieldDefaulted$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFVGetFieldDefaulted-LTIFFVGetFieldDefaulted$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFVGetFieldDefaulted() {
	__asm__(".symbol_resolver _TIFFVGetFieldDefaulted");
#if defined(__arm64__)
	return __elf_lazy_TIFFVGetFieldDefaulted;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFVGetFieldDefaulted");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFVSetField = { 0, "TIFFVSetField" };
extern void __elf_lazy_TIFFVSetField(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFVSetField\n___elf_lazy_TIFFVSetField:\n\tadrp x16, ___elf_lazy_symbol_TIFFVSetField@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFVSetField@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFVSetField = { 0, "TIFFVSetField" };
__asm__(".text\n.align 2\n.globl _TIFFVSetField\n_TIFFVSetField:\n\tmflr r0\n\tbcl 20, 31, LTIFFVSetField$pb\nLTIFFVSetField$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFVSetField-LTIFFVSetField$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFVSetField-LTIFFVSetField$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFVSetField() {
	__asm__(".symbol_resolver _TIFFVSetField");
#if defined(__arm64__)
	return __elf_lazy_TIFFVSetField;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFVSetField");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFVStripSize = { 0, "TIFFVStripSize" };
extern void __elf_lazy_TIFFVStripSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFVStripSize\n___elf_lazy_TIFFVStripSize:\n\tadrp x16, ___elf_lazy_symbol_TIFFVStripSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFVStripSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFVStripSize = { 0, "TIFFVStripSize" };
__asm__(".text\n.align 2\n.globl _TIFFVStripSize\n_TIFFVStripSize:\n\tmflr r0\n\tbcl 20, 31, LTIFFVStripSize$pb\nLTIFFVStripSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFVStripSize-LTIFFVStripSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFVStripSize-LTIFFVStripSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFVStripSize() {
	__asm__(".symbol_resolver _TIFFVStripSize");
#if defined(__arm64__)
	return __elf_lazy_TIFFVStripSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFVStripSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFVStripSize64 = { 0, "TIFFVStripSize64" };
extern void __elf_lazy_TIFFVStripSize64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFVStripSize64\n___elf_lazy_TIFFVStripSize64:\n\tadrp x16, ___elf_lazy_symbol_TIFFVStripSize64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFVStripSize64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFVStripSize64 = { 0, "TIFFVStripSize64" };
__asm__(".text\n.align 2\n.globl _TIFFVStripSize64\n_TIFFVStripSize64:\n\tmflr r0\n\tbcl 20, 31, LTIFFVStripSize64$pb\nLTIFFVStripSize64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFVStripSize64-LTIFFVStripSize64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFVStripSize64-LTIFFVStripSize64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFVStripSize64() {
	__asm__(".symbol_resolver _TIFFVStripSize64");
#if defined(__arm64__)
	return __elf_lazy_TIFFVStripSize64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFVStripSize64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFVTileSize = { 0, "TIFFVTileSize" };
extern void __elf_lazy_TIFFVTileSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFVTileSize\n___elf_lazy_TIFFVTileSize:\n\tadrp x16, ___elf_lazy_symbol_TIFFVTileSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFVTileSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFVTileSize = { 0, "TIFFVTileSize" };
__asm__(".text\n.align 2\n.globl _TIFFVTileSize\n_TIFFVTileSize:\n\tmflr r0\n\tbcl 20, 31, LTIFFVTileSize$pb\nLTIFFVTileSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFVTileSize-LTIFFVTileSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFVTileSize-LTIFFVTileSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFVTileSize() {
	__asm__(".symbol_resolver _TIFFVTileSize");
#if defined(__arm64__)
	return __elf_lazy_TIFFVTileSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFVTileSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFVTileSize64 = { 0, "TIFFVTileSize64" };
extern void __elf_lazy_TIFFVTileSize64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFVTileSize64\n___elf_lazy_TIFFVTileSize64:\n\tadrp x16, ___elf_lazy_symbol_TIFFVTileSize64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFVTileSize64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFVTileSize64 = { 0, "TIFFVTileSize64" };
__asm__(".text\n.align 2\n.globl _TIFFVTileSize64\n_TIFFVTileSize64:\n\tmflr r0\n\tbcl 20, 31, LTIFFVTileSize64$pb\nLTIFFVTileSize64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFVTileSize64-LTIFFVTileSize64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFVTileSize64-LTIFFVTileSize64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFVTileSize64() {
	__asm__(".symbol_resolver _TIFFVTileSize64");
#if defined(__arm64__)
	return __elf_lazy_TIFFVTileSize64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFVTileSize64");
}
#endif

#warning "wrapgen: 'TIFFWarning' from libtiff.so.6 is variadic. A guest caller passes arguments in a different layout than the host expects and the call will crash. Call it through a hand-written shim that does not forward the variadic tail, or avoid it."
#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWarning = { 0, "TIFFWarning" };
extern void __elf_lazy_TIFFWarning(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFWarning\n___elf_lazy_TIFFWarning:\n\tadrp x16, ___elf_lazy_symbol_TIFFWarning@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFWarning@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWarning = { 0, "TIFFWarning" };
__asm__(".text\n.align 2\n.globl _TIFFWarning\n_TIFFWarning:\n\tmflr r0\n\tbcl 20, 31, LTIFFWarning$pb\nLTIFFWarning$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFWarning-LTIFFWarning$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFWarning-LTIFFWarning$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFWarning() {
	__asm__(".symbol_resolver _TIFFWarning");
#if defined(__arm64__)
	return __elf_lazy_TIFFWarning;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFWarning");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWarningExt = { 0, "TIFFWarningExt" };
extern void __elf_lazy_TIFFWarningExt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFWarningExt\n___elf_lazy_TIFFWarningExt:\n\tadrp x16, ___elf_lazy_symbol_TIFFWarningExt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFWarningExt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWarningExt = { 0, "TIFFWarningExt" };
__asm__(".text\n.align 2\n.globl _TIFFWarningExt\n_TIFFWarningExt:\n\tmflr r0\n\tbcl 20, 31, LTIFFWarningExt$pb\nLTIFFWarningExt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFWarningExt-LTIFFWarningExt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFWarningExt-LTIFFWarningExt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFWarningExt() {
	__asm__(".symbol_resolver _TIFFWarningExt");
#if defined(__arm64__)
	return __elf_lazy_TIFFWarningExt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFWarningExt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWarningExtR = { 0, "TIFFWarningExtR" };
extern void __elf_lazy_TIFFWarningExtR(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFWarningExtR\n___elf_lazy_TIFFWarningExtR:\n\tadrp x16, ___elf_lazy_symbol_TIFFWarningExtR@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFWarningExtR@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWarningExtR = { 0, "TIFFWarningExtR" };
__asm__(".text\n.align 2\n.globl _TIFFWarningExtR\n_TIFFWarningExtR:\n\tmflr r0\n\tbcl 20, 31, LTIFFWarningExtR$pb\nLTIFFWarningExtR$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFWarningExtR-LTIFFWarningExtR$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFWarningExtR-LTIFFWarningExtR$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFWarningExtR() {
	__asm__(".symbol_resolver _TIFFWarningExtR");
#if defined(__arm64__)
	return __elf_lazy_TIFFWarningExtR;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFWarningExtR");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteBufferSetup = { 0, "TIFFWriteBufferSetup" };
extern void __elf_lazy_TIFFWriteBufferSetup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFWriteBufferSetup\n___elf_lazy_TIFFWriteBufferSetup:\n\tadrp x16, ___elf_lazy_symbol_TIFFWriteBufferSetup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFWriteBufferSetup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteBufferSetup = { 0, "TIFFWriteBufferSetup" };
__asm__(".text\n.align 2\n.globl _TIFFWriteBufferSetup\n_TIFFWriteBufferSetup:\n\tmflr r0\n\tbcl 20, 31, LTIFFWriteBufferSetup$pb\nLTIFFWriteBufferSetup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFWriteBufferSetup-LTIFFWriteBufferSetup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFWriteBufferSetup-LTIFFWriteBufferSetup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFWriteBufferSetup() {
	__asm__(".symbol_resolver _TIFFWriteBufferSetup");
#if defined(__arm64__)
	return __elf_lazy_TIFFWriteBufferSetup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFWriteBufferSetup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteCheck = { 0, "TIFFWriteCheck" };
extern void __elf_lazy_TIFFWriteCheck(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFWriteCheck\n___elf_lazy_TIFFWriteCheck:\n\tadrp x16, ___elf_lazy_symbol_TIFFWriteCheck@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFWriteCheck@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteCheck = { 0, "TIFFWriteCheck" };
__asm__(".text\n.align 2\n.globl _TIFFWriteCheck\n_TIFFWriteCheck:\n\tmflr r0\n\tbcl 20, 31, LTIFFWriteCheck$pb\nLTIFFWriteCheck$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFWriteCheck-LTIFFWriteCheck$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFWriteCheck-LTIFFWriteCheck$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFWriteCheck() {
	__asm__(".symbol_resolver _TIFFWriteCheck");
#if defined(__arm64__)
	return __elf_lazy_TIFFWriteCheck;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFWriteCheck");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteCustomDirectory = { 0, "TIFFWriteCustomDirectory" };
extern void __elf_lazy_TIFFWriteCustomDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFWriteCustomDirectory\n___elf_lazy_TIFFWriteCustomDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFWriteCustomDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFWriteCustomDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteCustomDirectory = { 0, "TIFFWriteCustomDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFWriteCustomDirectory\n_TIFFWriteCustomDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFWriteCustomDirectory$pb\nLTIFFWriteCustomDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFWriteCustomDirectory-LTIFFWriteCustomDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFWriteCustomDirectory-LTIFFWriteCustomDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFWriteCustomDirectory() {
	__asm__(".symbol_resolver _TIFFWriteCustomDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFWriteCustomDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFWriteCustomDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteDirectory = { 0, "TIFFWriteDirectory" };
extern void __elf_lazy_TIFFWriteDirectory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFWriteDirectory\n___elf_lazy_TIFFWriteDirectory:\n\tadrp x16, ___elf_lazy_symbol_TIFFWriteDirectory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFWriteDirectory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteDirectory = { 0, "TIFFWriteDirectory" };
__asm__(".text\n.align 2\n.globl _TIFFWriteDirectory\n_TIFFWriteDirectory:\n\tmflr r0\n\tbcl 20, 31, LTIFFWriteDirectory$pb\nLTIFFWriteDirectory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFWriteDirectory-LTIFFWriteDirectory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFWriteDirectory-LTIFFWriteDirectory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFWriteDirectory() {
	__asm__(".symbol_resolver _TIFFWriteDirectory");
#if defined(__arm64__)
	return __elf_lazy_TIFFWriteDirectory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFWriteDirectory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteEncodedStrip = { 0, "TIFFWriteEncodedStrip" };
extern void __elf_lazy_TIFFWriteEncodedStrip(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFWriteEncodedStrip\n___elf_lazy_TIFFWriteEncodedStrip:\n\tadrp x16, ___elf_lazy_symbol_TIFFWriteEncodedStrip@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFWriteEncodedStrip@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteEncodedStrip = { 0, "TIFFWriteEncodedStrip" };
__asm__(".text\n.align 2\n.globl _TIFFWriteEncodedStrip\n_TIFFWriteEncodedStrip:\n\tmflr r0\n\tbcl 20, 31, LTIFFWriteEncodedStrip$pb\nLTIFFWriteEncodedStrip$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFWriteEncodedStrip-LTIFFWriteEncodedStrip$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFWriteEncodedStrip-LTIFFWriteEncodedStrip$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFWriteEncodedStrip() {
	__asm__(".symbol_resolver _TIFFWriteEncodedStrip");
#if defined(__arm64__)
	return __elf_lazy_TIFFWriteEncodedStrip;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFWriteEncodedStrip");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteEncodedTile = { 0, "TIFFWriteEncodedTile" };
extern void __elf_lazy_TIFFWriteEncodedTile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFWriteEncodedTile\n___elf_lazy_TIFFWriteEncodedTile:\n\tadrp x16, ___elf_lazy_symbol_TIFFWriteEncodedTile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFWriteEncodedTile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteEncodedTile = { 0, "TIFFWriteEncodedTile" };
__asm__(".text\n.align 2\n.globl _TIFFWriteEncodedTile\n_TIFFWriteEncodedTile:\n\tmflr r0\n\tbcl 20, 31, LTIFFWriteEncodedTile$pb\nLTIFFWriteEncodedTile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFWriteEncodedTile-LTIFFWriteEncodedTile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFWriteEncodedTile-LTIFFWriteEncodedTile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFWriteEncodedTile() {
	__asm__(".symbol_resolver _TIFFWriteEncodedTile");
#if defined(__arm64__)
	return __elf_lazy_TIFFWriteEncodedTile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFWriteEncodedTile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteRawStrip = { 0, "TIFFWriteRawStrip" };
extern void __elf_lazy_TIFFWriteRawStrip(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFWriteRawStrip\n___elf_lazy_TIFFWriteRawStrip:\n\tadrp x16, ___elf_lazy_symbol_TIFFWriteRawStrip@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFWriteRawStrip@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteRawStrip = { 0, "TIFFWriteRawStrip" };
__asm__(".text\n.align 2\n.globl _TIFFWriteRawStrip\n_TIFFWriteRawStrip:\n\tmflr r0\n\tbcl 20, 31, LTIFFWriteRawStrip$pb\nLTIFFWriteRawStrip$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFWriteRawStrip-LTIFFWriteRawStrip$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFWriteRawStrip-LTIFFWriteRawStrip$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFWriteRawStrip() {
	__asm__(".symbol_resolver _TIFFWriteRawStrip");
#if defined(__arm64__)
	return __elf_lazy_TIFFWriteRawStrip;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFWriteRawStrip");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteRawTile = { 0, "TIFFWriteRawTile" };
extern void __elf_lazy_TIFFWriteRawTile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFWriteRawTile\n___elf_lazy_TIFFWriteRawTile:\n\tadrp x16, ___elf_lazy_symbol_TIFFWriteRawTile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFWriteRawTile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteRawTile = { 0, "TIFFWriteRawTile" };
__asm__(".text\n.align 2\n.globl _TIFFWriteRawTile\n_TIFFWriteRawTile:\n\tmflr r0\n\tbcl 20, 31, LTIFFWriteRawTile$pb\nLTIFFWriteRawTile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFWriteRawTile-LTIFFWriteRawTile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFWriteRawTile-LTIFFWriteRawTile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFWriteRawTile() {
	__asm__(".symbol_resolver _TIFFWriteRawTile");
#if defined(__arm64__)
	return __elf_lazy_TIFFWriteRawTile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFWriteRawTile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteScanline = { 0, "TIFFWriteScanline" };
extern void __elf_lazy_TIFFWriteScanline(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFWriteScanline\n___elf_lazy_TIFFWriteScanline:\n\tadrp x16, ___elf_lazy_symbol_TIFFWriteScanline@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFWriteScanline@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteScanline = { 0, "TIFFWriteScanline" };
__asm__(".text\n.align 2\n.globl _TIFFWriteScanline\n_TIFFWriteScanline:\n\tmflr r0\n\tbcl 20, 31, LTIFFWriteScanline$pb\nLTIFFWriteScanline$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFWriteScanline-LTIFFWriteScanline$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFWriteScanline-LTIFFWriteScanline$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFWriteScanline() {
	__asm__(".symbol_resolver _TIFFWriteScanline");
#if defined(__arm64__)
	return __elf_lazy_TIFFWriteScanline;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFWriteScanline");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteTile = { 0, "TIFFWriteTile" };
extern void __elf_lazy_TIFFWriteTile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFWriteTile\n___elf_lazy_TIFFWriteTile:\n\tadrp x16, ___elf_lazy_symbol_TIFFWriteTile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFWriteTile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFWriteTile = { 0, "TIFFWriteTile" };
__asm__(".text\n.align 2\n.globl _TIFFWriteTile\n_TIFFWriteTile:\n\tmflr r0\n\tbcl 20, 31, LTIFFWriteTile$pb\nLTIFFWriteTile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFWriteTile-LTIFFWriteTile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFWriteTile-LTIFFWriteTile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFWriteTile() {
	__asm__(".symbol_resolver _TIFFWriteTile");
#if defined(__arm64__)
	return __elf_lazy_TIFFWriteTile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFWriteTile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFXYZToRGB = { 0, "TIFFXYZToRGB" };
extern void __elf_lazy_TIFFXYZToRGB(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFXYZToRGB\n___elf_lazy_TIFFXYZToRGB:\n\tadrp x16, ___elf_lazy_symbol_TIFFXYZToRGB@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFXYZToRGB@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFXYZToRGB = { 0, "TIFFXYZToRGB" };
__asm__(".text\n.align 2\n.globl _TIFFXYZToRGB\n_TIFFXYZToRGB:\n\tmflr r0\n\tbcl 20, 31, LTIFFXYZToRGB$pb\nLTIFFXYZToRGB$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFXYZToRGB-LTIFFXYZToRGB$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFXYZToRGB-LTIFFXYZToRGB$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFXYZToRGB() {
	__asm__(".symbol_resolver _TIFFXYZToRGB");
#if defined(__arm64__)
	return __elf_lazy_TIFFXYZToRGB;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFXYZToRGB");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFYCbCrToRGBInit = { 0, "TIFFYCbCrToRGBInit" };
extern void __elf_lazy_TIFFYCbCrToRGBInit(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFYCbCrToRGBInit\n___elf_lazy_TIFFYCbCrToRGBInit:\n\tadrp x16, ___elf_lazy_symbol_TIFFYCbCrToRGBInit@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFYCbCrToRGBInit@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFYCbCrToRGBInit = { 0, "TIFFYCbCrToRGBInit" };
__asm__(".text\n.align 2\n.globl _TIFFYCbCrToRGBInit\n_TIFFYCbCrToRGBInit:\n\tmflr r0\n\tbcl 20, 31, LTIFFYCbCrToRGBInit$pb\nLTIFFYCbCrToRGBInit$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFYCbCrToRGBInit-LTIFFYCbCrToRGBInit$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFYCbCrToRGBInit-LTIFFYCbCrToRGBInit$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFYCbCrToRGBInit() {
	__asm__(".symbol_resolver _TIFFYCbCrToRGBInit");
#if defined(__arm64__)
	return __elf_lazy_TIFFYCbCrToRGBInit;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFYCbCrToRGBInit");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFYCbCrtoRGB = { 0, "TIFFYCbCrtoRGB" };
extern void __elf_lazy_TIFFYCbCrtoRGB(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TIFFYCbCrtoRGB\n___elf_lazy_TIFFYCbCrtoRGB:\n\tadrp x16, ___elf_lazy_symbol_TIFFYCbCrtoRGB@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TIFFYCbCrtoRGB@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TIFFYCbCrtoRGB = { 0, "TIFFYCbCrtoRGB" };
__asm__(".text\n.align 2\n.globl _TIFFYCbCrtoRGB\n_TIFFYCbCrtoRGB:\n\tmflr r0\n\tbcl 20, 31, LTIFFYCbCrtoRGB$pb\nLTIFFYCbCrtoRGB$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TIFFYCbCrtoRGB-LTIFFYCbCrtoRGB$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TIFFYCbCrtoRGB-LTIFFYCbCrtoRGB$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TIFFYCbCrtoRGB() {
	__asm__(".symbol_resolver _TIFFYCbCrtoRGB");
#if defined(__arm64__)
	return __elf_lazy_TIFFYCbCrtoRGB;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TIFFYCbCrtoRGB");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFAdd64 = { 0, "_TIFFAdd64" };
extern void __elf_lazy__TIFFAdd64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFAdd64\n___elf_lazy__TIFFAdd64:\n\tadrp x16, ___elf_lazy_symbol__TIFFAdd64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFAdd64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFAdd64 = { 0, "_TIFFAdd64" };
__asm__(".text\n.align 2\n.globl __TIFFAdd64\n__TIFFAdd64:\n\tmflr r0\n\tbcl 20, 31, L_TIFFAdd64$pb\nL_TIFFAdd64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFAdd64-L_TIFFAdd64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFAdd64-L_TIFFAdd64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFAdd64() {
	__asm__(".symbol_resolver __TIFFAdd64");
#if defined(__arm64__)
	return __elf_lazy__TIFFAdd64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFAdd64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFAddSSize = { 0, "_TIFFAddSSize" };
extern void __elf_lazy__TIFFAddSSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFAddSSize\n___elf_lazy__TIFFAddSSize:\n\tadrp x16, ___elf_lazy_symbol__TIFFAddSSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFAddSSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFAddSSize = { 0, "_TIFFAddSSize" };
__asm__(".text\n.align 2\n.globl __TIFFAddSSize\n__TIFFAddSSize:\n\tmflr r0\n\tbcl 20, 31, L_TIFFAddSSize$pb\nL_TIFFAddSSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFAddSSize-L_TIFFAddSSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFAddSSize-L_TIFFAddSSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFAddSSize() {
	__asm__(".symbol_resolver __TIFFAddSSize");
#if defined(__arm64__)
	return __elf_lazy__TIFFAddSSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFAddSSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFCastUInt64ToSSize = { 0, "_TIFFCastUInt64ToSSize" };
extern void __elf_lazy__TIFFCastUInt64ToSSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFCastUInt64ToSSize\n___elf_lazy__TIFFCastUInt64ToSSize:\n\tadrp x16, ___elf_lazy_symbol__TIFFCastUInt64ToSSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFCastUInt64ToSSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFCastUInt64ToSSize = { 0, "_TIFFCastUInt64ToSSize" };
__asm__(".text\n.align 2\n.globl __TIFFCastUInt64ToSSize\n__TIFFCastUInt64ToSSize:\n\tmflr r0\n\tbcl 20, 31, L_TIFFCastUInt64ToSSize$pb\nL_TIFFCastUInt64ToSSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFCastUInt64ToSSize-L_TIFFCastUInt64ToSSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFCastUInt64ToSSize-L_TIFFCastUInt64ToSSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFCastUInt64ToSSize() {
	__asm__(".symbol_resolver __TIFFCastUInt64ToSSize");
#if defined(__arm64__)
	return __elf_lazy__TIFFCastUInt64ToSSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFCastUInt64ToSSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFCastUInt64ToUInt32 = { 0, "_TIFFCastUInt64ToUInt32" };
extern void __elf_lazy__TIFFCastUInt64ToUInt32(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFCastUInt64ToUInt32\n___elf_lazy__TIFFCastUInt64ToUInt32:\n\tadrp x16, ___elf_lazy_symbol__TIFFCastUInt64ToUInt32@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFCastUInt64ToUInt32@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFCastUInt64ToUInt32 = { 0, "_TIFFCastUInt64ToUInt32" };
__asm__(".text\n.align 2\n.globl __TIFFCastUInt64ToUInt32\n__TIFFCastUInt64ToUInt32:\n\tmflr r0\n\tbcl 20, 31, L_TIFFCastUInt64ToUInt32$pb\nL_TIFFCastUInt64ToUInt32$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFCastUInt64ToUInt32-L_TIFFCastUInt64ToUInt32$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFCastUInt64ToUInt32-L_TIFFCastUInt64ToUInt32$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFCastUInt64ToUInt32() {
	__asm__(".symbol_resolver __TIFFCastUInt64ToUInt32");
#if defined(__arm64__)
	return __elf_lazy__TIFFCastUInt64ToUInt32;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFCastUInt64ToUInt32");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFCheckMalloc = { 0, "_TIFFCheckMalloc" };
extern void __elf_lazy__TIFFCheckMalloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFCheckMalloc\n___elf_lazy__TIFFCheckMalloc:\n\tadrp x16, ___elf_lazy_symbol__TIFFCheckMalloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFCheckMalloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFCheckMalloc = { 0, "_TIFFCheckMalloc" };
__asm__(".text\n.align 2\n.globl __TIFFCheckMalloc\n__TIFFCheckMalloc:\n\tmflr r0\n\tbcl 20, 31, L_TIFFCheckMalloc$pb\nL_TIFFCheckMalloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFCheckMalloc-L_TIFFCheckMalloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFCheckMalloc-L_TIFFCheckMalloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFCheckMalloc() {
	__asm__(".symbol_resolver __TIFFCheckMalloc");
#if defined(__arm64__)
	return __elf_lazy__TIFFCheckMalloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFCheckMalloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFCheckRealloc = { 0, "_TIFFCheckRealloc" };
extern void __elf_lazy__TIFFCheckRealloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFCheckRealloc\n___elf_lazy__TIFFCheckRealloc:\n\tadrp x16, ___elf_lazy_symbol__TIFFCheckRealloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFCheckRealloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFCheckRealloc = { 0, "_TIFFCheckRealloc" };
__asm__(".text\n.align 2\n.globl __TIFFCheckRealloc\n__TIFFCheckRealloc:\n\tmflr r0\n\tbcl 20, 31, L_TIFFCheckRealloc$pb\nL_TIFFCheckRealloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFCheckRealloc-L_TIFFCheckRealloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFCheckRealloc-L_TIFFCheckRealloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFCheckRealloc() {
	__asm__(".symbol_resolver __TIFFCheckRealloc");
#if defined(__arm64__)
	return __elf_lazy__TIFFCheckRealloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFCheckRealloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFClampDoubleToUInt32 = { 0, "_TIFFClampDoubleToUInt32" };
extern void __elf_lazy__TIFFClampDoubleToUInt32(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFClampDoubleToUInt32\n___elf_lazy__TIFFClampDoubleToUInt32:\n\tadrp x16, ___elf_lazy_symbol__TIFFClampDoubleToUInt32@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFClampDoubleToUInt32@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFClampDoubleToUInt32 = { 0, "_TIFFClampDoubleToUInt32" };
__asm__(".text\n.align 2\n.globl __TIFFClampDoubleToUInt32\n__TIFFClampDoubleToUInt32:\n\tmflr r0\n\tbcl 20, 31, L_TIFFClampDoubleToUInt32$pb\nL_TIFFClampDoubleToUInt32$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFClampDoubleToUInt32-L_TIFFClampDoubleToUInt32$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFClampDoubleToUInt32-L_TIFFClampDoubleToUInt32$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFClampDoubleToUInt32() {
	__asm__(".symbol_resolver __TIFFClampDoubleToUInt32");
#if defined(__arm64__)
	return __elf_lazy__TIFFClampDoubleToUInt32;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFClampDoubleToUInt32");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFComputeBitOffset = { 0, "_TIFFComputeBitOffset" };
extern void __elf_lazy__TIFFComputeBitOffset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFComputeBitOffset\n___elf_lazy__TIFFComputeBitOffset:\n\tadrp x16, ___elf_lazy_symbol__TIFFComputeBitOffset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFComputeBitOffset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFComputeBitOffset = { 0, "_TIFFComputeBitOffset" };
__asm__(".text\n.align 2\n.globl __TIFFComputeBitOffset\n__TIFFComputeBitOffset:\n\tmflr r0\n\tbcl 20, 31, L_TIFFComputeBitOffset$pb\nL_TIFFComputeBitOffset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFComputeBitOffset-L_TIFFComputeBitOffset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFComputeBitOffset-L_TIFFComputeBitOffset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFComputeBitOffset() {
	__asm__(".symbol_resolver __TIFFComputeBitOffset");
#if defined(__arm64__)
	return __elf_lazy__TIFFComputeBitOffset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFComputeBitOffset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFComputeRowOffset = { 0, "_TIFFComputeRowOffset" };
extern void __elf_lazy__TIFFComputeRowOffset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFComputeRowOffset\n___elf_lazy__TIFFComputeRowOffset:\n\tadrp x16, ___elf_lazy_symbol__TIFFComputeRowOffset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFComputeRowOffset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFComputeRowOffset = { 0, "_TIFFComputeRowOffset" };
__asm__(".text\n.align 2\n.globl __TIFFComputeRowOffset\n__TIFFComputeRowOffset:\n\tmflr r0\n\tbcl 20, 31, L_TIFFComputeRowOffset$pb\nL_TIFFComputeRowOffset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFComputeRowOffset-L_TIFFComputeRowOffset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFComputeRowOffset-L_TIFFComputeRowOffset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFComputeRowOffset() {
	__asm__(".symbol_resolver __TIFFComputeRowOffset");
#if defined(__arm64__)
	return __elf_lazy__TIFFComputeRowOffset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFComputeRowOffset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFComputeRowSize64 = { 0, "_TIFFComputeRowSize64" };
extern void __elf_lazy__TIFFComputeRowSize64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFComputeRowSize64\n___elf_lazy__TIFFComputeRowSize64:\n\tadrp x16, ___elf_lazy_symbol__TIFFComputeRowSize64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFComputeRowSize64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFComputeRowSize64 = { 0, "_TIFFComputeRowSize64" };
__asm__(".text\n.align 2\n.globl __TIFFComputeRowSize64\n__TIFFComputeRowSize64:\n\tmflr r0\n\tbcl 20, 31, L_TIFFComputeRowSize64$pb\nL_TIFFComputeRowSize64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFComputeRowSize64-L_TIFFComputeRowSize64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFComputeRowSize64-L_TIFFComputeRowSize64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFComputeRowSize64() {
	__asm__(".symbol_resolver __TIFFComputeRowSize64");
#if defined(__arm64__)
	return __elf_lazy__TIFFComputeRowSize64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFComputeRowSize64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFGetExifFields = { 0, "_TIFFGetExifFields" };
extern void __elf_lazy__TIFFGetExifFields(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFGetExifFields\n___elf_lazy__TIFFGetExifFields:\n\tadrp x16, ___elf_lazy_symbol__TIFFGetExifFields@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFGetExifFields@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFGetExifFields = { 0, "_TIFFGetExifFields" };
__asm__(".text\n.align 2\n.globl __TIFFGetExifFields\n__TIFFGetExifFields:\n\tmflr r0\n\tbcl 20, 31, L_TIFFGetExifFields$pb\nL_TIFFGetExifFields$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFGetExifFields-L_TIFFGetExifFields$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFGetExifFields-L_TIFFGetExifFields$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFGetExifFields() {
	__asm__(".symbol_resolver __TIFFGetExifFields");
#if defined(__arm64__)
	return __elf_lazy__TIFFGetExifFields;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFGetExifFields");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFGetGpsFields = { 0, "_TIFFGetGpsFields" };
extern void __elf_lazy__TIFFGetGpsFields(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFGetGpsFields\n___elf_lazy__TIFFGetGpsFields:\n\tadrp x16, ___elf_lazy_symbol__TIFFGetGpsFields@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFGetGpsFields@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFGetGpsFields = { 0, "_TIFFGetGpsFields" };
__asm__(".text\n.align 2\n.globl __TIFFGetGpsFields\n__TIFFGetGpsFields:\n\tmflr r0\n\tbcl 20, 31, L_TIFFGetGpsFields$pb\nL_TIFFGetGpsFields$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFGetGpsFields-L_TIFFGetGpsFields$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFGetGpsFields-L_TIFFGetGpsFields$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFGetGpsFields() {
	__asm__(".symbol_resolver __TIFFGetGpsFields");
#if defined(__arm64__)
	return __elf_lazy__TIFFGetGpsFields;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFGetGpsFields");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFMultiply32 = { 0, "_TIFFMultiply32" };
extern void __elf_lazy__TIFFMultiply32(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFMultiply32\n___elf_lazy__TIFFMultiply32:\n\tadrp x16, ___elf_lazy_symbol__TIFFMultiply32@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFMultiply32@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFMultiply32 = { 0, "_TIFFMultiply32" };
__asm__(".text\n.align 2\n.globl __TIFFMultiply32\n__TIFFMultiply32:\n\tmflr r0\n\tbcl 20, 31, L_TIFFMultiply32$pb\nL_TIFFMultiply32$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFMultiply32-L_TIFFMultiply32$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFMultiply32-L_TIFFMultiply32$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFMultiply32() {
	__asm__(".symbol_resolver __TIFFMultiply32");
#if defined(__arm64__)
	return __elf_lazy__TIFFMultiply32;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFMultiply32");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFMultiply64 = { 0, "_TIFFMultiply64" };
extern void __elf_lazy__TIFFMultiply64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFMultiply64\n___elf_lazy__TIFFMultiply64:\n\tadrp x16, ___elf_lazy_symbol__TIFFMultiply64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFMultiply64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFMultiply64 = { 0, "_TIFFMultiply64" };
__asm__(".text\n.align 2\n.globl __TIFFMultiply64\n__TIFFMultiply64:\n\tmflr r0\n\tbcl 20, 31, L_TIFFMultiply64$pb\nL_TIFFMultiply64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFMultiply64-L_TIFFMultiply64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFMultiply64-L_TIFFMultiply64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFMultiply64() {
	__asm__(".symbol_resolver __TIFFMultiply64");
#if defined(__arm64__)
	return __elf_lazy__TIFFMultiply64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFMultiply64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFMultiplySSize = { 0, "_TIFFMultiplySSize" };
extern void __elf_lazy__TIFFMultiplySSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFMultiplySSize\n___elf_lazy__TIFFMultiplySSize:\n\tadrp x16, ___elf_lazy_symbol__TIFFMultiplySSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFMultiplySSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFMultiplySSize = { 0, "_TIFFMultiplySSize" };
__asm__(".text\n.align 2\n.globl __TIFFMultiplySSize\n__TIFFMultiplySSize:\n\tmflr r0\n\tbcl 20, 31, L_TIFFMultiplySSize$pb\nL_TIFFMultiplySSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFMultiplySSize-L_TIFFMultiplySSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFMultiplySSize-L_TIFFMultiplySSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFMultiplySSize() {
	__asm__(".symbol_resolver __TIFFMultiplySSize");
#if defined(__arm64__)
	return __elf_lazy__TIFFMultiplySSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFMultiplySSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFRewriteField = { 0, "_TIFFRewriteField" };
extern void __elf_lazy__TIFFRewriteField(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFRewriteField\n___elf_lazy__TIFFRewriteField:\n\tadrp x16, ___elf_lazy_symbol__TIFFRewriteField@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFRewriteField@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFRewriteField = { 0, "_TIFFRewriteField" };
__asm__(".text\n.align 2\n.globl __TIFFRewriteField\n__TIFFRewriteField:\n\tmflr r0\n\tbcl 20, 31, L_TIFFRewriteField$pb\nL_TIFFRewriteField$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFRewriteField-L_TIFFRewriteField$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFRewriteField-L_TIFFRewriteField$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFRewriteField() {
	__asm__(".symbol_resolver __TIFFRewriteField");
#if defined(__arm64__)
	return __elf_lazy__TIFFRewriteField;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFRewriteField");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFfree = { 0, "_TIFFfree" };
extern void __elf_lazy__TIFFfree(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFfree\n___elf_lazy__TIFFfree:\n\tadrp x16, ___elf_lazy_symbol__TIFFfree@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFfree@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFfree = { 0, "_TIFFfree" };
__asm__(".text\n.align 2\n.globl __TIFFfree\n__TIFFfree:\n\tmflr r0\n\tbcl 20, 31, L_TIFFfree$pb\nL_TIFFfree$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFfree-L_TIFFfree$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFfree-L_TIFFfree$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFfree() {
	__asm__(".symbol_resolver __TIFFfree");
#if defined(__arm64__)
	return __elf_lazy__TIFFfree;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFfree");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFmalloc = { 0, "_TIFFmalloc" };
extern void __elf_lazy__TIFFmalloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFmalloc\n___elf_lazy__TIFFmalloc:\n\tadrp x16, ___elf_lazy_symbol__TIFFmalloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFmalloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFmalloc = { 0, "_TIFFmalloc" };
__asm__(".text\n.align 2\n.globl __TIFFmalloc\n__TIFFmalloc:\n\tmflr r0\n\tbcl 20, 31, L_TIFFmalloc$pb\nL_TIFFmalloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFmalloc-L_TIFFmalloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFmalloc-L_TIFFmalloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFmalloc() {
	__asm__(".symbol_resolver __TIFFmalloc");
#if defined(__arm64__)
	return __elf_lazy__TIFFmalloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFmalloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFmemcmp = { 0, "_TIFFmemcmp" };
extern void __elf_lazy__TIFFmemcmp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFmemcmp\n___elf_lazy__TIFFmemcmp:\n\tadrp x16, ___elf_lazy_symbol__TIFFmemcmp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFmemcmp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFmemcmp = { 0, "_TIFFmemcmp" };
__asm__(".text\n.align 2\n.globl __TIFFmemcmp\n__TIFFmemcmp:\n\tmflr r0\n\tbcl 20, 31, L_TIFFmemcmp$pb\nL_TIFFmemcmp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFmemcmp-L_TIFFmemcmp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFmemcmp-L_TIFFmemcmp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFmemcmp() {
	__asm__(".symbol_resolver __TIFFmemcmp");
#if defined(__arm64__)
	return __elf_lazy__TIFFmemcmp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFmemcmp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFmemcpy = { 0, "_TIFFmemcpy" };
extern void __elf_lazy__TIFFmemcpy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFmemcpy\n___elf_lazy__TIFFmemcpy:\n\tadrp x16, ___elf_lazy_symbol__TIFFmemcpy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFmemcpy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFmemcpy = { 0, "_TIFFmemcpy" };
__asm__(".text\n.align 2\n.globl __TIFFmemcpy\n__TIFFmemcpy:\n\tmflr r0\n\tbcl 20, 31, L_TIFFmemcpy$pb\nL_TIFFmemcpy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFmemcpy-L_TIFFmemcpy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFmemcpy-L_TIFFmemcpy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFmemcpy() {
	__asm__(".symbol_resolver __TIFFmemcpy");
#if defined(__arm64__)
	return __elf_lazy__TIFFmemcpy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFmemcpy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFmemset = { 0, "_TIFFmemset" };
extern void __elf_lazy__TIFFmemset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFmemset\n___elf_lazy__TIFFmemset:\n\tadrp x16, ___elf_lazy_symbol__TIFFmemset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFmemset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFmemset = { 0, "_TIFFmemset" };
__asm__(".text\n.align 2\n.globl __TIFFmemset\n__TIFFmemset:\n\tmflr r0\n\tbcl 20, 31, L_TIFFmemset$pb\nL_TIFFmemset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFmemset-L_TIFFmemset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFmemset-L_TIFFmemset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFmemset() {
	__asm__(".symbol_resolver __TIFFmemset");
#if defined(__arm64__)
	return __elf_lazy__TIFFmemset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFmemset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFrealloc = { 0, "_TIFFrealloc" };
extern void __elf_lazy__TIFFrealloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__TIFFrealloc\n___elf_lazy__TIFFrealloc:\n\tadrp x16, ___elf_lazy_symbol__TIFFrealloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__TIFFrealloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__TIFFrealloc = { 0, "_TIFFrealloc" };
__asm__(".text\n.align 2\n.globl __TIFFrealloc\n__TIFFrealloc:\n\tmflr r0\n\tbcl 20, 31, L_TIFFrealloc$pb\nL_TIFFrealloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__TIFFrealloc-L_TIFFrealloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__TIFFrealloc-L_TIFFrealloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _TIFFrealloc() {
	__asm__(".symbol_resolver __TIFFrealloc");
#if defined(__arm64__)
	return __elf_lazy__TIFFrealloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_TIFFrealloc");
}
#endif

asm(".section __TEXT,__elfname\n.private_extern ___elfname\n___elfname: .asciz \"libtiff.so.6\"");
