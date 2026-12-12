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
struct lazy_symbol __elf_lazy_symbol_DGifCloseFile = { 0, "DGifCloseFile" };
extern void __elf_lazy_DGifCloseFile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifCloseFile\n___elf_lazy_DGifCloseFile:\n\tadrp x16, ___elf_lazy_symbol_DGifCloseFile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifCloseFile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifCloseFile = { 0, "DGifCloseFile" };
__asm__(".text\n.align 2\n.globl _DGifCloseFile\n_DGifCloseFile:\n\tmflr r0\n\tbcl 20, 31, LDGifCloseFile$pb\nLDGifCloseFile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifCloseFile-LDGifCloseFile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifCloseFile-LDGifCloseFile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifCloseFile() {
	__asm__(".symbol_resolver _DGifCloseFile");
#if defined(__arm64__)
	return __elf_lazy_DGifCloseFile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifCloseFile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifDecreaseImageCounter = { 0, "DGifDecreaseImageCounter" };
extern void __elf_lazy_DGifDecreaseImageCounter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifDecreaseImageCounter\n___elf_lazy_DGifDecreaseImageCounter:\n\tadrp x16, ___elf_lazy_symbol_DGifDecreaseImageCounter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifDecreaseImageCounter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifDecreaseImageCounter = { 0, "DGifDecreaseImageCounter" };
__asm__(".text\n.align 2\n.globl _DGifDecreaseImageCounter\n_DGifDecreaseImageCounter:\n\tmflr r0\n\tbcl 20, 31, LDGifDecreaseImageCounter$pb\nLDGifDecreaseImageCounter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifDecreaseImageCounter-LDGifDecreaseImageCounter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifDecreaseImageCounter-LDGifDecreaseImageCounter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifDecreaseImageCounter() {
	__asm__(".symbol_resolver _DGifDecreaseImageCounter");
#if defined(__arm64__)
	return __elf_lazy_DGifDecreaseImageCounter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifDecreaseImageCounter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifExtensionToGCB = { 0, "DGifExtensionToGCB" };
extern void __elf_lazy_DGifExtensionToGCB(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifExtensionToGCB\n___elf_lazy_DGifExtensionToGCB:\n\tadrp x16, ___elf_lazy_symbol_DGifExtensionToGCB@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifExtensionToGCB@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifExtensionToGCB = { 0, "DGifExtensionToGCB" };
__asm__(".text\n.align 2\n.globl _DGifExtensionToGCB\n_DGifExtensionToGCB:\n\tmflr r0\n\tbcl 20, 31, LDGifExtensionToGCB$pb\nLDGifExtensionToGCB$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifExtensionToGCB-LDGifExtensionToGCB$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifExtensionToGCB-LDGifExtensionToGCB$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifExtensionToGCB() {
	__asm__(".symbol_resolver _DGifExtensionToGCB");
#if defined(__arm64__)
	return __elf_lazy_DGifExtensionToGCB;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifExtensionToGCB");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetCode = { 0, "DGifGetCode" };
extern void __elf_lazy_DGifGetCode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifGetCode\n___elf_lazy_DGifGetCode:\n\tadrp x16, ___elf_lazy_symbol_DGifGetCode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifGetCode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetCode = { 0, "DGifGetCode" };
__asm__(".text\n.align 2\n.globl _DGifGetCode\n_DGifGetCode:\n\tmflr r0\n\tbcl 20, 31, LDGifGetCode$pb\nLDGifGetCode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifGetCode-LDGifGetCode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifGetCode-LDGifGetCode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifGetCode() {
	__asm__(".symbol_resolver _DGifGetCode");
#if defined(__arm64__)
	return __elf_lazy_DGifGetCode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifGetCode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetCodeNext = { 0, "DGifGetCodeNext" };
extern void __elf_lazy_DGifGetCodeNext(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifGetCodeNext\n___elf_lazy_DGifGetCodeNext:\n\tadrp x16, ___elf_lazy_symbol_DGifGetCodeNext@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifGetCodeNext@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetCodeNext = { 0, "DGifGetCodeNext" };
__asm__(".text\n.align 2\n.globl _DGifGetCodeNext\n_DGifGetCodeNext:\n\tmflr r0\n\tbcl 20, 31, LDGifGetCodeNext$pb\nLDGifGetCodeNext$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifGetCodeNext-LDGifGetCodeNext$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifGetCodeNext-LDGifGetCodeNext$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifGetCodeNext() {
	__asm__(".symbol_resolver _DGifGetCodeNext");
#if defined(__arm64__)
	return __elf_lazy_DGifGetCodeNext;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifGetCodeNext");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetExtension = { 0, "DGifGetExtension" };
extern void __elf_lazy_DGifGetExtension(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifGetExtension\n___elf_lazy_DGifGetExtension:\n\tadrp x16, ___elf_lazy_symbol_DGifGetExtension@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifGetExtension@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetExtension = { 0, "DGifGetExtension" };
__asm__(".text\n.align 2\n.globl _DGifGetExtension\n_DGifGetExtension:\n\tmflr r0\n\tbcl 20, 31, LDGifGetExtension$pb\nLDGifGetExtension$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifGetExtension-LDGifGetExtension$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifGetExtension-LDGifGetExtension$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifGetExtension() {
	__asm__(".symbol_resolver _DGifGetExtension");
#if defined(__arm64__)
	return __elf_lazy_DGifGetExtension;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifGetExtension");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetExtensionNext = { 0, "DGifGetExtensionNext" };
extern void __elf_lazy_DGifGetExtensionNext(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifGetExtensionNext\n___elf_lazy_DGifGetExtensionNext:\n\tadrp x16, ___elf_lazy_symbol_DGifGetExtensionNext@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifGetExtensionNext@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetExtensionNext = { 0, "DGifGetExtensionNext" };
__asm__(".text\n.align 2\n.globl _DGifGetExtensionNext\n_DGifGetExtensionNext:\n\tmflr r0\n\tbcl 20, 31, LDGifGetExtensionNext$pb\nLDGifGetExtensionNext$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifGetExtensionNext-LDGifGetExtensionNext$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifGetExtensionNext-LDGifGetExtensionNext$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifGetExtensionNext() {
	__asm__(".symbol_resolver _DGifGetExtensionNext");
#if defined(__arm64__)
	return __elf_lazy_DGifGetExtensionNext;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifGetExtensionNext");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetGifVersion = { 0, "DGifGetGifVersion" };
extern void __elf_lazy_DGifGetGifVersion(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifGetGifVersion\n___elf_lazy_DGifGetGifVersion:\n\tadrp x16, ___elf_lazy_symbol_DGifGetGifVersion@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifGetGifVersion@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetGifVersion = { 0, "DGifGetGifVersion" };
__asm__(".text\n.align 2\n.globl _DGifGetGifVersion\n_DGifGetGifVersion:\n\tmflr r0\n\tbcl 20, 31, LDGifGetGifVersion$pb\nLDGifGetGifVersion$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifGetGifVersion-LDGifGetGifVersion$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifGetGifVersion-LDGifGetGifVersion$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifGetGifVersion() {
	__asm__(".symbol_resolver _DGifGetGifVersion");
#if defined(__arm64__)
	return __elf_lazy_DGifGetGifVersion;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifGetGifVersion");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetImageDesc = { 0, "DGifGetImageDesc" };
extern void __elf_lazy_DGifGetImageDesc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifGetImageDesc\n___elf_lazy_DGifGetImageDesc:\n\tadrp x16, ___elf_lazy_symbol_DGifGetImageDesc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifGetImageDesc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetImageDesc = { 0, "DGifGetImageDesc" };
__asm__(".text\n.align 2\n.globl _DGifGetImageDesc\n_DGifGetImageDesc:\n\tmflr r0\n\tbcl 20, 31, LDGifGetImageDesc$pb\nLDGifGetImageDesc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifGetImageDesc-LDGifGetImageDesc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifGetImageDesc-LDGifGetImageDesc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifGetImageDesc() {
	__asm__(".symbol_resolver _DGifGetImageDesc");
#if defined(__arm64__)
	return __elf_lazy_DGifGetImageDesc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifGetImageDesc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetImageHeader = { 0, "DGifGetImageHeader" };
extern void __elf_lazy_DGifGetImageHeader(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifGetImageHeader\n___elf_lazy_DGifGetImageHeader:\n\tadrp x16, ___elf_lazy_symbol_DGifGetImageHeader@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifGetImageHeader@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetImageHeader = { 0, "DGifGetImageHeader" };
__asm__(".text\n.align 2\n.globl _DGifGetImageHeader\n_DGifGetImageHeader:\n\tmflr r0\n\tbcl 20, 31, LDGifGetImageHeader$pb\nLDGifGetImageHeader$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifGetImageHeader-LDGifGetImageHeader$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifGetImageHeader-LDGifGetImageHeader$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifGetImageHeader() {
	__asm__(".symbol_resolver _DGifGetImageHeader");
#if defined(__arm64__)
	return __elf_lazy_DGifGetImageHeader;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifGetImageHeader");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetLZCodes = { 0, "DGifGetLZCodes" };
extern void __elf_lazy_DGifGetLZCodes(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifGetLZCodes\n___elf_lazy_DGifGetLZCodes:\n\tadrp x16, ___elf_lazy_symbol_DGifGetLZCodes@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifGetLZCodes@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetLZCodes = { 0, "DGifGetLZCodes" };
__asm__(".text\n.align 2\n.globl _DGifGetLZCodes\n_DGifGetLZCodes:\n\tmflr r0\n\tbcl 20, 31, LDGifGetLZCodes$pb\nLDGifGetLZCodes$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifGetLZCodes-LDGifGetLZCodes$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifGetLZCodes-LDGifGetLZCodes$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifGetLZCodes() {
	__asm__(".symbol_resolver _DGifGetLZCodes");
#if defined(__arm64__)
	return __elf_lazy_DGifGetLZCodes;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifGetLZCodes");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetLine = { 0, "DGifGetLine" };
extern void __elf_lazy_DGifGetLine(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifGetLine\n___elf_lazy_DGifGetLine:\n\tadrp x16, ___elf_lazy_symbol_DGifGetLine@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifGetLine@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetLine = { 0, "DGifGetLine" };
__asm__(".text\n.align 2\n.globl _DGifGetLine\n_DGifGetLine:\n\tmflr r0\n\tbcl 20, 31, LDGifGetLine$pb\nLDGifGetLine$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifGetLine-LDGifGetLine$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifGetLine-LDGifGetLine$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifGetLine() {
	__asm__(".symbol_resolver _DGifGetLine");
#if defined(__arm64__)
	return __elf_lazy_DGifGetLine;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifGetLine");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetPixel = { 0, "DGifGetPixel" };
extern void __elf_lazy_DGifGetPixel(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifGetPixel\n___elf_lazy_DGifGetPixel:\n\tadrp x16, ___elf_lazy_symbol_DGifGetPixel@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifGetPixel@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetPixel = { 0, "DGifGetPixel" };
__asm__(".text\n.align 2\n.globl _DGifGetPixel\n_DGifGetPixel:\n\tmflr r0\n\tbcl 20, 31, LDGifGetPixel$pb\nLDGifGetPixel$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifGetPixel-LDGifGetPixel$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifGetPixel-LDGifGetPixel$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifGetPixel() {
	__asm__(".symbol_resolver _DGifGetPixel");
#if defined(__arm64__)
	return __elf_lazy_DGifGetPixel;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifGetPixel");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetRecordType = { 0, "DGifGetRecordType" };
extern void __elf_lazy_DGifGetRecordType(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifGetRecordType\n___elf_lazy_DGifGetRecordType:\n\tadrp x16, ___elf_lazy_symbol_DGifGetRecordType@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifGetRecordType@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetRecordType = { 0, "DGifGetRecordType" };
__asm__(".text\n.align 2\n.globl _DGifGetRecordType\n_DGifGetRecordType:\n\tmflr r0\n\tbcl 20, 31, LDGifGetRecordType$pb\nLDGifGetRecordType$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifGetRecordType-LDGifGetRecordType$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifGetRecordType-LDGifGetRecordType$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifGetRecordType() {
	__asm__(".symbol_resolver _DGifGetRecordType");
#if defined(__arm64__)
	return __elf_lazy_DGifGetRecordType;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifGetRecordType");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetScreenDesc = { 0, "DGifGetScreenDesc" };
extern void __elf_lazy_DGifGetScreenDesc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifGetScreenDesc\n___elf_lazy_DGifGetScreenDesc:\n\tadrp x16, ___elf_lazy_symbol_DGifGetScreenDesc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifGetScreenDesc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifGetScreenDesc = { 0, "DGifGetScreenDesc" };
__asm__(".text\n.align 2\n.globl _DGifGetScreenDesc\n_DGifGetScreenDesc:\n\tmflr r0\n\tbcl 20, 31, LDGifGetScreenDesc$pb\nLDGifGetScreenDesc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifGetScreenDesc-LDGifGetScreenDesc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifGetScreenDesc-LDGifGetScreenDesc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifGetScreenDesc() {
	__asm__(".symbol_resolver _DGifGetScreenDesc");
#if defined(__arm64__)
	return __elf_lazy_DGifGetScreenDesc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifGetScreenDesc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifOpen = { 0, "DGifOpen" };
extern void __elf_lazy_DGifOpen(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifOpen\n___elf_lazy_DGifOpen:\n\tadrp x16, ___elf_lazy_symbol_DGifOpen@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifOpen@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifOpen = { 0, "DGifOpen" };
__asm__(".text\n.align 2\n.globl _DGifOpen\n_DGifOpen:\n\tmflr r0\n\tbcl 20, 31, LDGifOpen$pb\nLDGifOpen$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifOpen-LDGifOpen$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifOpen-LDGifOpen$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifOpen() {
	__asm__(".symbol_resolver _DGifOpen");
#if defined(__arm64__)
	return __elf_lazy_DGifOpen;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifOpen");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifOpenFileHandle = { 0, "DGifOpenFileHandle" };
extern void __elf_lazy_DGifOpenFileHandle(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifOpenFileHandle\n___elf_lazy_DGifOpenFileHandle:\n\tadrp x16, ___elf_lazy_symbol_DGifOpenFileHandle@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifOpenFileHandle@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifOpenFileHandle = { 0, "DGifOpenFileHandle" };
__asm__(".text\n.align 2\n.globl _DGifOpenFileHandle\n_DGifOpenFileHandle:\n\tmflr r0\n\tbcl 20, 31, LDGifOpenFileHandle$pb\nLDGifOpenFileHandle$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifOpenFileHandle-LDGifOpenFileHandle$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifOpenFileHandle-LDGifOpenFileHandle$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifOpenFileHandle() {
	__asm__(".symbol_resolver _DGifOpenFileHandle");
#if defined(__arm64__)
	return __elf_lazy_DGifOpenFileHandle;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifOpenFileHandle");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifOpenFileName = { 0, "DGifOpenFileName" };
extern void __elf_lazy_DGifOpenFileName(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifOpenFileName\n___elf_lazy_DGifOpenFileName:\n\tadrp x16, ___elf_lazy_symbol_DGifOpenFileName@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifOpenFileName@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifOpenFileName = { 0, "DGifOpenFileName" };
__asm__(".text\n.align 2\n.globl _DGifOpenFileName\n_DGifOpenFileName:\n\tmflr r0\n\tbcl 20, 31, LDGifOpenFileName$pb\nLDGifOpenFileName$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifOpenFileName-LDGifOpenFileName$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifOpenFileName-LDGifOpenFileName$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifOpenFileName() {
	__asm__(".symbol_resolver _DGifOpenFileName");
#if defined(__arm64__)
	return __elf_lazy_DGifOpenFileName;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifOpenFileName");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifSavedExtensionToGCB = { 0, "DGifSavedExtensionToGCB" };
extern void __elf_lazy_DGifSavedExtensionToGCB(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifSavedExtensionToGCB\n___elf_lazy_DGifSavedExtensionToGCB:\n\tadrp x16, ___elf_lazy_symbol_DGifSavedExtensionToGCB@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifSavedExtensionToGCB@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifSavedExtensionToGCB = { 0, "DGifSavedExtensionToGCB" };
__asm__(".text\n.align 2\n.globl _DGifSavedExtensionToGCB\n_DGifSavedExtensionToGCB:\n\tmflr r0\n\tbcl 20, 31, LDGifSavedExtensionToGCB$pb\nLDGifSavedExtensionToGCB$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifSavedExtensionToGCB-LDGifSavedExtensionToGCB$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifSavedExtensionToGCB-LDGifSavedExtensionToGCB$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifSavedExtensionToGCB() {
	__asm__(".symbol_resolver _DGifSavedExtensionToGCB");
#if defined(__arm64__)
	return __elf_lazy_DGifSavedExtensionToGCB;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifSavedExtensionToGCB");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifSlurp = { 0, "DGifSlurp" };
extern void __elf_lazy_DGifSlurp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_DGifSlurp\n___elf_lazy_DGifSlurp:\n\tadrp x16, ___elf_lazy_symbol_DGifSlurp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_DGifSlurp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_DGifSlurp = { 0, "DGifSlurp" };
__asm__(".text\n.align 2\n.globl _DGifSlurp\n_DGifSlurp:\n\tmflr r0\n\tbcl 20, 31, LDGifSlurp$pb\nLDGifSlurp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_DGifSlurp-LDGifSlurp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_DGifSlurp-LDGifSlurp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* DGifSlurp() {
	__asm__(".symbol_resolver _DGifSlurp");
#if defined(__arm64__)
	return __elf_lazy_DGifSlurp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "DGifSlurp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifCloseFile = { 0, "EGifCloseFile" };
extern void __elf_lazy_EGifCloseFile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifCloseFile\n___elf_lazy_EGifCloseFile:\n\tadrp x16, ___elf_lazy_symbol_EGifCloseFile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifCloseFile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifCloseFile = { 0, "EGifCloseFile" };
__asm__(".text\n.align 2\n.globl _EGifCloseFile\n_EGifCloseFile:\n\tmflr r0\n\tbcl 20, 31, LEGifCloseFile$pb\nLEGifCloseFile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifCloseFile-LEGifCloseFile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifCloseFile-LEGifCloseFile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifCloseFile() {
	__asm__(".symbol_resolver _EGifCloseFile");
#if defined(__arm64__)
	return __elf_lazy_EGifCloseFile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifCloseFile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifGCBToExtension = { 0, "EGifGCBToExtension" };
extern void __elf_lazy_EGifGCBToExtension(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifGCBToExtension\n___elf_lazy_EGifGCBToExtension:\n\tadrp x16, ___elf_lazy_symbol_EGifGCBToExtension@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifGCBToExtension@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifGCBToExtension = { 0, "EGifGCBToExtension" };
__asm__(".text\n.align 2\n.globl _EGifGCBToExtension\n_EGifGCBToExtension:\n\tmflr r0\n\tbcl 20, 31, LEGifGCBToExtension$pb\nLEGifGCBToExtension$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifGCBToExtension-LEGifGCBToExtension$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifGCBToExtension-LEGifGCBToExtension$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifGCBToExtension() {
	__asm__(".symbol_resolver _EGifGCBToExtension");
#if defined(__arm64__)
	return __elf_lazy_EGifGCBToExtension;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifGCBToExtension");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifGCBToSavedExtension = { 0, "EGifGCBToSavedExtension" };
extern void __elf_lazy_EGifGCBToSavedExtension(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifGCBToSavedExtension\n___elf_lazy_EGifGCBToSavedExtension:\n\tadrp x16, ___elf_lazy_symbol_EGifGCBToSavedExtension@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifGCBToSavedExtension@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifGCBToSavedExtension = { 0, "EGifGCBToSavedExtension" };
__asm__(".text\n.align 2\n.globl _EGifGCBToSavedExtension\n_EGifGCBToSavedExtension:\n\tmflr r0\n\tbcl 20, 31, LEGifGCBToSavedExtension$pb\nLEGifGCBToSavedExtension$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifGCBToSavedExtension-LEGifGCBToSavedExtension$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifGCBToSavedExtension-LEGifGCBToSavedExtension$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifGCBToSavedExtension() {
	__asm__(".symbol_resolver _EGifGCBToSavedExtension");
#if defined(__arm64__)
	return __elf_lazy_EGifGCBToSavedExtension;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifGCBToSavedExtension");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifGetGifVersion = { 0, "EGifGetGifVersion" };
extern void __elf_lazy_EGifGetGifVersion(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifGetGifVersion\n___elf_lazy_EGifGetGifVersion:\n\tadrp x16, ___elf_lazy_symbol_EGifGetGifVersion@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifGetGifVersion@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifGetGifVersion = { 0, "EGifGetGifVersion" };
__asm__(".text\n.align 2\n.globl _EGifGetGifVersion\n_EGifGetGifVersion:\n\tmflr r0\n\tbcl 20, 31, LEGifGetGifVersion$pb\nLEGifGetGifVersion$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifGetGifVersion-LEGifGetGifVersion$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifGetGifVersion-LEGifGetGifVersion$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifGetGifVersion() {
	__asm__(".symbol_resolver _EGifGetGifVersion");
#if defined(__arm64__)
	return __elf_lazy_EGifGetGifVersion;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifGetGifVersion");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifOpen = { 0, "EGifOpen" };
extern void __elf_lazy_EGifOpen(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifOpen\n___elf_lazy_EGifOpen:\n\tadrp x16, ___elf_lazy_symbol_EGifOpen@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifOpen@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifOpen = { 0, "EGifOpen" };
__asm__(".text\n.align 2\n.globl _EGifOpen\n_EGifOpen:\n\tmflr r0\n\tbcl 20, 31, LEGifOpen$pb\nLEGifOpen$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifOpen-LEGifOpen$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifOpen-LEGifOpen$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifOpen() {
	__asm__(".symbol_resolver _EGifOpen");
#if defined(__arm64__)
	return __elf_lazy_EGifOpen;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifOpen");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifOpenFileHandle = { 0, "EGifOpenFileHandle" };
extern void __elf_lazy_EGifOpenFileHandle(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifOpenFileHandle\n___elf_lazy_EGifOpenFileHandle:\n\tadrp x16, ___elf_lazy_symbol_EGifOpenFileHandle@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifOpenFileHandle@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifOpenFileHandle = { 0, "EGifOpenFileHandle" };
__asm__(".text\n.align 2\n.globl _EGifOpenFileHandle\n_EGifOpenFileHandle:\n\tmflr r0\n\tbcl 20, 31, LEGifOpenFileHandle$pb\nLEGifOpenFileHandle$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifOpenFileHandle-LEGifOpenFileHandle$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifOpenFileHandle-LEGifOpenFileHandle$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifOpenFileHandle() {
	__asm__(".symbol_resolver _EGifOpenFileHandle");
#if defined(__arm64__)
	return __elf_lazy_EGifOpenFileHandle;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifOpenFileHandle");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifOpenFileName = { 0, "EGifOpenFileName" };
extern void __elf_lazy_EGifOpenFileName(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifOpenFileName\n___elf_lazy_EGifOpenFileName:\n\tadrp x16, ___elf_lazy_symbol_EGifOpenFileName@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifOpenFileName@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifOpenFileName = { 0, "EGifOpenFileName" };
__asm__(".text\n.align 2\n.globl _EGifOpenFileName\n_EGifOpenFileName:\n\tmflr r0\n\tbcl 20, 31, LEGifOpenFileName$pb\nLEGifOpenFileName$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifOpenFileName-LEGifOpenFileName$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifOpenFileName-LEGifOpenFileName$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifOpenFileName() {
	__asm__(".symbol_resolver _EGifOpenFileName");
#if defined(__arm64__)
	return __elf_lazy_EGifOpenFileName;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifOpenFileName");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutCode = { 0, "EGifPutCode" };
extern void __elf_lazy_EGifPutCode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifPutCode\n___elf_lazy_EGifPutCode:\n\tadrp x16, ___elf_lazy_symbol_EGifPutCode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifPutCode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutCode = { 0, "EGifPutCode" };
__asm__(".text\n.align 2\n.globl _EGifPutCode\n_EGifPutCode:\n\tmflr r0\n\tbcl 20, 31, LEGifPutCode$pb\nLEGifPutCode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifPutCode-LEGifPutCode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifPutCode-LEGifPutCode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifPutCode() {
	__asm__(".symbol_resolver _EGifPutCode");
#if defined(__arm64__)
	return __elf_lazy_EGifPutCode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifPutCode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutCodeNext = { 0, "EGifPutCodeNext" };
extern void __elf_lazy_EGifPutCodeNext(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifPutCodeNext\n___elf_lazy_EGifPutCodeNext:\n\tadrp x16, ___elf_lazy_symbol_EGifPutCodeNext@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifPutCodeNext@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutCodeNext = { 0, "EGifPutCodeNext" };
__asm__(".text\n.align 2\n.globl _EGifPutCodeNext\n_EGifPutCodeNext:\n\tmflr r0\n\tbcl 20, 31, LEGifPutCodeNext$pb\nLEGifPutCodeNext$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifPutCodeNext-LEGifPutCodeNext$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifPutCodeNext-LEGifPutCodeNext$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifPutCodeNext() {
	__asm__(".symbol_resolver _EGifPutCodeNext");
#if defined(__arm64__)
	return __elf_lazy_EGifPutCodeNext;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifPutCodeNext");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutComment = { 0, "EGifPutComment" };
extern void __elf_lazy_EGifPutComment(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifPutComment\n___elf_lazy_EGifPutComment:\n\tadrp x16, ___elf_lazy_symbol_EGifPutComment@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifPutComment@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutComment = { 0, "EGifPutComment" };
__asm__(".text\n.align 2\n.globl _EGifPutComment\n_EGifPutComment:\n\tmflr r0\n\tbcl 20, 31, LEGifPutComment$pb\nLEGifPutComment$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifPutComment-LEGifPutComment$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifPutComment-LEGifPutComment$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifPutComment() {
	__asm__(".symbol_resolver _EGifPutComment");
#if defined(__arm64__)
	return __elf_lazy_EGifPutComment;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifPutComment");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutExtension = { 0, "EGifPutExtension" };
extern void __elf_lazy_EGifPutExtension(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifPutExtension\n___elf_lazy_EGifPutExtension:\n\tadrp x16, ___elf_lazy_symbol_EGifPutExtension@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifPutExtension@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutExtension = { 0, "EGifPutExtension" };
__asm__(".text\n.align 2\n.globl _EGifPutExtension\n_EGifPutExtension:\n\tmflr r0\n\tbcl 20, 31, LEGifPutExtension$pb\nLEGifPutExtension$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifPutExtension-LEGifPutExtension$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifPutExtension-LEGifPutExtension$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifPutExtension() {
	__asm__(".symbol_resolver _EGifPutExtension");
#if defined(__arm64__)
	return __elf_lazy_EGifPutExtension;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifPutExtension");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutExtensionBlock = { 0, "EGifPutExtensionBlock" };
extern void __elf_lazy_EGifPutExtensionBlock(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifPutExtensionBlock\n___elf_lazy_EGifPutExtensionBlock:\n\tadrp x16, ___elf_lazy_symbol_EGifPutExtensionBlock@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifPutExtensionBlock@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutExtensionBlock = { 0, "EGifPutExtensionBlock" };
__asm__(".text\n.align 2\n.globl _EGifPutExtensionBlock\n_EGifPutExtensionBlock:\n\tmflr r0\n\tbcl 20, 31, LEGifPutExtensionBlock$pb\nLEGifPutExtensionBlock$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifPutExtensionBlock-LEGifPutExtensionBlock$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifPutExtensionBlock-LEGifPutExtensionBlock$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifPutExtensionBlock() {
	__asm__(".symbol_resolver _EGifPutExtensionBlock");
#if defined(__arm64__)
	return __elf_lazy_EGifPutExtensionBlock;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifPutExtensionBlock");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutExtensionLeader = { 0, "EGifPutExtensionLeader" };
extern void __elf_lazy_EGifPutExtensionLeader(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifPutExtensionLeader\n___elf_lazy_EGifPutExtensionLeader:\n\tadrp x16, ___elf_lazy_symbol_EGifPutExtensionLeader@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifPutExtensionLeader@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutExtensionLeader = { 0, "EGifPutExtensionLeader" };
__asm__(".text\n.align 2\n.globl _EGifPutExtensionLeader\n_EGifPutExtensionLeader:\n\tmflr r0\n\tbcl 20, 31, LEGifPutExtensionLeader$pb\nLEGifPutExtensionLeader$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifPutExtensionLeader-LEGifPutExtensionLeader$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifPutExtensionLeader-LEGifPutExtensionLeader$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifPutExtensionLeader() {
	__asm__(".symbol_resolver _EGifPutExtensionLeader");
#if defined(__arm64__)
	return __elf_lazy_EGifPutExtensionLeader;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifPutExtensionLeader");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutExtensionTrailer = { 0, "EGifPutExtensionTrailer" };
extern void __elf_lazy_EGifPutExtensionTrailer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifPutExtensionTrailer\n___elf_lazy_EGifPutExtensionTrailer:\n\tadrp x16, ___elf_lazy_symbol_EGifPutExtensionTrailer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifPutExtensionTrailer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutExtensionTrailer = { 0, "EGifPutExtensionTrailer" };
__asm__(".text\n.align 2\n.globl _EGifPutExtensionTrailer\n_EGifPutExtensionTrailer:\n\tmflr r0\n\tbcl 20, 31, LEGifPutExtensionTrailer$pb\nLEGifPutExtensionTrailer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifPutExtensionTrailer-LEGifPutExtensionTrailer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifPutExtensionTrailer-LEGifPutExtensionTrailer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifPutExtensionTrailer() {
	__asm__(".symbol_resolver _EGifPutExtensionTrailer");
#if defined(__arm64__)
	return __elf_lazy_EGifPutExtensionTrailer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifPutExtensionTrailer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutImageDesc = { 0, "EGifPutImageDesc" };
extern void __elf_lazy_EGifPutImageDesc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifPutImageDesc\n___elf_lazy_EGifPutImageDesc:\n\tadrp x16, ___elf_lazy_symbol_EGifPutImageDesc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifPutImageDesc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutImageDesc = { 0, "EGifPutImageDesc" };
__asm__(".text\n.align 2\n.globl _EGifPutImageDesc\n_EGifPutImageDesc:\n\tmflr r0\n\tbcl 20, 31, LEGifPutImageDesc$pb\nLEGifPutImageDesc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifPutImageDesc-LEGifPutImageDesc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifPutImageDesc-LEGifPutImageDesc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifPutImageDesc() {
	__asm__(".symbol_resolver _EGifPutImageDesc");
#if defined(__arm64__)
	return __elf_lazy_EGifPutImageDesc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifPutImageDesc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutLine = { 0, "EGifPutLine" };
extern void __elf_lazy_EGifPutLine(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifPutLine\n___elf_lazy_EGifPutLine:\n\tadrp x16, ___elf_lazy_symbol_EGifPutLine@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifPutLine@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutLine = { 0, "EGifPutLine" };
__asm__(".text\n.align 2\n.globl _EGifPutLine\n_EGifPutLine:\n\tmflr r0\n\tbcl 20, 31, LEGifPutLine$pb\nLEGifPutLine$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifPutLine-LEGifPutLine$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifPutLine-LEGifPutLine$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifPutLine() {
	__asm__(".symbol_resolver _EGifPutLine");
#if defined(__arm64__)
	return __elf_lazy_EGifPutLine;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifPutLine");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutPixel = { 0, "EGifPutPixel" };
extern void __elf_lazy_EGifPutPixel(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifPutPixel\n___elf_lazy_EGifPutPixel:\n\tadrp x16, ___elf_lazy_symbol_EGifPutPixel@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifPutPixel@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutPixel = { 0, "EGifPutPixel" };
__asm__(".text\n.align 2\n.globl _EGifPutPixel\n_EGifPutPixel:\n\tmflr r0\n\tbcl 20, 31, LEGifPutPixel$pb\nLEGifPutPixel$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifPutPixel-LEGifPutPixel$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifPutPixel-LEGifPutPixel$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifPutPixel() {
	__asm__(".symbol_resolver _EGifPutPixel");
#if defined(__arm64__)
	return __elf_lazy_EGifPutPixel;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifPutPixel");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutScreenDesc = { 0, "EGifPutScreenDesc" };
extern void __elf_lazy_EGifPutScreenDesc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifPutScreenDesc\n___elf_lazy_EGifPutScreenDesc:\n\tadrp x16, ___elf_lazy_symbol_EGifPutScreenDesc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifPutScreenDesc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifPutScreenDesc = { 0, "EGifPutScreenDesc" };
__asm__(".text\n.align 2\n.globl _EGifPutScreenDesc\n_EGifPutScreenDesc:\n\tmflr r0\n\tbcl 20, 31, LEGifPutScreenDesc$pb\nLEGifPutScreenDesc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifPutScreenDesc-LEGifPutScreenDesc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifPutScreenDesc-LEGifPutScreenDesc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifPutScreenDesc() {
	__asm__(".symbol_resolver _EGifPutScreenDesc");
#if defined(__arm64__)
	return __elf_lazy_EGifPutScreenDesc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifPutScreenDesc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifSetGifVersion = { 0, "EGifSetGifVersion" };
extern void __elf_lazy_EGifSetGifVersion(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifSetGifVersion\n___elf_lazy_EGifSetGifVersion:\n\tadrp x16, ___elf_lazy_symbol_EGifSetGifVersion@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifSetGifVersion@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifSetGifVersion = { 0, "EGifSetGifVersion" };
__asm__(".text\n.align 2\n.globl _EGifSetGifVersion\n_EGifSetGifVersion:\n\tmflr r0\n\tbcl 20, 31, LEGifSetGifVersion$pb\nLEGifSetGifVersion$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifSetGifVersion-LEGifSetGifVersion$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifSetGifVersion-LEGifSetGifVersion$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifSetGifVersion() {
	__asm__(".symbol_resolver _EGifSetGifVersion");
#if defined(__arm64__)
	return __elf_lazy_EGifSetGifVersion;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifSetGifVersion");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifSpew = { 0, "EGifSpew" };
extern void __elf_lazy_EGifSpew(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_EGifSpew\n___elf_lazy_EGifSpew:\n\tadrp x16, ___elf_lazy_symbol_EGifSpew@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_EGifSpew@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_EGifSpew = { 0, "EGifSpew" };
__asm__(".text\n.align 2\n.globl _EGifSpew\n_EGifSpew:\n\tmflr r0\n\tbcl 20, 31, LEGifSpew$pb\nLEGifSpew$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_EGifSpew-LEGifSpew$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_EGifSpew-LEGifSpew$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* EGifSpew() {
	__asm__(".symbol_resolver _EGifSpew");
#if defined(__arm64__)
	return __elf_lazy_EGifSpew;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "EGifSpew");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FreeLastSavedImage = { 0, "FreeLastSavedImage" };
extern void __elf_lazy_FreeLastSavedImage(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FreeLastSavedImage\n___elf_lazy_FreeLastSavedImage:\n\tadrp x16, ___elf_lazy_symbol_FreeLastSavedImage@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FreeLastSavedImage@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FreeLastSavedImage = { 0, "FreeLastSavedImage" };
__asm__(".text\n.align 2\n.globl _FreeLastSavedImage\n_FreeLastSavedImage:\n\tmflr r0\n\tbcl 20, 31, LFreeLastSavedImage$pb\nLFreeLastSavedImage$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FreeLastSavedImage-LFreeLastSavedImage$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FreeLastSavedImage-LFreeLastSavedImage$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FreeLastSavedImage() {
	__asm__(".symbol_resolver _FreeLastSavedImage");
#if defined(__arm64__)
	return __elf_lazy_FreeLastSavedImage;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FreeLastSavedImage");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GAGetArgs = { 0, "GAGetArgs" };
extern void __elf_lazy_GAGetArgs(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GAGetArgs\n___elf_lazy_GAGetArgs:\n\tadrp x16, ___elf_lazy_symbol_GAGetArgs@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GAGetArgs@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GAGetArgs = { 0, "GAGetArgs" };
__asm__(".text\n.align 2\n.globl _GAGetArgs\n_GAGetArgs:\n\tmflr r0\n\tbcl 20, 31, LGAGetArgs$pb\nLGAGetArgs$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GAGetArgs-LGAGetArgs$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GAGetArgs-LGAGetArgs$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GAGetArgs() {
	__asm__(".symbol_resolver _GAGetArgs");
#if defined(__arm64__)
	return __elf_lazy_GAGetArgs;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GAGetArgs");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GAPrintErrMsg = { 0, "GAPrintErrMsg" };
extern void __elf_lazy_GAPrintErrMsg(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GAPrintErrMsg\n___elf_lazy_GAPrintErrMsg:\n\tadrp x16, ___elf_lazy_symbol_GAPrintErrMsg@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GAPrintErrMsg@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GAPrintErrMsg = { 0, "GAPrintErrMsg" };
__asm__(".text\n.align 2\n.globl _GAPrintErrMsg\n_GAPrintErrMsg:\n\tmflr r0\n\tbcl 20, 31, LGAPrintErrMsg$pb\nLGAPrintErrMsg$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GAPrintErrMsg-LGAPrintErrMsg$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GAPrintErrMsg-LGAPrintErrMsg$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GAPrintErrMsg() {
	__asm__(".symbol_resolver _GAPrintErrMsg");
#if defined(__arm64__)
	return __elf_lazy_GAPrintErrMsg;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GAPrintErrMsg");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GAPrintHowTo = { 0, "GAPrintHowTo" };
extern void __elf_lazy_GAPrintHowTo(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GAPrintHowTo\n___elf_lazy_GAPrintHowTo:\n\tadrp x16, ___elf_lazy_symbol_GAPrintHowTo@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GAPrintHowTo@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GAPrintHowTo = { 0, "GAPrintHowTo" };
__asm__(".text\n.align 2\n.globl _GAPrintHowTo\n_GAPrintHowTo:\n\tmflr r0\n\tbcl 20, 31, LGAPrintHowTo$pb\nLGAPrintHowTo$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GAPrintHowTo-LGAPrintHowTo$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GAPrintHowTo-LGAPrintHowTo$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GAPrintHowTo() {
	__asm__(".symbol_resolver _GAPrintHowTo");
#if defined(__arm64__)
	return __elf_lazy_GAPrintHowTo;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GAPrintHowTo");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifAddExtensionBlock = { 0, "GifAddExtensionBlock" };
extern void __elf_lazy_GifAddExtensionBlock(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifAddExtensionBlock\n___elf_lazy_GifAddExtensionBlock:\n\tadrp x16, ___elf_lazy_symbol_GifAddExtensionBlock@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifAddExtensionBlock@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifAddExtensionBlock = { 0, "GifAddExtensionBlock" };
__asm__(".text\n.align 2\n.globl _GifAddExtensionBlock\n_GifAddExtensionBlock:\n\tmflr r0\n\tbcl 20, 31, LGifAddExtensionBlock$pb\nLGifAddExtensionBlock$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifAddExtensionBlock-LGifAddExtensionBlock$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifAddExtensionBlock-LGifAddExtensionBlock$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifAddExtensionBlock() {
	__asm__(".symbol_resolver _GifAddExtensionBlock");
#if defined(__arm64__)
	return __elf_lazy_GifAddExtensionBlock;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifAddExtensionBlock");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifApplyTranslation = { 0, "GifApplyTranslation" };
extern void __elf_lazy_GifApplyTranslation(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifApplyTranslation\n___elf_lazy_GifApplyTranslation:\n\tadrp x16, ___elf_lazy_symbol_GifApplyTranslation@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifApplyTranslation@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifApplyTranslation = { 0, "GifApplyTranslation" };
__asm__(".text\n.align 2\n.globl _GifApplyTranslation\n_GifApplyTranslation:\n\tmflr r0\n\tbcl 20, 31, LGifApplyTranslation$pb\nLGifApplyTranslation$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifApplyTranslation-LGifApplyTranslation$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifApplyTranslation-LGifApplyTranslation$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifApplyTranslation() {
	__asm__(".symbol_resolver _GifApplyTranslation");
#if defined(__arm64__)
	return __elf_lazy_GifApplyTranslation;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifApplyTranslation");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifBitSize = { 0, "GifBitSize" };
extern void __elf_lazy_GifBitSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifBitSize\n___elf_lazy_GifBitSize:\n\tadrp x16, ___elf_lazy_symbol_GifBitSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifBitSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifBitSize = { 0, "GifBitSize" };
__asm__(".text\n.align 2\n.globl _GifBitSize\n_GifBitSize:\n\tmflr r0\n\tbcl 20, 31, LGifBitSize$pb\nLGifBitSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifBitSize-LGifBitSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifBitSize-LGifBitSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifBitSize() {
	__asm__(".symbol_resolver _GifBitSize");
#if defined(__arm64__)
	return __elf_lazy_GifBitSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifBitSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifDrawBox = { 0, "GifDrawBox" };
extern void __elf_lazy_GifDrawBox(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifDrawBox\n___elf_lazy_GifDrawBox:\n\tadrp x16, ___elf_lazy_symbol_GifDrawBox@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifDrawBox@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifDrawBox = { 0, "GifDrawBox" };
__asm__(".text\n.align 2\n.globl _GifDrawBox\n_GifDrawBox:\n\tmflr r0\n\tbcl 20, 31, LGifDrawBox$pb\nLGifDrawBox$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifDrawBox-LGifDrawBox$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifDrawBox-LGifDrawBox$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifDrawBox() {
	__asm__(".symbol_resolver _GifDrawBox");
#if defined(__arm64__)
	return __elf_lazy_GifDrawBox;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifDrawBox");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifDrawBoxedText8x8 = { 0, "GifDrawBoxedText8x8" };
extern void __elf_lazy_GifDrawBoxedText8x8(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifDrawBoxedText8x8\n___elf_lazy_GifDrawBoxedText8x8:\n\tadrp x16, ___elf_lazy_symbol_GifDrawBoxedText8x8@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifDrawBoxedText8x8@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifDrawBoxedText8x8 = { 0, "GifDrawBoxedText8x8" };
__asm__(".text\n.align 2\n.globl _GifDrawBoxedText8x8\n_GifDrawBoxedText8x8:\n\tmflr r0\n\tbcl 20, 31, LGifDrawBoxedText8x8$pb\nLGifDrawBoxedText8x8$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifDrawBoxedText8x8-LGifDrawBoxedText8x8$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifDrawBoxedText8x8-LGifDrawBoxedText8x8$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifDrawBoxedText8x8() {
	__asm__(".symbol_resolver _GifDrawBoxedText8x8");
#if defined(__arm64__)
	return __elf_lazy_GifDrawBoxedText8x8;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifDrawBoxedText8x8");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifDrawRectangle = { 0, "GifDrawRectangle" };
extern void __elf_lazy_GifDrawRectangle(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifDrawRectangle\n___elf_lazy_GifDrawRectangle:\n\tadrp x16, ___elf_lazy_symbol_GifDrawRectangle@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifDrawRectangle@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifDrawRectangle = { 0, "GifDrawRectangle" };
__asm__(".text\n.align 2\n.globl _GifDrawRectangle\n_GifDrawRectangle:\n\tmflr r0\n\tbcl 20, 31, LGifDrawRectangle$pb\nLGifDrawRectangle$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifDrawRectangle-LGifDrawRectangle$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifDrawRectangle-LGifDrawRectangle$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifDrawRectangle() {
	__asm__(".symbol_resolver _GifDrawRectangle");
#if defined(__arm64__)
	return __elf_lazy_GifDrawRectangle;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifDrawRectangle");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifDrawText8x8 = { 0, "GifDrawText8x8" };
extern void __elf_lazy_GifDrawText8x8(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifDrawText8x8\n___elf_lazy_GifDrawText8x8:\n\tadrp x16, ___elf_lazy_symbol_GifDrawText8x8@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifDrawText8x8@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifDrawText8x8 = { 0, "GifDrawText8x8" };
__asm__(".text\n.align 2\n.globl _GifDrawText8x8\n_GifDrawText8x8:\n\tmflr r0\n\tbcl 20, 31, LGifDrawText8x8$pb\nLGifDrawText8x8$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifDrawText8x8-LGifDrawText8x8$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifDrawText8x8-LGifDrawText8x8$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifDrawText8x8() {
	__asm__(".symbol_resolver _GifDrawText8x8");
#if defined(__arm64__)
	return __elf_lazy_GifDrawText8x8;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifDrawText8x8");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifErrorString = { 0, "GifErrorString" };
extern void __elf_lazy_GifErrorString(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifErrorString\n___elf_lazy_GifErrorString:\n\tadrp x16, ___elf_lazy_symbol_GifErrorString@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifErrorString@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifErrorString = { 0, "GifErrorString" };
__asm__(".text\n.align 2\n.globl _GifErrorString\n_GifErrorString:\n\tmflr r0\n\tbcl 20, 31, LGifErrorString$pb\nLGifErrorString$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifErrorString-LGifErrorString$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifErrorString-LGifErrorString$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifErrorString() {
	__asm__(".symbol_resolver _GifErrorString");
#if defined(__arm64__)
	return __elf_lazy_GifErrorString;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifErrorString");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifFreeExtensions = { 0, "GifFreeExtensions" };
extern void __elf_lazy_GifFreeExtensions(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifFreeExtensions\n___elf_lazy_GifFreeExtensions:\n\tadrp x16, ___elf_lazy_symbol_GifFreeExtensions@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifFreeExtensions@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifFreeExtensions = { 0, "GifFreeExtensions" };
__asm__(".text\n.align 2\n.globl _GifFreeExtensions\n_GifFreeExtensions:\n\tmflr r0\n\tbcl 20, 31, LGifFreeExtensions$pb\nLGifFreeExtensions$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifFreeExtensions-LGifFreeExtensions$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifFreeExtensions-LGifFreeExtensions$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifFreeExtensions() {
	__asm__(".symbol_resolver _GifFreeExtensions");
#if defined(__arm64__)
	return __elf_lazy_GifFreeExtensions;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifFreeExtensions");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifFreeMapObject = { 0, "GifFreeMapObject" };
extern void __elf_lazy_GifFreeMapObject(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifFreeMapObject\n___elf_lazy_GifFreeMapObject:\n\tadrp x16, ___elf_lazy_symbol_GifFreeMapObject@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifFreeMapObject@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifFreeMapObject = { 0, "GifFreeMapObject" };
__asm__(".text\n.align 2\n.globl _GifFreeMapObject\n_GifFreeMapObject:\n\tmflr r0\n\tbcl 20, 31, LGifFreeMapObject$pb\nLGifFreeMapObject$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifFreeMapObject-LGifFreeMapObject$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifFreeMapObject-LGifFreeMapObject$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifFreeMapObject() {
	__asm__(".symbol_resolver _GifFreeMapObject");
#if defined(__arm64__)
	return __elf_lazy_GifFreeMapObject;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifFreeMapObject");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifFreeSavedImages = { 0, "GifFreeSavedImages" };
extern void __elf_lazy_GifFreeSavedImages(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifFreeSavedImages\n___elf_lazy_GifFreeSavedImages:\n\tadrp x16, ___elf_lazy_symbol_GifFreeSavedImages@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifFreeSavedImages@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifFreeSavedImages = { 0, "GifFreeSavedImages" };
__asm__(".text\n.align 2\n.globl _GifFreeSavedImages\n_GifFreeSavedImages:\n\tmflr r0\n\tbcl 20, 31, LGifFreeSavedImages$pb\nLGifFreeSavedImages$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifFreeSavedImages-LGifFreeSavedImages$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifFreeSavedImages-LGifFreeSavedImages$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifFreeSavedImages() {
	__asm__(".symbol_resolver _GifFreeSavedImages");
#if defined(__arm64__)
	return __elf_lazy_GifFreeSavedImages;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifFreeSavedImages");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifMakeMapObject = { 0, "GifMakeMapObject" };
extern void __elf_lazy_GifMakeMapObject(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifMakeMapObject\n___elf_lazy_GifMakeMapObject:\n\tadrp x16, ___elf_lazy_symbol_GifMakeMapObject@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifMakeMapObject@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifMakeMapObject = { 0, "GifMakeMapObject" };
__asm__(".text\n.align 2\n.globl _GifMakeMapObject\n_GifMakeMapObject:\n\tmflr r0\n\tbcl 20, 31, LGifMakeMapObject$pb\nLGifMakeMapObject$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifMakeMapObject-LGifMakeMapObject$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifMakeMapObject-LGifMakeMapObject$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifMakeMapObject() {
	__asm__(".symbol_resolver _GifMakeMapObject");
#if defined(__arm64__)
	return __elf_lazy_GifMakeMapObject;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifMakeMapObject");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifMakeSavedImage = { 0, "GifMakeSavedImage" };
extern void __elf_lazy_GifMakeSavedImage(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifMakeSavedImage\n___elf_lazy_GifMakeSavedImage:\n\tadrp x16, ___elf_lazy_symbol_GifMakeSavedImage@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifMakeSavedImage@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifMakeSavedImage = { 0, "GifMakeSavedImage" };
__asm__(".text\n.align 2\n.globl _GifMakeSavedImage\n_GifMakeSavedImage:\n\tmflr r0\n\tbcl 20, 31, LGifMakeSavedImage$pb\nLGifMakeSavedImage$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifMakeSavedImage-LGifMakeSavedImage$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifMakeSavedImage-LGifMakeSavedImage$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifMakeSavedImage() {
	__asm__(".symbol_resolver _GifMakeSavedImage");
#if defined(__arm64__)
	return __elf_lazy_GifMakeSavedImage;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifMakeSavedImage");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifQprintf = { 0, "GifQprintf" };
extern void __elf_lazy_GifQprintf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifQprintf\n___elf_lazy_GifQprintf:\n\tadrp x16, ___elf_lazy_symbol_GifQprintf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifQprintf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifQprintf = { 0, "GifQprintf" };
__asm__(".text\n.align 2\n.globl _GifQprintf\n_GifQprintf:\n\tmflr r0\n\tbcl 20, 31, LGifQprintf$pb\nLGifQprintf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifQprintf-LGifQprintf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifQprintf-LGifQprintf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifQprintf() {
	__asm__(".symbol_resolver _GifQprintf");
#if defined(__arm64__)
	return __elf_lazy_GifQprintf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifQprintf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifQuantizeBuffer = { 0, "GifQuantizeBuffer" };
extern void __elf_lazy_GifQuantizeBuffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifQuantizeBuffer\n___elf_lazy_GifQuantizeBuffer:\n\tadrp x16, ___elf_lazy_symbol_GifQuantizeBuffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifQuantizeBuffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifQuantizeBuffer = { 0, "GifQuantizeBuffer" };
__asm__(".text\n.align 2\n.globl _GifQuantizeBuffer\n_GifQuantizeBuffer:\n\tmflr r0\n\tbcl 20, 31, LGifQuantizeBuffer$pb\nLGifQuantizeBuffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifQuantizeBuffer-LGifQuantizeBuffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifQuantizeBuffer-LGifQuantizeBuffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifQuantizeBuffer() {
	__asm__(".symbol_resolver _GifQuantizeBuffer");
#if defined(__arm64__)
	return __elf_lazy_GifQuantizeBuffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifQuantizeBuffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifUnionColorMap = { 0, "GifUnionColorMap" };
extern void __elf_lazy_GifUnionColorMap(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_GifUnionColorMap\n___elf_lazy_GifUnionColorMap:\n\tadrp x16, ___elf_lazy_symbol_GifUnionColorMap@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_GifUnionColorMap@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_GifUnionColorMap = { 0, "GifUnionColorMap" };
__asm__(".text\n.align 2\n.globl _GifUnionColorMap\n_GifUnionColorMap:\n\tmflr r0\n\tbcl 20, 31, LGifUnionColorMap$pb\nLGifUnionColorMap$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_GifUnionColorMap-LGifUnionColorMap$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_GifUnionColorMap-LGifUnionColorMap$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* GifUnionColorMap() {
	__asm__(".symbol_resolver _GifUnionColorMap");
#if defined(__arm64__)
	return __elf_lazy_GifUnionColorMap;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifUnionColorMap");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_PrintGifError = { 0, "PrintGifError" };
extern void __elf_lazy_PrintGifError(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_PrintGifError\n___elf_lazy_PrintGifError:\n\tadrp x16, ___elf_lazy_symbol_PrintGifError@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_PrintGifError@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_PrintGifError = { 0, "PrintGifError" };
__asm__(".text\n.align 2\n.globl _PrintGifError\n_PrintGifError:\n\tmflr r0\n\tbcl 20, 31, LPrintGifError$pb\nLPrintGifError$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_PrintGifError-LPrintGifError$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_PrintGifError-LPrintGifError$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* PrintGifError() {
	__asm__(".symbol_resolver _PrintGifError");
#if defined(__arm64__)
	return __elf_lazy_PrintGifError;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "PrintGifError");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__ClearHashTable = { 0, "_ClearHashTable" };
extern void __elf_lazy__ClearHashTable(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__ClearHashTable\n___elf_lazy__ClearHashTable:\n\tadrp x16, ___elf_lazy_symbol__ClearHashTable@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__ClearHashTable@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__ClearHashTable = { 0, "_ClearHashTable" };
__asm__(".text\n.align 2\n.globl __ClearHashTable\n__ClearHashTable:\n\tmflr r0\n\tbcl 20, 31, L_ClearHashTable$pb\nL_ClearHashTable$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__ClearHashTable-L_ClearHashTable$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__ClearHashTable-L_ClearHashTable$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _ClearHashTable() {
	__asm__(".symbol_resolver __ClearHashTable");
#if defined(__arm64__)
	return __elf_lazy__ClearHashTable;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_ClearHashTable");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__ExistsHashTable = { 0, "_ExistsHashTable" };
extern void __elf_lazy__ExistsHashTable(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__ExistsHashTable\n___elf_lazy__ExistsHashTable:\n\tadrp x16, ___elf_lazy_symbol__ExistsHashTable@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__ExistsHashTable@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__ExistsHashTable = { 0, "_ExistsHashTable" };
__asm__(".text\n.align 2\n.globl __ExistsHashTable\n__ExistsHashTable:\n\tmflr r0\n\tbcl 20, 31, L_ExistsHashTable$pb\nL_ExistsHashTable$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__ExistsHashTable-L_ExistsHashTable$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__ExistsHashTable-L_ExistsHashTable$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _ExistsHashTable() {
	__asm__(".symbol_resolver __ExistsHashTable");
#if defined(__arm64__)
	return __elf_lazy__ExistsHashTable;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_ExistsHashTable");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__InitHashTable = { 0, "_InitHashTable" };
extern void __elf_lazy__InitHashTable(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__InitHashTable\n___elf_lazy__InitHashTable:\n\tadrp x16, ___elf_lazy_symbol__InitHashTable@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__InitHashTable@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__InitHashTable = { 0, "_InitHashTable" };
__asm__(".text\n.align 2\n.globl __InitHashTable\n__InitHashTable:\n\tmflr r0\n\tbcl 20, 31, L_InitHashTable$pb\nL_InitHashTable$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__InitHashTable-L_InitHashTable$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__InitHashTable-L_InitHashTable$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _InitHashTable() {
	__asm__(".symbol_resolver __InitHashTable");
#if defined(__arm64__)
	return __elf_lazy__InitHashTable;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_InitHashTable");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__InsertHashTable = { 0, "_InsertHashTable" };
extern void __elf_lazy__InsertHashTable(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy__InsertHashTable\n___elf_lazy__InsertHashTable:\n\tadrp x16, ___elf_lazy_symbol__InsertHashTable@PAGE\n\tadd x16, x16, ___elf_lazy_symbol__InsertHashTable@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol__InsertHashTable = { 0, "_InsertHashTable" };
__asm__(".text\n.align 2\n.globl __InsertHashTable\n__InsertHashTable:\n\tmflr r0\n\tbcl 20, 31, L_InsertHashTable$pb\nL_InsertHashTable$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol__InsertHashTable-L_InsertHashTable$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol__InsertHashTable-L_InsertHashTable$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* _InsertHashTable() {
	__asm__(".symbol_resolver __InsertHashTable");
#if defined(__arm64__)
	return __elf_lazy__InsertHashTable;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "_InsertHashTable");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_openbsd_reallocarray = { 0, "openbsd_reallocarray" };
extern void __elf_lazy_openbsd_reallocarray(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_openbsd_reallocarray\n___elf_lazy_openbsd_reallocarray:\n\tadrp x16, ___elf_lazy_symbol_openbsd_reallocarray@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_openbsd_reallocarray@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_openbsd_reallocarray = { 0, "openbsd_reallocarray" };
__asm__(".text\n.align 2\n.globl _openbsd_reallocarray\n_openbsd_reallocarray:\n\tmflr r0\n\tbcl 20, 31, Lopenbsd_reallocarray$pb\nLopenbsd_reallocarray$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_openbsd_reallocarray-Lopenbsd_reallocarray$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_openbsd_reallocarray-Lopenbsd_reallocarray$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* openbsd_reallocarray() {
	__asm__(".symbol_resolver _openbsd_reallocarray");
#if defined(__arm64__)
	return __elf_lazy_openbsd_reallocarray;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "openbsd_reallocarray");
}
#endif

asm(".section __TEXT,__elfname\n.private_extern ___elfname\n___elfname: .asciz \"libgif.so.7\"");
void* __elf_get_GifAsciiTable8x8(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifAsciiTable8x8");
}

void* __elf_get_GifNoisyPrint(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "GifNoisyPrint");
}

