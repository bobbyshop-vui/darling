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
struct lazy_symbol __elf_lazy_symbol_FcAtomicCreate = { 0, "FcAtomicCreate" };
extern void __elf_lazy_FcAtomicCreate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcAtomicCreate\n___elf_lazy_FcAtomicCreate:\n\tadrp x16, ___elf_lazy_symbol_FcAtomicCreate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcAtomicCreate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcAtomicCreate = { 0, "FcAtomicCreate" };
__asm__(".text\n.align 2\n.globl _FcAtomicCreate\n_FcAtomicCreate:\n\tmflr r0\n\tbcl 20, 31, LFcAtomicCreate$pb\nLFcAtomicCreate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcAtomicCreate-LFcAtomicCreate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcAtomicCreate-LFcAtomicCreate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcAtomicCreate() {
	__asm__(".symbol_resolver _FcAtomicCreate");
#if defined(__arm64__)
	return __elf_lazy_FcAtomicCreate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcAtomicCreate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcAtomicDeleteNew = { 0, "FcAtomicDeleteNew" };
extern void __elf_lazy_FcAtomicDeleteNew(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcAtomicDeleteNew\n___elf_lazy_FcAtomicDeleteNew:\n\tadrp x16, ___elf_lazy_symbol_FcAtomicDeleteNew@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcAtomicDeleteNew@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcAtomicDeleteNew = { 0, "FcAtomicDeleteNew" };
__asm__(".text\n.align 2\n.globl _FcAtomicDeleteNew\n_FcAtomicDeleteNew:\n\tmflr r0\n\tbcl 20, 31, LFcAtomicDeleteNew$pb\nLFcAtomicDeleteNew$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcAtomicDeleteNew-LFcAtomicDeleteNew$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcAtomicDeleteNew-LFcAtomicDeleteNew$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcAtomicDeleteNew() {
	__asm__(".symbol_resolver _FcAtomicDeleteNew");
#if defined(__arm64__)
	return __elf_lazy_FcAtomicDeleteNew;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcAtomicDeleteNew");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcAtomicDestroy = { 0, "FcAtomicDestroy" };
extern void __elf_lazy_FcAtomicDestroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcAtomicDestroy\n___elf_lazy_FcAtomicDestroy:\n\tadrp x16, ___elf_lazy_symbol_FcAtomicDestroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcAtomicDestroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcAtomicDestroy = { 0, "FcAtomicDestroy" };
__asm__(".text\n.align 2\n.globl _FcAtomicDestroy\n_FcAtomicDestroy:\n\tmflr r0\n\tbcl 20, 31, LFcAtomicDestroy$pb\nLFcAtomicDestroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcAtomicDestroy-LFcAtomicDestroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcAtomicDestroy-LFcAtomicDestroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcAtomicDestroy() {
	__asm__(".symbol_resolver _FcAtomicDestroy");
#if defined(__arm64__)
	return __elf_lazy_FcAtomicDestroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcAtomicDestroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcAtomicLock = { 0, "FcAtomicLock" };
extern void __elf_lazy_FcAtomicLock(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcAtomicLock\n___elf_lazy_FcAtomicLock:\n\tadrp x16, ___elf_lazy_symbol_FcAtomicLock@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcAtomicLock@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcAtomicLock = { 0, "FcAtomicLock" };
__asm__(".text\n.align 2\n.globl _FcAtomicLock\n_FcAtomicLock:\n\tmflr r0\n\tbcl 20, 31, LFcAtomicLock$pb\nLFcAtomicLock$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcAtomicLock-LFcAtomicLock$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcAtomicLock-LFcAtomicLock$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcAtomicLock() {
	__asm__(".symbol_resolver _FcAtomicLock");
#if defined(__arm64__)
	return __elf_lazy_FcAtomicLock;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcAtomicLock");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcAtomicNewFile = { 0, "FcAtomicNewFile" };
extern void __elf_lazy_FcAtomicNewFile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcAtomicNewFile\n___elf_lazy_FcAtomicNewFile:\n\tadrp x16, ___elf_lazy_symbol_FcAtomicNewFile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcAtomicNewFile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcAtomicNewFile = { 0, "FcAtomicNewFile" };
__asm__(".text\n.align 2\n.globl _FcAtomicNewFile\n_FcAtomicNewFile:\n\tmflr r0\n\tbcl 20, 31, LFcAtomicNewFile$pb\nLFcAtomicNewFile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcAtomicNewFile-LFcAtomicNewFile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcAtomicNewFile-LFcAtomicNewFile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcAtomicNewFile() {
	__asm__(".symbol_resolver _FcAtomicNewFile");
#if defined(__arm64__)
	return __elf_lazy_FcAtomicNewFile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcAtomicNewFile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcAtomicOrigFile = { 0, "FcAtomicOrigFile" };
extern void __elf_lazy_FcAtomicOrigFile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcAtomicOrigFile\n___elf_lazy_FcAtomicOrigFile:\n\tadrp x16, ___elf_lazy_symbol_FcAtomicOrigFile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcAtomicOrigFile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcAtomicOrigFile = { 0, "FcAtomicOrigFile" };
__asm__(".text\n.align 2\n.globl _FcAtomicOrigFile\n_FcAtomicOrigFile:\n\tmflr r0\n\tbcl 20, 31, LFcAtomicOrigFile$pb\nLFcAtomicOrigFile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcAtomicOrigFile-LFcAtomicOrigFile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcAtomicOrigFile-LFcAtomicOrigFile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcAtomicOrigFile() {
	__asm__(".symbol_resolver _FcAtomicOrigFile");
#if defined(__arm64__)
	return __elf_lazy_FcAtomicOrigFile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcAtomicOrigFile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcAtomicReplaceOrig = { 0, "FcAtomicReplaceOrig" };
extern void __elf_lazy_FcAtomicReplaceOrig(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcAtomicReplaceOrig\n___elf_lazy_FcAtomicReplaceOrig:\n\tadrp x16, ___elf_lazy_symbol_FcAtomicReplaceOrig@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcAtomicReplaceOrig@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcAtomicReplaceOrig = { 0, "FcAtomicReplaceOrig" };
__asm__(".text\n.align 2\n.globl _FcAtomicReplaceOrig\n_FcAtomicReplaceOrig:\n\tmflr r0\n\tbcl 20, 31, LFcAtomicReplaceOrig$pb\nLFcAtomicReplaceOrig$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcAtomicReplaceOrig-LFcAtomicReplaceOrig$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcAtomicReplaceOrig-LFcAtomicReplaceOrig$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcAtomicReplaceOrig() {
	__asm__(".symbol_resolver _FcAtomicReplaceOrig");
#if defined(__arm64__)
	return __elf_lazy_FcAtomicReplaceOrig;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcAtomicReplaceOrig");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcAtomicUnlock = { 0, "FcAtomicUnlock" };
extern void __elf_lazy_FcAtomicUnlock(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcAtomicUnlock\n___elf_lazy_FcAtomicUnlock:\n\tadrp x16, ___elf_lazy_symbol_FcAtomicUnlock@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcAtomicUnlock@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcAtomicUnlock = { 0, "FcAtomicUnlock" };
__asm__(".text\n.align 2\n.globl _FcAtomicUnlock\n_FcAtomicUnlock:\n\tmflr r0\n\tbcl 20, 31, LFcAtomicUnlock$pb\nLFcAtomicUnlock$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcAtomicUnlock-LFcAtomicUnlock$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcAtomicUnlock-LFcAtomicUnlock$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcAtomicUnlock() {
	__asm__(".symbol_resolver _FcAtomicUnlock");
#if defined(__arm64__)
	return __elf_lazy_FcAtomicUnlock;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcAtomicUnlock");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcBlanksAdd = { 0, "FcBlanksAdd" };
extern void __elf_lazy_FcBlanksAdd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcBlanksAdd\n___elf_lazy_FcBlanksAdd:\n\tadrp x16, ___elf_lazy_symbol_FcBlanksAdd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcBlanksAdd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcBlanksAdd = { 0, "FcBlanksAdd" };
__asm__(".text\n.align 2\n.globl _FcBlanksAdd\n_FcBlanksAdd:\n\tmflr r0\n\tbcl 20, 31, LFcBlanksAdd$pb\nLFcBlanksAdd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcBlanksAdd-LFcBlanksAdd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcBlanksAdd-LFcBlanksAdd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcBlanksAdd() {
	__asm__(".symbol_resolver _FcBlanksAdd");
#if defined(__arm64__)
	return __elf_lazy_FcBlanksAdd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcBlanksAdd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcBlanksCreate = { 0, "FcBlanksCreate" };
extern void __elf_lazy_FcBlanksCreate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcBlanksCreate\n___elf_lazy_FcBlanksCreate:\n\tadrp x16, ___elf_lazy_symbol_FcBlanksCreate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcBlanksCreate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcBlanksCreate = { 0, "FcBlanksCreate" };
__asm__(".text\n.align 2\n.globl _FcBlanksCreate\n_FcBlanksCreate:\n\tmflr r0\n\tbcl 20, 31, LFcBlanksCreate$pb\nLFcBlanksCreate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcBlanksCreate-LFcBlanksCreate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcBlanksCreate-LFcBlanksCreate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcBlanksCreate() {
	__asm__(".symbol_resolver _FcBlanksCreate");
#if defined(__arm64__)
	return __elf_lazy_FcBlanksCreate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcBlanksCreate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcBlanksDestroy = { 0, "FcBlanksDestroy" };
extern void __elf_lazy_FcBlanksDestroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcBlanksDestroy\n___elf_lazy_FcBlanksDestroy:\n\tadrp x16, ___elf_lazy_symbol_FcBlanksDestroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcBlanksDestroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcBlanksDestroy = { 0, "FcBlanksDestroy" };
__asm__(".text\n.align 2\n.globl _FcBlanksDestroy\n_FcBlanksDestroy:\n\tmflr r0\n\tbcl 20, 31, LFcBlanksDestroy$pb\nLFcBlanksDestroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcBlanksDestroy-LFcBlanksDestroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcBlanksDestroy-LFcBlanksDestroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcBlanksDestroy() {
	__asm__(".symbol_resolver _FcBlanksDestroy");
#if defined(__arm64__)
	return __elf_lazy_FcBlanksDestroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcBlanksDestroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcBlanksIsMember = { 0, "FcBlanksIsMember" };
extern void __elf_lazy_FcBlanksIsMember(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcBlanksIsMember\n___elf_lazy_FcBlanksIsMember:\n\tadrp x16, ___elf_lazy_symbol_FcBlanksIsMember@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcBlanksIsMember@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcBlanksIsMember = { 0, "FcBlanksIsMember" };
__asm__(".text\n.align 2\n.globl _FcBlanksIsMember\n_FcBlanksIsMember:\n\tmflr r0\n\tbcl 20, 31, LFcBlanksIsMember$pb\nLFcBlanksIsMember$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcBlanksIsMember-LFcBlanksIsMember$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcBlanksIsMember-LFcBlanksIsMember$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcBlanksIsMember() {
	__asm__(".symbol_resolver _FcBlanksIsMember");
#if defined(__arm64__)
	return __elf_lazy_FcBlanksIsMember;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcBlanksIsMember");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCacheCopySet = { 0, "FcCacheCopySet" };
extern void __elf_lazy_FcCacheCopySet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCacheCopySet\n___elf_lazy_FcCacheCopySet:\n\tadrp x16, ___elf_lazy_symbol_FcCacheCopySet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCacheCopySet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCacheCopySet = { 0, "FcCacheCopySet" };
__asm__(".text\n.align 2\n.globl _FcCacheCopySet\n_FcCacheCopySet:\n\tmflr r0\n\tbcl 20, 31, LFcCacheCopySet$pb\nLFcCacheCopySet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCacheCopySet-LFcCacheCopySet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCacheCopySet-LFcCacheCopySet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCacheCopySet() {
	__asm__(".symbol_resolver _FcCacheCopySet");
#if defined(__arm64__)
	return __elf_lazy_FcCacheCopySet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCacheCopySet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCacheCreateTagFile = { 0, "FcCacheCreateTagFile" };
extern void __elf_lazy_FcCacheCreateTagFile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCacheCreateTagFile\n___elf_lazy_FcCacheCreateTagFile:\n\tadrp x16, ___elf_lazy_symbol_FcCacheCreateTagFile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCacheCreateTagFile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCacheCreateTagFile = { 0, "FcCacheCreateTagFile" };
__asm__(".text\n.align 2\n.globl _FcCacheCreateTagFile\n_FcCacheCreateTagFile:\n\tmflr r0\n\tbcl 20, 31, LFcCacheCreateTagFile$pb\nLFcCacheCreateTagFile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCacheCreateTagFile-LFcCacheCreateTagFile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCacheCreateTagFile-LFcCacheCreateTagFile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCacheCreateTagFile() {
	__asm__(".symbol_resolver _FcCacheCreateTagFile");
#if defined(__arm64__)
	return __elf_lazy_FcCacheCreateTagFile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCacheCreateTagFile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCacheDir = { 0, "FcCacheDir" };
extern void __elf_lazy_FcCacheDir(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCacheDir\n___elf_lazy_FcCacheDir:\n\tadrp x16, ___elf_lazy_symbol_FcCacheDir@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCacheDir@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCacheDir = { 0, "FcCacheDir" };
__asm__(".text\n.align 2\n.globl _FcCacheDir\n_FcCacheDir:\n\tmflr r0\n\tbcl 20, 31, LFcCacheDir$pb\nLFcCacheDir$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCacheDir-LFcCacheDir$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCacheDir-LFcCacheDir$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCacheDir() {
	__asm__(".symbol_resolver _FcCacheDir");
#if defined(__arm64__)
	return __elf_lazy_FcCacheDir;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCacheDir");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCacheNumFont = { 0, "FcCacheNumFont" };
extern void __elf_lazy_FcCacheNumFont(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCacheNumFont\n___elf_lazy_FcCacheNumFont:\n\tadrp x16, ___elf_lazy_symbol_FcCacheNumFont@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCacheNumFont@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCacheNumFont = { 0, "FcCacheNumFont" };
__asm__(".text\n.align 2\n.globl _FcCacheNumFont\n_FcCacheNumFont:\n\tmflr r0\n\tbcl 20, 31, LFcCacheNumFont$pb\nLFcCacheNumFont$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCacheNumFont-LFcCacheNumFont$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCacheNumFont-LFcCacheNumFont$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCacheNumFont() {
	__asm__(".symbol_resolver _FcCacheNumFont");
#if defined(__arm64__)
	return __elf_lazy_FcCacheNumFont;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCacheNumFont");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCacheNumSubdir = { 0, "FcCacheNumSubdir" };
extern void __elf_lazy_FcCacheNumSubdir(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCacheNumSubdir\n___elf_lazy_FcCacheNumSubdir:\n\tadrp x16, ___elf_lazy_symbol_FcCacheNumSubdir@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCacheNumSubdir@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCacheNumSubdir = { 0, "FcCacheNumSubdir" };
__asm__(".text\n.align 2\n.globl _FcCacheNumSubdir\n_FcCacheNumSubdir:\n\tmflr r0\n\tbcl 20, 31, LFcCacheNumSubdir$pb\nLFcCacheNumSubdir$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCacheNumSubdir-LFcCacheNumSubdir$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCacheNumSubdir-LFcCacheNumSubdir$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCacheNumSubdir() {
	__asm__(".symbol_resolver _FcCacheNumSubdir");
#if defined(__arm64__)
	return __elf_lazy_FcCacheNumSubdir;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCacheNumSubdir");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCacheSubdir = { 0, "FcCacheSubdir" };
extern void __elf_lazy_FcCacheSubdir(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCacheSubdir\n___elf_lazy_FcCacheSubdir:\n\tadrp x16, ___elf_lazy_symbol_FcCacheSubdir@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCacheSubdir@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCacheSubdir = { 0, "FcCacheSubdir" };
__asm__(".text\n.align 2\n.globl _FcCacheSubdir\n_FcCacheSubdir:\n\tmflr r0\n\tbcl 20, 31, LFcCacheSubdir$pb\nLFcCacheSubdir$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCacheSubdir-LFcCacheSubdir$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCacheSubdir-LFcCacheSubdir$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCacheSubdir() {
	__asm__(".symbol_resolver _FcCacheSubdir");
#if defined(__arm64__)
	return __elf_lazy_FcCacheSubdir;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCacheSubdir");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetAddChar = { 0, "FcCharSetAddChar" };
extern void __elf_lazy_FcCharSetAddChar(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetAddChar\n___elf_lazy_FcCharSetAddChar:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetAddChar@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetAddChar@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetAddChar = { 0, "FcCharSetAddChar" };
__asm__(".text\n.align 2\n.globl _FcCharSetAddChar\n_FcCharSetAddChar:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetAddChar$pb\nLFcCharSetAddChar$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetAddChar-LFcCharSetAddChar$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetAddChar-LFcCharSetAddChar$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetAddChar() {
	__asm__(".symbol_resolver _FcCharSetAddChar");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetAddChar;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetAddChar");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetCopy = { 0, "FcCharSetCopy" };
extern void __elf_lazy_FcCharSetCopy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetCopy\n___elf_lazy_FcCharSetCopy:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetCopy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetCopy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetCopy = { 0, "FcCharSetCopy" };
__asm__(".text\n.align 2\n.globl _FcCharSetCopy\n_FcCharSetCopy:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetCopy$pb\nLFcCharSetCopy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetCopy-LFcCharSetCopy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetCopy-LFcCharSetCopy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetCopy() {
	__asm__(".symbol_resolver _FcCharSetCopy");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetCopy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetCopy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetCount = { 0, "FcCharSetCount" };
extern void __elf_lazy_FcCharSetCount(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetCount\n___elf_lazy_FcCharSetCount:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetCount@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetCount@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetCount = { 0, "FcCharSetCount" };
__asm__(".text\n.align 2\n.globl _FcCharSetCount\n_FcCharSetCount:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetCount$pb\nLFcCharSetCount$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetCount-LFcCharSetCount$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetCount-LFcCharSetCount$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetCount() {
	__asm__(".symbol_resolver _FcCharSetCount");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetCount;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetCount");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetCoverage = { 0, "FcCharSetCoverage" };
extern void __elf_lazy_FcCharSetCoverage(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetCoverage\n___elf_lazy_FcCharSetCoverage:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetCoverage@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetCoverage@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetCoverage = { 0, "FcCharSetCoverage" };
__asm__(".text\n.align 2\n.globl _FcCharSetCoverage\n_FcCharSetCoverage:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetCoverage$pb\nLFcCharSetCoverage$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetCoverage-LFcCharSetCoverage$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetCoverage-LFcCharSetCoverage$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetCoverage() {
	__asm__(".symbol_resolver _FcCharSetCoverage");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetCoverage;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetCoverage");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetCreate = { 0, "FcCharSetCreate" };
extern void __elf_lazy_FcCharSetCreate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetCreate\n___elf_lazy_FcCharSetCreate:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetCreate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetCreate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetCreate = { 0, "FcCharSetCreate" };
__asm__(".text\n.align 2\n.globl _FcCharSetCreate\n_FcCharSetCreate:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetCreate$pb\nLFcCharSetCreate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetCreate-LFcCharSetCreate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetCreate-LFcCharSetCreate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetCreate() {
	__asm__(".symbol_resolver _FcCharSetCreate");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetCreate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetCreate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetDelChar = { 0, "FcCharSetDelChar" };
extern void __elf_lazy_FcCharSetDelChar(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetDelChar\n___elf_lazy_FcCharSetDelChar:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetDelChar@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetDelChar@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetDelChar = { 0, "FcCharSetDelChar" };
__asm__(".text\n.align 2\n.globl _FcCharSetDelChar\n_FcCharSetDelChar:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetDelChar$pb\nLFcCharSetDelChar$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetDelChar-LFcCharSetDelChar$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetDelChar-LFcCharSetDelChar$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetDelChar() {
	__asm__(".symbol_resolver _FcCharSetDelChar");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetDelChar;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetDelChar");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetDestroy = { 0, "FcCharSetDestroy" };
extern void __elf_lazy_FcCharSetDestroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetDestroy\n___elf_lazy_FcCharSetDestroy:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetDestroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetDestroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetDestroy = { 0, "FcCharSetDestroy" };
__asm__(".text\n.align 2\n.globl _FcCharSetDestroy\n_FcCharSetDestroy:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetDestroy$pb\nLFcCharSetDestroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetDestroy-LFcCharSetDestroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetDestroy-LFcCharSetDestroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetDestroy() {
	__asm__(".symbol_resolver _FcCharSetDestroy");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetDestroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetDestroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetEqual = { 0, "FcCharSetEqual" };
extern void __elf_lazy_FcCharSetEqual(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetEqual\n___elf_lazy_FcCharSetEqual:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetEqual@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetEqual@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetEqual = { 0, "FcCharSetEqual" };
__asm__(".text\n.align 2\n.globl _FcCharSetEqual\n_FcCharSetEqual:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetEqual$pb\nLFcCharSetEqual$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetEqual-LFcCharSetEqual$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetEqual-LFcCharSetEqual$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetEqual() {
	__asm__(".symbol_resolver _FcCharSetEqual");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetEqual;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetEqual");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetFirstPage = { 0, "FcCharSetFirstPage" };
extern void __elf_lazy_FcCharSetFirstPage(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetFirstPage\n___elf_lazy_FcCharSetFirstPage:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetFirstPage@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetFirstPage@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetFirstPage = { 0, "FcCharSetFirstPage" };
__asm__(".text\n.align 2\n.globl _FcCharSetFirstPage\n_FcCharSetFirstPage:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetFirstPage$pb\nLFcCharSetFirstPage$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetFirstPage-LFcCharSetFirstPage$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetFirstPage-LFcCharSetFirstPage$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetFirstPage() {
	__asm__(".symbol_resolver _FcCharSetFirstPage");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetFirstPage;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetFirstPage");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetHasChar = { 0, "FcCharSetHasChar" };
extern void __elf_lazy_FcCharSetHasChar(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetHasChar\n___elf_lazy_FcCharSetHasChar:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetHasChar@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetHasChar@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetHasChar = { 0, "FcCharSetHasChar" };
__asm__(".text\n.align 2\n.globl _FcCharSetHasChar\n_FcCharSetHasChar:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetHasChar$pb\nLFcCharSetHasChar$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetHasChar-LFcCharSetHasChar$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetHasChar-LFcCharSetHasChar$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetHasChar() {
	__asm__(".symbol_resolver _FcCharSetHasChar");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetHasChar;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetHasChar");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetIntersect = { 0, "FcCharSetIntersect" };
extern void __elf_lazy_FcCharSetIntersect(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetIntersect\n___elf_lazy_FcCharSetIntersect:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetIntersect@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetIntersect@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetIntersect = { 0, "FcCharSetIntersect" };
__asm__(".text\n.align 2\n.globl _FcCharSetIntersect\n_FcCharSetIntersect:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetIntersect$pb\nLFcCharSetIntersect$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetIntersect-LFcCharSetIntersect$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetIntersect-LFcCharSetIntersect$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetIntersect() {
	__asm__(".symbol_resolver _FcCharSetIntersect");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetIntersect;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetIntersect");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetIntersectCount = { 0, "FcCharSetIntersectCount" };
extern void __elf_lazy_FcCharSetIntersectCount(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetIntersectCount\n___elf_lazy_FcCharSetIntersectCount:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetIntersectCount@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetIntersectCount@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetIntersectCount = { 0, "FcCharSetIntersectCount" };
__asm__(".text\n.align 2\n.globl _FcCharSetIntersectCount\n_FcCharSetIntersectCount:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetIntersectCount$pb\nLFcCharSetIntersectCount$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetIntersectCount-LFcCharSetIntersectCount$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetIntersectCount-LFcCharSetIntersectCount$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetIntersectCount() {
	__asm__(".symbol_resolver _FcCharSetIntersectCount");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetIntersectCount;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetIntersectCount");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetIsSubset = { 0, "FcCharSetIsSubset" };
extern void __elf_lazy_FcCharSetIsSubset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetIsSubset\n___elf_lazy_FcCharSetIsSubset:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetIsSubset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetIsSubset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetIsSubset = { 0, "FcCharSetIsSubset" };
__asm__(".text\n.align 2\n.globl _FcCharSetIsSubset\n_FcCharSetIsSubset:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetIsSubset$pb\nLFcCharSetIsSubset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetIsSubset-LFcCharSetIsSubset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetIsSubset-LFcCharSetIsSubset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetIsSubset() {
	__asm__(".symbol_resolver _FcCharSetIsSubset");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetIsSubset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetIsSubset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetMerge = { 0, "FcCharSetMerge" };
extern void __elf_lazy_FcCharSetMerge(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetMerge\n___elf_lazy_FcCharSetMerge:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetMerge@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetMerge@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetMerge = { 0, "FcCharSetMerge" };
__asm__(".text\n.align 2\n.globl _FcCharSetMerge\n_FcCharSetMerge:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetMerge$pb\nLFcCharSetMerge$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetMerge-LFcCharSetMerge$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetMerge-LFcCharSetMerge$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetMerge() {
	__asm__(".symbol_resolver _FcCharSetMerge");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetMerge;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetMerge");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetNew = { 0, "FcCharSetNew" };
extern void __elf_lazy_FcCharSetNew(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetNew\n___elf_lazy_FcCharSetNew:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetNew@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetNew@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetNew = { 0, "FcCharSetNew" };
__asm__(".text\n.align 2\n.globl _FcCharSetNew\n_FcCharSetNew:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetNew$pb\nLFcCharSetNew$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetNew-LFcCharSetNew$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetNew-LFcCharSetNew$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetNew() {
	__asm__(".symbol_resolver _FcCharSetNew");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetNew;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetNew");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetNextPage = { 0, "FcCharSetNextPage" };
extern void __elf_lazy_FcCharSetNextPage(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetNextPage\n___elf_lazy_FcCharSetNextPage:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetNextPage@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetNextPage@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetNextPage = { 0, "FcCharSetNextPage" };
__asm__(".text\n.align 2\n.globl _FcCharSetNextPage\n_FcCharSetNextPage:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetNextPage$pb\nLFcCharSetNextPage$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetNextPage-LFcCharSetNextPage$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetNextPage-LFcCharSetNextPage$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetNextPage() {
	__asm__(".symbol_resolver _FcCharSetNextPage");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetNextPage;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetNextPage");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetSubtract = { 0, "FcCharSetSubtract" };
extern void __elf_lazy_FcCharSetSubtract(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetSubtract\n___elf_lazy_FcCharSetSubtract:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetSubtract@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetSubtract@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetSubtract = { 0, "FcCharSetSubtract" };
__asm__(".text\n.align 2\n.globl _FcCharSetSubtract\n_FcCharSetSubtract:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetSubtract$pb\nLFcCharSetSubtract$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetSubtract-LFcCharSetSubtract$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetSubtract-LFcCharSetSubtract$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetSubtract() {
	__asm__(".symbol_resolver _FcCharSetSubtract");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetSubtract;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetSubtract");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetSubtractCount = { 0, "FcCharSetSubtractCount" };
extern void __elf_lazy_FcCharSetSubtractCount(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetSubtractCount\n___elf_lazy_FcCharSetSubtractCount:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetSubtractCount@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetSubtractCount@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetSubtractCount = { 0, "FcCharSetSubtractCount" };
__asm__(".text\n.align 2\n.globl _FcCharSetSubtractCount\n_FcCharSetSubtractCount:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetSubtractCount$pb\nLFcCharSetSubtractCount$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetSubtractCount-LFcCharSetSubtractCount$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetSubtractCount-LFcCharSetSubtractCount$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetSubtractCount() {
	__asm__(".symbol_resolver _FcCharSetSubtractCount");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetSubtractCount;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetSubtractCount");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetUnion = { 0, "FcCharSetUnion" };
extern void __elf_lazy_FcCharSetUnion(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcCharSetUnion\n___elf_lazy_FcCharSetUnion:\n\tadrp x16, ___elf_lazy_symbol_FcCharSetUnion@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcCharSetUnion@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcCharSetUnion = { 0, "FcCharSetUnion" };
__asm__(".text\n.align 2\n.globl _FcCharSetUnion\n_FcCharSetUnion:\n\tmflr r0\n\tbcl 20, 31, LFcCharSetUnion$pb\nLFcCharSetUnion$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcCharSetUnion-LFcCharSetUnion$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcCharSetUnion-LFcCharSetUnion$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcCharSetUnion() {
	__asm__(".symbol_resolver _FcCharSetUnion");
#if defined(__arm64__)
	return __elf_lazy_FcCharSetUnion;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcCharSetUnion");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigAcceptFilter = { 0, "FcConfigAcceptFilter" };
extern void __elf_lazy_FcConfigAcceptFilter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigAcceptFilter\n___elf_lazy_FcConfigAcceptFilter:\n\tadrp x16, ___elf_lazy_symbol_FcConfigAcceptFilter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigAcceptFilter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigAcceptFilter = { 0, "FcConfigAcceptFilter" };
__asm__(".text\n.align 2\n.globl _FcConfigAcceptFilter\n_FcConfigAcceptFilter:\n\tmflr r0\n\tbcl 20, 31, LFcConfigAcceptFilter$pb\nLFcConfigAcceptFilter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigAcceptFilter-LFcConfigAcceptFilter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigAcceptFilter-LFcConfigAcceptFilter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigAcceptFilter() {
	__asm__(".symbol_resolver _FcConfigAcceptFilter");
#if defined(__arm64__)
	return __elf_lazy_FcConfigAcceptFilter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigAcceptFilter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigAcceptFont = { 0, "FcConfigAcceptFont" };
extern void __elf_lazy_FcConfigAcceptFont(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigAcceptFont\n___elf_lazy_FcConfigAcceptFont:\n\tadrp x16, ___elf_lazy_symbol_FcConfigAcceptFont@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigAcceptFont@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigAcceptFont = { 0, "FcConfigAcceptFont" };
__asm__(".text\n.align 2\n.globl _FcConfigAcceptFont\n_FcConfigAcceptFont:\n\tmflr r0\n\tbcl 20, 31, LFcConfigAcceptFont$pb\nLFcConfigAcceptFont$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigAcceptFont-LFcConfigAcceptFont$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigAcceptFont-LFcConfigAcceptFont$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigAcceptFont() {
	__asm__(".symbol_resolver _FcConfigAcceptFont");
#if defined(__arm64__)
	return __elf_lazy_FcConfigAcceptFont;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigAcceptFont");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigAddRule = { 0, "FcConfigAddRule" };
extern void __elf_lazy_FcConfigAddRule(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigAddRule\n___elf_lazy_FcConfigAddRule:\n\tadrp x16, ___elf_lazy_symbol_FcConfigAddRule@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigAddRule@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigAddRule = { 0, "FcConfigAddRule" };
__asm__(".text\n.align 2\n.globl _FcConfigAddRule\n_FcConfigAddRule:\n\tmflr r0\n\tbcl 20, 31, LFcConfigAddRule$pb\nLFcConfigAddRule$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigAddRule-LFcConfigAddRule$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigAddRule-LFcConfigAddRule$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigAddRule() {
	__asm__(".symbol_resolver _FcConfigAddRule");
#if defined(__arm64__)
	return __elf_lazy_FcConfigAddRule;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigAddRule");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigAppFontAddDir = { 0, "FcConfigAppFontAddDir" };
extern void __elf_lazy_FcConfigAppFontAddDir(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigAppFontAddDir\n___elf_lazy_FcConfigAppFontAddDir:\n\tadrp x16, ___elf_lazy_symbol_FcConfigAppFontAddDir@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigAppFontAddDir@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigAppFontAddDir = { 0, "FcConfigAppFontAddDir" };
__asm__(".text\n.align 2\n.globl _FcConfigAppFontAddDir\n_FcConfigAppFontAddDir:\n\tmflr r0\n\tbcl 20, 31, LFcConfigAppFontAddDir$pb\nLFcConfigAppFontAddDir$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigAppFontAddDir-LFcConfigAppFontAddDir$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigAppFontAddDir-LFcConfigAppFontAddDir$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigAppFontAddDir() {
	__asm__(".symbol_resolver _FcConfigAppFontAddDir");
#if defined(__arm64__)
	return __elf_lazy_FcConfigAppFontAddDir;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigAppFontAddDir");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigAppFontAddFile = { 0, "FcConfigAppFontAddFile" };
extern void __elf_lazy_FcConfigAppFontAddFile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigAppFontAddFile\n___elf_lazy_FcConfigAppFontAddFile:\n\tadrp x16, ___elf_lazy_symbol_FcConfigAppFontAddFile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigAppFontAddFile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigAppFontAddFile = { 0, "FcConfigAppFontAddFile" };
__asm__(".text\n.align 2\n.globl _FcConfigAppFontAddFile\n_FcConfigAppFontAddFile:\n\tmflr r0\n\tbcl 20, 31, LFcConfigAppFontAddFile$pb\nLFcConfigAppFontAddFile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigAppFontAddFile-LFcConfigAppFontAddFile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigAppFontAddFile-LFcConfigAppFontAddFile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigAppFontAddFile() {
	__asm__(".symbol_resolver _FcConfigAppFontAddFile");
#if defined(__arm64__)
	return __elf_lazy_FcConfigAppFontAddFile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigAppFontAddFile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigAppFontClear = { 0, "FcConfigAppFontClear" };
extern void __elf_lazy_FcConfigAppFontClear(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigAppFontClear\n___elf_lazy_FcConfigAppFontClear:\n\tadrp x16, ___elf_lazy_symbol_FcConfigAppFontClear@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigAppFontClear@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigAppFontClear = { 0, "FcConfigAppFontClear" };
__asm__(".text\n.align 2\n.globl _FcConfigAppFontClear\n_FcConfigAppFontClear:\n\tmflr r0\n\tbcl 20, 31, LFcConfigAppFontClear$pb\nLFcConfigAppFontClear$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigAppFontClear-LFcConfigAppFontClear$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigAppFontClear-LFcConfigAppFontClear$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigAppFontClear() {
	__asm__(".symbol_resolver _FcConfigAppFontClear");
#if defined(__arm64__)
	return __elf_lazy_FcConfigAppFontClear;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigAppFontClear");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigBuildFonts = { 0, "FcConfigBuildFonts" };
extern void __elf_lazy_FcConfigBuildFonts(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigBuildFonts\n___elf_lazy_FcConfigBuildFonts:\n\tadrp x16, ___elf_lazy_symbol_FcConfigBuildFonts@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigBuildFonts@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigBuildFonts = { 0, "FcConfigBuildFonts" };
__asm__(".text\n.align 2\n.globl _FcConfigBuildFonts\n_FcConfigBuildFonts:\n\tmflr r0\n\tbcl 20, 31, LFcConfigBuildFonts$pb\nLFcConfigBuildFonts$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigBuildFonts-LFcConfigBuildFonts$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigBuildFonts-LFcConfigBuildFonts$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigBuildFonts() {
	__asm__(".symbol_resolver _FcConfigBuildFonts");
#if defined(__arm64__)
	return __elf_lazy_FcConfigBuildFonts;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigBuildFonts");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigCreate = { 0, "FcConfigCreate" };
extern void __elf_lazy_FcConfigCreate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigCreate\n___elf_lazy_FcConfigCreate:\n\tadrp x16, ___elf_lazy_symbol_FcConfigCreate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigCreate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigCreate = { 0, "FcConfigCreate" };
__asm__(".text\n.align 2\n.globl _FcConfigCreate\n_FcConfigCreate:\n\tmflr r0\n\tbcl 20, 31, LFcConfigCreate$pb\nLFcConfigCreate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigCreate-LFcConfigCreate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigCreate-LFcConfigCreate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigCreate() {
	__asm__(".symbol_resolver _FcConfigCreate");
#if defined(__arm64__)
	return __elf_lazy_FcConfigCreate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigCreate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigDestroy = { 0, "FcConfigDestroy" };
extern void __elf_lazy_FcConfigDestroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigDestroy\n___elf_lazy_FcConfigDestroy:\n\tadrp x16, ___elf_lazy_symbol_FcConfigDestroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigDestroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigDestroy = { 0, "FcConfigDestroy" };
__asm__(".text\n.align 2\n.globl _FcConfigDestroy\n_FcConfigDestroy:\n\tmflr r0\n\tbcl 20, 31, LFcConfigDestroy$pb\nLFcConfigDestroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigDestroy-LFcConfigDestroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigDestroy-LFcConfigDestroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigDestroy() {
	__asm__(".symbol_resolver _FcConfigDestroy");
#if defined(__arm64__)
	return __elf_lazy_FcConfigDestroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigDestroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigEnableHome = { 0, "FcConfigEnableHome" };
extern void __elf_lazy_FcConfigEnableHome(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigEnableHome\n___elf_lazy_FcConfigEnableHome:\n\tadrp x16, ___elf_lazy_symbol_FcConfigEnableHome@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigEnableHome@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigEnableHome = { 0, "FcConfigEnableHome" };
__asm__(".text\n.align 2\n.globl _FcConfigEnableHome\n_FcConfigEnableHome:\n\tmflr r0\n\tbcl 20, 31, LFcConfigEnableHome$pb\nLFcConfigEnableHome$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigEnableHome-LFcConfigEnableHome$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigEnableHome-LFcConfigEnableHome$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigEnableHome() {
	__asm__(".symbol_resolver _FcConfigEnableHome");
#if defined(__arm64__)
	return __elf_lazy_FcConfigEnableHome;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigEnableHome");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigFileInfoIterGet = { 0, "FcConfigFileInfoIterGet" };
extern void __elf_lazy_FcConfigFileInfoIterGet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigFileInfoIterGet\n___elf_lazy_FcConfigFileInfoIterGet:\n\tadrp x16, ___elf_lazy_symbol_FcConfigFileInfoIterGet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigFileInfoIterGet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigFileInfoIterGet = { 0, "FcConfigFileInfoIterGet" };
__asm__(".text\n.align 2\n.globl _FcConfigFileInfoIterGet\n_FcConfigFileInfoIterGet:\n\tmflr r0\n\tbcl 20, 31, LFcConfigFileInfoIterGet$pb\nLFcConfigFileInfoIterGet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigFileInfoIterGet-LFcConfigFileInfoIterGet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigFileInfoIterGet-LFcConfigFileInfoIterGet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigFileInfoIterGet() {
	__asm__(".symbol_resolver _FcConfigFileInfoIterGet");
#if defined(__arm64__)
	return __elf_lazy_FcConfigFileInfoIterGet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigFileInfoIterGet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigFileInfoIterInit = { 0, "FcConfigFileInfoIterInit" };
extern void __elf_lazy_FcConfigFileInfoIterInit(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigFileInfoIterInit\n___elf_lazy_FcConfigFileInfoIterInit:\n\tadrp x16, ___elf_lazy_symbol_FcConfigFileInfoIterInit@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigFileInfoIterInit@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigFileInfoIterInit = { 0, "FcConfigFileInfoIterInit" };
__asm__(".text\n.align 2\n.globl _FcConfigFileInfoIterInit\n_FcConfigFileInfoIterInit:\n\tmflr r0\n\tbcl 20, 31, LFcConfigFileInfoIterInit$pb\nLFcConfigFileInfoIterInit$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigFileInfoIterInit-LFcConfigFileInfoIterInit$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigFileInfoIterInit-LFcConfigFileInfoIterInit$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigFileInfoIterInit() {
	__asm__(".symbol_resolver _FcConfigFileInfoIterInit");
#if defined(__arm64__)
	return __elf_lazy_FcConfigFileInfoIterInit;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigFileInfoIterInit");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigFileInfoIterNext = { 0, "FcConfigFileInfoIterNext" };
extern void __elf_lazy_FcConfigFileInfoIterNext(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigFileInfoIterNext\n___elf_lazy_FcConfigFileInfoIterNext:\n\tadrp x16, ___elf_lazy_symbol_FcConfigFileInfoIterNext@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigFileInfoIterNext@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigFileInfoIterNext = { 0, "FcConfigFileInfoIterNext" };
__asm__(".text\n.align 2\n.globl _FcConfigFileInfoIterNext\n_FcConfigFileInfoIterNext:\n\tmflr r0\n\tbcl 20, 31, LFcConfigFileInfoIterNext$pb\nLFcConfigFileInfoIterNext$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigFileInfoIterNext-LFcConfigFileInfoIterNext$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigFileInfoIterNext-LFcConfigFileInfoIterNext$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigFileInfoIterNext() {
	__asm__(".symbol_resolver _FcConfigFileInfoIterNext");
#if defined(__arm64__)
	return __elf_lazy_FcConfigFileInfoIterNext;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigFileInfoIterNext");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigFilename = { 0, "FcConfigFilename" };
extern void __elf_lazy_FcConfigFilename(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigFilename\n___elf_lazy_FcConfigFilename:\n\tadrp x16, ___elf_lazy_symbol_FcConfigFilename@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigFilename@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigFilename = { 0, "FcConfigFilename" };
__asm__(".text\n.align 2\n.globl _FcConfigFilename\n_FcConfigFilename:\n\tmflr r0\n\tbcl 20, 31, LFcConfigFilename$pb\nLFcConfigFilename$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigFilename-LFcConfigFilename$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigFilename-LFcConfigFilename$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigFilename() {
	__asm__(".symbol_resolver _FcConfigFilename");
#if defined(__arm64__)
	return __elf_lazy_FcConfigFilename;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigFilename");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetBlanks = { 0, "FcConfigGetBlanks" };
extern void __elf_lazy_FcConfigGetBlanks(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigGetBlanks\n___elf_lazy_FcConfigGetBlanks:\n\tadrp x16, ___elf_lazy_symbol_FcConfigGetBlanks@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigGetBlanks@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetBlanks = { 0, "FcConfigGetBlanks" };
__asm__(".text\n.align 2\n.globl _FcConfigGetBlanks\n_FcConfigGetBlanks:\n\tmflr r0\n\tbcl 20, 31, LFcConfigGetBlanks$pb\nLFcConfigGetBlanks$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigGetBlanks-LFcConfigGetBlanks$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigGetBlanks-LFcConfigGetBlanks$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigGetBlanks() {
	__asm__(".symbol_resolver _FcConfigGetBlanks");
#if defined(__arm64__)
	return __elf_lazy_FcConfigGetBlanks;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigGetBlanks");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetCache = { 0, "FcConfigGetCache" };
extern void __elf_lazy_FcConfigGetCache(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigGetCache\n___elf_lazy_FcConfigGetCache:\n\tadrp x16, ___elf_lazy_symbol_FcConfigGetCache@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigGetCache@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetCache = { 0, "FcConfigGetCache" };
__asm__(".text\n.align 2\n.globl _FcConfigGetCache\n_FcConfigGetCache:\n\tmflr r0\n\tbcl 20, 31, LFcConfigGetCache$pb\nLFcConfigGetCache$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigGetCache-LFcConfigGetCache$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigGetCache-LFcConfigGetCache$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigGetCache() {
	__asm__(".symbol_resolver _FcConfigGetCache");
#if defined(__arm64__)
	return __elf_lazy_FcConfigGetCache;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigGetCache");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetCacheDirs = { 0, "FcConfigGetCacheDirs" };
extern void __elf_lazy_FcConfigGetCacheDirs(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigGetCacheDirs\n___elf_lazy_FcConfigGetCacheDirs:\n\tadrp x16, ___elf_lazy_symbol_FcConfigGetCacheDirs@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigGetCacheDirs@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetCacheDirs = { 0, "FcConfigGetCacheDirs" };
__asm__(".text\n.align 2\n.globl _FcConfigGetCacheDirs\n_FcConfigGetCacheDirs:\n\tmflr r0\n\tbcl 20, 31, LFcConfigGetCacheDirs$pb\nLFcConfigGetCacheDirs$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigGetCacheDirs-LFcConfigGetCacheDirs$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigGetCacheDirs-LFcConfigGetCacheDirs$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigGetCacheDirs() {
	__asm__(".symbol_resolver _FcConfigGetCacheDirs");
#if defined(__arm64__)
	return __elf_lazy_FcConfigGetCacheDirs;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigGetCacheDirs");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetConfigDirs = { 0, "FcConfigGetConfigDirs" };
extern void __elf_lazy_FcConfigGetConfigDirs(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigGetConfigDirs\n___elf_lazy_FcConfigGetConfigDirs:\n\tadrp x16, ___elf_lazy_symbol_FcConfigGetConfigDirs@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigGetConfigDirs@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetConfigDirs = { 0, "FcConfigGetConfigDirs" };
__asm__(".text\n.align 2\n.globl _FcConfigGetConfigDirs\n_FcConfigGetConfigDirs:\n\tmflr r0\n\tbcl 20, 31, LFcConfigGetConfigDirs$pb\nLFcConfigGetConfigDirs$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigGetConfigDirs-LFcConfigGetConfigDirs$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigGetConfigDirs-LFcConfigGetConfigDirs$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigGetConfigDirs() {
	__asm__(".symbol_resolver _FcConfigGetConfigDirs");
#if defined(__arm64__)
	return __elf_lazy_FcConfigGetConfigDirs;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigGetConfigDirs");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetConfigFiles = { 0, "FcConfigGetConfigFiles" };
extern void __elf_lazy_FcConfigGetConfigFiles(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigGetConfigFiles\n___elf_lazy_FcConfigGetConfigFiles:\n\tadrp x16, ___elf_lazy_symbol_FcConfigGetConfigFiles@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigGetConfigFiles@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetConfigFiles = { 0, "FcConfigGetConfigFiles" };
__asm__(".text\n.align 2\n.globl _FcConfigGetConfigFiles\n_FcConfigGetConfigFiles:\n\tmflr r0\n\tbcl 20, 31, LFcConfigGetConfigFiles$pb\nLFcConfigGetConfigFiles$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigGetConfigFiles-LFcConfigGetConfigFiles$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigGetConfigFiles-LFcConfigGetConfigFiles$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigGetConfigFiles() {
	__asm__(".symbol_resolver _FcConfigGetConfigFiles");
#if defined(__arm64__)
	return __elf_lazy_FcConfigGetConfigFiles;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigGetConfigFiles");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetCurrent = { 0, "FcConfigGetCurrent" };
extern void __elf_lazy_FcConfigGetCurrent(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigGetCurrent\n___elf_lazy_FcConfigGetCurrent:\n\tadrp x16, ___elf_lazy_symbol_FcConfigGetCurrent@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigGetCurrent@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetCurrent = { 0, "FcConfigGetCurrent" };
__asm__(".text\n.align 2\n.globl _FcConfigGetCurrent\n_FcConfigGetCurrent:\n\tmflr r0\n\tbcl 20, 31, LFcConfigGetCurrent$pb\nLFcConfigGetCurrent$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigGetCurrent-LFcConfigGetCurrent$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigGetCurrent-LFcConfigGetCurrent$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigGetCurrent() {
	__asm__(".symbol_resolver _FcConfigGetCurrent");
#if defined(__arm64__)
	return __elf_lazy_FcConfigGetCurrent;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigGetCurrent");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetDefaultLangs = { 0, "FcConfigGetDefaultLangs" };
extern void __elf_lazy_FcConfigGetDefaultLangs(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigGetDefaultLangs\n___elf_lazy_FcConfigGetDefaultLangs:\n\tadrp x16, ___elf_lazy_symbol_FcConfigGetDefaultLangs@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigGetDefaultLangs@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetDefaultLangs = { 0, "FcConfigGetDefaultLangs" };
__asm__(".text\n.align 2\n.globl _FcConfigGetDefaultLangs\n_FcConfigGetDefaultLangs:\n\tmflr r0\n\tbcl 20, 31, LFcConfigGetDefaultLangs$pb\nLFcConfigGetDefaultLangs$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigGetDefaultLangs-LFcConfigGetDefaultLangs$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigGetDefaultLangs-LFcConfigGetDefaultLangs$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigGetDefaultLangs() {
	__asm__(".symbol_resolver _FcConfigGetDefaultLangs");
#if defined(__arm64__)
	return __elf_lazy_FcConfigGetDefaultLangs;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigGetDefaultLangs");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetFilename = { 0, "FcConfigGetFilename" };
extern void __elf_lazy_FcConfigGetFilename(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigGetFilename\n___elf_lazy_FcConfigGetFilename:\n\tadrp x16, ___elf_lazy_symbol_FcConfigGetFilename@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigGetFilename@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetFilename = { 0, "FcConfigGetFilename" };
__asm__(".text\n.align 2\n.globl _FcConfigGetFilename\n_FcConfigGetFilename:\n\tmflr r0\n\tbcl 20, 31, LFcConfigGetFilename$pb\nLFcConfigGetFilename$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigGetFilename-LFcConfigGetFilename$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigGetFilename-LFcConfigGetFilename$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigGetFilename() {
	__asm__(".symbol_resolver _FcConfigGetFilename");
#if defined(__arm64__)
	return __elf_lazy_FcConfigGetFilename;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigGetFilename");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetFontDirs = { 0, "FcConfigGetFontDirs" };
extern void __elf_lazy_FcConfigGetFontDirs(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigGetFontDirs\n___elf_lazy_FcConfigGetFontDirs:\n\tadrp x16, ___elf_lazy_symbol_FcConfigGetFontDirs@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigGetFontDirs@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetFontDirs = { 0, "FcConfigGetFontDirs" };
__asm__(".text\n.align 2\n.globl _FcConfigGetFontDirs\n_FcConfigGetFontDirs:\n\tmflr r0\n\tbcl 20, 31, LFcConfigGetFontDirs$pb\nLFcConfigGetFontDirs$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigGetFontDirs-LFcConfigGetFontDirs$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigGetFontDirs-LFcConfigGetFontDirs$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigGetFontDirs() {
	__asm__(".symbol_resolver _FcConfigGetFontDirs");
#if defined(__arm64__)
	return __elf_lazy_FcConfigGetFontDirs;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigGetFontDirs");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetFonts = { 0, "FcConfigGetFonts" };
extern void __elf_lazy_FcConfigGetFonts(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigGetFonts\n___elf_lazy_FcConfigGetFonts:\n\tadrp x16, ___elf_lazy_symbol_FcConfigGetFonts@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigGetFonts@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetFonts = { 0, "FcConfigGetFonts" };
__asm__(".text\n.align 2\n.globl _FcConfigGetFonts\n_FcConfigGetFonts:\n\tmflr r0\n\tbcl 20, 31, LFcConfigGetFonts$pb\nLFcConfigGetFonts$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigGetFonts-LFcConfigGetFonts$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigGetFonts-LFcConfigGetFonts$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigGetFonts() {
	__asm__(".symbol_resolver _FcConfigGetFonts");
#if defined(__arm64__)
	return __elf_lazy_FcConfigGetFonts;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigGetFonts");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetRescanInterval = { 0, "FcConfigGetRescanInterval" };
extern void __elf_lazy_FcConfigGetRescanInterval(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigGetRescanInterval\n___elf_lazy_FcConfigGetRescanInterval:\n\tadrp x16, ___elf_lazy_symbol_FcConfigGetRescanInterval@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigGetRescanInterval@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetRescanInterval = { 0, "FcConfigGetRescanInterval" };
__asm__(".text\n.align 2\n.globl _FcConfigGetRescanInterval\n_FcConfigGetRescanInterval:\n\tmflr r0\n\tbcl 20, 31, LFcConfigGetRescanInterval$pb\nLFcConfigGetRescanInterval$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigGetRescanInterval-LFcConfigGetRescanInterval$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigGetRescanInterval-LFcConfigGetRescanInterval$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigGetRescanInterval() {
	__asm__(".symbol_resolver _FcConfigGetRescanInterval");
#if defined(__arm64__)
	return __elf_lazy_FcConfigGetRescanInterval;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigGetRescanInterval");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetRescanInverval = { 0, "FcConfigGetRescanInverval" };
extern void __elf_lazy_FcConfigGetRescanInverval(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigGetRescanInverval\n___elf_lazy_FcConfigGetRescanInverval:\n\tadrp x16, ___elf_lazy_symbol_FcConfigGetRescanInverval@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigGetRescanInverval@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetRescanInverval = { 0, "FcConfigGetRescanInverval" };
__asm__(".text\n.align 2\n.globl _FcConfigGetRescanInverval\n_FcConfigGetRescanInverval:\n\tmflr r0\n\tbcl 20, 31, LFcConfigGetRescanInverval$pb\nLFcConfigGetRescanInverval$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigGetRescanInverval-LFcConfigGetRescanInverval$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigGetRescanInverval-LFcConfigGetRescanInverval$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigGetRescanInverval() {
	__asm__(".symbol_resolver _FcConfigGetRescanInverval");
#if defined(__arm64__)
	return __elf_lazy_FcConfigGetRescanInverval;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigGetRescanInverval");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetSysRoot = { 0, "FcConfigGetSysRoot" };
extern void __elf_lazy_FcConfigGetSysRoot(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigGetSysRoot\n___elf_lazy_FcConfigGetSysRoot:\n\tadrp x16, ___elf_lazy_symbol_FcConfigGetSysRoot@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigGetSysRoot@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigGetSysRoot = { 0, "FcConfigGetSysRoot" };
__asm__(".text\n.align 2\n.globl _FcConfigGetSysRoot\n_FcConfigGetSysRoot:\n\tmflr r0\n\tbcl 20, 31, LFcConfigGetSysRoot$pb\nLFcConfigGetSysRoot$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigGetSysRoot-LFcConfigGetSysRoot$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigGetSysRoot-LFcConfigGetSysRoot$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigGetSysRoot() {
	__asm__(".symbol_resolver _FcConfigGetSysRoot");
#if defined(__arm64__)
	return __elf_lazy_FcConfigGetSysRoot;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigGetSysRoot");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigHome = { 0, "FcConfigHome" };
extern void __elf_lazy_FcConfigHome(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigHome\n___elf_lazy_FcConfigHome:\n\tadrp x16, ___elf_lazy_symbol_FcConfigHome@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigHome@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigHome = { 0, "FcConfigHome" };
__asm__(".text\n.align 2\n.globl _FcConfigHome\n_FcConfigHome:\n\tmflr r0\n\tbcl 20, 31, LFcConfigHome$pb\nLFcConfigHome$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigHome-LFcConfigHome$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigHome-LFcConfigHome$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigHome() {
	__asm__(".symbol_resolver _FcConfigHome");
#if defined(__arm64__)
	return __elf_lazy_FcConfigHome;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigHome");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigParseAndLoad = { 0, "FcConfigParseAndLoad" };
extern void __elf_lazy_FcConfigParseAndLoad(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigParseAndLoad\n___elf_lazy_FcConfigParseAndLoad:\n\tadrp x16, ___elf_lazy_symbol_FcConfigParseAndLoad@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigParseAndLoad@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigParseAndLoad = { 0, "FcConfigParseAndLoad" };
__asm__(".text\n.align 2\n.globl _FcConfigParseAndLoad\n_FcConfigParseAndLoad:\n\tmflr r0\n\tbcl 20, 31, LFcConfigParseAndLoad$pb\nLFcConfigParseAndLoad$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigParseAndLoad-LFcConfigParseAndLoad$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigParseAndLoad-LFcConfigParseAndLoad$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigParseAndLoad() {
	__asm__(".symbol_resolver _FcConfigParseAndLoad");
#if defined(__arm64__)
	return __elf_lazy_FcConfigParseAndLoad;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigParseAndLoad");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigParseAndLoadFromMemory = { 0, "FcConfigParseAndLoadFromMemory" };
extern void __elf_lazy_FcConfigParseAndLoadFromMemory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigParseAndLoadFromMemory\n___elf_lazy_FcConfigParseAndLoadFromMemory:\n\tadrp x16, ___elf_lazy_symbol_FcConfigParseAndLoadFromMemory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigParseAndLoadFromMemory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigParseAndLoadFromMemory = { 0, "FcConfigParseAndLoadFromMemory" };
__asm__(".text\n.align 2\n.globl _FcConfigParseAndLoadFromMemory\n_FcConfigParseAndLoadFromMemory:\n\tmflr r0\n\tbcl 20, 31, LFcConfigParseAndLoadFromMemory$pb\nLFcConfigParseAndLoadFromMemory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigParseAndLoadFromMemory-LFcConfigParseAndLoadFromMemory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigParseAndLoadFromMemory-LFcConfigParseAndLoadFromMemory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigParseAndLoadFromMemory() {
	__asm__(".symbol_resolver _FcConfigParseAndLoadFromMemory");
#if defined(__arm64__)
	return __elf_lazy_FcConfigParseAndLoadFromMemory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigParseAndLoadFromMemory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigPreferAppFont = { 0, "FcConfigPreferAppFont" };
extern void __elf_lazy_FcConfigPreferAppFont(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigPreferAppFont\n___elf_lazy_FcConfigPreferAppFont:\n\tadrp x16, ___elf_lazy_symbol_FcConfigPreferAppFont@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigPreferAppFont@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigPreferAppFont = { 0, "FcConfigPreferAppFont" };
__asm__(".text\n.align 2\n.globl _FcConfigPreferAppFont\n_FcConfigPreferAppFont:\n\tmflr r0\n\tbcl 20, 31, LFcConfigPreferAppFont$pb\nLFcConfigPreferAppFont$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigPreferAppFont-LFcConfigPreferAppFont$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigPreferAppFont-LFcConfigPreferAppFont$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigPreferAppFont() {
	__asm__(".symbol_resolver _FcConfigPreferAppFont");
#if defined(__arm64__)
	return __elf_lazy_FcConfigPreferAppFont;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigPreferAppFont");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigReference = { 0, "FcConfigReference" };
extern void __elf_lazy_FcConfigReference(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigReference\n___elf_lazy_FcConfigReference:\n\tadrp x16, ___elf_lazy_symbol_FcConfigReference@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigReference@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigReference = { 0, "FcConfigReference" };
__asm__(".text\n.align 2\n.globl _FcConfigReference\n_FcConfigReference:\n\tmflr r0\n\tbcl 20, 31, LFcConfigReference$pb\nLFcConfigReference$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigReference-LFcConfigReference$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigReference-LFcConfigReference$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigReference() {
	__asm__(".symbol_resolver _FcConfigReference");
#if defined(__arm64__)
	return __elf_lazy_FcConfigReference;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigReference");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSetCurrent = { 0, "FcConfigSetCurrent" };
extern void __elf_lazy_FcConfigSetCurrent(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigSetCurrent\n___elf_lazy_FcConfigSetCurrent:\n\tadrp x16, ___elf_lazy_symbol_FcConfigSetCurrent@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigSetCurrent@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSetCurrent = { 0, "FcConfigSetCurrent" };
__asm__(".text\n.align 2\n.globl _FcConfigSetCurrent\n_FcConfigSetCurrent:\n\tmflr r0\n\tbcl 20, 31, LFcConfigSetCurrent$pb\nLFcConfigSetCurrent$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigSetCurrent-LFcConfigSetCurrent$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigSetCurrent-LFcConfigSetCurrent$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigSetCurrent() {
	__asm__(".symbol_resolver _FcConfigSetCurrent");
#if defined(__arm64__)
	return __elf_lazy_FcConfigSetCurrent;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigSetCurrent");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSetDefaultSubstitute = { 0, "FcConfigSetDefaultSubstitute" };
extern void __elf_lazy_FcConfigSetDefaultSubstitute(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigSetDefaultSubstitute\n___elf_lazy_FcConfigSetDefaultSubstitute:\n\tadrp x16, ___elf_lazy_symbol_FcConfigSetDefaultSubstitute@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigSetDefaultSubstitute@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSetDefaultSubstitute = { 0, "FcConfigSetDefaultSubstitute" };
__asm__(".text\n.align 2\n.globl _FcConfigSetDefaultSubstitute\n_FcConfigSetDefaultSubstitute:\n\tmflr r0\n\tbcl 20, 31, LFcConfigSetDefaultSubstitute$pb\nLFcConfigSetDefaultSubstitute$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigSetDefaultSubstitute-LFcConfigSetDefaultSubstitute$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigSetDefaultSubstitute-LFcConfigSetDefaultSubstitute$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigSetDefaultSubstitute() {
	__asm__(".symbol_resolver _FcConfigSetDefaultSubstitute");
#if defined(__arm64__)
	return __elf_lazy_FcConfigSetDefaultSubstitute;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigSetDefaultSubstitute");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSetFontSetFilter = { 0, "FcConfigSetFontSetFilter" };
extern void __elf_lazy_FcConfigSetFontSetFilter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigSetFontSetFilter\n___elf_lazy_FcConfigSetFontSetFilter:\n\tadrp x16, ___elf_lazy_symbol_FcConfigSetFontSetFilter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigSetFontSetFilter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSetFontSetFilter = { 0, "FcConfigSetFontSetFilter" };
__asm__(".text\n.align 2\n.globl _FcConfigSetFontSetFilter\n_FcConfigSetFontSetFilter:\n\tmflr r0\n\tbcl 20, 31, LFcConfigSetFontSetFilter$pb\nLFcConfigSetFontSetFilter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigSetFontSetFilter-LFcConfigSetFontSetFilter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigSetFontSetFilter-LFcConfigSetFontSetFilter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigSetFontSetFilter() {
	__asm__(".symbol_resolver _FcConfigSetFontSetFilter");
#if defined(__arm64__)
	return __elf_lazy_FcConfigSetFontSetFilter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigSetFontSetFilter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSetRescanInterval = { 0, "FcConfigSetRescanInterval" };
extern void __elf_lazy_FcConfigSetRescanInterval(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigSetRescanInterval\n___elf_lazy_FcConfigSetRescanInterval:\n\tadrp x16, ___elf_lazy_symbol_FcConfigSetRescanInterval@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigSetRescanInterval@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSetRescanInterval = { 0, "FcConfigSetRescanInterval" };
__asm__(".text\n.align 2\n.globl _FcConfigSetRescanInterval\n_FcConfigSetRescanInterval:\n\tmflr r0\n\tbcl 20, 31, LFcConfigSetRescanInterval$pb\nLFcConfigSetRescanInterval$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigSetRescanInterval-LFcConfigSetRescanInterval$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigSetRescanInterval-LFcConfigSetRescanInterval$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigSetRescanInterval() {
	__asm__(".symbol_resolver _FcConfigSetRescanInterval");
#if defined(__arm64__)
	return __elf_lazy_FcConfigSetRescanInterval;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigSetRescanInterval");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSetRescanInverval = { 0, "FcConfigSetRescanInverval" };
extern void __elf_lazy_FcConfigSetRescanInverval(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigSetRescanInverval\n___elf_lazy_FcConfigSetRescanInverval:\n\tadrp x16, ___elf_lazy_symbol_FcConfigSetRescanInverval@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigSetRescanInverval@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSetRescanInverval = { 0, "FcConfigSetRescanInverval" };
__asm__(".text\n.align 2\n.globl _FcConfigSetRescanInverval\n_FcConfigSetRescanInverval:\n\tmflr r0\n\tbcl 20, 31, LFcConfigSetRescanInverval$pb\nLFcConfigSetRescanInverval$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigSetRescanInverval-LFcConfigSetRescanInverval$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigSetRescanInverval-LFcConfigSetRescanInverval$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigSetRescanInverval() {
	__asm__(".symbol_resolver _FcConfigSetRescanInverval");
#if defined(__arm64__)
	return __elf_lazy_FcConfigSetRescanInverval;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigSetRescanInverval");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSetSysRoot = { 0, "FcConfigSetSysRoot" };
extern void __elf_lazy_FcConfigSetSysRoot(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigSetSysRoot\n___elf_lazy_FcConfigSetSysRoot:\n\tadrp x16, ___elf_lazy_symbol_FcConfigSetSysRoot@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigSetSysRoot@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSetSysRoot = { 0, "FcConfigSetSysRoot" };
__asm__(".text\n.align 2\n.globl _FcConfigSetSysRoot\n_FcConfigSetSysRoot:\n\tmflr r0\n\tbcl 20, 31, LFcConfigSetSysRoot$pb\nLFcConfigSetSysRoot$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigSetSysRoot-LFcConfigSetSysRoot$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigSetSysRoot-LFcConfigSetSysRoot$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigSetSysRoot() {
	__asm__(".symbol_resolver _FcConfigSetSysRoot");
#if defined(__arm64__)
	return __elf_lazy_FcConfigSetSysRoot;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigSetSysRoot");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSubstitute = { 0, "FcConfigSubstitute" };
extern void __elf_lazy_FcConfigSubstitute(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigSubstitute\n___elf_lazy_FcConfigSubstitute:\n\tadrp x16, ___elf_lazy_symbol_FcConfigSubstitute@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigSubstitute@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSubstitute = { 0, "FcConfigSubstitute" };
__asm__(".text\n.align 2\n.globl _FcConfigSubstitute\n_FcConfigSubstitute:\n\tmflr r0\n\tbcl 20, 31, LFcConfigSubstitute$pb\nLFcConfigSubstitute$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigSubstitute-LFcConfigSubstitute$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigSubstitute-LFcConfigSubstitute$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigSubstitute() {
	__asm__(".symbol_resolver _FcConfigSubstitute");
#if defined(__arm64__)
	return __elf_lazy_FcConfigSubstitute;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigSubstitute");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSubstituteWithPat = { 0, "FcConfigSubstituteWithPat" };
extern void __elf_lazy_FcConfigSubstituteWithPat(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigSubstituteWithPat\n___elf_lazy_FcConfigSubstituteWithPat:\n\tadrp x16, ___elf_lazy_symbol_FcConfigSubstituteWithPat@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigSubstituteWithPat@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigSubstituteWithPat = { 0, "FcConfigSubstituteWithPat" };
__asm__(".text\n.align 2\n.globl _FcConfigSubstituteWithPat\n_FcConfigSubstituteWithPat:\n\tmflr r0\n\tbcl 20, 31, LFcConfigSubstituteWithPat$pb\nLFcConfigSubstituteWithPat$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigSubstituteWithPat-LFcConfigSubstituteWithPat$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigSubstituteWithPat-LFcConfigSubstituteWithPat$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigSubstituteWithPat() {
	__asm__(".symbol_resolver _FcConfigSubstituteWithPat");
#if defined(__arm64__)
	return __elf_lazy_FcConfigSubstituteWithPat;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigSubstituteWithPat");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigUptoDate = { 0, "FcConfigUptoDate" };
extern void __elf_lazy_FcConfigUptoDate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcConfigUptoDate\n___elf_lazy_FcConfigUptoDate:\n\tadrp x16, ___elf_lazy_symbol_FcConfigUptoDate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcConfigUptoDate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcConfigUptoDate = { 0, "FcConfigUptoDate" };
__asm__(".text\n.align 2\n.globl _FcConfigUptoDate\n_FcConfigUptoDate:\n\tmflr r0\n\tbcl 20, 31, LFcConfigUptoDate$pb\nLFcConfigUptoDate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcConfigUptoDate-LFcConfigUptoDate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcConfigUptoDate-LFcConfigUptoDate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcConfigUptoDate() {
	__asm__(".symbol_resolver _FcConfigUptoDate");
#if defined(__arm64__)
	return __elf_lazy_FcConfigUptoDate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcConfigUptoDate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDefaultSubstitute = { 0, "FcDefaultSubstitute" };
extern void __elf_lazy_FcDefaultSubstitute(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcDefaultSubstitute\n___elf_lazy_FcDefaultSubstitute:\n\tadrp x16, ___elf_lazy_symbol_FcDefaultSubstitute@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcDefaultSubstitute@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDefaultSubstitute = { 0, "FcDefaultSubstitute" };
__asm__(".text\n.align 2\n.globl _FcDefaultSubstitute\n_FcDefaultSubstitute:\n\tmflr r0\n\tbcl 20, 31, LFcDefaultSubstitute$pb\nLFcDefaultSubstitute$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcDefaultSubstitute-LFcDefaultSubstitute$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcDefaultSubstitute-LFcDefaultSubstitute$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcDefaultSubstitute() {
	__asm__(".symbol_resolver _FcDefaultSubstitute");
#if defined(__arm64__)
	return __elf_lazy_FcDefaultSubstitute;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcDefaultSubstitute");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheClean = { 0, "FcDirCacheClean" };
extern void __elf_lazy_FcDirCacheClean(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcDirCacheClean\n___elf_lazy_FcDirCacheClean:\n\tadrp x16, ___elf_lazy_symbol_FcDirCacheClean@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcDirCacheClean@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheClean = { 0, "FcDirCacheClean" };
__asm__(".text\n.align 2\n.globl _FcDirCacheClean\n_FcDirCacheClean:\n\tmflr r0\n\tbcl 20, 31, LFcDirCacheClean$pb\nLFcDirCacheClean$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcDirCacheClean-LFcDirCacheClean$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcDirCacheClean-LFcDirCacheClean$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcDirCacheClean() {
	__asm__(".symbol_resolver _FcDirCacheClean");
#if defined(__arm64__)
	return __elf_lazy_FcDirCacheClean;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcDirCacheClean");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheCreateUUID = { 0, "FcDirCacheCreateUUID" };
extern void __elf_lazy_FcDirCacheCreateUUID(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcDirCacheCreateUUID\n___elf_lazy_FcDirCacheCreateUUID:\n\tadrp x16, ___elf_lazy_symbol_FcDirCacheCreateUUID@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcDirCacheCreateUUID@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheCreateUUID = { 0, "FcDirCacheCreateUUID" };
__asm__(".text\n.align 2\n.globl _FcDirCacheCreateUUID\n_FcDirCacheCreateUUID:\n\tmflr r0\n\tbcl 20, 31, LFcDirCacheCreateUUID$pb\nLFcDirCacheCreateUUID$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcDirCacheCreateUUID-LFcDirCacheCreateUUID$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcDirCacheCreateUUID-LFcDirCacheCreateUUID$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcDirCacheCreateUUID() {
	__asm__(".symbol_resolver _FcDirCacheCreateUUID");
#if defined(__arm64__)
	return __elf_lazy_FcDirCacheCreateUUID;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcDirCacheCreateUUID");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheDeleteUUID = { 0, "FcDirCacheDeleteUUID" };
extern void __elf_lazy_FcDirCacheDeleteUUID(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcDirCacheDeleteUUID\n___elf_lazy_FcDirCacheDeleteUUID:\n\tadrp x16, ___elf_lazy_symbol_FcDirCacheDeleteUUID@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcDirCacheDeleteUUID@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheDeleteUUID = { 0, "FcDirCacheDeleteUUID" };
__asm__(".text\n.align 2\n.globl _FcDirCacheDeleteUUID\n_FcDirCacheDeleteUUID:\n\tmflr r0\n\tbcl 20, 31, LFcDirCacheDeleteUUID$pb\nLFcDirCacheDeleteUUID$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcDirCacheDeleteUUID-LFcDirCacheDeleteUUID$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcDirCacheDeleteUUID-LFcDirCacheDeleteUUID$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcDirCacheDeleteUUID() {
	__asm__(".symbol_resolver _FcDirCacheDeleteUUID");
#if defined(__arm64__)
	return __elf_lazy_FcDirCacheDeleteUUID;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcDirCacheDeleteUUID");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheLoad = { 0, "FcDirCacheLoad" };
extern void __elf_lazy_FcDirCacheLoad(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcDirCacheLoad\n___elf_lazy_FcDirCacheLoad:\n\tadrp x16, ___elf_lazy_symbol_FcDirCacheLoad@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcDirCacheLoad@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheLoad = { 0, "FcDirCacheLoad" };
__asm__(".text\n.align 2\n.globl _FcDirCacheLoad\n_FcDirCacheLoad:\n\tmflr r0\n\tbcl 20, 31, LFcDirCacheLoad$pb\nLFcDirCacheLoad$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcDirCacheLoad-LFcDirCacheLoad$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcDirCacheLoad-LFcDirCacheLoad$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcDirCacheLoad() {
	__asm__(".symbol_resolver _FcDirCacheLoad");
#if defined(__arm64__)
	return __elf_lazy_FcDirCacheLoad;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcDirCacheLoad");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheLoadFile = { 0, "FcDirCacheLoadFile" };
extern void __elf_lazy_FcDirCacheLoadFile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcDirCacheLoadFile\n___elf_lazy_FcDirCacheLoadFile:\n\tadrp x16, ___elf_lazy_symbol_FcDirCacheLoadFile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcDirCacheLoadFile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheLoadFile = { 0, "FcDirCacheLoadFile" };
__asm__(".text\n.align 2\n.globl _FcDirCacheLoadFile\n_FcDirCacheLoadFile:\n\tmflr r0\n\tbcl 20, 31, LFcDirCacheLoadFile$pb\nLFcDirCacheLoadFile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcDirCacheLoadFile-LFcDirCacheLoadFile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcDirCacheLoadFile-LFcDirCacheLoadFile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcDirCacheLoadFile() {
	__asm__(".symbol_resolver _FcDirCacheLoadFile");
#if defined(__arm64__)
	return __elf_lazy_FcDirCacheLoadFile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcDirCacheLoadFile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheRead = { 0, "FcDirCacheRead" };
extern void __elf_lazy_FcDirCacheRead(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcDirCacheRead\n___elf_lazy_FcDirCacheRead:\n\tadrp x16, ___elf_lazy_symbol_FcDirCacheRead@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcDirCacheRead@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheRead = { 0, "FcDirCacheRead" };
__asm__(".text\n.align 2\n.globl _FcDirCacheRead\n_FcDirCacheRead:\n\tmflr r0\n\tbcl 20, 31, LFcDirCacheRead$pb\nLFcDirCacheRead$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcDirCacheRead-LFcDirCacheRead$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcDirCacheRead-LFcDirCacheRead$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcDirCacheRead() {
	__asm__(".symbol_resolver _FcDirCacheRead");
#if defined(__arm64__)
	return __elf_lazy_FcDirCacheRead;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcDirCacheRead");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheRescan = { 0, "FcDirCacheRescan" };
extern void __elf_lazy_FcDirCacheRescan(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcDirCacheRescan\n___elf_lazy_FcDirCacheRescan:\n\tadrp x16, ___elf_lazy_symbol_FcDirCacheRescan@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcDirCacheRescan@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheRescan = { 0, "FcDirCacheRescan" };
__asm__(".text\n.align 2\n.globl _FcDirCacheRescan\n_FcDirCacheRescan:\n\tmflr r0\n\tbcl 20, 31, LFcDirCacheRescan$pb\nLFcDirCacheRescan$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcDirCacheRescan-LFcDirCacheRescan$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcDirCacheRescan-LFcDirCacheRescan$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcDirCacheRescan() {
	__asm__(".symbol_resolver _FcDirCacheRescan");
#if defined(__arm64__)
	return __elf_lazy_FcDirCacheRescan;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcDirCacheRescan");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheUnlink = { 0, "FcDirCacheUnlink" };
extern void __elf_lazy_FcDirCacheUnlink(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcDirCacheUnlink\n___elf_lazy_FcDirCacheUnlink:\n\tadrp x16, ___elf_lazy_symbol_FcDirCacheUnlink@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcDirCacheUnlink@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheUnlink = { 0, "FcDirCacheUnlink" };
__asm__(".text\n.align 2\n.globl _FcDirCacheUnlink\n_FcDirCacheUnlink:\n\tmflr r0\n\tbcl 20, 31, LFcDirCacheUnlink$pb\nLFcDirCacheUnlink$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcDirCacheUnlink-LFcDirCacheUnlink$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcDirCacheUnlink-LFcDirCacheUnlink$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcDirCacheUnlink() {
	__asm__(".symbol_resolver _FcDirCacheUnlink");
#if defined(__arm64__)
	return __elf_lazy_FcDirCacheUnlink;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcDirCacheUnlink");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheUnload = { 0, "FcDirCacheUnload" };
extern void __elf_lazy_FcDirCacheUnload(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcDirCacheUnload\n___elf_lazy_FcDirCacheUnload:\n\tadrp x16, ___elf_lazy_symbol_FcDirCacheUnload@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcDirCacheUnload@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheUnload = { 0, "FcDirCacheUnload" };
__asm__(".text\n.align 2\n.globl _FcDirCacheUnload\n_FcDirCacheUnload:\n\tmflr r0\n\tbcl 20, 31, LFcDirCacheUnload$pb\nLFcDirCacheUnload$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcDirCacheUnload-LFcDirCacheUnload$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcDirCacheUnload-LFcDirCacheUnload$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcDirCacheUnload() {
	__asm__(".symbol_resolver _FcDirCacheUnload");
#if defined(__arm64__)
	return __elf_lazy_FcDirCacheUnload;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcDirCacheUnload");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheValid = { 0, "FcDirCacheValid" };
extern void __elf_lazy_FcDirCacheValid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcDirCacheValid\n___elf_lazy_FcDirCacheValid:\n\tadrp x16, ___elf_lazy_symbol_FcDirCacheValid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcDirCacheValid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirCacheValid = { 0, "FcDirCacheValid" };
__asm__(".text\n.align 2\n.globl _FcDirCacheValid\n_FcDirCacheValid:\n\tmflr r0\n\tbcl 20, 31, LFcDirCacheValid$pb\nLFcDirCacheValid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcDirCacheValid-LFcDirCacheValid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcDirCacheValid-LFcDirCacheValid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcDirCacheValid() {
	__asm__(".symbol_resolver _FcDirCacheValid");
#if defined(__arm64__)
	return __elf_lazy_FcDirCacheValid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcDirCacheValid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirSave = { 0, "FcDirSave" };
extern void __elf_lazy_FcDirSave(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcDirSave\n___elf_lazy_FcDirSave:\n\tadrp x16, ___elf_lazy_symbol_FcDirSave@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcDirSave@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirSave = { 0, "FcDirSave" };
__asm__(".text\n.align 2\n.globl _FcDirSave\n_FcDirSave:\n\tmflr r0\n\tbcl 20, 31, LFcDirSave$pb\nLFcDirSave$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcDirSave-LFcDirSave$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcDirSave-LFcDirSave$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcDirSave() {
	__asm__(".symbol_resolver _FcDirSave");
#if defined(__arm64__)
	return __elf_lazy_FcDirSave;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcDirSave");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirScan = { 0, "FcDirScan" };
extern void __elf_lazy_FcDirScan(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcDirScan\n___elf_lazy_FcDirScan:\n\tadrp x16, ___elf_lazy_symbol_FcDirScan@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcDirScan@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcDirScan = { 0, "FcDirScan" };
__asm__(".text\n.align 2\n.globl _FcDirScan\n_FcDirScan:\n\tmflr r0\n\tbcl 20, 31, LFcDirScan$pb\nLFcDirScan$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcDirScan-LFcDirScan$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcDirScan-LFcDirScan$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcDirScan() {
	__asm__(".symbol_resolver _FcDirScan");
#if defined(__arm64__)
	return __elf_lazy_FcDirScan;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcDirScan");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFileIsDir = { 0, "FcFileIsDir" };
extern void __elf_lazy_FcFileIsDir(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFileIsDir\n___elf_lazy_FcFileIsDir:\n\tadrp x16, ___elf_lazy_symbol_FcFileIsDir@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFileIsDir@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFileIsDir = { 0, "FcFileIsDir" };
__asm__(".text\n.align 2\n.globl _FcFileIsDir\n_FcFileIsDir:\n\tmflr r0\n\tbcl 20, 31, LFcFileIsDir$pb\nLFcFileIsDir$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFileIsDir-LFcFileIsDir$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFileIsDir-LFcFileIsDir$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFileIsDir() {
	__asm__(".symbol_resolver _FcFileIsDir");
#if defined(__arm64__)
	return __elf_lazy_FcFileIsDir;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFileIsDir");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFileScan = { 0, "FcFileScan" };
extern void __elf_lazy_FcFileScan(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFileScan\n___elf_lazy_FcFileScan:\n\tadrp x16, ___elf_lazy_symbol_FcFileScan@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFileScan@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFileScan = { 0, "FcFileScan" };
__asm__(".text\n.align 2\n.globl _FcFileScan\n_FcFileScan:\n\tmflr r0\n\tbcl 20, 31, LFcFileScan$pb\nLFcFileScan$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFileScan-LFcFileScan$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFileScan-LFcFileScan$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFileScan() {
	__asm__(".symbol_resolver _FcFileScan");
#if defined(__arm64__)
	return __elf_lazy_FcFileScan;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFileScan");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFini = { 0, "FcFini" };
extern void __elf_lazy_FcFini(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFini\n___elf_lazy_FcFini:\n\tadrp x16, ___elf_lazy_symbol_FcFini@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFini@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFini = { 0, "FcFini" };
__asm__(".text\n.align 2\n.globl _FcFini\n_FcFini:\n\tmflr r0\n\tbcl 20, 31, LFcFini$pb\nLFcFini$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFini-LFcFini$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFini-LFcFini$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFini() {
	__asm__(".symbol_resolver _FcFini");
#if defined(__arm64__)
	return __elf_lazy_FcFini;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFini");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontList = { 0, "FcFontList" };
extern void __elf_lazy_FcFontList(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFontList\n___elf_lazy_FcFontList:\n\tadrp x16, ___elf_lazy_symbol_FcFontList@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFontList@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontList = { 0, "FcFontList" };
__asm__(".text\n.align 2\n.globl _FcFontList\n_FcFontList:\n\tmflr r0\n\tbcl 20, 31, LFcFontList$pb\nLFcFontList$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFontList-LFcFontList$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFontList-LFcFontList$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFontList() {
	__asm__(".symbol_resolver _FcFontList");
#if defined(__arm64__)
	return __elf_lazy_FcFontList;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFontList");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontMatch = { 0, "FcFontMatch" };
extern void __elf_lazy_FcFontMatch(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFontMatch\n___elf_lazy_FcFontMatch:\n\tadrp x16, ___elf_lazy_symbol_FcFontMatch@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFontMatch@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontMatch = { 0, "FcFontMatch" };
__asm__(".text\n.align 2\n.globl _FcFontMatch\n_FcFontMatch:\n\tmflr r0\n\tbcl 20, 31, LFcFontMatch$pb\nLFcFontMatch$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFontMatch-LFcFontMatch$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFontMatch-LFcFontMatch$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFontMatch() {
	__asm__(".symbol_resolver _FcFontMatch");
#if defined(__arm64__)
	return __elf_lazy_FcFontMatch;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFontMatch");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontRenderPrepare = { 0, "FcFontRenderPrepare" };
extern void __elf_lazy_FcFontRenderPrepare(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFontRenderPrepare\n___elf_lazy_FcFontRenderPrepare:\n\tadrp x16, ___elf_lazy_symbol_FcFontRenderPrepare@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFontRenderPrepare@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontRenderPrepare = { 0, "FcFontRenderPrepare" };
__asm__(".text\n.align 2\n.globl _FcFontRenderPrepare\n_FcFontRenderPrepare:\n\tmflr r0\n\tbcl 20, 31, LFcFontRenderPrepare$pb\nLFcFontRenderPrepare$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFontRenderPrepare-LFcFontRenderPrepare$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFontRenderPrepare-LFcFontRenderPrepare$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFontRenderPrepare() {
	__asm__(".symbol_resolver _FcFontRenderPrepare");
#if defined(__arm64__)
	return __elf_lazy_FcFontRenderPrepare;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFontRenderPrepare");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetAdd = { 0, "FcFontSetAdd" };
extern void __elf_lazy_FcFontSetAdd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFontSetAdd\n___elf_lazy_FcFontSetAdd:\n\tadrp x16, ___elf_lazy_symbol_FcFontSetAdd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFontSetAdd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetAdd = { 0, "FcFontSetAdd" };
__asm__(".text\n.align 2\n.globl _FcFontSetAdd\n_FcFontSetAdd:\n\tmflr r0\n\tbcl 20, 31, LFcFontSetAdd$pb\nLFcFontSetAdd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFontSetAdd-LFcFontSetAdd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFontSetAdd-LFcFontSetAdd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFontSetAdd() {
	__asm__(".symbol_resolver _FcFontSetAdd");
#if defined(__arm64__)
	return __elf_lazy_FcFontSetAdd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFontSetAdd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetCreate = { 0, "FcFontSetCreate" };
extern void __elf_lazy_FcFontSetCreate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFontSetCreate\n___elf_lazy_FcFontSetCreate:\n\tadrp x16, ___elf_lazy_symbol_FcFontSetCreate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFontSetCreate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetCreate = { 0, "FcFontSetCreate" };
__asm__(".text\n.align 2\n.globl _FcFontSetCreate\n_FcFontSetCreate:\n\tmflr r0\n\tbcl 20, 31, LFcFontSetCreate$pb\nLFcFontSetCreate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFontSetCreate-LFcFontSetCreate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFontSetCreate-LFcFontSetCreate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFontSetCreate() {
	__asm__(".symbol_resolver _FcFontSetCreate");
#if defined(__arm64__)
	return __elf_lazy_FcFontSetCreate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFontSetCreate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetDestroy = { 0, "FcFontSetDestroy" };
extern void __elf_lazy_FcFontSetDestroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFontSetDestroy\n___elf_lazy_FcFontSetDestroy:\n\tadrp x16, ___elf_lazy_symbol_FcFontSetDestroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFontSetDestroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetDestroy = { 0, "FcFontSetDestroy" };
__asm__(".text\n.align 2\n.globl _FcFontSetDestroy\n_FcFontSetDestroy:\n\tmflr r0\n\tbcl 20, 31, LFcFontSetDestroy$pb\nLFcFontSetDestroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFontSetDestroy-LFcFontSetDestroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFontSetDestroy-LFcFontSetDestroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFontSetDestroy() {
	__asm__(".symbol_resolver _FcFontSetDestroy");
#if defined(__arm64__)
	return __elf_lazy_FcFontSetDestroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFontSetDestroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetList = { 0, "FcFontSetList" };
extern void __elf_lazy_FcFontSetList(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFontSetList\n___elf_lazy_FcFontSetList:\n\tadrp x16, ___elf_lazy_symbol_FcFontSetList@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFontSetList@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetList = { 0, "FcFontSetList" };
__asm__(".text\n.align 2\n.globl _FcFontSetList\n_FcFontSetList:\n\tmflr r0\n\tbcl 20, 31, LFcFontSetList$pb\nLFcFontSetList$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFontSetList-LFcFontSetList$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFontSetList-LFcFontSetList$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFontSetList() {
	__asm__(".symbol_resolver _FcFontSetList");
#if defined(__arm64__)
	return __elf_lazy_FcFontSetList;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFontSetList");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetMatch = { 0, "FcFontSetMatch" };
extern void __elf_lazy_FcFontSetMatch(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFontSetMatch\n___elf_lazy_FcFontSetMatch:\n\tadrp x16, ___elf_lazy_symbol_FcFontSetMatch@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFontSetMatch@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetMatch = { 0, "FcFontSetMatch" };
__asm__(".text\n.align 2\n.globl _FcFontSetMatch\n_FcFontSetMatch:\n\tmflr r0\n\tbcl 20, 31, LFcFontSetMatch$pb\nLFcFontSetMatch$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFontSetMatch-LFcFontSetMatch$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFontSetMatch-LFcFontSetMatch$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFontSetMatch() {
	__asm__(".symbol_resolver _FcFontSetMatch");
#if defined(__arm64__)
	return __elf_lazy_FcFontSetMatch;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFontSetMatch");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetPrint = { 0, "FcFontSetPrint" };
extern void __elf_lazy_FcFontSetPrint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFontSetPrint\n___elf_lazy_FcFontSetPrint:\n\tadrp x16, ___elf_lazy_symbol_FcFontSetPrint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFontSetPrint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetPrint = { 0, "FcFontSetPrint" };
__asm__(".text\n.align 2\n.globl _FcFontSetPrint\n_FcFontSetPrint:\n\tmflr r0\n\tbcl 20, 31, LFcFontSetPrint$pb\nLFcFontSetPrint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFontSetPrint-LFcFontSetPrint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFontSetPrint-LFcFontSetPrint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFontSetPrint() {
	__asm__(".symbol_resolver _FcFontSetPrint");
#if defined(__arm64__)
	return __elf_lazy_FcFontSetPrint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFontSetPrint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetSort = { 0, "FcFontSetSort" };
extern void __elf_lazy_FcFontSetSort(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFontSetSort\n___elf_lazy_FcFontSetSort:\n\tadrp x16, ___elf_lazy_symbol_FcFontSetSort@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFontSetSort@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetSort = { 0, "FcFontSetSort" };
__asm__(".text\n.align 2\n.globl _FcFontSetSort\n_FcFontSetSort:\n\tmflr r0\n\tbcl 20, 31, LFcFontSetSort$pb\nLFcFontSetSort$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFontSetSort-LFcFontSetSort$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFontSetSort-LFcFontSetSort$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFontSetSort() {
	__asm__(".symbol_resolver _FcFontSetSort");
#if defined(__arm64__)
	return __elf_lazy_FcFontSetSort;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFontSetSort");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetSortDestroy = { 0, "FcFontSetSortDestroy" };
extern void __elf_lazy_FcFontSetSortDestroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFontSetSortDestroy\n___elf_lazy_FcFontSetSortDestroy:\n\tadrp x16, ___elf_lazy_symbol_FcFontSetSortDestroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFontSetSortDestroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSetSortDestroy = { 0, "FcFontSetSortDestroy" };
__asm__(".text\n.align 2\n.globl _FcFontSetSortDestroy\n_FcFontSetSortDestroy:\n\tmflr r0\n\tbcl 20, 31, LFcFontSetSortDestroy$pb\nLFcFontSetSortDestroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFontSetSortDestroy-LFcFontSetSortDestroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFontSetSortDestroy-LFcFontSetSortDestroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFontSetSortDestroy() {
	__asm__(".symbol_resolver _FcFontSetSortDestroy");
#if defined(__arm64__)
	return __elf_lazy_FcFontSetSortDestroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFontSetSortDestroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSort = { 0, "FcFontSort" };
extern void __elf_lazy_FcFontSort(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFontSort\n___elf_lazy_FcFontSort:\n\tadrp x16, ___elf_lazy_symbol_FcFontSort@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFontSort@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFontSort = { 0, "FcFontSort" };
__asm__(".text\n.align 2\n.globl _FcFontSort\n_FcFontSort:\n\tmflr r0\n\tbcl 20, 31, LFcFontSort$pb\nLFcFontSort$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFontSort-LFcFontSort$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFontSort-LFcFontSort$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFontSort() {
	__asm__(".symbol_resolver _FcFontSort");
#if defined(__arm64__)
	return __elf_lazy_FcFontSort;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFontSort");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFreeTypeCharIndex = { 0, "FcFreeTypeCharIndex" };
extern void __elf_lazy_FcFreeTypeCharIndex(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFreeTypeCharIndex\n___elf_lazy_FcFreeTypeCharIndex:\n\tadrp x16, ___elf_lazy_symbol_FcFreeTypeCharIndex@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFreeTypeCharIndex@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFreeTypeCharIndex = { 0, "FcFreeTypeCharIndex" };
__asm__(".text\n.align 2\n.globl _FcFreeTypeCharIndex\n_FcFreeTypeCharIndex:\n\tmflr r0\n\tbcl 20, 31, LFcFreeTypeCharIndex$pb\nLFcFreeTypeCharIndex$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFreeTypeCharIndex-LFcFreeTypeCharIndex$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFreeTypeCharIndex-LFcFreeTypeCharIndex$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFreeTypeCharIndex() {
	__asm__(".symbol_resolver _FcFreeTypeCharIndex");
#if defined(__arm64__)
	return __elf_lazy_FcFreeTypeCharIndex;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFreeTypeCharIndex");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFreeTypeCharSet = { 0, "FcFreeTypeCharSet" };
extern void __elf_lazy_FcFreeTypeCharSet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFreeTypeCharSet\n___elf_lazy_FcFreeTypeCharSet:\n\tadrp x16, ___elf_lazy_symbol_FcFreeTypeCharSet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFreeTypeCharSet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFreeTypeCharSet = { 0, "FcFreeTypeCharSet" };
__asm__(".text\n.align 2\n.globl _FcFreeTypeCharSet\n_FcFreeTypeCharSet:\n\tmflr r0\n\tbcl 20, 31, LFcFreeTypeCharSet$pb\nLFcFreeTypeCharSet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFreeTypeCharSet-LFcFreeTypeCharSet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFreeTypeCharSet-LFcFreeTypeCharSet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFreeTypeCharSet() {
	__asm__(".symbol_resolver _FcFreeTypeCharSet");
#if defined(__arm64__)
	return __elf_lazy_FcFreeTypeCharSet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFreeTypeCharSet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFreeTypeCharSetAndSpacing = { 0, "FcFreeTypeCharSetAndSpacing" };
extern void __elf_lazy_FcFreeTypeCharSetAndSpacing(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFreeTypeCharSetAndSpacing\n___elf_lazy_FcFreeTypeCharSetAndSpacing:\n\tadrp x16, ___elf_lazy_symbol_FcFreeTypeCharSetAndSpacing@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFreeTypeCharSetAndSpacing@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFreeTypeCharSetAndSpacing = { 0, "FcFreeTypeCharSetAndSpacing" };
__asm__(".text\n.align 2\n.globl _FcFreeTypeCharSetAndSpacing\n_FcFreeTypeCharSetAndSpacing:\n\tmflr r0\n\tbcl 20, 31, LFcFreeTypeCharSetAndSpacing$pb\nLFcFreeTypeCharSetAndSpacing$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFreeTypeCharSetAndSpacing-LFcFreeTypeCharSetAndSpacing$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFreeTypeCharSetAndSpacing-LFcFreeTypeCharSetAndSpacing$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFreeTypeCharSetAndSpacing() {
	__asm__(".symbol_resolver _FcFreeTypeCharSetAndSpacing");
#if defined(__arm64__)
	return __elf_lazy_FcFreeTypeCharSetAndSpacing;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFreeTypeCharSetAndSpacing");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFreeTypeQuery = { 0, "FcFreeTypeQuery" };
extern void __elf_lazy_FcFreeTypeQuery(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFreeTypeQuery\n___elf_lazy_FcFreeTypeQuery:\n\tadrp x16, ___elf_lazy_symbol_FcFreeTypeQuery@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFreeTypeQuery@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFreeTypeQuery = { 0, "FcFreeTypeQuery" };
__asm__(".text\n.align 2\n.globl _FcFreeTypeQuery\n_FcFreeTypeQuery:\n\tmflr r0\n\tbcl 20, 31, LFcFreeTypeQuery$pb\nLFcFreeTypeQuery$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFreeTypeQuery-LFcFreeTypeQuery$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFreeTypeQuery-LFcFreeTypeQuery$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFreeTypeQuery() {
	__asm__(".symbol_resolver _FcFreeTypeQuery");
#if defined(__arm64__)
	return __elf_lazy_FcFreeTypeQuery;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFreeTypeQuery");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFreeTypeQueryAll = { 0, "FcFreeTypeQueryAll" };
extern void __elf_lazy_FcFreeTypeQueryAll(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFreeTypeQueryAll\n___elf_lazy_FcFreeTypeQueryAll:\n\tadrp x16, ___elf_lazy_symbol_FcFreeTypeQueryAll@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFreeTypeQueryAll@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFreeTypeQueryAll = { 0, "FcFreeTypeQueryAll" };
__asm__(".text\n.align 2\n.globl _FcFreeTypeQueryAll\n_FcFreeTypeQueryAll:\n\tmflr r0\n\tbcl 20, 31, LFcFreeTypeQueryAll$pb\nLFcFreeTypeQueryAll$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFreeTypeQueryAll-LFcFreeTypeQueryAll$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFreeTypeQueryAll-LFcFreeTypeQueryAll$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFreeTypeQueryAll() {
	__asm__(".symbol_resolver _FcFreeTypeQueryAll");
#if defined(__arm64__)
	return __elf_lazy_FcFreeTypeQueryAll;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFreeTypeQueryAll");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFreeTypeQueryFace = { 0, "FcFreeTypeQueryFace" };
extern void __elf_lazy_FcFreeTypeQueryFace(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcFreeTypeQueryFace\n___elf_lazy_FcFreeTypeQueryFace:\n\tadrp x16, ___elf_lazy_symbol_FcFreeTypeQueryFace@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcFreeTypeQueryFace@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcFreeTypeQueryFace = { 0, "FcFreeTypeQueryFace" };
__asm__(".text\n.align 2\n.globl _FcFreeTypeQueryFace\n_FcFreeTypeQueryFace:\n\tmflr r0\n\tbcl 20, 31, LFcFreeTypeQueryFace$pb\nLFcFreeTypeQueryFace$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcFreeTypeQueryFace-LFcFreeTypeQueryFace$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcFreeTypeQueryFace-LFcFreeTypeQueryFace$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcFreeTypeQueryFace() {
	__asm__(".symbol_resolver _FcFreeTypeQueryFace");
#if defined(__arm64__)
	return __elf_lazy_FcFreeTypeQueryFace;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcFreeTypeQueryFace");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcGetDefaultLangs = { 0, "FcGetDefaultLangs" };
extern void __elf_lazy_FcGetDefaultLangs(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcGetDefaultLangs\n___elf_lazy_FcGetDefaultLangs:\n\tadrp x16, ___elf_lazy_symbol_FcGetDefaultLangs@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcGetDefaultLangs@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcGetDefaultLangs = { 0, "FcGetDefaultLangs" };
__asm__(".text\n.align 2\n.globl _FcGetDefaultLangs\n_FcGetDefaultLangs:\n\tmflr r0\n\tbcl 20, 31, LFcGetDefaultLangs$pb\nLFcGetDefaultLangs$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcGetDefaultLangs-LFcGetDefaultLangs$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcGetDefaultLangs-LFcGetDefaultLangs$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcGetDefaultLangs() {
	__asm__(".symbol_resolver _FcGetDefaultLangs");
#if defined(__arm64__)
	return __elf_lazy_FcGetDefaultLangs;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcGetDefaultLangs");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcGetLangs = { 0, "FcGetLangs" };
extern void __elf_lazy_FcGetLangs(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcGetLangs\n___elf_lazy_FcGetLangs:\n\tadrp x16, ___elf_lazy_symbol_FcGetLangs@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcGetLangs@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcGetLangs = { 0, "FcGetLangs" };
__asm__(".text\n.align 2\n.globl _FcGetLangs\n_FcGetLangs:\n\tmflr r0\n\tbcl 20, 31, LFcGetLangs$pb\nLFcGetLangs$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcGetLangs-LFcGetLangs$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcGetLangs-LFcGetLangs$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcGetLangs() {
	__asm__(".symbol_resolver _FcGetLangs");
#if defined(__arm64__)
	return __elf_lazy_FcGetLangs;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcGetLangs");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcGetVersion = { 0, "FcGetVersion" };
extern void __elf_lazy_FcGetVersion(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcGetVersion\n___elf_lazy_FcGetVersion:\n\tadrp x16, ___elf_lazy_symbol_FcGetVersion@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcGetVersion@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcGetVersion = { 0, "FcGetVersion" };
__asm__(".text\n.align 2\n.globl _FcGetVersion\n_FcGetVersion:\n\tmflr r0\n\tbcl 20, 31, LFcGetVersion$pb\nLFcGetVersion$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcGetVersion-LFcGetVersion$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcGetVersion-LFcGetVersion$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcGetVersion() {
	__asm__(".symbol_resolver _FcGetVersion");
#if defined(__arm64__)
	return __elf_lazy_FcGetVersion;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcGetVersion");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcInit = { 0, "FcInit" };
extern void __elf_lazy_FcInit(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcInit\n___elf_lazy_FcInit:\n\tadrp x16, ___elf_lazy_symbol_FcInit@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcInit@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcInit = { 0, "FcInit" };
__asm__(".text\n.align 2\n.globl _FcInit\n_FcInit:\n\tmflr r0\n\tbcl 20, 31, LFcInit$pb\nLFcInit$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcInit-LFcInit$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcInit-LFcInit$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcInit() {
	__asm__(".symbol_resolver _FcInit");
#if defined(__arm64__)
	return __elf_lazy_FcInit;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcInit");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcInitBringUptoDate = { 0, "FcInitBringUptoDate" };
extern void __elf_lazy_FcInitBringUptoDate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcInitBringUptoDate\n___elf_lazy_FcInitBringUptoDate:\n\tadrp x16, ___elf_lazy_symbol_FcInitBringUptoDate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcInitBringUptoDate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcInitBringUptoDate = { 0, "FcInitBringUptoDate" };
__asm__(".text\n.align 2\n.globl _FcInitBringUptoDate\n_FcInitBringUptoDate:\n\tmflr r0\n\tbcl 20, 31, LFcInitBringUptoDate$pb\nLFcInitBringUptoDate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcInitBringUptoDate-LFcInitBringUptoDate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcInitBringUptoDate-LFcInitBringUptoDate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcInitBringUptoDate() {
	__asm__(".symbol_resolver _FcInitBringUptoDate");
#if defined(__arm64__)
	return __elf_lazy_FcInitBringUptoDate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcInitBringUptoDate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcInitLoadConfig = { 0, "FcInitLoadConfig" };
extern void __elf_lazy_FcInitLoadConfig(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcInitLoadConfig\n___elf_lazy_FcInitLoadConfig:\n\tadrp x16, ___elf_lazy_symbol_FcInitLoadConfig@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcInitLoadConfig@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcInitLoadConfig = { 0, "FcInitLoadConfig" };
__asm__(".text\n.align 2\n.globl _FcInitLoadConfig\n_FcInitLoadConfig:\n\tmflr r0\n\tbcl 20, 31, LFcInitLoadConfig$pb\nLFcInitLoadConfig$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcInitLoadConfig-LFcInitLoadConfig$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcInitLoadConfig-LFcInitLoadConfig$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcInitLoadConfig() {
	__asm__(".symbol_resolver _FcInitLoadConfig");
#if defined(__arm64__)
	return __elf_lazy_FcInitLoadConfig;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcInitLoadConfig");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcInitLoadConfigAndFonts = { 0, "FcInitLoadConfigAndFonts" };
extern void __elf_lazy_FcInitLoadConfigAndFonts(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcInitLoadConfigAndFonts\n___elf_lazy_FcInitLoadConfigAndFonts:\n\tadrp x16, ___elf_lazy_symbol_FcInitLoadConfigAndFonts@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcInitLoadConfigAndFonts@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcInitLoadConfigAndFonts = { 0, "FcInitLoadConfigAndFonts" };
__asm__(".text\n.align 2\n.globl _FcInitLoadConfigAndFonts\n_FcInitLoadConfigAndFonts:\n\tmflr r0\n\tbcl 20, 31, LFcInitLoadConfigAndFonts$pb\nLFcInitLoadConfigAndFonts$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcInitLoadConfigAndFonts-LFcInitLoadConfigAndFonts$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcInitLoadConfigAndFonts-LFcInitLoadConfigAndFonts$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcInitLoadConfigAndFonts() {
	__asm__(".symbol_resolver _FcInitLoadConfigAndFonts");
#if defined(__arm64__)
	return __elf_lazy_FcInitLoadConfigAndFonts;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcInitLoadConfigAndFonts");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcInitReinitialize = { 0, "FcInitReinitialize" };
extern void __elf_lazy_FcInitReinitialize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcInitReinitialize\n___elf_lazy_FcInitReinitialize:\n\tadrp x16, ___elf_lazy_symbol_FcInitReinitialize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcInitReinitialize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcInitReinitialize = { 0, "FcInitReinitialize" };
__asm__(".text\n.align 2\n.globl _FcInitReinitialize\n_FcInitReinitialize:\n\tmflr r0\n\tbcl 20, 31, LFcInitReinitialize$pb\nLFcInitReinitialize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcInitReinitialize-LFcInitReinitialize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcInitReinitialize-LFcInitReinitialize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcInitReinitialize() {
	__asm__(".symbol_resolver _FcInitReinitialize");
#if defined(__arm64__)
	return __elf_lazy_FcInitReinitialize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcInitReinitialize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangGetCharSet = { 0, "FcLangGetCharSet" };
extern void __elf_lazy_FcLangGetCharSet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcLangGetCharSet\n___elf_lazy_FcLangGetCharSet:\n\tadrp x16, ___elf_lazy_symbol_FcLangGetCharSet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcLangGetCharSet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangGetCharSet = { 0, "FcLangGetCharSet" };
__asm__(".text\n.align 2\n.globl _FcLangGetCharSet\n_FcLangGetCharSet:\n\tmflr r0\n\tbcl 20, 31, LFcLangGetCharSet$pb\nLFcLangGetCharSet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcLangGetCharSet-LFcLangGetCharSet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcLangGetCharSet-LFcLangGetCharSet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcLangGetCharSet() {
	__asm__(".symbol_resolver _FcLangGetCharSet");
#if defined(__arm64__)
	return __elf_lazy_FcLangGetCharSet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcLangGetCharSet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangNormalize = { 0, "FcLangNormalize" };
extern void __elf_lazy_FcLangNormalize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcLangNormalize\n___elf_lazy_FcLangNormalize:\n\tadrp x16, ___elf_lazy_symbol_FcLangNormalize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcLangNormalize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangNormalize = { 0, "FcLangNormalize" };
__asm__(".text\n.align 2\n.globl _FcLangNormalize\n_FcLangNormalize:\n\tmflr r0\n\tbcl 20, 31, LFcLangNormalize$pb\nLFcLangNormalize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcLangNormalize-LFcLangNormalize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcLangNormalize-LFcLangNormalize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcLangNormalize() {
	__asm__(".symbol_resolver _FcLangNormalize");
#if defined(__arm64__)
	return __elf_lazy_FcLangNormalize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcLangNormalize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetAdd = { 0, "FcLangSetAdd" };
extern void __elf_lazy_FcLangSetAdd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcLangSetAdd\n___elf_lazy_FcLangSetAdd:\n\tadrp x16, ___elf_lazy_symbol_FcLangSetAdd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcLangSetAdd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetAdd = { 0, "FcLangSetAdd" };
__asm__(".text\n.align 2\n.globl _FcLangSetAdd\n_FcLangSetAdd:\n\tmflr r0\n\tbcl 20, 31, LFcLangSetAdd$pb\nLFcLangSetAdd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcLangSetAdd-LFcLangSetAdd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcLangSetAdd-LFcLangSetAdd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcLangSetAdd() {
	__asm__(".symbol_resolver _FcLangSetAdd");
#if defined(__arm64__)
	return __elf_lazy_FcLangSetAdd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcLangSetAdd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetCompare = { 0, "FcLangSetCompare" };
extern void __elf_lazy_FcLangSetCompare(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcLangSetCompare\n___elf_lazy_FcLangSetCompare:\n\tadrp x16, ___elf_lazy_symbol_FcLangSetCompare@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcLangSetCompare@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetCompare = { 0, "FcLangSetCompare" };
__asm__(".text\n.align 2\n.globl _FcLangSetCompare\n_FcLangSetCompare:\n\tmflr r0\n\tbcl 20, 31, LFcLangSetCompare$pb\nLFcLangSetCompare$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcLangSetCompare-LFcLangSetCompare$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcLangSetCompare-LFcLangSetCompare$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcLangSetCompare() {
	__asm__(".symbol_resolver _FcLangSetCompare");
#if defined(__arm64__)
	return __elf_lazy_FcLangSetCompare;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcLangSetCompare");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetContains = { 0, "FcLangSetContains" };
extern void __elf_lazy_FcLangSetContains(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcLangSetContains\n___elf_lazy_FcLangSetContains:\n\tadrp x16, ___elf_lazy_symbol_FcLangSetContains@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcLangSetContains@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetContains = { 0, "FcLangSetContains" };
__asm__(".text\n.align 2\n.globl _FcLangSetContains\n_FcLangSetContains:\n\tmflr r0\n\tbcl 20, 31, LFcLangSetContains$pb\nLFcLangSetContains$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcLangSetContains-LFcLangSetContains$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcLangSetContains-LFcLangSetContains$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcLangSetContains() {
	__asm__(".symbol_resolver _FcLangSetContains");
#if defined(__arm64__)
	return __elf_lazy_FcLangSetContains;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcLangSetContains");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetCopy = { 0, "FcLangSetCopy" };
extern void __elf_lazy_FcLangSetCopy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcLangSetCopy\n___elf_lazy_FcLangSetCopy:\n\tadrp x16, ___elf_lazy_symbol_FcLangSetCopy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcLangSetCopy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetCopy = { 0, "FcLangSetCopy" };
__asm__(".text\n.align 2\n.globl _FcLangSetCopy\n_FcLangSetCopy:\n\tmflr r0\n\tbcl 20, 31, LFcLangSetCopy$pb\nLFcLangSetCopy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcLangSetCopy-LFcLangSetCopy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcLangSetCopy-LFcLangSetCopy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcLangSetCopy() {
	__asm__(".symbol_resolver _FcLangSetCopy");
#if defined(__arm64__)
	return __elf_lazy_FcLangSetCopy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcLangSetCopy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetCreate = { 0, "FcLangSetCreate" };
extern void __elf_lazy_FcLangSetCreate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcLangSetCreate\n___elf_lazy_FcLangSetCreate:\n\tadrp x16, ___elf_lazy_symbol_FcLangSetCreate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcLangSetCreate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetCreate = { 0, "FcLangSetCreate" };
__asm__(".text\n.align 2\n.globl _FcLangSetCreate\n_FcLangSetCreate:\n\tmflr r0\n\tbcl 20, 31, LFcLangSetCreate$pb\nLFcLangSetCreate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcLangSetCreate-LFcLangSetCreate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcLangSetCreate-LFcLangSetCreate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcLangSetCreate() {
	__asm__(".symbol_resolver _FcLangSetCreate");
#if defined(__arm64__)
	return __elf_lazy_FcLangSetCreate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcLangSetCreate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetDel = { 0, "FcLangSetDel" };
extern void __elf_lazy_FcLangSetDel(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcLangSetDel\n___elf_lazy_FcLangSetDel:\n\tadrp x16, ___elf_lazy_symbol_FcLangSetDel@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcLangSetDel@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetDel = { 0, "FcLangSetDel" };
__asm__(".text\n.align 2\n.globl _FcLangSetDel\n_FcLangSetDel:\n\tmflr r0\n\tbcl 20, 31, LFcLangSetDel$pb\nLFcLangSetDel$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcLangSetDel-LFcLangSetDel$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcLangSetDel-LFcLangSetDel$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcLangSetDel() {
	__asm__(".symbol_resolver _FcLangSetDel");
#if defined(__arm64__)
	return __elf_lazy_FcLangSetDel;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcLangSetDel");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetDestroy = { 0, "FcLangSetDestroy" };
extern void __elf_lazy_FcLangSetDestroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcLangSetDestroy\n___elf_lazy_FcLangSetDestroy:\n\tadrp x16, ___elf_lazy_symbol_FcLangSetDestroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcLangSetDestroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetDestroy = { 0, "FcLangSetDestroy" };
__asm__(".text\n.align 2\n.globl _FcLangSetDestroy\n_FcLangSetDestroy:\n\tmflr r0\n\tbcl 20, 31, LFcLangSetDestroy$pb\nLFcLangSetDestroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcLangSetDestroy-LFcLangSetDestroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcLangSetDestroy-LFcLangSetDestroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcLangSetDestroy() {
	__asm__(".symbol_resolver _FcLangSetDestroy");
#if defined(__arm64__)
	return __elf_lazy_FcLangSetDestroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcLangSetDestroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetEqual = { 0, "FcLangSetEqual" };
extern void __elf_lazy_FcLangSetEqual(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcLangSetEqual\n___elf_lazy_FcLangSetEqual:\n\tadrp x16, ___elf_lazy_symbol_FcLangSetEqual@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcLangSetEqual@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetEqual = { 0, "FcLangSetEqual" };
__asm__(".text\n.align 2\n.globl _FcLangSetEqual\n_FcLangSetEqual:\n\tmflr r0\n\tbcl 20, 31, LFcLangSetEqual$pb\nLFcLangSetEqual$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcLangSetEqual-LFcLangSetEqual$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcLangSetEqual-LFcLangSetEqual$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcLangSetEqual() {
	__asm__(".symbol_resolver _FcLangSetEqual");
#if defined(__arm64__)
	return __elf_lazy_FcLangSetEqual;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcLangSetEqual");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetGetLangs = { 0, "FcLangSetGetLangs" };
extern void __elf_lazy_FcLangSetGetLangs(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcLangSetGetLangs\n___elf_lazy_FcLangSetGetLangs:\n\tadrp x16, ___elf_lazy_symbol_FcLangSetGetLangs@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcLangSetGetLangs@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetGetLangs = { 0, "FcLangSetGetLangs" };
__asm__(".text\n.align 2\n.globl _FcLangSetGetLangs\n_FcLangSetGetLangs:\n\tmflr r0\n\tbcl 20, 31, LFcLangSetGetLangs$pb\nLFcLangSetGetLangs$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcLangSetGetLangs-LFcLangSetGetLangs$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcLangSetGetLangs-LFcLangSetGetLangs$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcLangSetGetLangs() {
	__asm__(".symbol_resolver _FcLangSetGetLangs");
#if defined(__arm64__)
	return __elf_lazy_FcLangSetGetLangs;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcLangSetGetLangs");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetHasLang = { 0, "FcLangSetHasLang" };
extern void __elf_lazy_FcLangSetHasLang(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcLangSetHasLang\n___elf_lazy_FcLangSetHasLang:\n\tadrp x16, ___elf_lazy_symbol_FcLangSetHasLang@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcLangSetHasLang@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetHasLang = { 0, "FcLangSetHasLang" };
__asm__(".text\n.align 2\n.globl _FcLangSetHasLang\n_FcLangSetHasLang:\n\tmflr r0\n\tbcl 20, 31, LFcLangSetHasLang$pb\nLFcLangSetHasLang$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcLangSetHasLang-LFcLangSetHasLang$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcLangSetHasLang-LFcLangSetHasLang$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcLangSetHasLang() {
	__asm__(".symbol_resolver _FcLangSetHasLang");
#if defined(__arm64__)
	return __elf_lazy_FcLangSetHasLang;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcLangSetHasLang");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetHash = { 0, "FcLangSetHash" };
extern void __elf_lazy_FcLangSetHash(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcLangSetHash\n___elf_lazy_FcLangSetHash:\n\tadrp x16, ___elf_lazy_symbol_FcLangSetHash@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcLangSetHash@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetHash = { 0, "FcLangSetHash" };
__asm__(".text\n.align 2\n.globl _FcLangSetHash\n_FcLangSetHash:\n\tmflr r0\n\tbcl 20, 31, LFcLangSetHash$pb\nLFcLangSetHash$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcLangSetHash-LFcLangSetHash$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcLangSetHash-LFcLangSetHash$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcLangSetHash() {
	__asm__(".symbol_resolver _FcLangSetHash");
#if defined(__arm64__)
	return __elf_lazy_FcLangSetHash;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcLangSetHash");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetSubtract = { 0, "FcLangSetSubtract" };
extern void __elf_lazy_FcLangSetSubtract(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcLangSetSubtract\n___elf_lazy_FcLangSetSubtract:\n\tadrp x16, ___elf_lazy_symbol_FcLangSetSubtract@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcLangSetSubtract@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetSubtract = { 0, "FcLangSetSubtract" };
__asm__(".text\n.align 2\n.globl _FcLangSetSubtract\n_FcLangSetSubtract:\n\tmflr r0\n\tbcl 20, 31, LFcLangSetSubtract$pb\nLFcLangSetSubtract$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcLangSetSubtract-LFcLangSetSubtract$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcLangSetSubtract-LFcLangSetSubtract$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcLangSetSubtract() {
	__asm__(".symbol_resolver _FcLangSetSubtract");
#if defined(__arm64__)
	return __elf_lazy_FcLangSetSubtract;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcLangSetSubtract");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetUnion = { 0, "FcLangSetUnion" };
extern void __elf_lazy_FcLangSetUnion(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcLangSetUnion\n___elf_lazy_FcLangSetUnion:\n\tadrp x16, ___elf_lazy_symbol_FcLangSetUnion@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcLangSetUnion@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcLangSetUnion = { 0, "FcLangSetUnion" };
__asm__(".text\n.align 2\n.globl _FcLangSetUnion\n_FcLangSetUnion:\n\tmflr r0\n\tbcl 20, 31, LFcLangSetUnion$pb\nLFcLangSetUnion$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcLangSetUnion-LFcLangSetUnion$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcLangSetUnion-LFcLangSetUnion$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcLangSetUnion() {
	__asm__(".symbol_resolver _FcLangSetUnion");
#if defined(__arm64__)
	return __elf_lazy_FcLangSetUnion;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcLangSetUnion");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcMatrixCopy = { 0, "FcMatrixCopy" };
extern void __elf_lazy_FcMatrixCopy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcMatrixCopy\n___elf_lazy_FcMatrixCopy:\n\tadrp x16, ___elf_lazy_symbol_FcMatrixCopy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcMatrixCopy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcMatrixCopy = { 0, "FcMatrixCopy" };
__asm__(".text\n.align 2\n.globl _FcMatrixCopy\n_FcMatrixCopy:\n\tmflr r0\n\tbcl 20, 31, LFcMatrixCopy$pb\nLFcMatrixCopy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcMatrixCopy-LFcMatrixCopy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcMatrixCopy-LFcMatrixCopy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcMatrixCopy() {
	__asm__(".symbol_resolver _FcMatrixCopy");
#if defined(__arm64__)
	return __elf_lazy_FcMatrixCopy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcMatrixCopy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcMatrixEqual = { 0, "FcMatrixEqual" };
extern void __elf_lazy_FcMatrixEqual(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcMatrixEqual\n___elf_lazy_FcMatrixEqual:\n\tadrp x16, ___elf_lazy_symbol_FcMatrixEqual@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcMatrixEqual@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcMatrixEqual = { 0, "FcMatrixEqual" };
__asm__(".text\n.align 2\n.globl _FcMatrixEqual\n_FcMatrixEqual:\n\tmflr r0\n\tbcl 20, 31, LFcMatrixEqual$pb\nLFcMatrixEqual$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcMatrixEqual-LFcMatrixEqual$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcMatrixEqual-LFcMatrixEqual$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcMatrixEqual() {
	__asm__(".symbol_resolver _FcMatrixEqual");
#if defined(__arm64__)
	return __elf_lazy_FcMatrixEqual;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcMatrixEqual");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcMatrixMultiply = { 0, "FcMatrixMultiply" };
extern void __elf_lazy_FcMatrixMultiply(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcMatrixMultiply\n___elf_lazy_FcMatrixMultiply:\n\tadrp x16, ___elf_lazy_symbol_FcMatrixMultiply@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcMatrixMultiply@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcMatrixMultiply = { 0, "FcMatrixMultiply" };
__asm__(".text\n.align 2\n.globl _FcMatrixMultiply\n_FcMatrixMultiply:\n\tmflr r0\n\tbcl 20, 31, LFcMatrixMultiply$pb\nLFcMatrixMultiply$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcMatrixMultiply-LFcMatrixMultiply$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcMatrixMultiply-LFcMatrixMultiply$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcMatrixMultiply() {
	__asm__(".symbol_resolver _FcMatrixMultiply");
#if defined(__arm64__)
	return __elf_lazy_FcMatrixMultiply;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcMatrixMultiply");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcMatrixRotate = { 0, "FcMatrixRotate" };
extern void __elf_lazy_FcMatrixRotate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcMatrixRotate\n___elf_lazy_FcMatrixRotate:\n\tadrp x16, ___elf_lazy_symbol_FcMatrixRotate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcMatrixRotate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcMatrixRotate = { 0, "FcMatrixRotate" };
__asm__(".text\n.align 2\n.globl _FcMatrixRotate\n_FcMatrixRotate:\n\tmflr r0\n\tbcl 20, 31, LFcMatrixRotate$pb\nLFcMatrixRotate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcMatrixRotate-LFcMatrixRotate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcMatrixRotate-LFcMatrixRotate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcMatrixRotate() {
	__asm__(".symbol_resolver _FcMatrixRotate");
#if defined(__arm64__)
	return __elf_lazy_FcMatrixRotate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcMatrixRotate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcMatrixScale = { 0, "FcMatrixScale" };
extern void __elf_lazy_FcMatrixScale(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcMatrixScale\n___elf_lazy_FcMatrixScale:\n\tadrp x16, ___elf_lazy_symbol_FcMatrixScale@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcMatrixScale@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcMatrixScale = { 0, "FcMatrixScale" };
__asm__(".text\n.align 2\n.globl _FcMatrixScale\n_FcMatrixScale:\n\tmflr r0\n\tbcl 20, 31, LFcMatrixScale$pb\nLFcMatrixScale$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcMatrixScale-LFcMatrixScale$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcMatrixScale-LFcMatrixScale$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcMatrixScale() {
	__asm__(".symbol_resolver _FcMatrixScale");
#if defined(__arm64__)
	return __elf_lazy_FcMatrixScale;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcMatrixScale");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcMatrixShear = { 0, "FcMatrixShear" };
extern void __elf_lazy_FcMatrixShear(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcMatrixShear\n___elf_lazy_FcMatrixShear:\n\tadrp x16, ___elf_lazy_symbol_FcMatrixShear@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcMatrixShear@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcMatrixShear = { 0, "FcMatrixShear" };
__asm__(".text\n.align 2\n.globl _FcMatrixShear\n_FcMatrixShear:\n\tmflr r0\n\tbcl 20, 31, LFcMatrixShear$pb\nLFcMatrixShear$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcMatrixShear-LFcMatrixShear$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcMatrixShear-LFcMatrixShear$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcMatrixShear() {
	__asm__(".symbol_resolver _FcMatrixShear");
#if defined(__arm64__)
	return __elf_lazy_FcMatrixShear;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcMatrixShear");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameConstant = { 0, "FcNameConstant" };
extern void __elf_lazy_FcNameConstant(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcNameConstant\n___elf_lazy_FcNameConstant:\n\tadrp x16, ___elf_lazy_symbol_FcNameConstant@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcNameConstant@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameConstant = { 0, "FcNameConstant" };
__asm__(".text\n.align 2\n.globl _FcNameConstant\n_FcNameConstant:\n\tmflr r0\n\tbcl 20, 31, LFcNameConstant$pb\nLFcNameConstant$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcNameConstant-LFcNameConstant$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcNameConstant-LFcNameConstant$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcNameConstant() {
	__asm__(".symbol_resolver _FcNameConstant");
#if defined(__arm64__)
	return __elf_lazy_FcNameConstant;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcNameConstant");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameGetConstant = { 0, "FcNameGetConstant" };
extern void __elf_lazy_FcNameGetConstant(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcNameGetConstant\n___elf_lazy_FcNameGetConstant:\n\tadrp x16, ___elf_lazy_symbol_FcNameGetConstant@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcNameGetConstant@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameGetConstant = { 0, "FcNameGetConstant" };
__asm__(".text\n.align 2\n.globl _FcNameGetConstant\n_FcNameGetConstant:\n\tmflr r0\n\tbcl 20, 31, LFcNameGetConstant$pb\nLFcNameGetConstant$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcNameGetConstant-LFcNameGetConstant$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcNameGetConstant-LFcNameGetConstant$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcNameGetConstant() {
	__asm__(".symbol_resolver _FcNameGetConstant");
#if defined(__arm64__)
	return __elf_lazy_FcNameGetConstant;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcNameGetConstant");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameGetConstantFor = { 0, "FcNameGetConstantFor" };
extern void __elf_lazy_FcNameGetConstantFor(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcNameGetConstantFor\n___elf_lazy_FcNameGetConstantFor:\n\tadrp x16, ___elf_lazy_symbol_FcNameGetConstantFor@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcNameGetConstantFor@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameGetConstantFor = { 0, "FcNameGetConstantFor" };
__asm__(".text\n.align 2\n.globl _FcNameGetConstantFor\n_FcNameGetConstantFor:\n\tmflr r0\n\tbcl 20, 31, LFcNameGetConstantFor$pb\nLFcNameGetConstantFor$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcNameGetConstantFor-LFcNameGetConstantFor$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcNameGetConstantFor-LFcNameGetConstantFor$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcNameGetConstantFor() {
	__asm__(".symbol_resolver _FcNameGetConstantFor");
#if defined(__arm64__)
	return __elf_lazy_FcNameGetConstantFor;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcNameGetConstantFor");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameGetObjectType = { 0, "FcNameGetObjectType" };
extern void __elf_lazy_FcNameGetObjectType(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcNameGetObjectType\n___elf_lazy_FcNameGetObjectType:\n\tadrp x16, ___elf_lazy_symbol_FcNameGetObjectType@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcNameGetObjectType@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameGetObjectType = { 0, "FcNameGetObjectType" };
__asm__(".text\n.align 2\n.globl _FcNameGetObjectType\n_FcNameGetObjectType:\n\tmflr r0\n\tbcl 20, 31, LFcNameGetObjectType$pb\nLFcNameGetObjectType$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcNameGetObjectType-LFcNameGetObjectType$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcNameGetObjectType-LFcNameGetObjectType$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcNameGetObjectType() {
	__asm__(".symbol_resolver _FcNameGetObjectType");
#if defined(__arm64__)
	return __elf_lazy_FcNameGetObjectType;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcNameGetObjectType");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameParse = { 0, "FcNameParse" };
extern void __elf_lazy_FcNameParse(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcNameParse\n___elf_lazy_FcNameParse:\n\tadrp x16, ___elf_lazy_symbol_FcNameParse@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcNameParse@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameParse = { 0, "FcNameParse" };
__asm__(".text\n.align 2\n.globl _FcNameParse\n_FcNameParse:\n\tmflr r0\n\tbcl 20, 31, LFcNameParse$pb\nLFcNameParse$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcNameParse-LFcNameParse$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcNameParse-LFcNameParse$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcNameParse() {
	__asm__(".symbol_resolver _FcNameParse");
#if defined(__arm64__)
	return __elf_lazy_FcNameParse;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcNameParse");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameRegisterConstants = { 0, "FcNameRegisterConstants" };
extern void __elf_lazy_FcNameRegisterConstants(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcNameRegisterConstants\n___elf_lazy_FcNameRegisterConstants:\n\tadrp x16, ___elf_lazy_symbol_FcNameRegisterConstants@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcNameRegisterConstants@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameRegisterConstants = { 0, "FcNameRegisterConstants" };
__asm__(".text\n.align 2\n.globl _FcNameRegisterConstants\n_FcNameRegisterConstants:\n\tmflr r0\n\tbcl 20, 31, LFcNameRegisterConstants$pb\nLFcNameRegisterConstants$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcNameRegisterConstants-LFcNameRegisterConstants$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcNameRegisterConstants-LFcNameRegisterConstants$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcNameRegisterConstants() {
	__asm__(".symbol_resolver _FcNameRegisterConstants");
#if defined(__arm64__)
	return __elf_lazy_FcNameRegisterConstants;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcNameRegisterConstants");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameRegisterObjectTypes = { 0, "FcNameRegisterObjectTypes" };
extern void __elf_lazy_FcNameRegisterObjectTypes(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcNameRegisterObjectTypes\n___elf_lazy_FcNameRegisterObjectTypes:\n\tadrp x16, ___elf_lazy_symbol_FcNameRegisterObjectTypes@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcNameRegisterObjectTypes@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameRegisterObjectTypes = { 0, "FcNameRegisterObjectTypes" };
__asm__(".text\n.align 2\n.globl _FcNameRegisterObjectTypes\n_FcNameRegisterObjectTypes:\n\tmflr r0\n\tbcl 20, 31, LFcNameRegisterObjectTypes$pb\nLFcNameRegisterObjectTypes$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcNameRegisterObjectTypes-LFcNameRegisterObjectTypes$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcNameRegisterObjectTypes-LFcNameRegisterObjectTypes$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcNameRegisterObjectTypes() {
	__asm__(".symbol_resolver _FcNameRegisterObjectTypes");
#if defined(__arm64__)
	return __elf_lazy_FcNameRegisterObjectTypes;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcNameRegisterObjectTypes");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameUnparse = { 0, "FcNameUnparse" };
extern void __elf_lazy_FcNameUnparse(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcNameUnparse\n___elf_lazy_FcNameUnparse:\n\tadrp x16, ___elf_lazy_symbol_FcNameUnparse@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcNameUnparse@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameUnparse = { 0, "FcNameUnparse" };
__asm__(".text\n.align 2\n.globl _FcNameUnparse\n_FcNameUnparse:\n\tmflr r0\n\tbcl 20, 31, LFcNameUnparse$pb\nLFcNameUnparse$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcNameUnparse-LFcNameUnparse$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcNameUnparse-LFcNameUnparse$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcNameUnparse() {
	__asm__(".symbol_resolver _FcNameUnparse");
#if defined(__arm64__)
	return __elf_lazy_FcNameUnparse;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcNameUnparse");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameUnregisterConstants = { 0, "FcNameUnregisterConstants" };
extern void __elf_lazy_FcNameUnregisterConstants(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcNameUnregisterConstants\n___elf_lazy_FcNameUnregisterConstants:\n\tadrp x16, ___elf_lazy_symbol_FcNameUnregisterConstants@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcNameUnregisterConstants@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameUnregisterConstants = { 0, "FcNameUnregisterConstants" };
__asm__(".text\n.align 2\n.globl _FcNameUnregisterConstants\n_FcNameUnregisterConstants:\n\tmflr r0\n\tbcl 20, 31, LFcNameUnregisterConstants$pb\nLFcNameUnregisterConstants$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcNameUnregisterConstants-LFcNameUnregisterConstants$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcNameUnregisterConstants-LFcNameUnregisterConstants$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcNameUnregisterConstants() {
	__asm__(".symbol_resolver _FcNameUnregisterConstants");
#if defined(__arm64__)
	return __elf_lazy_FcNameUnregisterConstants;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcNameUnregisterConstants");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameUnregisterObjectTypes = { 0, "FcNameUnregisterObjectTypes" };
extern void __elf_lazy_FcNameUnregisterObjectTypes(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcNameUnregisterObjectTypes\n___elf_lazy_FcNameUnregisterObjectTypes:\n\tadrp x16, ___elf_lazy_symbol_FcNameUnregisterObjectTypes@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcNameUnregisterObjectTypes@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcNameUnregisterObjectTypes = { 0, "FcNameUnregisterObjectTypes" };
__asm__(".text\n.align 2\n.globl _FcNameUnregisterObjectTypes\n_FcNameUnregisterObjectTypes:\n\tmflr r0\n\tbcl 20, 31, LFcNameUnregisterObjectTypes$pb\nLFcNameUnregisterObjectTypes$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcNameUnregisterObjectTypes-LFcNameUnregisterObjectTypes$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcNameUnregisterObjectTypes-LFcNameUnregisterObjectTypes$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcNameUnregisterObjectTypes() {
	__asm__(".symbol_resolver _FcNameUnregisterObjectTypes");
#if defined(__arm64__)
	return __elf_lazy_FcNameUnregisterObjectTypes;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcNameUnregisterObjectTypes");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcObjectSetAdd = { 0, "FcObjectSetAdd" };
extern void __elf_lazy_FcObjectSetAdd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcObjectSetAdd\n___elf_lazy_FcObjectSetAdd:\n\tadrp x16, ___elf_lazy_symbol_FcObjectSetAdd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcObjectSetAdd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcObjectSetAdd = { 0, "FcObjectSetAdd" };
__asm__(".text\n.align 2\n.globl _FcObjectSetAdd\n_FcObjectSetAdd:\n\tmflr r0\n\tbcl 20, 31, LFcObjectSetAdd$pb\nLFcObjectSetAdd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcObjectSetAdd-LFcObjectSetAdd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcObjectSetAdd-LFcObjectSetAdd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcObjectSetAdd() {
	__asm__(".symbol_resolver _FcObjectSetAdd");
#if defined(__arm64__)
	return __elf_lazy_FcObjectSetAdd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcObjectSetAdd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcObjectSetBuild = { 0, "FcObjectSetBuild" };
extern void __elf_lazy_FcObjectSetBuild(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcObjectSetBuild\n___elf_lazy_FcObjectSetBuild:\n\tadrp x16, ___elf_lazy_symbol_FcObjectSetBuild@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcObjectSetBuild@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcObjectSetBuild = { 0, "FcObjectSetBuild" };
__asm__(".text\n.align 2\n.globl _FcObjectSetBuild\n_FcObjectSetBuild:\n\tmflr r0\n\tbcl 20, 31, LFcObjectSetBuild$pb\nLFcObjectSetBuild$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcObjectSetBuild-LFcObjectSetBuild$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcObjectSetBuild-LFcObjectSetBuild$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcObjectSetBuild() {
	__asm__(".symbol_resolver _FcObjectSetBuild");
#if defined(__arm64__)
	return __elf_lazy_FcObjectSetBuild;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcObjectSetBuild");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcObjectSetCreate = { 0, "FcObjectSetCreate" };
extern void __elf_lazy_FcObjectSetCreate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcObjectSetCreate\n___elf_lazy_FcObjectSetCreate:\n\tadrp x16, ___elf_lazy_symbol_FcObjectSetCreate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcObjectSetCreate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcObjectSetCreate = { 0, "FcObjectSetCreate" };
__asm__(".text\n.align 2\n.globl _FcObjectSetCreate\n_FcObjectSetCreate:\n\tmflr r0\n\tbcl 20, 31, LFcObjectSetCreate$pb\nLFcObjectSetCreate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcObjectSetCreate-LFcObjectSetCreate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcObjectSetCreate-LFcObjectSetCreate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcObjectSetCreate() {
	__asm__(".symbol_resolver _FcObjectSetCreate");
#if defined(__arm64__)
	return __elf_lazy_FcObjectSetCreate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcObjectSetCreate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcObjectSetDestroy = { 0, "FcObjectSetDestroy" };
extern void __elf_lazy_FcObjectSetDestroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcObjectSetDestroy\n___elf_lazy_FcObjectSetDestroy:\n\tadrp x16, ___elf_lazy_symbol_FcObjectSetDestroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcObjectSetDestroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcObjectSetDestroy = { 0, "FcObjectSetDestroy" };
__asm__(".text\n.align 2\n.globl _FcObjectSetDestroy\n_FcObjectSetDestroy:\n\tmflr r0\n\tbcl 20, 31, LFcObjectSetDestroy$pb\nLFcObjectSetDestroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcObjectSetDestroy-LFcObjectSetDestroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcObjectSetDestroy-LFcObjectSetDestroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcObjectSetDestroy() {
	__asm__(".symbol_resolver _FcObjectSetDestroy");
#if defined(__arm64__)
	return __elf_lazy_FcObjectSetDestroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcObjectSetDestroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcObjectSetVaBuild = { 0, "FcObjectSetVaBuild" };
extern void __elf_lazy_FcObjectSetVaBuild(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcObjectSetVaBuild\n___elf_lazy_FcObjectSetVaBuild:\n\tadrp x16, ___elf_lazy_symbol_FcObjectSetVaBuild@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcObjectSetVaBuild@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcObjectSetVaBuild = { 0, "FcObjectSetVaBuild" };
__asm__(".text\n.align 2\n.globl _FcObjectSetVaBuild\n_FcObjectSetVaBuild:\n\tmflr r0\n\tbcl 20, 31, LFcObjectSetVaBuild$pb\nLFcObjectSetVaBuild$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcObjectSetVaBuild-LFcObjectSetVaBuild$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcObjectSetVaBuild-LFcObjectSetVaBuild$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcObjectSetVaBuild() {
	__asm__(".symbol_resolver _FcObjectSetVaBuild");
#if defined(__arm64__)
	return __elf_lazy_FcObjectSetVaBuild;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcObjectSetVaBuild");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAdd = { 0, "FcPatternAdd" };
extern void __elf_lazy_FcPatternAdd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternAdd\n___elf_lazy_FcPatternAdd:\n\tadrp x16, ___elf_lazy_symbol_FcPatternAdd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternAdd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAdd = { 0, "FcPatternAdd" };
__asm__(".text\n.align 2\n.globl _FcPatternAdd\n_FcPatternAdd:\n\tmflr r0\n\tbcl 20, 31, LFcPatternAdd$pb\nLFcPatternAdd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternAdd-LFcPatternAdd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternAdd-LFcPatternAdd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternAdd() {
	__asm__(".symbol_resolver _FcPatternAdd");
#if defined(__arm64__)
	return __elf_lazy_FcPatternAdd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternAdd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddBool = { 0, "FcPatternAddBool" };
extern void __elf_lazy_FcPatternAddBool(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternAddBool\n___elf_lazy_FcPatternAddBool:\n\tadrp x16, ___elf_lazy_symbol_FcPatternAddBool@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternAddBool@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddBool = { 0, "FcPatternAddBool" };
__asm__(".text\n.align 2\n.globl _FcPatternAddBool\n_FcPatternAddBool:\n\tmflr r0\n\tbcl 20, 31, LFcPatternAddBool$pb\nLFcPatternAddBool$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternAddBool-LFcPatternAddBool$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternAddBool-LFcPatternAddBool$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternAddBool() {
	__asm__(".symbol_resolver _FcPatternAddBool");
#if defined(__arm64__)
	return __elf_lazy_FcPatternAddBool;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternAddBool");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddCharSet = { 0, "FcPatternAddCharSet" };
extern void __elf_lazy_FcPatternAddCharSet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternAddCharSet\n___elf_lazy_FcPatternAddCharSet:\n\tadrp x16, ___elf_lazy_symbol_FcPatternAddCharSet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternAddCharSet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddCharSet = { 0, "FcPatternAddCharSet" };
__asm__(".text\n.align 2\n.globl _FcPatternAddCharSet\n_FcPatternAddCharSet:\n\tmflr r0\n\tbcl 20, 31, LFcPatternAddCharSet$pb\nLFcPatternAddCharSet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternAddCharSet-LFcPatternAddCharSet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternAddCharSet-LFcPatternAddCharSet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternAddCharSet() {
	__asm__(".symbol_resolver _FcPatternAddCharSet");
#if defined(__arm64__)
	return __elf_lazy_FcPatternAddCharSet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternAddCharSet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddDouble = { 0, "FcPatternAddDouble" };
extern void __elf_lazy_FcPatternAddDouble(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternAddDouble\n___elf_lazy_FcPatternAddDouble:\n\tadrp x16, ___elf_lazy_symbol_FcPatternAddDouble@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternAddDouble@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddDouble = { 0, "FcPatternAddDouble" };
__asm__(".text\n.align 2\n.globl _FcPatternAddDouble\n_FcPatternAddDouble:\n\tmflr r0\n\tbcl 20, 31, LFcPatternAddDouble$pb\nLFcPatternAddDouble$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternAddDouble-LFcPatternAddDouble$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternAddDouble-LFcPatternAddDouble$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternAddDouble() {
	__asm__(".symbol_resolver _FcPatternAddDouble");
#if defined(__arm64__)
	return __elf_lazy_FcPatternAddDouble;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternAddDouble");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddFTFace = { 0, "FcPatternAddFTFace" };
extern void __elf_lazy_FcPatternAddFTFace(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternAddFTFace\n___elf_lazy_FcPatternAddFTFace:\n\tadrp x16, ___elf_lazy_symbol_FcPatternAddFTFace@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternAddFTFace@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddFTFace = { 0, "FcPatternAddFTFace" };
__asm__(".text\n.align 2\n.globl _FcPatternAddFTFace\n_FcPatternAddFTFace:\n\tmflr r0\n\tbcl 20, 31, LFcPatternAddFTFace$pb\nLFcPatternAddFTFace$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternAddFTFace-LFcPatternAddFTFace$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternAddFTFace-LFcPatternAddFTFace$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternAddFTFace() {
	__asm__(".symbol_resolver _FcPatternAddFTFace");
#if defined(__arm64__)
	return __elf_lazy_FcPatternAddFTFace;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternAddFTFace");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddInteger = { 0, "FcPatternAddInteger" };
extern void __elf_lazy_FcPatternAddInteger(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternAddInteger\n___elf_lazy_FcPatternAddInteger:\n\tadrp x16, ___elf_lazy_symbol_FcPatternAddInteger@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternAddInteger@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddInteger = { 0, "FcPatternAddInteger" };
__asm__(".text\n.align 2\n.globl _FcPatternAddInteger\n_FcPatternAddInteger:\n\tmflr r0\n\tbcl 20, 31, LFcPatternAddInteger$pb\nLFcPatternAddInteger$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternAddInteger-LFcPatternAddInteger$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternAddInteger-LFcPatternAddInteger$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternAddInteger() {
	__asm__(".symbol_resolver _FcPatternAddInteger");
#if defined(__arm64__)
	return __elf_lazy_FcPatternAddInteger;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternAddInteger");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddLangSet = { 0, "FcPatternAddLangSet" };
extern void __elf_lazy_FcPatternAddLangSet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternAddLangSet\n___elf_lazy_FcPatternAddLangSet:\n\tadrp x16, ___elf_lazy_symbol_FcPatternAddLangSet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternAddLangSet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddLangSet = { 0, "FcPatternAddLangSet" };
__asm__(".text\n.align 2\n.globl _FcPatternAddLangSet\n_FcPatternAddLangSet:\n\tmflr r0\n\tbcl 20, 31, LFcPatternAddLangSet$pb\nLFcPatternAddLangSet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternAddLangSet-LFcPatternAddLangSet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternAddLangSet-LFcPatternAddLangSet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternAddLangSet() {
	__asm__(".symbol_resolver _FcPatternAddLangSet");
#if defined(__arm64__)
	return __elf_lazy_FcPatternAddLangSet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternAddLangSet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddMatrix = { 0, "FcPatternAddMatrix" };
extern void __elf_lazy_FcPatternAddMatrix(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternAddMatrix\n___elf_lazy_FcPatternAddMatrix:\n\tadrp x16, ___elf_lazy_symbol_FcPatternAddMatrix@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternAddMatrix@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddMatrix = { 0, "FcPatternAddMatrix" };
__asm__(".text\n.align 2\n.globl _FcPatternAddMatrix\n_FcPatternAddMatrix:\n\tmflr r0\n\tbcl 20, 31, LFcPatternAddMatrix$pb\nLFcPatternAddMatrix$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternAddMatrix-LFcPatternAddMatrix$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternAddMatrix-LFcPatternAddMatrix$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternAddMatrix() {
	__asm__(".symbol_resolver _FcPatternAddMatrix");
#if defined(__arm64__)
	return __elf_lazy_FcPatternAddMatrix;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternAddMatrix");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddRange = { 0, "FcPatternAddRange" };
extern void __elf_lazy_FcPatternAddRange(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternAddRange\n___elf_lazy_FcPatternAddRange:\n\tadrp x16, ___elf_lazy_symbol_FcPatternAddRange@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternAddRange@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddRange = { 0, "FcPatternAddRange" };
__asm__(".text\n.align 2\n.globl _FcPatternAddRange\n_FcPatternAddRange:\n\tmflr r0\n\tbcl 20, 31, LFcPatternAddRange$pb\nLFcPatternAddRange$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternAddRange-LFcPatternAddRange$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternAddRange-LFcPatternAddRange$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternAddRange() {
	__asm__(".symbol_resolver _FcPatternAddRange");
#if defined(__arm64__)
	return __elf_lazy_FcPatternAddRange;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternAddRange");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddString = { 0, "FcPatternAddString" };
extern void __elf_lazy_FcPatternAddString(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternAddString\n___elf_lazy_FcPatternAddString:\n\tadrp x16, ___elf_lazy_symbol_FcPatternAddString@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternAddString@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddString = { 0, "FcPatternAddString" };
__asm__(".text\n.align 2\n.globl _FcPatternAddString\n_FcPatternAddString:\n\tmflr r0\n\tbcl 20, 31, LFcPatternAddString$pb\nLFcPatternAddString$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternAddString-LFcPatternAddString$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternAddString-LFcPatternAddString$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternAddString() {
	__asm__(".symbol_resolver _FcPatternAddString");
#if defined(__arm64__)
	return __elf_lazy_FcPatternAddString;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternAddString");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddWeak = { 0, "FcPatternAddWeak" };
extern void __elf_lazy_FcPatternAddWeak(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternAddWeak\n___elf_lazy_FcPatternAddWeak:\n\tadrp x16, ___elf_lazy_symbol_FcPatternAddWeak@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternAddWeak@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternAddWeak = { 0, "FcPatternAddWeak" };
__asm__(".text\n.align 2\n.globl _FcPatternAddWeak\n_FcPatternAddWeak:\n\tmflr r0\n\tbcl 20, 31, LFcPatternAddWeak$pb\nLFcPatternAddWeak$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternAddWeak-LFcPatternAddWeak$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternAddWeak-LFcPatternAddWeak$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternAddWeak() {
	__asm__(".symbol_resolver _FcPatternAddWeak");
#if defined(__arm64__)
	return __elf_lazy_FcPatternAddWeak;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternAddWeak");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternBuild = { 0, "FcPatternBuild" };
extern void __elf_lazy_FcPatternBuild(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternBuild\n___elf_lazy_FcPatternBuild:\n\tadrp x16, ___elf_lazy_symbol_FcPatternBuild@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternBuild@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternBuild = { 0, "FcPatternBuild" };
__asm__(".text\n.align 2\n.globl _FcPatternBuild\n_FcPatternBuild:\n\tmflr r0\n\tbcl 20, 31, LFcPatternBuild$pb\nLFcPatternBuild$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternBuild-LFcPatternBuild$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternBuild-LFcPatternBuild$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternBuild() {
	__asm__(".symbol_resolver _FcPatternBuild");
#if defined(__arm64__)
	return __elf_lazy_FcPatternBuild;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternBuild");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternCreate = { 0, "FcPatternCreate" };
extern void __elf_lazy_FcPatternCreate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternCreate\n___elf_lazy_FcPatternCreate:\n\tadrp x16, ___elf_lazy_symbol_FcPatternCreate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternCreate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternCreate = { 0, "FcPatternCreate" };
__asm__(".text\n.align 2\n.globl _FcPatternCreate\n_FcPatternCreate:\n\tmflr r0\n\tbcl 20, 31, LFcPatternCreate$pb\nLFcPatternCreate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternCreate-LFcPatternCreate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternCreate-LFcPatternCreate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternCreate() {
	__asm__(".symbol_resolver _FcPatternCreate");
#if defined(__arm64__)
	return __elf_lazy_FcPatternCreate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternCreate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternDel = { 0, "FcPatternDel" };
extern void __elf_lazy_FcPatternDel(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternDel\n___elf_lazy_FcPatternDel:\n\tadrp x16, ___elf_lazy_symbol_FcPatternDel@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternDel@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternDel = { 0, "FcPatternDel" };
__asm__(".text\n.align 2\n.globl _FcPatternDel\n_FcPatternDel:\n\tmflr r0\n\tbcl 20, 31, LFcPatternDel$pb\nLFcPatternDel$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternDel-LFcPatternDel$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternDel-LFcPatternDel$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternDel() {
	__asm__(".symbol_resolver _FcPatternDel");
#if defined(__arm64__)
	return __elf_lazy_FcPatternDel;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternDel");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternDestroy = { 0, "FcPatternDestroy" };
extern void __elf_lazy_FcPatternDestroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternDestroy\n___elf_lazy_FcPatternDestroy:\n\tadrp x16, ___elf_lazy_symbol_FcPatternDestroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternDestroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternDestroy = { 0, "FcPatternDestroy" };
__asm__(".text\n.align 2\n.globl _FcPatternDestroy\n_FcPatternDestroy:\n\tmflr r0\n\tbcl 20, 31, LFcPatternDestroy$pb\nLFcPatternDestroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternDestroy-LFcPatternDestroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternDestroy-LFcPatternDestroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternDestroy() {
	__asm__(".symbol_resolver _FcPatternDestroy");
#if defined(__arm64__)
	return __elf_lazy_FcPatternDestroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternDestroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternDuplicate = { 0, "FcPatternDuplicate" };
extern void __elf_lazy_FcPatternDuplicate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternDuplicate\n___elf_lazy_FcPatternDuplicate:\n\tadrp x16, ___elf_lazy_symbol_FcPatternDuplicate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternDuplicate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternDuplicate = { 0, "FcPatternDuplicate" };
__asm__(".text\n.align 2\n.globl _FcPatternDuplicate\n_FcPatternDuplicate:\n\tmflr r0\n\tbcl 20, 31, LFcPatternDuplicate$pb\nLFcPatternDuplicate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternDuplicate-LFcPatternDuplicate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternDuplicate-LFcPatternDuplicate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternDuplicate() {
	__asm__(".symbol_resolver _FcPatternDuplicate");
#if defined(__arm64__)
	return __elf_lazy_FcPatternDuplicate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternDuplicate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternEqual = { 0, "FcPatternEqual" };
extern void __elf_lazy_FcPatternEqual(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternEqual\n___elf_lazy_FcPatternEqual:\n\tadrp x16, ___elf_lazy_symbol_FcPatternEqual@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternEqual@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternEqual = { 0, "FcPatternEqual" };
__asm__(".text\n.align 2\n.globl _FcPatternEqual\n_FcPatternEqual:\n\tmflr r0\n\tbcl 20, 31, LFcPatternEqual$pb\nLFcPatternEqual$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternEqual-LFcPatternEqual$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternEqual-LFcPatternEqual$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternEqual() {
	__asm__(".symbol_resolver _FcPatternEqual");
#if defined(__arm64__)
	return __elf_lazy_FcPatternEqual;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternEqual");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternEqualSubset = { 0, "FcPatternEqualSubset" };
extern void __elf_lazy_FcPatternEqualSubset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternEqualSubset\n___elf_lazy_FcPatternEqualSubset:\n\tadrp x16, ___elf_lazy_symbol_FcPatternEqualSubset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternEqualSubset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternEqualSubset = { 0, "FcPatternEqualSubset" };
__asm__(".text\n.align 2\n.globl _FcPatternEqualSubset\n_FcPatternEqualSubset:\n\tmflr r0\n\tbcl 20, 31, LFcPatternEqualSubset$pb\nLFcPatternEqualSubset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternEqualSubset-LFcPatternEqualSubset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternEqualSubset-LFcPatternEqualSubset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternEqualSubset() {
	__asm__(".symbol_resolver _FcPatternEqualSubset");
#if defined(__arm64__)
	return __elf_lazy_FcPatternEqualSubset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternEqualSubset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternFilter = { 0, "FcPatternFilter" };
extern void __elf_lazy_FcPatternFilter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternFilter\n___elf_lazy_FcPatternFilter:\n\tadrp x16, ___elf_lazy_symbol_FcPatternFilter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternFilter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternFilter = { 0, "FcPatternFilter" };
__asm__(".text\n.align 2\n.globl _FcPatternFilter\n_FcPatternFilter:\n\tmflr r0\n\tbcl 20, 31, LFcPatternFilter$pb\nLFcPatternFilter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternFilter-LFcPatternFilter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternFilter-LFcPatternFilter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternFilter() {
	__asm__(".symbol_resolver _FcPatternFilter");
#if defined(__arm64__)
	return __elf_lazy_FcPatternFilter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternFilter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternFindIter = { 0, "FcPatternFindIter" };
extern void __elf_lazy_FcPatternFindIter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternFindIter\n___elf_lazy_FcPatternFindIter:\n\tadrp x16, ___elf_lazy_symbol_FcPatternFindIter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternFindIter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternFindIter = { 0, "FcPatternFindIter" };
__asm__(".text\n.align 2\n.globl _FcPatternFindIter\n_FcPatternFindIter:\n\tmflr r0\n\tbcl 20, 31, LFcPatternFindIter$pb\nLFcPatternFindIter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternFindIter-LFcPatternFindIter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternFindIter-LFcPatternFindIter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternFindIter() {
	__asm__(".symbol_resolver _FcPatternFindIter");
#if defined(__arm64__)
	return __elf_lazy_FcPatternFindIter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternFindIter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternFormat = { 0, "FcPatternFormat" };
extern void __elf_lazy_FcPatternFormat(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternFormat\n___elf_lazy_FcPatternFormat:\n\tadrp x16, ___elf_lazy_symbol_FcPatternFormat@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternFormat@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternFormat = { 0, "FcPatternFormat" };
__asm__(".text\n.align 2\n.globl _FcPatternFormat\n_FcPatternFormat:\n\tmflr r0\n\tbcl 20, 31, LFcPatternFormat$pb\nLFcPatternFormat$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternFormat-LFcPatternFormat$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternFormat-LFcPatternFormat$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternFormat() {
	__asm__(".symbol_resolver _FcPatternFormat");
#if defined(__arm64__)
	return __elf_lazy_FcPatternFormat;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternFormat");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGet = { 0, "FcPatternGet" };
extern void __elf_lazy_FcPatternGet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternGet\n___elf_lazy_FcPatternGet:\n\tadrp x16, ___elf_lazy_symbol_FcPatternGet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternGet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGet = { 0, "FcPatternGet" };
__asm__(".text\n.align 2\n.globl _FcPatternGet\n_FcPatternGet:\n\tmflr r0\n\tbcl 20, 31, LFcPatternGet$pb\nLFcPatternGet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternGet-LFcPatternGet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternGet-LFcPatternGet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternGet() {
	__asm__(".symbol_resolver _FcPatternGet");
#if defined(__arm64__)
	return __elf_lazy_FcPatternGet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternGet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetBool = { 0, "FcPatternGetBool" };
extern void __elf_lazy_FcPatternGetBool(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternGetBool\n___elf_lazy_FcPatternGetBool:\n\tadrp x16, ___elf_lazy_symbol_FcPatternGetBool@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternGetBool@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetBool = { 0, "FcPatternGetBool" };
__asm__(".text\n.align 2\n.globl _FcPatternGetBool\n_FcPatternGetBool:\n\tmflr r0\n\tbcl 20, 31, LFcPatternGetBool$pb\nLFcPatternGetBool$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternGetBool-LFcPatternGetBool$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternGetBool-LFcPatternGetBool$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternGetBool() {
	__asm__(".symbol_resolver _FcPatternGetBool");
#if defined(__arm64__)
	return __elf_lazy_FcPatternGetBool;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternGetBool");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetCharSet = { 0, "FcPatternGetCharSet" };
extern void __elf_lazy_FcPatternGetCharSet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternGetCharSet\n___elf_lazy_FcPatternGetCharSet:\n\tadrp x16, ___elf_lazy_symbol_FcPatternGetCharSet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternGetCharSet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetCharSet = { 0, "FcPatternGetCharSet" };
__asm__(".text\n.align 2\n.globl _FcPatternGetCharSet\n_FcPatternGetCharSet:\n\tmflr r0\n\tbcl 20, 31, LFcPatternGetCharSet$pb\nLFcPatternGetCharSet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternGetCharSet-LFcPatternGetCharSet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternGetCharSet-LFcPatternGetCharSet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternGetCharSet() {
	__asm__(".symbol_resolver _FcPatternGetCharSet");
#if defined(__arm64__)
	return __elf_lazy_FcPatternGetCharSet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternGetCharSet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetDouble = { 0, "FcPatternGetDouble" };
extern void __elf_lazy_FcPatternGetDouble(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternGetDouble\n___elf_lazy_FcPatternGetDouble:\n\tadrp x16, ___elf_lazy_symbol_FcPatternGetDouble@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternGetDouble@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetDouble = { 0, "FcPatternGetDouble" };
__asm__(".text\n.align 2\n.globl _FcPatternGetDouble\n_FcPatternGetDouble:\n\tmflr r0\n\tbcl 20, 31, LFcPatternGetDouble$pb\nLFcPatternGetDouble$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternGetDouble-LFcPatternGetDouble$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternGetDouble-LFcPatternGetDouble$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternGetDouble() {
	__asm__(".symbol_resolver _FcPatternGetDouble");
#if defined(__arm64__)
	return __elf_lazy_FcPatternGetDouble;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternGetDouble");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetFTFace = { 0, "FcPatternGetFTFace" };
extern void __elf_lazy_FcPatternGetFTFace(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternGetFTFace\n___elf_lazy_FcPatternGetFTFace:\n\tadrp x16, ___elf_lazy_symbol_FcPatternGetFTFace@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternGetFTFace@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetFTFace = { 0, "FcPatternGetFTFace" };
__asm__(".text\n.align 2\n.globl _FcPatternGetFTFace\n_FcPatternGetFTFace:\n\tmflr r0\n\tbcl 20, 31, LFcPatternGetFTFace$pb\nLFcPatternGetFTFace$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternGetFTFace-LFcPatternGetFTFace$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternGetFTFace-LFcPatternGetFTFace$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternGetFTFace() {
	__asm__(".symbol_resolver _FcPatternGetFTFace");
#if defined(__arm64__)
	return __elf_lazy_FcPatternGetFTFace;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternGetFTFace");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetInteger = { 0, "FcPatternGetInteger" };
extern void __elf_lazy_FcPatternGetInteger(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternGetInteger\n___elf_lazy_FcPatternGetInteger:\n\tadrp x16, ___elf_lazy_symbol_FcPatternGetInteger@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternGetInteger@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetInteger = { 0, "FcPatternGetInteger" };
__asm__(".text\n.align 2\n.globl _FcPatternGetInteger\n_FcPatternGetInteger:\n\tmflr r0\n\tbcl 20, 31, LFcPatternGetInteger$pb\nLFcPatternGetInteger$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternGetInteger-LFcPatternGetInteger$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternGetInteger-LFcPatternGetInteger$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternGetInteger() {
	__asm__(".symbol_resolver _FcPatternGetInteger");
#if defined(__arm64__)
	return __elf_lazy_FcPatternGetInteger;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternGetInteger");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetLangSet = { 0, "FcPatternGetLangSet" };
extern void __elf_lazy_FcPatternGetLangSet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternGetLangSet\n___elf_lazy_FcPatternGetLangSet:\n\tadrp x16, ___elf_lazy_symbol_FcPatternGetLangSet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternGetLangSet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetLangSet = { 0, "FcPatternGetLangSet" };
__asm__(".text\n.align 2\n.globl _FcPatternGetLangSet\n_FcPatternGetLangSet:\n\tmflr r0\n\tbcl 20, 31, LFcPatternGetLangSet$pb\nLFcPatternGetLangSet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternGetLangSet-LFcPatternGetLangSet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternGetLangSet-LFcPatternGetLangSet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternGetLangSet() {
	__asm__(".symbol_resolver _FcPatternGetLangSet");
#if defined(__arm64__)
	return __elf_lazy_FcPatternGetLangSet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternGetLangSet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetMatrix = { 0, "FcPatternGetMatrix" };
extern void __elf_lazy_FcPatternGetMatrix(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternGetMatrix\n___elf_lazy_FcPatternGetMatrix:\n\tadrp x16, ___elf_lazy_symbol_FcPatternGetMatrix@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternGetMatrix@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetMatrix = { 0, "FcPatternGetMatrix" };
__asm__(".text\n.align 2\n.globl _FcPatternGetMatrix\n_FcPatternGetMatrix:\n\tmflr r0\n\tbcl 20, 31, LFcPatternGetMatrix$pb\nLFcPatternGetMatrix$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternGetMatrix-LFcPatternGetMatrix$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternGetMatrix-LFcPatternGetMatrix$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternGetMatrix() {
	__asm__(".symbol_resolver _FcPatternGetMatrix");
#if defined(__arm64__)
	return __elf_lazy_FcPatternGetMatrix;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternGetMatrix");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetRange = { 0, "FcPatternGetRange" };
extern void __elf_lazy_FcPatternGetRange(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternGetRange\n___elf_lazy_FcPatternGetRange:\n\tadrp x16, ___elf_lazy_symbol_FcPatternGetRange@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternGetRange@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetRange = { 0, "FcPatternGetRange" };
__asm__(".text\n.align 2\n.globl _FcPatternGetRange\n_FcPatternGetRange:\n\tmflr r0\n\tbcl 20, 31, LFcPatternGetRange$pb\nLFcPatternGetRange$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternGetRange-LFcPatternGetRange$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternGetRange-LFcPatternGetRange$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternGetRange() {
	__asm__(".symbol_resolver _FcPatternGetRange");
#if defined(__arm64__)
	return __elf_lazy_FcPatternGetRange;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternGetRange");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetString = { 0, "FcPatternGetString" };
extern void __elf_lazy_FcPatternGetString(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternGetString\n___elf_lazy_FcPatternGetString:\n\tadrp x16, ___elf_lazy_symbol_FcPatternGetString@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternGetString@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetString = { 0, "FcPatternGetString" };
__asm__(".text\n.align 2\n.globl _FcPatternGetString\n_FcPatternGetString:\n\tmflr r0\n\tbcl 20, 31, LFcPatternGetString$pb\nLFcPatternGetString$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternGetString-LFcPatternGetString$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternGetString-LFcPatternGetString$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternGetString() {
	__asm__(".symbol_resolver _FcPatternGetString");
#if defined(__arm64__)
	return __elf_lazy_FcPatternGetString;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternGetString");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetWithBinding = { 0, "FcPatternGetWithBinding" };
extern void __elf_lazy_FcPatternGetWithBinding(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternGetWithBinding\n___elf_lazy_FcPatternGetWithBinding:\n\tadrp x16, ___elf_lazy_symbol_FcPatternGetWithBinding@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternGetWithBinding@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternGetWithBinding = { 0, "FcPatternGetWithBinding" };
__asm__(".text\n.align 2\n.globl _FcPatternGetWithBinding\n_FcPatternGetWithBinding:\n\tmflr r0\n\tbcl 20, 31, LFcPatternGetWithBinding$pb\nLFcPatternGetWithBinding$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternGetWithBinding-LFcPatternGetWithBinding$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternGetWithBinding-LFcPatternGetWithBinding$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternGetWithBinding() {
	__asm__(".symbol_resolver _FcPatternGetWithBinding");
#if defined(__arm64__)
	return __elf_lazy_FcPatternGetWithBinding;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternGetWithBinding");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternHash = { 0, "FcPatternHash" };
extern void __elf_lazy_FcPatternHash(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternHash\n___elf_lazy_FcPatternHash:\n\tadrp x16, ___elf_lazy_symbol_FcPatternHash@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternHash@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternHash = { 0, "FcPatternHash" };
__asm__(".text\n.align 2\n.globl _FcPatternHash\n_FcPatternHash:\n\tmflr r0\n\tbcl 20, 31, LFcPatternHash$pb\nLFcPatternHash$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternHash-LFcPatternHash$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternHash-LFcPatternHash$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternHash() {
	__asm__(".symbol_resolver _FcPatternHash");
#if defined(__arm64__)
	return __elf_lazy_FcPatternHash;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternHash");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternIterEqual = { 0, "FcPatternIterEqual" };
extern void __elf_lazy_FcPatternIterEqual(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternIterEqual\n___elf_lazy_FcPatternIterEqual:\n\tadrp x16, ___elf_lazy_symbol_FcPatternIterEqual@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternIterEqual@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternIterEqual = { 0, "FcPatternIterEqual" };
__asm__(".text\n.align 2\n.globl _FcPatternIterEqual\n_FcPatternIterEqual:\n\tmflr r0\n\tbcl 20, 31, LFcPatternIterEqual$pb\nLFcPatternIterEqual$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternIterEqual-LFcPatternIterEqual$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternIterEqual-LFcPatternIterEqual$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternIterEqual() {
	__asm__(".symbol_resolver _FcPatternIterEqual");
#if defined(__arm64__)
	return __elf_lazy_FcPatternIterEqual;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternIterEqual");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternIterGetObject = { 0, "FcPatternIterGetObject" };
extern void __elf_lazy_FcPatternIterGetObject(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternIterGetObject\n___elf_lazy_FcPatternIterGetObject:\n\tadrp x16, ___elf_lazy_symbol_FcPatternIterGetObject@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternIterGetObject@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternIterGetObject = { 0, "FcPatternIterGetObject" };
__asm__(".text\n.align 2\n.globl _FcPatternIterGetObject\n_FcPatternIterGetObject:\n\tmflr r0\n\tbcl 20, 31, LFcPatternIterGetObject$pb\nLFcPatternIterGetObject$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternIterGetObject-LFcPatternIterGetObject$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternIterGetObject-LFcPatternIterGetObject$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternIterGetObject() {
	__asm__(".symbol_resolver _FcPatternIterGetObject");
#if defined(__arm64__)
	return __elf_lazy_FcPatternIterGetObject;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternIterGetObject");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternIterGetValue = { 0, "FcPatternIterGetValue" };
extern void __elf_lazy_FcPatternIterGetValue(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternIterGetValue\n___elf_lazy_FcPatternIterGetValue:\n\tadrp x16, ___elf_lazy_symbol_FcPatternIterGetValue@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternIterGetValue@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternIterGetValue = { 0, "FcPatternIterGetValue" };
__asm__(".text\n.align 2\n.globl _FcPatternIterGetValue\n_FcPatternIterGetValue:\n\tmflr r0\n\tbcl 20, 31, LFcPatternIterGetValue$pb\nLFcPatternIterGetValue$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternIterGetValue-LFcPatternIterGetValue$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternIterGetValue-LFcPatternIterGetValue$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternIterGetValue() {
	__asm__(".symbol_resolver _FcPatternIterGetValue");
#if defined(__arm64__)
	return __elf_lazy_FcPatternIterGetValue;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternIterGetValue");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternIterIsValid = { 0, "FcPatternIterIsValid" };
extern void __elf_lazy_FcPatternIterIsValid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternIterIsValid\n___elf_lazy_FcPatternIterIsValid:\n\tadrp x16, ___elf_lazy_symbol_FcPatternIterIsValid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternIterIsValid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternIterIsValid = { 0, "FcPatternIterIsValid" };
__asm__(".text\n.align 2\n.globl _FcPatternIterIsValid\n_FcPatternIterIsValid:\n\tmflr r0\n\tbcl 20, 31, LFcPatternIterIsValid$pb\nLFcPatternIterIsValid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternIterIsValid-LFcPatternIterIsValid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternIterIsValid-LFcPatternIterIsValid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternIterIsValid() {
	__asm__(".symbol_resolver _FcPatternIterIsValid");
#if defined(__arm64__)
	return __elf_lazy_FcPatternIterIsValid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternIterIsValid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternIterNext = { 0, "FcPatternIterNext" };
extern void __elf_lazy_FcPatternIterNext(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternIterNext\n___elf_lazy_FcPatternIterNext:\n\tadrp x16, ___elf_lazy_symbol_FcPatternIterNext@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternIterNext@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternIterNext = { 0, "FcPatternIterNext" };
__asm__(".text\n.align 2\n.globl _FcPatternIterNext\n_FcPatternIterNext:\n\tmflr r0\n\tbcl 20, 31, LFcPatternIterNext$pb\nLFcPatternIterNext$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternIterNext-LFcPatternIterNext$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternIterNext-LFcPatternIterNext$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternIterNext() {
	__asm__(".symbol_resolver _FcPatternIterNext");
#if defined(__arm64__)
	return __elf_lazy_FcPatternIterNext;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternIterNext");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternIterStart = { 0, "FcPatternIterStart" };
extern void __elf_lazy_FcPatternIterStart(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternIterStart\n___elf_lazy_FcPatternIterStart:\n\tadrp x16, ___elf_lazy_symbol_FcPatternIterStart@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternIterStart@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternIterStart = { 0, "FcPatternIterStart" };
__asm__(".text\n.align 2\n.globl _FcPatternIterStart\n_FcPatternIterStart:\n\tmflr r0\n\tbcl 20, 31, LFcPatternIterStart$pb\nLFcPatternIterStart$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternIterStart-LFcPatternIterStart$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternIterStart-LFcPatternIterStart$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternIterStart() {
	__asm__(".symbol_resolver _FcPatternIterStart");
#if defined(__arm64__)
	return __elf_lazy_FcPatternIterStart;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternIterStart");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternIterValueCount = { 0, "FcPatternIterValueCount" };
extern void __elf_lazy_FcPatternIterValueCount(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternIterValueCount\n___elf_lazy_FcPatternIterValueCount:\n\tadrp x16, ___elf_lazy_symbol_FcPatternIterValueCount@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternIterValueCount@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternIterValueCount = { 0, "FcPatternIterValueCount" };
__asm__(".text\n.align 2\n.globl _FcPatternIterValueCount\n_FcPatternIterValueCount:\n\tmflr r0\n\tbcl 20, 31, LFcPatternIterValueCount$pb\nLFcPatternIterValueCount$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternIterValueCount-LFcPatternIterValueCount$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternIterValueCount-LFcPatternIterValueCount$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternIterValueCount() {
	__asm__(".symbol_resolver _FcPatternIterValueCount");
#if defined(__arm64__)
	return __elf_lazy_FcPatternIterValueCount;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternIterValueCount");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternObjectCount = { 0, "FcPatternObjectCount" };
extern void __elf_lazy_FcPatternObjectCount(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternObjectCount\n___elf_lazy_FcPatternObjectCount:\n\tadrp x16, ___elf_lazy_symbol_FcPatternObjectCount@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternObjectCount@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternObjectCount = { 0, "FcPatternObjectCount" };
__asm__(".text\n.align 2\n.globl _FcPatternObjectCount\n_FcPatternObjectCount:\n\tmflr r0\n\tbcl 20, 31, LFcPatternObjectCount$pb\nLFcPatternObjectCount$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternObjectCount-LFcPatternObjectCount$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternObjectCount-LFcPatternObjectCount$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternObjectCount() {
	__asm__(".symbol_resolver _FcPatternObjectCount");
#if defined(__arm64__)
	return __elf_lazy_FcPatternObjectCount;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternObjectCount");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternPrint = { 0, "FcPatternPrint" };
extern void __elf_lazy_FcPatternPrint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternPrint\n___elf_lazy_FcPatternPrint:\n\tadrp x16, ___elf_lazy_symbol_FcPatternPrint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternPrint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternPrint = { 0, "FcPatternPrint" };
__asm__(".text\n.align 2\n.globl _FcPatternPrint\n_FcPatternPrint:\n\tmflr r0\n\tbcl 20, 31, LFcPatternPrint$pb\nLFcPatternPrint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternPrint-LFcPatternPrint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternPrint-LFcPatternPrint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternPrint() {
	__asm__(".symbol_resolver _FcPatternPrint");
#if defined(__arm64__)
	return __elf_lazy_FcPatternPrint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternPrint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternReference = { 0, "FcPatternReference" };
extern void __elf_lazy_FcPatternReference(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternReference\n___elf_lazy_FcPatternReference:\n\tadrp x16, ___elf_lazy_symbol_FcPatternReference@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternReference@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternReference = { 0, "FcPatternReference" };
__asm__(".text\n.align 2\n.globl _FcPatternReference\n_FcPatternReference:\n\tmflr r0\n\tbcl 20, 31, LFcPatternReference$pb\nLFcPatternReference$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternReference-LFcPatternReference$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternReference-LFcPatternReference$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternReference() {
	__asm__(".symbol_resolver _FcPatternReference");
#if defined(__arm64__)
	return __elf_lazy_FcPatternReference;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternReference");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternRemove = { 0, "FcPatternRemove" };
extern void __elf_lazy_FcPatternRemove(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternRemove\n___elf_lazy_FcPatternRemove:\n\tadrp x16, ___elf_lazy_symbol_FcPatternRemove@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternRemove@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternRemove = { 0, "FcPatternRemove" };
__asm__(".text\n.align 2\n.globl _FcPatternRemove\n_FcPatternRemove:\n\tmflr r0\n\tbcl 20, 31, LFcPatternRemove$pb\nLFcPatternRemove$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternRemove-LFcPatternRemove$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternRemove-LFcPatternRemove$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternRemove() {
	__asm__(".symbol_resolver _FcPatternRemove");
#if defined(__arm64__)
	return __elf_lazy_FcPatternRemove;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternRemove");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternVaBuild = { 0, "FcPatternVaBuild" };
extern void __elf_lazy_FcPatternVaBuild(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcPatternVaBuild\n___elf_lazy_FcPatternVaBuild:\n\tadrp x16, ___elf_lazy_symbol_FcPatternVaBuild@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcPatternVaBuild@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcPatternVaBuild = { 0, "FcPatternVaBuild" };
__asm__(".text\n.align 2\n.globl _FcPatternVaBuild\n_FcPatternVaBuild:\n\tmflr r0\n\tbcl 20, 31, LFcPatternVaBuild$pb\nLFcPatternVaBuild$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcPatternVaBuild-LFcPatternVaBuild$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcPatternVaBuild-LFcPatternVaBuild$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcPatternVaBuild() {
	__asm__(".symbol_resolver _FcPatternVaBuild");
#if defined(__arm64__)
	return __elf_lazy_FcPatternVaBuild;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcPatternVaBuild");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcRangeCopy = { 0, "FcRangeCopy" };
extern void __elf_lazy_FcRangeCopy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcRangeCopy\n___elf_lazy_FcRangeCopy:\n\tadrp x16, ___elf_lazy_symbol_FcRangeCopy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcRangeCopy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcRangeCopy = { 0, "FcRangeCopy" };
__asm__(".text\n.align 2\n.globl _FcRangeCopy\n_FcRangeCopy:\n\tmflr r0\n\tbcl 20, 31, LFcRangeCopy$pb\nLFcRangeCopy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcRangeCopy-LFcRangeCopy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcRangeCopy-LFcRangeCopy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcRangeCopy() {
	__asm__(".symbol_resolver _FcRangeCopy");
#if defined(__arm64__)
	return __elf_lazy_FcRangeCopy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcRangeCopy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcRangeCreateDouble = { 0, "FcRangeCreateDouble" };
extern void __elf_lazy_FcRangeCreateDouble(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcRangeCreateDouble\n___elf_lazy_FcRangeCreateDouble:\n\tadrp x16, ___elf_lazy_symbol_FcRangeCreateDouble@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcRangeCreateDouble@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcRangeCreateDouble = { 0, "FcRangeCreateDouble" };
__asm__(".text\n.align 2\n.globl _FcRangeCreateDouble\n_FcRangeCreateDouble:\n\tmflr r0\n\tbcl 20, 31, LFcRangeCreateDouble$pb\nLFcRangeCreateDouble$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcRangeCreateDouble-LFcRangeCreateDouble$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcRangeCreateDouble-LFcRangeCreateDouble$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcRangeCreateDouble() {
	__asm__(".symbol_resolver _FcRangeCreateDouble");
#if defined(__arm64__)
	return __elf_lazy_FcRangeCreateDouble;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcRangeCreateDouble");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcRangeCreateInteger = { 0, "FcRangeCreateInteger" };
extern void __elf_lazy_FcRangeCreateInteger(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcRangeCreateInteger\n___elf_lazy_FcRangeCreateInteger:\n\tadrp x16, ___elf_lazy_symbol_FcRangeCreateInteger@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcRangeCreateInteger@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcRangeCreateInteger = { 0, "FcRangeCreateInteger" };
__asm__(".text\n.align 2\n.globl _FcRangeCreateInteger\n_FcRangeCreateInteger:\n\tmflr r0\n\tbcl 20, 31, LFcRangeCreateInteger$pb\nLFcRangeCreateInteger$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcRangeCreateInteger-LFcRangeCreateInteger$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcRangeCreateInteger-LFcRangeCreateInteger$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcRangeCreateInteger() {
	__asm__(".symbol_resolver _FcRangeCreateInteger");
#if defined(__arm64__)
	return __elf_lazy_FcRangeCreateInteger;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcRangeCreateInteger");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcRangeDestroy = { 0, "FcRangeDestroy" };
extern void __elf_lazy_FcRangeDestroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcRangeDestroy\n___elf_lazy_FcRangeDestroy:\n\tadrp x16, ___elf_lazy_symbol_FcRangeDestroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcRangeDestroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcRangeDestroy = { 0, "FcRangeDestroy" };
__asm__(".text\n.align 2\n.globl _FcRangeDestroy\n_FcRangeDestroy:\n\tmflr r0\n\tbcl 20, 31, LFcRangeDestroy$pb\nLFcRangeDestroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcRangeDestroy-LFcRangeDestroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcRangeDestroy-LFcRangeDestroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcRangeDestroy() {
	__asm__(".symbol_resolver _FcRangeDestroy");
#if defined(__arm64__)
	return __elf_lazy_FcRangeDestroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcRangeDestroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcRangeGetDouble = { 0, "FcRangeGetDouble" };
extern void __elf_lazy_FcRangeGetDouble(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcRangeGetDouble\n___elf_lazy_FcRangeGetDouble:\n\tadrp x16, ___elf_lazy_symbol_FcRangeGetDouble@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcRangeGetDouble@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcRangeGetDouble = { 0, "FcRangeGetDouble" };
__asm__(".text\n.align 2\n.globl _FcRangeGetDouble\n_FcRangeGetDouble:\n\tmflr r0\n\tbcl 20, 31, LFcRangeGetDouble$pb\nLFcRangeGetDouble$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcRangeGetDouble-LFcRangeGetDouble$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcRangeGetDouble-LFcRangeGetDouble$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcRangeGetDouble() {
	__asm__(".symbol_resolver _FcRangeGetDouble");
#if defined(__arm64__)
	return __elf_lazy_FcRangeGetDouble;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcRangeGetDouble");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcRuleDestroy = { 0, "FcRuleDestroy" };
extern void __elf_lazy_FcRuleDestroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcRuleDestroy\n___elf_lazy_FcRuleDestroy:\n\tadrp x16, ___elf_lazy_symbol_FcRuleDestroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcRuleDestroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcRuleDestroy = { 0, "FcRuleDestroy" };
__asm__(".text\n.align 2\n.globl _FcRuleDestroy\n_FcRuleDestroy:\n\tmflr r0\n\tbcl 20, 31, LFcRuleDestroy$pb\nLFcRuleDestroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcRuleDestroy-LFcRuleDestroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcRuleDestroy-LFcRuleDestroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcRuleDestroy() {
	__asm__(".symbol_resolver _FcRuleDestroy");
#if defined(__arm64__)
	return __elf_lazy_FcRuleDestroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcRuleDestroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcScandir = { 0, "FcScandir" };
extern void __elf_lazy_FcScandir(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcScandir\n___elf_lazy_FcScandir:\n\tadrp x16, ___elf_lazy_symbol_FcScandir@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcScandir@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcScandir = { 0, "FcScandir" };
__asm__(".text\n.align 2\n.globl _FcScandir\n_FcScandir:\n\tmflr r0\n\tbcl 20, 31, LFcScandir$pb\nLFcScandir$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcScandir-LFcScandir$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcScandir-LFcScandir$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcScandir() {
	__asm__(".symbol_resolver _FcScandir");
#if defined(__arm64__)
	return __elf_lazy_FcScandir;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcScandir");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrBasename = { 0, "FcStrBasename" };
extern void __elf_lazy_FcStrBasename(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrBasename\n___elf_lazy_FcStrBasename:\n\tadrp x16, ___elf_lazy_symbol_FcStrBasename@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrBasename@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrBasename = { 0, "FcStrBasename" };
__asm__(".text\n.align 2\n.globl _FcStrBasename\n_FcStrBasename:\n\tmflr r0\n\tbcl 20, 31, LFcStrBasename$pb\nLFcStrBasename$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrBasename-LFcStrBasename$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrBasename-LFcStrBasename$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrBasename() {
	__asm__(".symbol_resolver _FcStrBasename");
#if defined(__arm64__)
	return __elf_lazy_FcStrBasename;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrBasename");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrBuildFilename = { 0, "FcStrBuildFilename" };
extern void __elf_lazy_FcStrBuildFilename(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrBuildFilename\n___elf_lazy_FcStrBuildFilename:\n\tadrp x16, ___elf_lazy_symbol_FcStrBuildFilename@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrBuildFilename@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrBuildFilename = { 0, "FcStrBuildFilename" };
__asm__(".text\n.align 2\n.globl _FcStrBuildFilename\n_FcStrBuildFilename:\n\tmflr r0\n\tbcl 20, 31, LFcStrBuildFilename$pb\nLFcStrBuildFilename$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrBuildFilename-LFcStrBuildFilename$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrBuildFilename-LFcStrBuildFilename$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrBuildFilename() {
	__asm__(".symbol_resolver _FcStrBuildFilename");
#if defined(__arm64__)
	return __elf_lazy_FcStrBuildFilename;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrBuildFilename");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrCmp = { 0, "FcStrCmp" };
extern void __elf_lazy_FcStrCmp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrCmp\n___elf_lazy_FcStrCmp:\n\tadrp x16, ___elf_lazy_symbol_FcStrCmp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrCmp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrCmp = { 0, "FcStrCmp" };
__asm__(".text\n.align 2\n.globl _FcStrCmp\n_FcStrCmp:\n\tmflr r0\n\tbcl 20, 31, LFcStrCmp$pb\nLFcStrCmp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrCmp-LFcStrCmp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrCmp-LFcStrCmp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrCmp() {
	__asm__(".symbol_resolver _FcStrCmp");
#if defined(__arm64__)
	return __elf_lazy_FcStrCmp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrCmp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrCmpIgnoreCase = { 0, "FcStrCmpIgnoreCase" };
extern void __elf_lazy_FcStrCmpIgnoreCase(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrCmpIgnoreCase\n___elf_lazy_FcStrCmpIgnoreCase:\n\tadrp x16, ___elf_lazy_symbol_FcStrCmpIgnoreCase@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrCmpIgnoreCase@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrCmpIgnoreCase = { 0, "FcStrCmpIgnoreCase" };
__asm__(".text\n.align 2\n.globl _FcStrCmpIgnoreCase\n_FcStrCmpIgnoreCase:\n\tmflr r0\n\tbcl 20, 31, LFcStrCmpIgnoreCase$pb\nLFcStrCmpIgnoreCase$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrCmpIgnoreCase-LFcStrCmpIgnoreCase$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrCmpIgnoreCase-LFcStrCmpIgnoreCase$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrCmpIgnoreCase() {
	__asm__(".symbol_resolver _FcStrCmpIgnoreCase");
#if defined(__arm64__)
	return __elf_lazy_FcStrCmpIgnoreCase;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrCmpIgnoreCase");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrCopy = { 0, "FcStrCopy" };
extern void __elf_lazy_FcStrCopy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrCopy\n___elf_lazy_FcStrCopy:\n\tadrp x16, ___elf_lazy_symbol_FcStrCopy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrCopy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrCopy = { 0, "FcStrCopy" };
__asm__(".text\n.align 2\n.globl _FcStrCopy\n_FcStrCopy:\n\tmflr r0\n\tbcl 20, 31, LFcStrCopy$pb\nLFcStrCopy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrCopy-LFcStrCopy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrCopy-LFcStrCopy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrCopy() {
	__asm__(".symbol_resolver _FcStrCopy");
#if defined(__arm64__)
	return __elf_lazy_FcStrCopy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrCopy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrCopyFilename = { 0, "FcStrCopyFilename" };
extern void __elf_lazy_FcStrCopyFilename(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrCopyFilename\n___elf_lazy_FcStrCopyFilename:\n\tadrp x16, ___elf_lazy_symbol_FcStrCopyFilename@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrCopyFilename@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrCopyFilename = { 0, "FcStrCopyFilename" };
__asm__(".text\n.align 2\n.globl _FcStrCopyFilename\n_FcStrCopyFilename:\n\tmflr r0\n\tbcl 20, 31, LFcStrCopyFilename$pb\nLFcStrCopyFilename$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrCopyFilename-LFcStrCopyFilename$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrCopyFilename-LFcStrCopyFilename$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrCopyFilename() {
	__asm__(".symbol_resolver _FcStrCopyFilename");
#if defined(__arm64__)
	return __elf_lazy_FcStrCopyFilename;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrCopyFilename");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrDirname = { 0, "FcStrDirname" };
extern void __elf_lazy_FcStrDirname(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrDirname\n___elf_lazy_FcStrDirname:\n\tadrp x16, ___elf_lazy_symbol_FcStrDirname@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrDirname@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrDirname = { 0, "FcStrDirname" };
__asm__(".text\n.align 2\n.globl _FcStrDirname\n_FcStrDirname:\n\tmflr r0\n\tbcl 20, 31, LFcStrDirname$pb\nLFcStrDirname$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrDirname-LFcStrDirname$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrDirname-LFcStrDirname$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrDirname() {
	__asm__(".symbol_resolver _FcStrDirname");
#if defined(__arm64__)
	return __elf_lazy_FcStrDirname;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrDirname");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrDowncase = { 0, "FcStrDowncase" };
extern void __elf_lazy_FcStrDowncase(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrDowncase\n___elf_lazy_FcStrDowncase:\n\tadrp x16, ___elf_lazy_symbol_FcStrDowncase@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrDowncase@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrDowncase = { 0, "FcStrDowncase" };
__asm__(".text\n.align 2\n.globl _FcStrDowncase\n_FcStrDowncase:\n\tmflr r0\n\tbcl 20, 31, LFcStrDowncase$pb\nLFcStrDowncase$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrDowncase-LFcStrDowncase$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrDowncase-LFcStrDowncase$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrDowncase() {
	__asm__(".symbol_resolver _FcStrDowncase");
#if defined(__arm64__)
	return __elf_lazy_FcStrDowncase;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrDowncase");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrFree = { 0, "FcStrFree" };
extern void __elf_lazy_FcStrFree(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrFree\n___elf_lazy_FcStrFree:\n\tadrp x16, ___elf_lazy_symbol_FcStrFree@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrFree@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrFree = { 0, "FcStrFree" };
__asm__(".text\n.align 2\n.globl _FcStrFree\n_FcStrFree:\n\tmflr r0\n\tbcl 20, 31, LFcStrFree$pb\nLFcStrFree$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrFree-LFcStrFree$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrFree-LFcStrFree$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrFree() {
	__asm__(".symbol_resolver _FcStrFree");
#if defined(__arm64__)
	return __elf_lazy_FcStrFree;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrFree");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrListCreate = { 0, "FcStrListCreate" };
extern void __elf_lazy_FcStrListCreate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrListCreate\n___elf_lazy_FcStrListCreate:\n\tadrp x16, ___elf_lazy_symbol_FcStrListCreate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrListCreate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrListCreate = { 0, "FcStrListCreate" };
__asm__(".text\n.align 2\n.globl _FcStrListCreate\n_FcStrListCreate:\n\tmflr r0\n\tbcl 20, 31, LFcStrListCreate$pb\nLFcStrListCreate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrListCreate-LFcStrListCreate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrListCreate-LFcStrListCreate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrListCreate() {
	__asm__(".symbol_resolver _FcStrListCreate");
#if defined(__arm64__)
	return __elf_lazy_FcStrListCreate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrListCreate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrListDone = { 0, "FcStrListDone" };
extern void __elf_lazy_FcStrListDone(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrListDone\n___elf_lazy_FcStrListDone:\n\tadrp x16, ___elf_lazy_symbol_FcStrListDone@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrListDone@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrListDone = { 0, "FcStrListDone" };
__asm__(".text\n.align 2\n.globl _FcStrListDone\n_FcStrListDone:\n\tmflr r0\n\tbcl 20, 31, LFcStrListDone$pb\nLFcStrListDone$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrListDone-LFcStrListDone$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrListDone-LFcStrListDone$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrListDone() {
	__asm__(".symbol_resolver _FcStrListDone");
#if defined(__arm64__)
	return __elf_lazy_FcStrListDone;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrListDone");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrListFirst = { 0, "FcStrListFirst" };
extern void __elf_lazy_FcStrListFirst(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrListFirst\n___elf_lazy_FcStrListFirst:\n\tadrp x16, ___elf_lazy_symbol_FcStrListFirst@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrListFirst@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrListFirst = { 0, "FcStrListFirst" };
__asm__(".text\n.align 2\n.globl _FcStrListFirst\n_FcStrListFirst:\n\tmflr r0\n\tbcl 20, 31, LFcStrListFirst$pb\nLFcStrListFirst$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrListFirst-LFcStrListFirst$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrListFirst-LFcStrListFirst$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrListFirst() {
	__asm__(".symbol_resolver _FcStrListFirst");
#if defined(__arm64__)
	return __elf_lazy_FcStrListFirst;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrListFirst");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrListNext = { 0, "FcStrListNext" };
extern void __elf_lazy_FcStrListNext(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrListNext\n___elf_lazy_FcStrListNext:\n\tadrp x16, ___elf_lazy_symbol_FcStrListNext@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrListNext@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrListNext = { 0, "FcStrListNext" };
__asm__(".text\n.align 2\n.globl _FcStrListNext\n_FcStrListNext:\n\tmflr r0\n\tbcl 20, 31, LFcStrListNext$pb\nLFcStrListNext$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrListNext-LFcStrListNext$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrListNext-LFcStrListNext$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrListNext() {
	__asm__(".symbol_resolver _FcStrListNext");
#if defined(__arm64__)
	return __elf_lazy_FcStrListNext;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrListNext");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrPlus = { 0, "FcStrPlus" };
extern void __elf_lazy_FcStrPlus(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrPlus\n___elf_lazy_FcStrPlus:\n\tadrp x16, ___elf_lazy_symbol_FcStrPlus@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrPlus@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrPlus = { 0, "FcStrPlus" };
__asm__(".text\n.align 2\n.globl _FcStrPlus\n_FcStrPlus:\n\tmflr r0\n\tbcl 20, 31, LFcStrPlus$pb\nLFcStrPlus$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrPlus-LFcStrPlus$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrPlus-LFcStrPlus$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrPlus() {
	__asm__(".symbol_resolver _FcStrPlus");
#if defined(__arm64__)
	return __elf_lazy_FcStrPlus;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrPlus");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrSetAdd = { 0, "FcStrSetAdd" };
extern void __elf_lazy_FcStrSetAdd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrSetAdd\n___elf_lazy_FcStrSetAdd:\n\tadrp x16, ___elf_lazy_symbol_FcStrSetAdd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrSetAdd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrSetAdd = { 0, "FcStrSetAdd" };
__asm__(".text\n.align 2\n.globl _FcStrSetAdd\n_FcStrSetAdd:\n\tmflr r0\n\tbcl 20, 31, LFcStrSetAdd$pb\nLFcStrSetAdd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrSetAdd-LFcStrSetAdd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrSetAdd-LFcStrSetAdd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrSetAdd() {
	__asm__(".symbol_resolver _FcStrSetAdd");
#if defined(__arm64__)
	return __elf_lazy_FcStrSetAdd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrSetAdd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrSetAddFilename = { 0, "FcStrSetAddFilename" };
extern void __elf_lazy_FcStrSetAddFilename(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrSetAddFilename\n___elf_lazy_FcStrSetAddFilename:\n\tadrp x16, ___elf_lazy_symbol_FcStrSetAddFilename@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrSetAddFilename@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrSetAddFilename = { 0, "FcStrSetAddFilename" };
__asm__(".text\n.align 2\n.globl _FcStrSetAddFilename\n_FcStrSetAddFilename:\n\tmflr r0\n\tbcl 20, 31, LFcStrSetAddFilename$pb\nLFcStrSetAddFilename$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrSetAddFilename-LFcStrSetAddFilename$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrSetAddFilename-LFcStrSetAddFilename$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrSetAddFilename() {
	__asm__(".symbol_resolver _FcStrSetAddFilename");
#if defined(__arm64__)
	return __elf_lazy_FcStrSetAddFilename;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrSetAddFilename");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrSetCreate = { 0, "FcStrSetCreate" };
extern void __elf_lazy_FcStrSetCreate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrSetCreate\n___elf_lazy_FcStrSetCreate:\n\tadrp x16, ___elf_lazy_symbol_FcStrSetCreate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrSetCreate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrSetCreate = { 0, "FcStrSetCreate" };
__asm__(".text\n.align 2\n.globl _FcStrSetCreate\n_FcStrSetCreate:\n\tmflr r0\n\tbcl 20, 31, LFcStrSetCreate$pb\nLFcStrSetCreate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrSetCreate-LFcStrSetCreate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrSetCreate-LFcStrSetCreate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrSetCreate() {
	__asm__(".symbol_resolver _FcStrSetCreate");
#if defined(__arm64__)
	return __elf_lazy_FcStrSetCreate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrSetCreate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrSetDel = { 0, "FcStrSetDel" };
extern void __elf_lazy_FcStrSetDel(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrSetDel\n___elf_lazy_FcStrSetDel:\n\tadrp x16, ___elf_lazy_symbol_FcStrSetDel@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrSetDel@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrSetDel = { 0, "FcStrSetDel" };
__asm__(".text\n.align 2\n.globl _FcStrSetDel\n_FcStrSetDel:\n\tmflr r0\n\tbcl 20, 31, LFcStrSetDel$pb\nLFcStrSetDel$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrSetDel-LFcStrSetDel$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrSetDel-LFcStrSetDel$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrSetDel() {
	__asm__(".symbol_resolver _FcStrSetDel");
#if defined(__arm64__)
	return __elf_lazy_FcStrSetDel;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrSetDel");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrSetDestroy = { 0, "FcStrSetDestroy" };
extern void __elf_lazy_FcStrSetDestroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrSetDestroy\n___elf_lazy_FcStrSetDestroy:\n\tadrp x16, ___elf_lazy_symbol_FcStrSetDestroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrSetDestroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrSetDestroy = { 0, "FcStrSetDestroy" };
__asm__(".text\n.align 2\n.globl _FcStrSetDestroy\n_FcStrSetDestroy:\n\tmflr r0\n\tbcl 20, 31, LFcStrSetDestroy$pb\nLFcStrSetDestroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrSetDestroy-LFcStrSetDestroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrSetDestroy-LFcStrSetDestroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrSetDestroy() {
	__asm__(".symbol_resolver _FcStrSetDestroy");
#if defined(__arm64__)
	return __elf_lazy_FcStrSetDestroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrSetDestroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrSetEqual = { 0, "FcStrSetEqual" };
extern void __elf_lazy_FcStrSetEqual(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrSetEqual\n___elf_lazy_FcStrSetEqual:\n\tadrp x16, ___elf_lazy_symbol_FcStrSetEqual@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrSetEqual@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrSetEqual = { 0, "FcStrSetEqual" };
__asm__(".text\n.align 2\n.globl _FcStrSetEqual\n_FcStrSetEqual:\n\tmflr r0\n\tbcl 20, 31, LFcStrSetEqual$pb\nLFcStrSetEqual$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrSetEqual-LFcStrSetEqual$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrSetEqual-LFcStrSetEqual$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrSetEqual() {
	__asm__(".symbol_resolver _FcStrSetEqual");
#if defined(__arm64__)
	return __elf_lazy_FcStrSetEqual;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrSetEqual");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrSetMember = { 0, "FcStrSetMember" };
extern void __elf_lazy_FcStrSetMember(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrSetMember\n___elf_lazy_FcStrSetMember:\n\tadrp x16, ___elf_lazy_symbol_FcStrSetMember@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrSetMember@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrSetMember = { 0, "FcStrSetMember" };
__asm__(".text\n.align 2\n.globl _FcStrSetMember\n_FcStrSetMember:\n\tmflr r0\n\tbcl 20, 31, LFcStrSetMember$pb\nLFcStrSetMember$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrSetMember-LFcStrSetMember$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrSetMember-LFcStrSetMember$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrSetMember() {
	__asm__(".symbol_resolver _FcStrSetMember");
#if defined(__arm64__)
	return __elf_lazy_FcStrSetMember;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrSetMember");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrStr = { 0, "FcStrStr" };
extern void __elf_lazy_FcStrStr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrStr\n___elf_lazy_FcStrStr:\n\tadrp x16, ___elf_lazy_symbol_FcStrStr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrStr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrStr = { 0, "FcStrStr" };
__asm__(".text\n.align 2\n.globl _FcStrStr\n_FcStrStr:\n\tmflr r0\n\tbcl 20, 31, LFcStrStr$pb\nLFcStrStr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrStr-LFcStrStr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrStr-LFcStrStr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrStr() {
	__asm__(".symbol_resolver _FcStrStr");
#if defined(__arm64__)
	return __elf_lazy_FcStrStr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrStr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrStrIgnoreCase = { 0, "FcStrStrIgnoreCase" };
extern void __elf_lazy_FcStrStrIgnoreCase(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcStrStrIgnoreCase\n___elf_lazy_FcStrStrIgnoreCase:\n\tadrp x16, ___elf_lazy_symbol_FcStrStrIgnoreCase@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcStrStrIgnoreCase@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcStrStrIgnoreCase = { 0, "FcStrStrIgnoreCase" };
__asm__(".text\n.align 2\n.globl _FcStrStrIgnoreCase\n_FcStrStrIgnoreCase:\n\tmflr r0\n\tbcl 20, 31, LFcStrStrIgnoreCase$pb\nLFcStrStrIgnoreCase$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcStrStrIgnoreCase-LFcStrStrIgnoreCase$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcStrStrIgnoreCase-LFcStrStrIgnoreCase$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcStrStrIgnoreCase() {
	__asm__(".symbol_resolver _FcStrStrIgnoreCase");
#if defined(__arm64__)
	return __elf_lazy_FcStrStrIgnoreCase;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcStrStrIgnoreCase");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcUcs4ToUtf8 = { 0, "FcUcs4ToUtf8" };
extern void __elf_lazy_FcUcs4ToUtf8(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcUcs4ToUtf8\n___elf_lazy_FcUcs4ToUtf8:\n\tadrp x16, ___elf_lazy_symbol_FcUcs4ToUtf8@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcUcs4ToUtf8@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcUcs4ToUtf8 = { 0, "FcUcs4ToUtf8" };
__asm__(".text\n.align 2\n.globl _FcUcs4ToUtf8\n_FcUcs4ToUtf8:\n\tmflr r0\n\tbcl 20, 31, LFcUcs4ToUtf8$pb\nLFcUcs4ToUtf8$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcUcs4ToUtf8-LFcUcs4ToUtf8$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcUcs4ToUtf8-LFcUcs4ToUtf8$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcUcs4ToUtf8() {
	__asm__(".symbol_resolver _FcUcs4ToUtf8");
#if defined(__arm64__)
	return __elf_lazy_FcUcs4ToUtf8;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcUcs4ToUtf8");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcUtf16Len = { 0, "FcUtf16Len" };
extern void __elf_lazy_FcUtf16Len(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcUtf16Len\n___elf_lazy_FcUtf16Len:\n\tadrp x16, ___elf_lazy_symbol_FcUtf16Len@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcUtf16Len@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcUtf16Len = { 0, "FcUtf16Len" };
__asm__(".text\n.align 2\n.globl _FcUtf16Len\n_FcUtf16Len:\n\tmflr r0\n\tbcl 20, 31, LFcUtf16Len$pb\nLFcUtf16Len$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcUtf16Len-LFcUtf16Len$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcUtf16Len-LFcUtf16Len$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcUtf16Len() {
	__asm__(".symbol_resolver _FcUtf16Len");
#if defined(__arm64__)
	return __elf_lazy_FcUtf16Len;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcUtf16Len");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcUtf16ToUcs4 = { 0, "FcUtf16ToUcs4" };
extern void __elf_lazy_FcUtf16ToUcs4(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcUtf16ToUcs4\n___elf_lazy_FcUtf16ToUcs4:\n\tadrp x16, ___elf_lazy_symbol_FcUtf16ToUcs4@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcUtf16ToUcs4@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcUtf16ToUcs4 = { 0, "FcUtf16ToUcs4" };
__asm__(".text\n.align 2\n.globl _FcUtf16ToUcs4\n_FcUtf16ToUcs4:\n\tmflr r0\n\tbcl 20, 31, LFcUtf16ToUcs4$pb\nLFcUtf16ToUcs4$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcUtf16ToUcs4-LFcUtf16ToUcs4$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcUtf16ToUcs4-LFcUtf16ToUcs4$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcUtf16ToUcs4() {
	__asm__(".symbol_resolver _FcUtf16ToUcs4");
#if defined(__arm64__)
	return __elf_lazy_FcUtf16ToUcs4;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcUtf16ToUcs4");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcUtf8Len = { 0, "FcUtf8Len" };
extern void __elf_lazy_FcUtf8Len(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcUtf8Len\n___elf_lazy_FcUtf8Len:\n\tadrp x16, ___elf_lazy_symbol_FcUtf8Len@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcUtf8Len@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcUtf8Len = { 0, "FcUtf8Len" };
__asm__(".text\n.align 2\n.globl _FcUtf8Len\n_FcUtf8Len:\n\tmflr r0\n\tbcl 20, 31, LFcUtf8Len$pb\nLFcUtf8Len$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcUtf8Len-LFcUtf8Len$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcUtf8Len-LFcUtf8Len$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcUtf8Len() {
	__asm__(".symbol_resolver _FcUtf8Len");
#if defined(__arm64__)
	return __elf_lazy_FcUtf8Len;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcUtf8Len");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcUtf8ToUcs4 = { 0, "FcUtf8ToUcs4" };
extern void __elf_lazy_FcUtf8ToUcs4(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcUtf8ToUcs4\n___elf_lazy_FcUtf8ToUcs4:\n\tadrp x16, ___elf_lazy_symbol_FcUtf8ToUcs4@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcUtf8ToUcs4@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcUtf8ToUcs4 = { 0, "FcUtf8ToUcs4" };
__asm__(".text\n.align 2\n.globl _FcUtf8ToUcs4\n_FcUtf8ToUcs4:\n\tmflr r0\n\tbcl 20, 31, LFcUtf8ToUcs4$pb\nLFcUtf8ToUcs4$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcUtf8ToUcs4-LFcUtf8ToUcs4$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcUtf8ToUcs4-LFcUtf8ToUcs4$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcUtf8ToUcs4() {
	__asm__(".symbol_resolver _FcUtf8ToUcs4");
#if defined(__arm64__)
	return __elf_lazy_FcUtf8ToUcs4;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcUtf8ToUcs4");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcValueDestroy = { 0, "FcValueDestroy" };
extern void __elf_lazy_FcValueDestroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcValueDestroy\n___elf_lazy_FcValueDestroy:\n\tadrp x16, ___elf_lazy_symbol_FcValueDestroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcValueDestroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcValueDestroy = { 0, "FcValueDestroy" };
__asm__(".text\n.align 2\n.globl _FcValueDestroy\n_FcValueDestroy:\n\tmflr r0\n\tbcl 20, 31, LFcValueDestroy$pb\nLFcValueDestroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcValueDestroy-LFcValueDestroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcValueDestroy-LFcValueDestroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcValueDestroy() {
	__asm__(".symbol_resolver _FcValueDestroy");
#if defined(__arm64__)
	return __elf_lazy_FcValueDestroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcValueDestroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcValueEqual = { 0, "FcValueEqual" };
extern void __elf_lazy_FcValueEqual(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcValueEqual\n___elf_lazy_FcValueEqual:\n\tadrp x16, ___elf_lazy_symbol_FcValueEqual@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcValueEqual@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcValueEqual = { 0, "FcValueEqual" };
__asm__(".text\n.align 2\n.globl _FcValueEqual\n_FcValueEqual:\n\tmflr r0\n\tbcl 20, 31, LFcValueEqual$pb\nLFcValueEqual$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcValueEqual-LFcValueEqual$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcValueEqual-LFcValueEqual$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcValueEqual() {
	__asm__(".symbol_resolver _FcValueEqual");
#if defined(__arm64__)
	return __elf_lazy_FcValueEqual;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcValueEqual");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcValuePrint = { 0, "FcValuePrint" };
extern void __elf_lazy_FcValuePrint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcValuePrint\n___elf_lazy_FcValuePrint:\n\tadrp x16, ___elf_lazy_symbol_FcValuePrint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcValuePrint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcValuePrint = { 0, "FcValuePrint" };
__asm__(".text\n.align 2\n.globl _FcValuePrint\n_FcValuePrint:\n\tmflr r0\n\tbcl 20, 31, LFcValuePrint$pb\nLFcValuePrint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcValuePrint-LFcValuePrint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcValuePrint-LFcValuePrint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcValuePrint() {
	__asm__(".symbol_resolver _FcValuePrint");
#if defined(__arm64__)
	return __elf_lazy_FcValuePrint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcValuePrint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcValueSave = { 0, "FcValueSave" };
extern void __elf_lazy_FcValueSave(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcValueSave\n___elf_lazy_FcValueSave:\n\tadrp x16, ___elf_lazy_symbol_FcValueSave@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcValueSave@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcValueSave = { 0, "FcValueSave" };
__asm__(".text\n.align 2\n.globl _FcValueSave\n_FcValueSave:\n\tmflr r0\n\tbcl 20, 31, LFcValueSave$pb\nLFcValueSave$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcValueSave-LFcValueSave$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcValueSave-LFcValueSave$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcValueSave() {
	__asm__(".symbol_resolver _FcValueSave");
#if defined(__arm64__)
	return __elf_lazy_FcValueSave;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcValueSave");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcWeightFromOpenType = { 0, "FcWeightFromOpenType" };
extern void __elf_lazy_FcWeightFromOpenType(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcWeightFromOpenType\n___elf_lazy_FcWeightFromOpenType:\n\tadrp x16, ___elf_lazy_symbol_FcWeightFromOpenType@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcWeightFromOpenType@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcWeightFromOpenType = { 0, "FcWeightFromOpenType" };
__asm__(".text\n.align 2\n.globl _FcWeightFromOpenType\n_FcWeightFromOpenType:\n\tmflr r0\n\tbcl 20, 31, LFcWeightFromOpenType$pb\nLFcWeightFromOpenType$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcWeightFromOpenType-LFcWeightFromOpenType$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcWeightFromOpenType-LFcWeightFromOpenType$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcWeightFromOpenType() {
	__asm__(".symbol_resolver _FcWeightFromOpenType");
#if defined(__arm64__)
	return __elf_lazy_FcWeightFromOpenType;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcWeightFromOpenType");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcWeightFromOpenTypeDouble = { 0, "FcWeightFromOpenTypeDouble" };
extern void __elf_lazy_FcWeightFromOpenTypeDouble(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcWeightFromOpenTypeDouble\n___elf_lazy_FcWeightFromOpenTypeDouble:\n\tadrp x16, ___elf_lazy_symbol_FcWeightFromOpenTypeDouble@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcWeightFromOpenTypeDouble@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcWeightFromOpenTypeDouble = { 0, "FcWeightFromOpenTypeDouble" };
__asm__(".text\n.align 2\n.globl _FcWeightFromOpenTypeDouble\n_FcWeightFromOpenTypeDouble:\n\tmflr r0\n\tbcl 20, 31, LFcWeightFromOpenTypeDouble$pb\nLFcWeightFromOpenTypeDouble$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcWeightFromOpenTypeDouble-LFcWeightFromOpenTypeDouble$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcWeightFromOpenTypeDouble-LFcWeightFromOpenTypeDouble$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcWeightFromOpenTypeDouble() {
	__asm__(".symbol_resolver _FcWeightFromOpenTypeDouble");
#if defined(__arm64__)
	return __elf_lazy_FcWeightFromOpenTypeDouble;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcWeightFromOpenTypeDouble");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcWeightToOpenType = { 0, "FcWeightToOpenType" };
extern void __elf_lazy_FcWeightToOpenType(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcWeightToOpenType\n___elf_lazy_FcWeightToOpenType:\n\tadrp x16, ___elf_lazy_symbol_FcWeightToOpenType@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcWeightToOpenType@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcWeightToOpenType = { 0, "FcWeightToOpenType" };
__asm__(".text\n.align 2\n.globl _FcWeightToOpenType\n_FcWeightToOpenType:\n\tmflr r0\n\tbcl 20, 31, LFcWeightToOpenType$pb\nLFcWeightToOpenType$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcWeightToOpenType-LFcWeightToOpenType$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcWeightToOpenType-LFcWeightToOpenType$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcWeightToOpenType() {
	__asm__(".symbol_resolver _FcWeightToOpenType");
#if defined(__arm64__)
	return __elf_lazy_FcWeightToOpenType;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcWeightToOpenType");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcWeightToOpenTypeDouble = { 0, "FcWeightToOpenTypeDouble" };
extern void __elf_lazy_FcWeightToOpenTypeDouble(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FcWeightToOpenTypeDouble\n___elf_lazy_FcWeightToOpenTypeDouble:\n\tadrp x16, ___elf_lazy_symbol_FcWeightToOpenTypeDouble@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FcWeightToOpenTypeDouble@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FcWeightToOpenTypeDouble = { 0, "FcWeightToOpenTypeDouble" };
__asm__(".text\n.align 2\n.globl _FcWeightToOpenTypeDouble\n_FcWeightToOpenTypeDouble:\n\tmflr r0\n\tbcl 20, 31, LFcWeightToOpenTypeDouble$pb\nLFcWeightToOpenTypeDouble$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FcWeightToOpenTypeDouble-LFcWeightToOpenTypeDouble$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FcWeightToOpenTypeDouble-LFcWeightToOpenTypeDouble$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FcWeightToOpenTypeDouble() {
	__asm__(".symbol_resolver _FcWeightToOpenTypeDouble");
#if defined(__arm64__)
	return __elf_lazy_FcWeightToOpenTypeDouble;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FcWeightToOpenTypeDouble");
}
#endif

asm(".section __TEXT,__elfname\n.private_extern ___elfname\n___elfname: .asciz \"libfontconfig.so.1\"");
void* __elf_get_default_langs(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "default_langs");
}

void* __elf_get_other_types(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "other_types");
}

