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
struct lazy_symbol __elf_lazy_symbol_FTC_CMapCache_Lookup = { 0, "FTC_CMapCache_Lookup" };
extern void __elf_lazy_FTC_CMapCache_Lookup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FTC_CMapCache_Lookup\n___elf_lazy_FTC_CMapCache_Lookup:\n\tadrp x16, ___elf_lazy_symbol_FTC_CMapCache_Lookup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FTC_CMapCache_Lookup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_CMapCache_Lookup = { 0, "FTC_CMapCache_Lookup" };
__asm__(".text\n.align 2\n.globl _FTC_CMapCache_Lookup\n_FTC_CMapCache_Lookup:\n\tmflr r0\n\tbcl 20, 31, LFTC_CMapCache_Lookup$pb\nLFTC_CMapCache_Lookup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FTC_CMapCache_Lookup-LFTC_CMapCache_Lookup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FTC_CMapCache_Lookup-LFTC_CMapCache_Lookup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FTC_CMapCache_Lookup() {
	__asm__(".symbol_resolver _FTC_CMapCache_Lookup");
#if defined(__arm64__)
	return __elf_lazy_FTC_CMapCache_Lookup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FTC_CMapCache_Lookup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_CMapCache_New = { 0, "FTC_CMapCache_New" };
extern void __elf_lazy_FTC_CMapCache_New(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FTC_CMapCache_New\n___elf_lazy_FTC_CMapCache_New:\n\tadrp x16, ___elf_lazy_symbol_FTC_CMapCache_New@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FTC_CMapCache_New@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_CMapCache_New = { 0, "FTC_CMapCache_New" };
__asm__(".text\n.align 2\n.globl _FTC_CMapCache_New\n_FTC_CMapCache_New:\n\tmflr r0\n\tbcl 20, 31, LFTC_CMapCache_New$pb\nLFTC_CMapCache_New$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FTC_CMapCache_New-LFTC_CMapCache_New$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FTC_CMapCache_New-LFTC_CMapCache_New$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FTC_CMapCache_New() {
	__asm__(".symbol_resolver _FTC_CMapCache_New");
#if defined(__arm64__)
	return __elf_lazy_FTC_CMapCache_New;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FTC_CMapCache_New");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_ImageCache_Lookup = { 0, "FTC_ImageCache_Lookup" };
extern void __elf_lazy_FTC_ImageCache_Lookup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FTC_ImageCache_Lookup\n___elf_lazy_FTC_ImageCache_Lookup:\n\tadrp x16, ___elf_lazy_symbol_FTC_ImageCache_Lookup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FTC_ImageCache_Lookup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_ImageCache_Lookup = { 0, "FTC_ImageCache_Lookup" };
__asm__(".text\n.align 2\n.globl _FTC_ImageCache_Lookup\n_FTC_ImageCache_Lookup:\n\tmflr r0\n\tbcl 20, 31, LFTC_ImageCache_Lookup$pb\nLFTC_ImageCache_Lookup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FTC_ImageCache_Lookup-LFTC_ImageCache_Lookup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FTC_ImageCache_Lookup-LFTC_ImageCache_Lookup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FTC_ImageCache_Lookup() {
	__asm__(".symbol_resolver _FTC_ImageCache_Lookup");
#if defined(__arm64__)
	return __elf_lazy_FTC_ImageCache_Lookup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FTC_ImageCache_Lookup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_ImageCache_LookupScaler = { 0, "FTC_ImageCache_LookupScaler" };
extern void __elf_lazy_FTC_ImageCache_LookupScaler(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FTC_ImageCache_LookupScaler\n___elf_lazy_FTC_ImageCache_LookupScaler:\n\tadrp x16, ___elf_lazy_symbol_FTC_ImageCache_LookupScaler@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FTC_ImageCache_LookupScaler@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_ImageCache_LookupScaler = { 0, "FTC_ImageCache_LookupScaler" };
__asm__(".text\n.align 2\n.globl _FTC_ImageCache_LookupScaler\n_FTC_ImageCache_LookupScaler:\n\tmflr r0\n\tbcl 20, 31, LFTC_ImageCache_LookupScaler$pb\nLFTC_ImageCache_LookupScaler$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FTC_ImageCache_LookupScaler-LFTC_ImageCache_LookupScaler$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FTC_ImageCache_LookupScaler-LFTC_ImageCache_LookupScaler$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FTC_ImageCache_LookupScaler() {
	__asm__(".symbol_resolver _FTC_ImageCache_LookupScaler");
#if defined(__arm64__)
	return __elf_lazy_FTC_ImageCache_LookupScaler;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FTC_ImageCache_LookupScaler");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_ImageCache_New = { 0, "FTC_ImageCache_New" };
extern void __elf_lazy_FTC_ImageCache_New(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FTC_ImageCache_New\n___elf_lazy_FTC_ImageCache_New:\n\tadrp x16, ___elf_lazy_symbol_FTC_ImageCache_New@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FTC_ImageCache_New@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_ImageCache_New = { 0, "FTC_ImageCache_New" };
__asm__(".text\n.align 2\n.globl _FTC_ImageCache_New\n_FTC_ImageCache_New:\n\tmflr r0\n\tbcl 20, 31, LFTC_ImageCache_New$pb\nLFTC_ImageCache_New$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FTC_ImageCache_New-LFTC_ImageCache_New$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FTC_ImageCache_New-LFTC_ImageCache_New$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FTC_ImageCache_New() {
	__asm__(".symbol_resolver _FTC_ImageCache_New");
#if defined(__arm64__)
	return __elf_lazy_FTC_ImageCache_New;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FTC_ImageCache_New");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_Manager_Done = { 0, "FTC_Manager_Done" };
extern void __elf_lazy_FTC_Manager_Done(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FTC_Manager_Done\n___elf_lazy_FTC_Manager_Done:\n\tadrp x16, ___elf_lazy_symbol_FTC_Manager_Done@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FTC_Manager_Done@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_Manager_Done = { 0, "FTC_Manager_Done" };
__asm__(".text\n.align 2\n.globl _FTC_Manager_Done\n_FTC_Manager_Done:\n\tmflr r0\n\tbcl 20, 31, LFTC_Manager_Done$pb\nLFTC_Manager_Done$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FTC_Manager_Done-LFTC_Manager_Done$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FTC_Manager_Done-LFTC_Manager_Done$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FTC_Manager_Done() {
	__asm__(".symbol_resolver _FTC_Manager_Done");
#if defined(__arm64__)
	return __elf_lazy_FTC_Manager_Done;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FTC_Manager_Done");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_Manager_LookupFace = { 0, "FTC_Manager_LookupFace" };
extern void __elf_lazy_FTC_Manager_LookupFace(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FTC_Manager_LookupFace\n___elf_lazy_FTC_Manager_LookupFace:\n\tadrp x16, ___elf_lazy_symbol_FTC_Manager_LookupFace@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FTC_Manager_LookupFace@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_Manager_LookupFace = { 0, "FTC_Manager_LookupFace" };
__asm__(".text\n.align 2\n.globl _FTC_Manager_LookupFace\n_FTC_Manager_LookupFace:\n\tmflr r0\n\tbcl 20, 31, LFTC_Manager_LookupFace$pb\nLFTC_Manager_LookupFace$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FTC_Manager_LookupFace-LFTC_Manager_LookupFace$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FTC_Manager_LookupFace-LFTC_Manager_LookupFace$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FTC_Manager_LookupFace() {
	__asm__(".symbol_resolver _FTC_Manager_LookupFace");
#if defined(__arm64__)
	return __elf_lazy_FTC_Manager_LookupFace;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FTC_Manager_LookupFace");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_Manager_LookupSize = { 0, "FTC_Manager_LookupSize" };
extern void __elf_lazy_FTC_Manager_LookupSize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FTC_Manager_LookupSize\n___elf_lazy_FTC_Manager_LookupSize:\n\tadrp x16, ___elf_lazy_symbol_FTC_Manager_LookupSize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FTC_Manager_LookupSize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_Manager_LookupSize = { 0, "FTC_Manager_LookupSize" };
__asm__(".text\n.align 2\n.globl _FTC_Manager_LookupSize\n_FTC_Manager_LookupSize:\n\tmflr r0\n\tbcl 20, 31, LFTC_Manager_LookupSize$pb\nLFTC_Manager_LookupSize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FTC_Manager_LookupSize-LFTC_Manager_LookupSize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FTC_Manager_LookupSize-LFTC_Manager_LookupSize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FTC_Manager_LookupSize() {
	__asm__(".symbol_resolver _FTC_Manager_LookupSize");
#if defined(__arm64__)
	return __elf_lazy_FTC_Manager_LookupSize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FTC_Manager_LookupSize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_Manager_New = { 0, "FTC_Manager_New" };
extern void __elf_lazy_FTC_Manager_New(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FTC_Manager_New\n___elf_lazy_FTC_Manager_New:\n\tadrp x16, ___elf_lazy_symbol_FTC_Manager_New@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FTC_Manager_New@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_Manager_New = { 0, "FTC_Manager_New" };
__asm__(".text\n.align 2\n.globl _FTC_Manager_New\n_FTC_Manager_New:\n\tmflr r0\n\tbcl 20, 31, LFTC_Manager_New$pb\nLFTC_Manager_New$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FTC_Manager_New-LFTC_Manager_New$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FTC_Manager_New-LFTC_Manager_New$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FTC_Manager_New() {
	__asm__(".symbol_resolver _FTC_Manager_New");
#if defined(__arm64__)
	return __elf_lazy_FTC_Manager_New;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FTC_Manager_New");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_Manager_RemoveFaceID = { 0, "FTC_Manager_RemoveFaceID" };
extern void __elf_lazy_FTC_Manager_RemoveFaceID(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FTC_Manager_RemoveFaceID\n___elf_lazy_FTC_Manager_RemoveFaceID:\n\tadrp x16, ___elf_lazy_symbol_FTC_Manager_RemoveFaceID@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FTC_Manager_RemoveFaceID@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_Manager_RemoveFaceID = { 0, "FTC_Manager_RemoveFaceID" };
__asm__(".text\n.align 2\n.globl _FTC_Manager_RemoveFaceID\n_FTC_Manager_RemoveFaceID:\n\tmflr r0\n\tbcl 20, 31, LFTC_Manager_RemoveFaceID$pb\nLFTC_Manager_RemoveFaceID$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FTC_Manager_RemoveFaceID-LFTC_Manager_RemoveFaceID$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FTC_Manager_RemoveFaceID-LFTC_Manager_RemoveFaceID$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FTC_Manager_RemoveFaceID() {
	__asm__(".symbol_resolver _FTC_Manager_RemoveFaceID");
#if defined(__arm64__)
	return __elf_lazy_FTC_Manager_RemoveFaceID;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FTC_Manager_RemoveFaceID");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_Manager_Reset = { 0, "FTC_Manager_Reset" };
extern void __elf_lazy_FTC_Manager_Reset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FTC_Manager_Reset\n___elf_lazy_FTC_Manager_Reset:\n\tadrp x16, ___elf_lazy_symbol_FTC_Manager_Reset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FTC_Manager_Reset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_Manager_Reset = { 0, "FTC_Manager_Reset" };
__asm__(".text\n.align 2\n.globl _FTC_Manager_Reset\n_FTC_Manager_Reset:\n\tmflr r0\n\tbcl 20, 31, LFTC_Manager_Reset$pb\nLFTC_Manager_Reset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FTC_Manager_Reset-LFTC_Manager_Reset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FTC_Manager_Reset-LFTC_Manager_Reset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FTC_Manager_Reset() {
	__asm__(".symbol_resolver _FTC_Manager_Reset");
#if defined(__arm64__)
	return __elf_lazy_FTC_Manager_Reset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FTC_Manager_Reset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_Node_Unref = { 0, "FTC_Node_Unref" };
extern void __elf_lazy_FTC_Node_Unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FTC_Node_Unref\n___elf_lazy_FTC_Node_Unref:\n\tadrp x16, ___elf_lazy_symbol_FTC_Node_Unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FTC_Node_Unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_Node_Unref = { 0, "FTC_Node_Unref" };
__asm__(".text\n.align 2\n.globl _FTC_Node_Unref\n_FTC_Node_Unref:\n\tmflr r0\n\tbcl 20, 31, LFTC_Node_Unref$pb\nLFTC_Node_Unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FTC_Node_Unref-LFTC_Node_Unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FTC_Node_Unref-LFTC_Node_Unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FTC_Node_Unref() {
	__asm__(".symbol_resolver _FTC_Node_Unref");
#if defined(__arm64__)
	return __elf_lazy_FTC_Node_Unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FTC_Node_Unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_SBitCache_Lookup = { 0, "FTC_SBitCache_Lookup" };
extern void __elf_lazy_FTC_SBitCache_Lookup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FTC_SBitCache_Lookup\n___elf_lazy_FTC_SBitCache_Lookup:\n\tadrp x16, ___elf_lazy_symbol_FTC_SBitCache_Lookup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FTC_SBitCache_Lookup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_SBitCache_Lookup = { 0, "FTC_SBitCache_Lookup" };
__asm__(".text\n.align 2\n.globl _FTC_SBitCache_Lookup\n_FTC_SBitCache_Lookup:\n\tmflr r0\n\tbcl 20, 31, LFTC_SBitCache_Lookup$pb\nLFTC_SBitCache_Lookup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FTC_SBitCache_Lookup-LFTC_SBitCache_Lookup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FTC_SBitCache_Lookup-LFTC_SBitCache_Lookup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FTC_SBitCache_Lookup() {
	__asm__(".symbol_resolver _FTC_SBitCache_Lookup");
#if defined(__arm64__)
	return __elf_lazy_FTC_SBitCache_Lookup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FTC_SBitCache_Lookup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_SBitCache_LookupScaler = { 0, "FTC_SBitCache_LookupScaler" };
extern void __elf_lazy_FTC_SBitCache_LookupScaler(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FTC_SBitCache_LookupScaler\n___elf_lazy_FTC_SBitCache_LookupScaler:\n\tadrp x16, ___elf_lazy_symbol_FTC_SBitCache_LookupScaler@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FTC_SBitCache_LookupScaler@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_SBitCache_LookupScaler = { 0, "FTC_SBitCache_LookupScaler" };
__asm__(".text\n.align 2\n.globl _FTC_SBitCache_LookupScaler\n_FTC_SBitCache_LookupScaler:\n\tmflr r0\n\tbcl 20, 31, LFTC_SBitCache_LookupScaler$pb\nLFTC_SBitCache_LookupScaler$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FTC_SBitCache_LookupScaler-LFTC_SBitCache_LookupScaler$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FTC_SBitCache_LookupScaler-LFTC_SBitCache_LookupScaler$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FTC_SBitCache_LookupScaler() {
	__asm__(".symbol_resolver _FTC_SBitCache_LookupScaler");
#if defined(__arm64__)
	return __elf_lazy_FTC_SBitCache_LookupScaler;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FTC_SBitCache_LookupScaler");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_SBitCache_New = { 0, "FTC_SBitCache_New" };
extern void __elf_lazy_FTC_SBitCache_New(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FTC_SBitCache_New\n___elf_lazy_FTC_SBitCache_New:\n\tadrp x16, ___elf_lazy_symbol_FTC_SBitCache_New@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FTC_SBitCache_New@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FTC_SBitCache_New = { 0, "FTC_SBitCache_New" };
__asm__(".text\n.align 2\n.globl _FTC_SBitCache_New\n_FTC_SBitCache_New:\n\tmflr r0\n\tbcl 20, 31, LFTC_SBitCache_New$pb\nLFTC_SBitCache_New$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FTC_SBitCache_New-LFTC_SBitCache_New$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FTC_SBitCache_New-LFTC_SBitCache_New$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FTC_SBitCache_New() {
	__asm__(".symbol_resolver _FTC_SBitCache_New");
#if defined(__arm64__)
	return __elf_lazy_FTC_SBitCache_New;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FTC_SBitCache_New");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Activate_Size = { 0, "FT_Activate_Size" };
extern void __elf_lazy_FT_Activate_Size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Activate_Size\n___elf_lazy_FT_Activate_Size:\n\tadrp x16, ___elf_lazy_symbol_FT_Activate_Size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Activate_Size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Activate_Size = { 0, "FT_Activate_Size" };
__asm__(".text\n.align 2\n.globl _FT_Activate_Size\n_FT_Activate_Size:\n\tmflr r0\n\tbcl 20, 31, LFT_Activate_Size$pb\nLFT_Activate_Size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Activate_Size-LFT_Activate_Size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Activate_Size-LFT_Activate_Size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Activate_Size() {
	__asm__(".symbol_resolver _FT_Activate_Size");
#if defined(__arm64__)
	return __elf_lazy_FT_Activate_Size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Activate_Size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Add_Default_Modules = { 0, "FT_Add_Default_Modules" };
extern void __elf_lazy_FT_Add_Default_Modules(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Add_Default_Modules\n___elf_lazy_FT_Add_Default_Modules:\n\tadrp x16, ___elf_lazy_symbol_FT_Add_Default_Modules@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Add_Default_Modules@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Add_Default_Modules = { 0, "FT_Add_Default_Modules" };
__asm__(".text\n.align 2\n.globl _FT_Add_Default_Modules\n_FT_Add_Default_Modules:\n\tmflr r0\n\tbcl 20, 31, LFT_Add_Default_Modules$pb\nLFT_Add_Default_Modules$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Add_Default_Modules-LFT_Add_Default_Modules$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Add_Default_Modules-LFT_Add_Default_Modules$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Add_Default_Modules() {
	__asm__(".symbol_resolver _FT_Add_Default_Modules");
#if defined(__arm64__)
	return __elf_lazy_FT_Add_Default_Modules;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Add_Default_Modules");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Add_Module = { 0, "FT_Add_Module" };
extern void __elf_lazy_FT_Add_Module(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Add_Module\n___elf_lazy_FT_Add_Module:\n\tadrp x16, ___elf_lazy_symbol_FT_Add_Module@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Add_Module@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Add_Module = { 0, "FT_Add_Module" };
__asm__(".text\n.align 2\n.globl _FT_Add_Module\n_FT_Add_Module:\n\tmflr r0\n\tbcl 20, 31, LFT_Add_Module$pb\nLFT_Add_Module$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Add_Module-LFT_Add_Module$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Add_Module-LFT_Add_Module$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Add_Module() {
	__asm__(".symbol_resolver _FT_Add_Module");
#if defined(__arm64__)
	return __elf_lazy_FT_Add_Module;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Add_Module");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Angle_Diff = { 0, "FT_Angle_Diff" };
extern void __elf_lazy_FT_Angle_Diff(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Angle_Diff\n___elf_lazy_FT_Angle_Diff:\n\tadrp x16, ___elf_lazy_symbol_FT_Angle_Diff@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Angle_Diff@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Angle_Diff = { 0, "FT_Angle_Diff" };
__asm__(".text\n.align 2\n.globl _FT_Angle_Diff\n_FT_Angle_Diff:\n\tmflr r0\n\tbcl 20, 31, LFT_Angle_Diff$pb\nLFT_Angle_Diff$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Angle_Diff-LFT_Angle_Diff$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Angle_Diff-LFT_Angle_Diff$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Angle_Diff() {
	__asm__(".symbol_resolver _FT_Angle_Diff");
#if defined(__arm64__)
	return __elf_lazy_FT_Angle_Diff;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Angle_Diff");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Atan2 = { 0, "FT_Atan2" };
extern void __elf_lazy_FT_Atan2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Atan2\n___elf_lazy_FT_Atan2:\n\tadrp x16, ___elf_lazy_symbol_FT_Atan2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Atan2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Atan2 = { 0, "FT_Atan2" };
__asm__(".text\n.align 2\n.globl _FT_Atan2\n_FT_Atan2:\n\tmflr r0\n\tbcl 20, 31, LFT_Atan2$pb\nLFT_Atan2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Atan2-LFT_Atan2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Atan2-LFT_Atan2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Atan2() {
	__asm__(".symbol_resolver _FT_Atan2");
#if defined(__arm64__)
	return __elf_lazy_FT_Atan2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Atan2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Attach_File = { 0, "FT_Attach_File" };
extern void __elf_lazy_FT_Attach_File(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Attach_File\n___elf_lazy_FT_Attach_File:\n\tadrp x16, ___elf_lazy_symbol_FT_Attach_File@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Attach_File@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Attach_File = { 0, "FT_Attach_File" };
__asm__(".text\n.align 2\n.globl _FT_Attach_File\n_FT_Attach_File:\n\tmflr r0\n\tbcl 20, 31, LFT_Attach_File$pb\nLFT_Attach_File$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Attach_File-LFT_Attach_File$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Attach_File-LFT_Attach_File$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Attach_File() {
	__asm__(".symbol_resolver _FT_Attach_File");
#if defined(__arm64__)
	return __elf_lazy_FT_Attach_File;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Attach_File");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Attach_Stream = { 0, "FT_Attach_Stream" };
extern void __elf_lazy_FT_Attach_Stream(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Attach_Stream\n___elf_lazy_FT_Attach_Stream:\n\tadrp x16, ___elf_lazy_symbol_FT_Attach_Stream@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Attach_Stream@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Attach_Stream = { 0, "FT_Attach_Stream" };
__asm__(".text\n.align 2\n.globl _FT_Attach_Stream\n_FT_Attach_Stream:\n\tmflr r0\n\tbcl 20, 31, LFT_Attach_Stream$pb\nLFT_Attach_Stream$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Attach_Stream-LFT_Attach_Stream$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Attach_Stream-LFT_Attach_Stream$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Attach_Stream() {
	__asm__(".symbol_resolver _FT_Attach_Stream");
#if defined(__arm64__)
	return __elf_lazy_FT_Attach_Stream;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Attach_Stream");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Bitmap_Blend = { 0, "FT_Bitmap_Blend" };
extern void __elf_lazy_FT_Bitmap_Blend(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Bitmap_Blend\n___elf_lazy_FT_Bitmap_Blend:\n\tadrp x16, ___elf_lazy_symbol_FT_Bitmap_Blend@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Bitmap_Blend@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Bitmap_Blend = { 0, "FT_Bitmap_Blend" };
__asm__(".text\n.align 2\n.globl _FT_Bitmap_Blend\n_FT_Bitmap_Blend:\n\tmflr r0\n\tbcl 20, 31, LFT_Bitmap_Blend$pb\nLFT_Bitmap_Blend$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Bitmap_Blend-LFT_Bitmap_Blend$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Bitmap_Blend-LFT_Bitmap_Blend$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Bitmap_Blend() {
	__asm__(".symbol_resolver _FT_Bitmap_Blend");
#if defined(__arm64__)
	return __elf_lazy_FT_Bitmap_Blend;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Bitmap_Blend");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Bitmap_Convert = { 0, "FT_Bitmap_Convert" };
extern void __elf_lazy_FT_Bitmap_Convert(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Bitmap_Convert\n___elf_lazy_FT_Bitmap_Convert:\n\tadrp x16, ___elf_lazy_symbol_FT_Bitmap_Convert@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Bitmap_Convert@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Bitmap_Convert = { 0, "FT_Bitmap_Convert" };
__asm__(".text\n.align 2\n.globl _FT_Bitmap_Convert\n_FT_Bitmap_Convert:\n\tmflr r0\n\tbcl 20, 31, LFT_Bitmap_Convert$pb\nLFT_Bitmap_Convert$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Bitmap_Convert-LFT_Bitmap_Convert$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Bitmap_Convert-LFT_Bitmap_Convert$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Bitmap_Convert() {
	__asm__(".symbol_resolver _FT_Bitmap_Convert");
#if defined(__arm64__)
	return __elf_lazy_FT_Bitmap_Convert;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Bitmap_Convert");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Bitmap_Copy = { 0, "FT_Bitmap_Copy" };
extern void __elf_lazy_FT_Bitmap_Copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Bitmap_Copy\n___elf_lazy_FT_Bitmap_Copy:\n\tadrp x16, ___elf_lazy_symbol_FT_Bitmap_Copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Bitmap_Copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Bitmap_Copy = { 0, "FT_Bitmap_Copy" };
__asm__(".text\n.align 2\n.globl _FT_Bitmap_Copy\n_FT_Bitmap_Copy:\n\tmflr r0\n\tbcl 20, 31, LFT_Bitmap_Copy$pb\nLFT_Bitmap_Copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Bitmap_Copy-LFT_Bitmap_Copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Bitmap_Copy-LFT_Bitmap_Copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Bitmap_Copy() {
	__asm__(".symbol_resolver _FT_Bitmap_Copy");
#if defined(__arm64__)
	return __elf_lazy_FT_Bitmap_Copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Bitmap_Copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Bitmap_Done = { 0, "FT_Bitmap_Done" };
extern void __elf_lazy_FT_Bitmap_Done(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Bitmap_Done\n___elf_lazy_FT_Bitmap_Done:\n\tadrp x16, ___elf_lazy_symbol_FT_Bitmap_Done@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Bitmap_Done@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Bitmap_Done = { 0, "FT_Bitmap_Done" };
__asm__(".text\n.align 2\n.globl _FT_Bitmap_Done\n_FT_Bitmap_Done:\n\tmflr r0\n\tbcl 20, 31, LFT_Bitmap_Done$pb\nLFT_Bitmap_Done$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Bitmap_Done-LFT_Bitmap_Done$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Bitmap_Done-LFT_Bitmap_Done$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Bitmap_Done() {
	__asm__(".symbol_resolver _FT_Bitmap_Done");
#if defined(__arm64__)
	return __elf_lazy_FT_Bitmap_Done;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Bitmap_Done");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Bitmap_Embolden = { 0, "FT_Bitmap_Embolden" };
extern void __elf_lazy_FT_Bitmap_Embolden(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Bitmap_Embolden\n___elf_lazy_FT_Bitmap_Embolden:\n\tadrp x16, ___elf_lazy_symbol_FT_Bitmap_Embolden@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Bitmap_Embolden@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Bitmap_Embolden = { 0, "FT_Bitmap_Embolden" };
__asm__(".text\n.align 2\n.globl _FT_Bitmap_Embolden\n_FT_Bitmap_Embolden:\n\tmflr r0\n\tbcl 20, 31, LFT_Bitmap_Embolden$pb\nLFT_Bitmap_Embolden$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Bitmap_Embolden-LFT_Bitmap_Embolden$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Bitmap_Embolden-LFT_Bitmap_Embolden$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Bitmap_Embolden() {
	__asm__(".symbol_resolver _FT_Bitmap_Embolden");
#if defined(__arm64__)
	return __elf_lazy_FT_Bitmap_Embolden;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Bitmap_Embolden");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Bitmap_Init = { 0, "FT_Bitmap_Init" };
extern void __elf_lazy_FT_Bitmap_Init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Bitmap_Init\n___elf_lazy_FT_Bitmap_Init:\n\tadrp x16, ___elf_lazy_symbol_FT_Bitmap_Init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Bitmap_Init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Bitmap_Init = { 0, "FT_Bitmap_Init" };
__asm__(".text\n.align 2\n.globl _FT_Bitmap_Init\n_FT_Bitmap_Init:\n\tmflr r0\n\tbcl 20, 31, LFT_Bitmap_Init$pb\nLFT_Bitmap_Init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Bitmap_Init-LFT_Bitmap_Init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Bitmap_Init-LFT_Bitmap_Init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Bitmap_Init() {
	__asm__(".symbol_resolver _FT_Bitmap_Init");
#if defined(__arm64__)
	return __elf_lazy_FT_Bitmap_Init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Bitmap_Init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Bitmap_New = { 0, "FT_Bitmap_New" };
extern void __elf_lazy_FT_Bitmap_New(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Bitmap_New\n___elf_lazy_FT_Bitmap_New:\n\tadrp x16, ___elf_lazy_symbol_FT_Bitmap_New@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Bitmap_New@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Bitmap_New = { 0, "FT_Bitmap_New" };
__asm__(".text\n.align 2\n.globl _FT_Bitmap_New\n_FT_Bitmap_New:\n\tmflr r0\n\tbcl 20, 31, LFT_Bitmap_New$pb\nLFT_Bitmap_New$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Bitmap_New-LFT_Bitmap_New$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Bitmap_New-LFT_Bitmap_New$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Bitmap_New() {
	__asm__(".symbol_resolver _FT_Bitmap_New");
#if defined(__arm64__)
	return __elf_lazy_FT_Bitmap_New;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Bitmap_New");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_CeilFix = { 0, "FT_CeilFix" };
extern void __elf_lazy_FT_CeilFix(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_CeilFix\n___elf_lazy_FT_CeilFix:\n\tadrp x16, ___elf_lazy_symbol_FT_CeilFix@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_CeilFix@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_CeilFix = { 0, "FT_CeilFix" };
__asm__(".text\n.align 2\n.globl _FT_CeilFix\n_FT_CeilFix:\n\tmflr r0\n\tbcl 20, 31, LFT_CeilFix$pb\nLFT_CeilFix$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_CeilFix-LFT_CeilFix$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_CeilFix-LFT_CeilFix$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_CeilFix() {
	__asm__(".symbol_resolver _FT_CeilFix");
#if defined(__arm64__)
	return __elf_lazy_FT_CeilFix;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_CeilFix");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_ClassicKern_Free = { 0, "FT_ClassicKern_Free" };
extern void __elf_lazy_FT_ClassicKern_Free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_ClassicKern_Free\n___elf_lazy_FT_ClassicKern_Free:\n\tadrp x16, ___elf_lazy_symbol_FT_ClassicKern_Free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_ClassicKern_Free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_ClassicKern_Free = { 0, "FT_ClassicKern_Free" };
__asm__(".text\n.align 2\n.globl _FT_ClassicKern_Free\n_FT_ClassicKern_Free:\n\tmflr r0\n\tbcl 20, 31, LFT_ClassicKern_Free$pb\nLFT_ClassicKern_Free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_ClassicKern_Free-LFT_ClassicKern_Free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_ClassicKern_Free-LFT_ClassicKern_Free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_ClassicKern_Free() {
	__asm__(".symbol_resolver _FT_ClassicKern_Free");
#if defined(__arm64__)
	return __elf_lazy_FT_ClassicKern_Free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_ClassicKern_Free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_ClassicKern_Validate = { 0, "FT_ClassicKern_Validate" };
extern void __elf_lazy_FT_ClassicKern_Validate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_ClassicKern_Validate\n___elf_lazy_FT_ClassicKern_Validate:\n\tadrp x16, ___elf_lazy_symbol_FT_ClassicKern_Validate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_ClassicKern_Validate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_ClassicKern_Validate = { 0, "FT_ClassicKern_Validate" };
__asm__(".text\n.align 2\n.globl _FT_ClassicKern_Validate\n_FT_ClassicKern_Validate:\n\tmflr r0\n\tbcl 20, 31, LFT_ClassicKern_Validate$pb\nLFT_ClassicKern_Validate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_ClassicKern_Validate-LFT_ClassicKern_Validate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_ClassicKern_Validate-LFT_ClassicKern_Validate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_ClassicKern_Validate() {
	__asm__(".symbol_resolver _FT_ClassicKern_Validate");
#if defined(__arm64__)
	return __elf_lazy_FT_ClassicKern_Validate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_ClassicKern_Validate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Cos = { 0, "FT_Cos" };
extern void __elf_lazy_FT_Cos(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Cos\n___elf_lazy_FT_Cos:\n\tadrp x16, ___elf_lazy_symbol_FT_Cos@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Cos@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Cos = { 0, "FT_Cos" };
__asm__(".text\n.align 2\n.globl _FT_Cos\n_FT_Cos:\n\tmflr r0\n\tbcl 20, 31, LFT_Cos$pb\nLFT_Cos$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Cos-LFT_Cos$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Cos-LFT_Cos$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Cos() {
	__asm__(".symbol_resolver _FT_Cos");
#if defined(__arm64__)
	return __elf_lazy_FT_Cos;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Cos");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_DivFix = { 0, "FT_DivFix" };
extern void __elf_lazy_FT_DivFix(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_DivFix\n___elf_lazy_FT_DivFix:\n\tadrp x16, ___elf_lazy_symbol_FT_DivFix@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_DivFix@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_DivFix = { 0, "FT_DivFix" };
__asm__(".text\n.align 2\n.globl _FT_DivFix\n_FT_DivFix:\n\tmflr r0\n\tbcl 20, 31, LFT_DivFix$pb\nLFT_DivFix$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_DivFix-LFT_DivFix$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_DivFix-LFT_DivFix$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_DivFix() {
	__asm__(".symbol_resolver _FT_DivFix");
#if defined(__arm64__)
	return __elf_lazy_FT_DivFix;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_DivFix");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Done_Face = { 0, "FT_Done_Face" };
extern void __elf_lazy_FT_Done_Face(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Done_Face\n___elf_lazy_FT_Done_Face:\n\tadrp x16, ___elf_lazy_symbol_FT_Done_Face@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Done_Face@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Done_Face = { 0, "FT_Done_Face" };
__asm__(".text\n.align 2\n.globl _FT_Done_Face\n_FT_Done_Face:\n\tmflr r0\n\tbcl 20, 31, LFT_Done_Face$pb\nLFT_Done_Face$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Done_Face-LFT_Done_Face$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Done_Face-LFT_Done_Face$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Done_Face() {
	__asm__(".symbol_resolver _FT_Done_Face");
#if defined(__arm64__)
	return __elf_lazy_FT_Done_Face;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Done_Face");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Done_FreeType = { 0, "FT_Done_FreeType" };
extern void __elf_lazy_FT_Done_FreeType(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Done_FreeType\n___elf_lazy_FT_Done_FreeType:\n\tadrp x16, ___elf_lazy_symbol_FT_Done_FreeType@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Done_FreeType@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Done_FreeType = { 0, "FT_Done_FreeType" };
__asm__(".text\n.align 2\n.globl _FT_Done_FreeType\n_FT_Done_FreeType:\n\tmflr r0\n\tbcl 20, 31, LFT_Done_FreeType$pb\nLFT_Done_FreeType$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Done_FreeType-LFT_Done_FreeType$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Done_FreeType-LFT_Done_FreeType$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Done_FreeType() {
	__asm__(".symbol_resolver _FT_Done_FreeType");
#if defined(__arm64__)
	return __elf_lazy_FT_Done_FreeType;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Done_FreeType");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Done_Glyph = { 0, "FT_Done_Glyph" };
extern void __elf_lazy_FT_Done_Glyph(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Done_Glyph\n___elf_lazy_FT_Done_Glyph:\n\tadrp x16, ___elf_lazy_symbol_FT_Done_Glyph@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Done_Glyph@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Done_Glyph = { 0, "FT_Done_Glyph" };
__asm__(".text\n.align 2\n.globl _FT_Done_Glyph\n_FT_Done_Glyph:\n\tmflr r0\n\tbcl 20, 31, LFT_Done_Glyph$pb\nLFT_Done_Glyph$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Done_Glyph-LFT_Done_Glyph$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Done_Glyph-LFT_Done_Glyph$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Done_Glyph() {
	__asm__(".symbol_resolver _FT_Done_Glyph");
#if defined(__arm64__)
	return __elf_lazy_FT_Done_Glyph;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Done_Glyph");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Done_Library = { 0, "FT_Done_Library" };
extern void __elf_lazy_FT_Done_Library(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Done_Library\n___elf_lazy_FT_Done_Library:\n\tadrp x16, ___elf_lazy_symbol_FT_Done_Library@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Done_Library@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Done_Library = { 0, "FT_Done_Library" };
__asm__(".text\n.align 2\n.globl _FT_Done_Library\n_FT_Done_Library:\n\tmflr r0\n\tbcl 20, 31, LFT_Done_Library$pb\nLFT_Done_Library$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Done_Library-LFT_Done_Library$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Done_Library-LFT_Done_Library$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Done_Library() {
	__asm__(".symbol_resolver _FT_Done_Library");
#if defined(__arm64__)
	return __elf_lazy_FT_Done_Library;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Done_Library");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Done_MM_Var = { 0, "FT_Done_MM_Var" };
extern void __elf_lazy_FT_Done_MM_Var(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Done_MM_Var\n___elf_lazy_FT_Done_MM_Var:\n\tadrp x16, ___elf_lazy_symbol_FT_Done_MM_Var@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Done_MM_Var@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Done_MM_Var = { 0, "FT_Done_MM_Var" };
__asm__(".text\n.align 2\n.globl _FT_Done_MM_Var\n_FT_Done_MM_Var:\n\tmflr r0\n\tbcl 20, 31, LFT_Done_MM_Var$pb\nLFT_Done_MM_Var$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Done_MM_Var-LFT_Done_MM_Var$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Done_MM_Var-LFT_Done_MM_Var$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Done_MM_Var() {
	__asm__(".symbol_resolver _FT_Done_MM_Var");
#if defined(__arm64__)
	return __elf_lazy_FT_Done_MM_Var;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Done_MM_Var");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Done_Size = { 0, "FT_Done_Size" };
extern void __elf_lazy_FT_Done_Size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Done_Size\n___elf_lazy_FT_Done_Size:\n\tadrp x16, ___elf_lazy_symbol_FT_Done_Size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Done_Size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Done_Size = { 0, "FT_Done_Size" };
__asm__(".text\n.align 2\n.globl _FT_Done_Size\n_FT_Done_Size:\n\tmflr r0\n\tbcl 20, 31, LFT_Done_Size$pb\nLFT_Done_Size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Done_Size-LFT_Done_Size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Done_Size-LFT_Done_Size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Done_Size() {
	__asm__(".symbol_resolver _FT_Done_Size");
#if defined(__arm64__)
	return __elf_lazy_FT_Done_Size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Done_Size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Error_String = { 0, "FT_Error_String" };
extern void __elf_lazy_FT_Error_String(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Error_String\n___elf_lazy_FT_Error_String:\n\tadrp x16, ___elf_lazy_symbol_FT_Error_String@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Error_String@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Error_String = { 0, "FT_Error_String" };
__asm__(".text\n.align 2\n.globl _FT_Error_String\n_FT_Error_String:\n\tmflr r0\n\tbcl 20, 31, LFT_Error_String$pb\nLFT_Error_String$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Error_String-LFT_Error_String$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Error_String-LFT_Error_String$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Error_String() {
	__asm__(".symbol_resolver _FT_Error_String");
#if defined(__arm64__)
	return __elf_lazy_FT_Error_String;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Error_String");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_CheckTrueTypePatents = { 0, "FT_Face_CheckTrueTypePatents" };
extern void __elf_lazy_FT_Face_CheckTrueTypePatents(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Face_CheckTrueTypePatents\n___elf_lazy_FT_Face_CheckTrueTypePatents:\n\tadrp x16, ___elf_lazy_symbol_FT_Face_CheckTrueTypePatents@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Face_CheckTrueTypePatents@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_CheckTrueTypePatents = { 0, "FT_Face_CheckTrueTypePatents" };
__asm__(".text\n.align 2\n.globl _FT_Face_CheckTrueTypePatents\n_FT_Face_CheckTrueTypePatents:\n\tmflr r0\n\tbcl 20, 31, LFT_Face_CheckTrueTypePatents$pb\nLFT_Face_CheckTrueTypePatents$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Face_CheckTrueTypePatents-LFT_Face_CheckTrueTypePatents$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Face_CheckTrueTypePatents-LFT_Face_CheckTrueTypePatents$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Face_CheckTrueTypePatents() {
	__asm__(".symbol_resolver _FT_Face_CheckTrueTypePatents");
#if defined(__arm64__)
	return __elf_lazy_FT_Face_CheckTrueTypePatents;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Face_CheckTrueTypePatents");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_GetCharVariantIndex = { 0, "FT_Face_GetCharVariantIndex" };
extern void __elf_lazy_FT_Face_GetCharVariantIndex(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Face_GetCharVariantIndex\n___elf_lazy_FT_Face_GetCharVariantIndex:\n\tadrp x16, ___elf_lazy_symbol_FT_Face_GetCharVariantIndex@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Face_GetCharVariantIndex@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_GetCharVariantIndex = { 0, "FT_Face_GetCharVariantIndex" };
__asm__(".text\n.align 2\n.globl _FT_Face_GetCharVariantIndex\n_FT_Face_GetCharVariantIndex:\n\tmflr r0\n\tbcl 20, 31, LFT_Face_GetCharVariantIndex$pb\nLFT_Face_GetCharVariantIndex$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Face_GetCharVariantIndex-LFT_Face_GetCharVariantIndex$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Face_GetCharVariantIndex-LFT_Face_GetCharVariantIndex$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Face_GetCharVariantIndex() {
	__asm__(".symbol_resolver _FT_Face_GetCharVariantIndex");
#if defined(__arm64__)
	return __elf_lazy_FT_Face_GetCharVariantIndex;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Face_GetCharVariantIndex");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_GetCharVariantIsDefault = { 0, "FT_Face_GetCharVariantIsDefault" };
extern void __elf_lazy_FT_Face_GetCharVariantIsDefault(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Face_GetCharVariantIsDefault\n___elf_lazy_FT_Face_GetCharVariantIsDefault:\n\tadrp x16, ___elf_lazy_symbol_FT_Face_GetCharVariantIsDefault@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Face_GetCharVariantIsDefault@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_GetCharVariantIsDefault = { 0, "FT_Face_GetCharVariantIsDefault" };
__asm__(".text\n.align 2\n.globl _FT_Face_GetCharVariantIsDefault\n_FT_Face_GetCharVariantIsDefault:\n\tmflr r0\n\tbcl 20, 31, LFT_Face_GetCharVariantIsDefault$pb\nLFT_Face_GetCharVariantIsDefault$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Face_GetCharVariantIsDefault-LFT_Face_GetCharVariantIsDefault$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Face_GetCharVariantIsDefault-LFT_Face_GetCharVariantIsDefault$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Face_GetCharVariantIsDefault() {
	__asm__(".symbol_resolver _FT_Face_GetCharVariantIsDefault");
#if defined(__arm64__)
	return __elf_lazy_FT_Face_GetCharVariantIsDefault;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Face_GetCharVariantIsDefault");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_GetCharsOfVariant = { 0, "FT_Face_GetCharsOfVariant" };
extern void __elf_lazy_FT_Face_GetCharsOfVariant(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Face_GetCharsOfVariant\n___elf_lazy_FT_Face_GetCharsOfVariant:\n\tadrp x16, ___elf_lazy_symbol_FT_Face_GetCharsOfVariant@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Face_GetCharsOfVariant@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_GetCharsOfVariant = { 0, "FT_Face_GetCharsOfVariant" };
__asm__(".text\n.align 2\n.globl _FT_Face_GetCharsOfVariant\n_FT_Face_GetCharsOfVariant:\n\tmflr r0\n\tbcl 20, 31, LFT_Face_GetCharsOfVariant$pb\nLFT_Face_GetCharsOfVariant$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Face_GetCharsOfVariant-LFT_Face_GetCharsOfVariant$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Face_GetCharsOfVariant-LFT_Face_GetCharsOfVariant$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Face_GetCharsOfVariant() {
	__asm__(".symbol_resolver _FT_Face_GetCharsOfVariant");
#if defined(__arm64__)
	return __elf_lazy_FT_Face_GetCharsOfVariant;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Face_GetCharsOfVariant");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_GetVariantSelectors = { 0, "FT_Face_GetVariantSelectors" };
extern void __elf_lazy_FT_Face_GetVariantSelectors(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Face_GetVariantSelectors\n___elf_lazy_FT_Face_GetVariantSelectors:\n\tadrp x16, ___elf_lazy_symbol_FT_Face_GetVariantSelectors@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Face_GetVariantSelectors@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_GetVariantSelectors = { 0, "FT_Face_GetVariantSelectors" };
__asm__(".text\n.align 2\n.globl _FT_Face_GetVariantSelectors\n_FT_Face_GetVariantSelectors:\n\tmflr r0\n\tbcl 20, 31, LFT_Face_GetVariantSelectors$pb\nLFT_Face_GetVariantSelectors$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Face_GetVariantSelectors-LFT_Face_GetVariantSelectors$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Face_GetVariantSelectors-LFT_Face_GetVariantSelectors$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Face_GetVariantSelectors() {
	__asm__(".symbol_resolver _FT_Face_GetVariantSelectors");
#if defined(__arm64__)
	return __elf_lazy_FT_Face_GetVariantSelectors;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Face_GetVariantSelectors");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_GetVariantsOfChar = { 0, "FT_Face_GetVariantsOfChar" };
extern void __elf_lazy_FT_Face_GetVariantsOfChar(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Face_GetVariantsOfChar\n___elf_lazy_FT_Face_GetVariantsOfChar:\n\tadrp x16, ___elf_lazy_symbol_FT_Face_GetVariantsOfChar@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Face_GetVariantsOfChar@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_GetVariantsOfChar = { 0, "FT_Face_GetVariantsOfChar" };
__asm__(".text\n.align 2\n.globl _FT_Face_GetVariantsOfChar\n_FT_Face_GetVariantsOfChar:\n\tmflr r0\n\tbcl 20, 31, LFT_Face_GetVariantsOfChar$pb\nLFT_Face_GetVariantsOfChar$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Face_GetVariantsOfChar-LFT_Face_GetVariantsOfChar$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Face_GetVariantsOfChar-LFT_Face_GetVariantsOfChar$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Face_GetVariantsOfChar() {
	__asm__(".symbol_resolver _FT_Face_GetVariantsOfChar");
#if defined(__arm64__)
	return __elf_lazy_FT_Face_GetVariantsOfChar;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Face_GetVariantsOfChar");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_Properties = { 0, "FT_Face_Properties" };
extern void __elf_lazy_FT_Face_Properties(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Face_Properties\n___elf_lazy_FT_Face_Properties:\n\tadrp x16, ___elf_lazy_symbol_FT_Face_Properties@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Face_Properties@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_Properties = { 0, "FT_Face_Properties" };
__asm__(".text\n.align 2\n.globl _FT_Face_Properties\n_FT_Face_Properties:\n\tmflr r0\n\tbcl 20, 31, LFT_Face_Properties$pb\nLFT_Face_Properties$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Face_Properties-LFT_Face_Properties$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Face_Properties-LFT_Face_Properties$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Face_Properties() {
	__asm__(".symbol_resolver _FT_Face_Properties");
#if defined(__arm64__)
	return __elf_lazy_FT_Face_Properties;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Face_Properties");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_SetUnpatentedHinting = { 0, "FT_Face_SetUnpatentedHinting" };
extern void __elf_lazy_FT_Face_SetUnpatentedHinting(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Face_SetUnpatentedHinting\n___elf_lazy_FT_Face_SetUnpatentedHinting:\n\tadrp x16, ___elf_lazy_symbol_FT_Face_SetUnpatentedHinting@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Face_SetUnpatentedHinting@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Face_SetUnpatentedHinting = { 0, "FT_Face_SetUnpatentedHinting" };
__asm__(".text\n.align 2\n.globl _FT_Face_SetUnpatentedHinting\n_FT_Face_SetUnpatentedHinting:\n\tmflr r0\n\tbcl 20, 31, LFT_Face_SetUnpatentedHinting$pb\nLFT_Face_SetUnpatentedHinting$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Face_SetUnpatentedHinting-LFT_Face_SetUnpatentedHinting$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Face_SetUnpatentedHinting-LFT_Face_SetUnpatentedHinting$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Face_SetUnpatentedHinting() {
	__asm__(".symbol_resolver _FT_Face_SetUnpatentedHinting");
#if defined(__arm64__)
	return __elf_lazy_FT_Face_SetUnpatentedHinting;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Face_SetUnpatentedHinting");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_FloorFix = { 0, "FT_FloorFix" };
extern void __elf_lazy_FT_FloorFix(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_FloorFix\n___elf_lazy_FT_FloorFix:\n\tadrp x16, ___elf_lazy_symbol_FT_FloorFix@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_FloorFix@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_FloorFix = { 0, "FT_FloorFix" };
__asm__(".text\n.align 2\n.globl _FT_FloorFix\n_FT_FloorFix:\n\tmflr r0\n\tbcl 20, 31, LFT_FloorFix$pb\nLFT_FloorFix$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_FloorFix-LFT_FloorFix$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_FloorFix-LFT_FloorFix$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_FloorFix() {
	__asm__(".symbol_resolver _FT_FloorFix");
#if defined(__arm64__)
	return __elf_lazy_FT_FloorFix;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_FloorFix");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Advance = { 0, "FT_Get_Advance" };
extern void __elf_lazy_FT_Get_Advance(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Advance\n___elf_lazy_FT_Get_Advance:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Advance@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Advance@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Advance = { 0, "FT_Get_Advance" };
__asm__(".text\n.align 2\n.globl _FT_Get_Advance\n_FT_Get_Advance:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Advance$pb\nLFT_Get_Advance$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Advance-LFT_Get_Advance$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Advance-LFT_Get_Advance$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Advance() {
	__asm__(".symbol_resolver _FT_Get_Advance");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Advance;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Advance");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Advances = { 0, "FT_Get_Advances" };
extern void __elf_lazy_FT_Get_Advances(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Advances\n___elf_lazy_FT_Get_Advances:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Advances@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Advances@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Advances = { 0, "FT_Get_Advances" };
__asm__(".text\n.align 2\n.globl _FT_Get_Advances\n_FT_Get_Advances:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Advances$pb\nLFT_Get_Advances$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Advances-LFT_Get_Advances$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Advances-LFT_Get_Advances$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Advances() {
	__asm__(".symbol_resolver _FT_Get_Advances");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Advances;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Advances");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_BDF_Charset_ID = { 0, "FT_Get_BDF_Charset_ID" };
extern void __elf_lazy_FT_Get_BDF_Charset_ID(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_BDF_Charset_ID\n___elf_lazy_FT_Get_BDF_Charset_ID:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_BDF_Charset_ID@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_BDF_Charset_ID@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_BDF_Charset_ID = { 0, "FT_Get_BDF_Charset_ID" };
__asm__(".text\n.align 2\n.globl _FT_Get_BDF_Charset_ID\n_FT_Get_BDF_Charset_ID:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_BDF_Charset_ID$pb\nLFT_Get_BDF_Charset_ID$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_BDF_Charset_ID-LFT_Get_BDF_Charset_ID$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_BDF_Charset_ID-LFT_Get_BDF_Charset_ID$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_BDF_Charset_ID() {
	__asm__(".symbol_resolver _FT_Get_BDF_Charset_ID");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_BDF_Charset_ID;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_BDF_Charset_ID");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_BDF_Property = { 0, "FT_Get_BDF_Property" };
extern void __elf_lazy_FT_Get_BDF_Property(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_BDF_Property\n___elf_lazy_FT_Get_BDF_Property:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_BDF_Property@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_BDF_Property@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_BDF_Property = { 0, "FT_Get_BDF_Property" };
__asm__(".text\n.align 2\n.globl _FT_Get_BDF_Property\n_FT_Get_BDF_Property:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_BDF_Property$pb\nLFT_Get_BDF_Property$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_BDF_Property-LFT_Get_BDF_Property$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_BDF_Property-LFT_Get_BDF_Property$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_BDF_Property() {
	__asm__(".symbol_resolver _FT_Get_BDF_Property");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_BDF_Property;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_BDF_Property");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_CID_From_Glyph_Index = { 0, "FT_Get_CID_From_Glyph_Index" };
extern void __elf_lazy_FT_Get_CID_From_Glyph_Index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_CID_From_Glyph_Index\n___elf_lazy_FT_Get_CID_From_Glyph_Index:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_CID_From_Glyph_Index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_CID_From_Glyph_Index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_CID_From_Glyph_Index = { 0, "FT_Get_CID_From_Glyph_Index" };
__asm__(".text\n.align 2\n.globl _FT_Get_CID_From_Glyph_Index\n_FT_Get_CID_From_Glyph_Index:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_CID_From_Glyph_Index$pb\nLFT_Get_CID_From_Glyph_Index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_CID_From_Glyph_Index-LFT_Get_CID_From_Glyph_Index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_CID_From_Glyph_Index-LFT_Get_CID_From_Glyph_Index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_CID_From_Glyph_Index() {
	__asm__(".symbol_resolver _FT_Get_CID_From_Glyph_Index");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_CID_From_Glyph_Index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_CID_From_Glyph_Index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_CID_Is_Internally_CID_Keyed = { 0, "FT_Get_CID_Is_Internally_CID_Keyed" };
extern void __elf_lazy_FT_Get_CID_Is_Internally_CID_Keyed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_CID_Is_Internally_CID_Keyed\n___elf_lazy_FT_Get_CID_Is_Internally_CID_Keyed:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_CID_Is_Internally_CID_Keyed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_CID_Is_Internally_CID_Keyed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_CID_Is_Internally_CID_Keyed = { 0, "FT_Get_CID_Is_Internally_CID_Keyed" };
__asm__(".text\n.align 2\n.globl _FT_Get_CID_Is_Internally_CID_Keyed\n_FT_Get_CID_Is_Internally_CID_Keyed:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_CID_Is_Internally_CID_Keyed$pb\nLFT_Get_CID_Is_Internally_CID_Keyed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_CID_Is_Internally_CID_Keyed-LFT_Get_CID_Is_Internally_CID_Keyed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_CID_Is_Internally_CID_Keyed-LFT_Get_CID_Is_Internally_CID_Keyed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_CID_Is_Internally_CID_Keyed() {
	__asm__(".symbol_resolver _FT_Get_CID_Is_Internally_CID_Keyed");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_CID_Is_Internally_CID_Keyed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_CID_Is_Internally_CID_Keyed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_CID_Registry_Ordering_Supplement = { 0, "FT_Get_CID_Registry_Ordering_Supplement" };
extern void __elf_lazy_FT_Get_CID_Registry_Ordering_Supplement(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_CID_Registry_Ordering_Supplement\n___elf_lazy_FT_Get_CID_Registry_Ordering_Supplement:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_CID_Registry_Ordering_Supplement@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_CID_Registry_Ordering_Supplement@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_CID_Registry_Ordering_Supplement = { 0, "FT_Get_CID_Registry_Ordering_Supplement" };
__asm__(".text\n.align 2\n.globl _FT_Get_CID_Registry_Ordering_Supplement\n_FT_Get_CID_Registry_Ordering_Supplement:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_CID_Registry_Ordering_Supplement$pb\nLFT_Get_CID_Registry_Ordering_Supplement$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_CID_Registry_Ordering_Supplement-LFT_Get_CID_Registry_Ordering_Supplement$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_CID_Registry_Ordering_Supplement-LFT_Get_CID_Registry_Ordering_Supplement$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_CID_Registry_Ordering_Supplement() {
	__asm__(".symbol_resolver _FT_Get_CID_Registry_Ordering_Supplement");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_CID_Registry_Ordering_Supplement;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_CID_Registry_Ordering_Supplement");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_CMap_Format = { 0, "FT_Get_CMap_Format" };
extern void __elf_lazy_FT_Get_CMap_Format(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_CMap_Format\n___elf_lazy_FT_Get_CMap_Format:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_CMap_Format@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_CMap_Format@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_CMap_Format = { 0, "FT_Get_CMap_Format" };
__asm__(".text\n.align 2\n.globl _FT_Get_CMap_Format\n_FT_Get_CMap_Format:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_CMap_Format$pb\nLFT_Get_CMap_Format$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_CMap_Format-LFT_Get_CMap_Format$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_CMap_Format-LFT_Get_CMap_Format$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_CMap_Format() {
	__asm__(".symbol_resolver _FT_Get_CMap_Format");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_CMap_Format;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_CMap_Format");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_CMap_Language_ID = { 0, "FT_Get_CMap_Language_ID" };
extern void __elf_lazy_FT_Get_CMap_Language_ID(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_CMap_Language_ID\n___elf_lazy_FT_Get_CMap_Language_ID:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_CMap_Language_ID@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_CMap_Language_ID@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_CMap_Language_ID = { 0, "FT_Get_CMap_Language_ID" };
__asm__(".text\n.align 2\n.globl _FT_Get_CMap_Language_ID\n_FT_Get_CMap_Language_ID:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_CMap_Language_ID$pb\nLFT_Get_CMap_Language_ID$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_CMap_Language_ID-LFT_Get_CMap_Language_ID$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_CMap_Language_ID-LFT_Get_CMap_Language_ID$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_CMap_Language_ID() {
	__asm__(".symbol_resolver _FT_Get_CMap_Language_ID");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_CMap_Language_ID;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_CMap_Language_ID");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Char_Index = { 0, "FT_Get_Char_Index" };
extern void __elf_lazy_FT_Get_Char_Index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Char_Index\n___elf_lazy_FT_Get_Char_Index:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Char_Index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Char_Index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Char_Index = { 0, "FT_Get_Char_Index" };
__asm__(".text\n.align 2\n.globl _FT_Get_Char_Index\n_FT_Get_Char_Index:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Char_Index$pb\nLFT_Get_Char_Index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Char_Index-LFT_Get_Char_Index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Char_Index-LFT_Get_Char_Index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Char_Index() {
	__asm__(".symbol_resolver _FT_Get_Char_Index");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Char_Index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Char_Index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Charmap_Index = { 0, "FT_Get_Charmap_Index" };
extern void __elf_lazy_FT_Get_Charmap_Index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Charmap_Index\n___elf_lazy_FT_Get_Charmap_Index:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Charmap_Index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Charmap_Index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Charmap_Index = { 0, "FT_Get_Charmap_Index" };
__asm__(".text\n.align 2\n.globl _FT_Get_Charmap_Index\n_FT_Get_Charmap_Index:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Charmap_Index$pb\nLFT_Get_Charmap_Index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Charmap_Index-LFT_Get_Charmap_Index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Charmap_Index-LFT_Get_Charmap_Index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Charmap_Index() {
	__asm__(".symbol_resolver _FT_Get_Charmap_Index");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Charmap_Index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Charmap_Index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Color_Glyph_ClipBox = { 0, "FT_Get_Color_Glyph_ClipBox" };
extern void __elf_lazy_FT_Get_Color_Glyph_ClipBox(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Color_Glyph_ClipBox\n___elf_lazy_FT_Get_Color_Glyph_ClipBox:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Color_Glyph_ClipBox@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Color_Glyph_ClipBox@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Color_Glyph_ClipBox = { 0, "FT_Get_Color_Glyph_ClipBox" };
__asm__(".text\n.align 2\n.globl _FT_Get_Color_Glyph_ClipBox\n_FT_Get_Color_Glyph_ClipBox:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Color_Glyph_ClipBox$pb\nLFT_Get_Color_Glyph_ClipBox$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Color_Glyph_ClipBox-LFT_Get_Color_Glyph_ClipBox$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Color_Glyph_ClipBox-LFT_Get_Color_Glyph_ClipBox$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Color_Glyph_ClipBox() {
	__asm__(".symbol_resolver _FT_Get_Color_Glyph_ClipBox");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Color_Glyph_ClipBox;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Color_Glyph_ClipBox");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Color_Glyph_Layer = { 0, "FT_Get_Color_Glyph_Layer" };
extern void __elf_lazy_FT_Get_Color_Glyph_Layer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Color_Glyph_Layer\n___elf_lazy_FT_Get_Color_Glyph_Layer:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Color_Glyph_Layer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Color_Glyph_Layer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Color_Glyph_Layer = { 0, "FT_Get_Color_Glyph_Layer" };
__asm__(".text\n.align 2\n.globl _FT_Get_Color_Glyph_Layer\n_FT_Get_Color_Glyph_Layer:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Color_Glyph_Layer$pb\nLFT_Get_Color_Glyph_Layer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Color_Glyph_Layer-LFT_Get_Color_Glyph_Layer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Color_Glyph_Layer-LFT_Get_Color_Glyph_Layer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Color_Glyph_Layer() {
	__asm__(".symbol_resolver _FT_Get_Color_Glyph_Layer");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Color_Glyph_Layer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Color_Glyph_Layer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Color_Glyph_Paint = { 0, "FT_Get_Color_Glyph_Paint" };
extern void __elf_lazy_FT_Get_Color_Glyph_Paint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Color_Glyph_Paint\n___elf_lazy_FT_Get_Color_Glyph_Paint:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Color_Glyph_Paint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Color_Glyph_Paint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Color_Glyph_Paint = { 0, "FT_Get_Color_Glyph_Paint" };
__asm__(".text\n.align 2\n.globl _FT_Get_Color_Glyph_Paint\n_FT_Get_Color_Glyph_Paint:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Color_Glyph_Paint$pb\nLFT_Get_Color_Glyph_Paint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Color_Glyph_Paint-LFT_Get_Color_Glyph_Paint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Color_Glyph_Paint-LFT_Get_Color_Glyph_Paint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Color_Glyph_Paint() {
	__asm__(".symbol_resolver _FT_Get_Color_Glyph_Paint");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Color_Glyph_Paint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Color_Glyph_Paint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Colorline_Stops = { 0, "FT_Get_Colorline_Stops" };
extern void __elf_lazy_FT_Get_Colorline_Stops(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Colorline_Stops\n___elf_lazy_FT_Get_Colorline_Stops:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Colorline_Stops@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Colorline_Stops@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Colorline_Stops = { 0, "FT_Get_Colorline_Stops" };
__asm__(".text\n.align 2\n.globl _FT_Get_Colorline_Stops\n_FT_Get_Colorline_Stops:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Colorline_Stops$pb\nLFT_Get_Colorline_Stops$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Colorline_Stops-LFT_Get_Colorline_Stops$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Colorline_Stops-LFT_Get_Colorline_Stops$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Colorline_Stops() {
	__asm__(".symbol_resolver _FT_Get_Colorline_Stops");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Colorline_Stops;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Colorline_Stops");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Default_Named_Instance = { 0, "FT_Get_Default_Named_Instance" };
extern void __elf_lazy_FT_Get_Default_Named_Instance(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Default_Named_Instance\n___elf_lazy_FT_Get_Default_Named_Instance:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Default_Named_Instance@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Default_Named_Instance@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Default_Named_Instance = { 0, "FT_Get_Default_Named_Instance" };
__asm__(".text\n.align 2\n.globl _FT_Get_Default_Named_Instance\n_FT_Get_Default_Named_Instance:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Default_Named_Instance$pb\nLFT_Get_Default_Named_Instance$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Default_Named_Instance-LFT_Get_Default_Named_Instance$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Default_Named_Instance-LFT_Get_Default_Named_Instance$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Default_Named_Instance() {
	__asm__(".symbol_resolver _FT_Get_Default_Named_Instance");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Default_Named_Instance;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Default_Named_Instance");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_FSType_Flags = { 0, "FT_Get_FSType_Flags" };
extern void __elf_lazy_FT_Get_FSType_Flags(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_FSType_Flags\n___elf_lazy_FT_Get_FSType_Flags:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_FSType_Flags@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_FSType_Flags@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_FSType_Flags = { 0, "FT_Get_FSType_Flags" };
__asm__(".text\n.align 2\n.globl _FT_Get_FSType_Flags\n_FT_Get_FSType_Flags:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_FSType_Flags$pb\nLFT_Get_FSType_Flags$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_FSType_Flags-LFT_Get_FSType_Flags$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_FSType_Flags-LFT_Get_FSType_Flags$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_FSType_Flags() {
	__asm__(".symbol_resolver _FT_Get_FSType_Flags");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_FSType_Flags;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_FSType_Flags");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_First_Char = { 0, "FT_Get_First_Char" };
extern void __elf_lazy_FT_Get_First_Char(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_First_Char\n___elf_lazy_FT_Get_First_Char:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_First_Char@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_First_Char@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_First_Char = { 0, "FT_Get_First_Char" };
__asm__(".text\n.align 2\n.globl _FT_Get_First_Char\n_FT_Get_First_Char:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_First_Char$pb\nLFT_Get_First_Char$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_First_Char-LFT_Get_First_Char$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_First_Char-LFT_Get_First_Char$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_First_Char() {
	__asm__(".symbol_resolver _FT_Get_First_Char");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_First_Char;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_First_Char");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Font_Format = { 0, "FT_Get_Font_Format" };
extern void __elf_lazy_FT_Get_Font_Format(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Font_Format\n___elf_lazy_FT_Get_Font_Format:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Font_Format@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Font_Format@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Font_Format = { 0, "FT_Get_Font_Format" };
__asm__(".text\n.align 2\n.globl _FT_Get_Font_Format\n_FT_Get_Font_Format:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Font_Format$pb\nLFT_Get_Font_Format$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Font_Format-LFT_Get_Font_Format$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Font_Format-LFT_Get_Font_Format$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Font_Format() {
	__asm__(".symbol_resolver _FT_Get_Font_Format");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Font_Format;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Font_Format");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Gasp = { 0, "FT_Get_Gasp" };
extern void __elf_lazy_FT_Get_Gasp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Gasp\n___elf_lazy_FT_Get_Gasp:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Gasp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Gasp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Gasp = { 0, "FT_Get_Gasp" };
__asm__(".text\n.align 2\n.globl _FT_Get_Gasp\n_FT_Get_Gasp:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Gasp$pb\nLFT_Get_Gasp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Gasp-LFT_Get_Gasp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Gasp-LFT_Get_Gasp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Gasp() {
	__asm__(".symbol_resolver _FT_Get_Gasp");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Gasp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Gasp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Glyph = { 0, "FT_Get_Glyph" };
extern void __elf_lazy_FT_Get_Glyph(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Glyph\n___elf_lazy_FT_Get_Glyph:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Glyph@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Glyph@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Glyph = { 0, "FT_Get_Glyph" };
__asm__(".text\n.align 2\n.globl _FT_Get_Glyph\n_FT_Get_Glyph:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Glyph$pb\nLFT_Get_Glyph$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Glyph-LFT_Get_Glyph$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Glyph-LFT_Get_Glyph$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Glyph() {
	__asm__(".symbol_resolver _FT_Get_Glyph");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Glyph;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Glyph");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Glyph_Name = { 0, "FT_Get_Glyph_Name" };
extern void __elf_lazy_FT_Get_Glyph_Name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Glyph_Name\n___elf_lazy_FT_Get_Glyph_Name:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Glyph_Name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Glyph_Name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Glyph_Name = { 0, "FT_Get_Glyph_Name" };
__asm__(".text\n.align 2\n.globl _FT_Get_Glyph_Name\n_FT_Get_Glyph_Name:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Glyph_Name$pb\nLFT_Get_Glyph_Name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Glyph_Name-LFT_Get_Glyph_Name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Glyph_Name-LFT_Get_Glyph_Name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Glyph_Name() {
	__asm__(".symbol_resolver _FT_Get_Glyph_Name");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Glyph_Name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Glyph_Name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Kerning = { 0, "FT_Get_Kerning" };
extern void __elf_lazy_FT_Get_Kerning(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Kerning\n___elf_lazy_FT_Get_Kerning:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Kerning@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Kerning@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Kerning = { 0, "FT_Get_Kerning" };
__asm__(".text\n.align 2\n.globl _FT_Get_Kerning\n_FT_Get_Kerning:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Kerning$pb\nLFT_Get_Kerning$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Kerning-LFT_Get_Kerning$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Kerning-LFT_Get_Kerning$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Kerning() {
	__asm__(".symbol_resolver _FT_Get_Kerning");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Kerning;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Kerning");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_MM_Blend_Coordinates = { 0, "FT_Get_MM_Blend_Coordinates" };
extern void __elf_lazy_FT_Get_MM_Blend_Coordinates(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_MM_Blend_Coordinates\n___elf_lazy_FT_Get_MM_Blend_Coordinates:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_MM_Blend_Coordinates@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_MM_Blend_Coordinates@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_MM_Blend_Coordinates = { 0, "FT_Get_MM_Blend_Coordinates" };
__asm__(".text\n.align 2\n.globl _FT_Get_MM_Blend_Coordinates\n_FT_Get_MM_Blend_Coordinates:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_MM_Blend_Coordinates$pb\nLFT_Get_MM_Blend_Coordinates$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_MM_Blend_Coordinates-LFT_Get_MM_Blend_Coordinates$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_MM_Blend_Coordinates-LFT_Get_MM_Blend_Coordinates$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_MM_Blend_Coordinates() {
	__asm__(".symbol_resolver _FT_Get_MM_Blend_Coordinates");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_MM_Blend_Coordinates;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_MM_Blend_Coordinates");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_MM_Var = { 0, "FT_Get_MM_Var" };
extern void __elf_lazy_FT_Get_MM_Var(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_MM_Var\n___elf_lazy_FT_Get_MM_Var:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_MM_Var@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_MM_Var@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_MM_Var = { 0, "FT_Get_MM_Var" };
__asm__(".text\n.align 2\n.globl _FT_Get_MM_Var\n_FT_Get_MM_Var:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_MM_Var$pb\nLFT_Get_MM_Var$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_MM_Var-LFT_Get_MM_Var$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_MM_Var-LFT_Get_MM_Var$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_MM_Var() {
	__asm__(".symbol_resolver _FT_Get_MM_Var");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_MM_Var;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_MM_Var");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_MM_WeightVector = { 0, "FT_Get_MM_WeightVector" };
extern void __elf_lazy_FT_Get_MM_WeightVector(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_MM_WeightVector\n___elf_lazy_FT_Get_MM_WeightVector:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_MM_WeightVector@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_MM_WeightVector@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_MM_WeightVector = { 0, "FT_Get_MM_WeightVector" };
__asm__(".text\n.align 2\n.globl _FT_Get_MM_WeightVector\n_FT_Get_MM_WeightVector:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_MM_WeightVector$pb\nLFT_Get_MM_WeightVector$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_MM_WeightVector-LFT_Get_MM_WeightVector$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_MM_WeightVector-LFT_Get_MM_WeightVector$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_MM_WeightVector() {
	__asm__(".symbol_resolver _FT_Get_MM_WeightVector");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_MM_WeightVector;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_MM_WeightVector");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Module = { 0, "FT_Get_Module" };
extern void __elf_lazy_FT_Get_Module(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Module\n___elf_lazy_FT_Get_Module:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Module@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Module@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Module = { 0, "FT_Get_Module" };
__asm__(".text\n.align 2\n.globl _FT_Get_Module\n_FT_Get_Module:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Module$pb\nLFT_Get_Module$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Module-LFT_Get_Module$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Module-LFT_Get_Module$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Module() {
	__asm__(".symbol_resolver _FT_Get_Module");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Module;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Module");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Multi_Master = { 0, "FT_Get_Multi_Master" };
extern void __elf_lazy_FT_Get_Multi_Master(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Multi_Master\n___elf_lazy_FT_Get_Multi_Master:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Multi_Master@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Multi_Master@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Multi_Master = { 0, "FT_Get_Multi_Master" };
__asm__(".text\n.align 2\n.globl _FT_Get_Multi_Master\n_FT_Get_Multi_Master:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Multi_Master$pb\nLFT_Get_Multi_Master$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Multi_Master-LFT_Get_Multi_Master$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Multi_Master-LFT_Get_Multi_Master$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Multi_Master() {
	__asm__(".symbol_resolver _FT_Get_Multi_Master");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Multi_Master;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Multi_Master");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Name_Index = { 0, "FT_Get_Name_Index" };
extern void __elf_lazy_FT_Get_Name_Index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Name_Index\n___elf_lazy_FT_Get_Name_Index:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Name_Index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Name_Index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Name_Index = { 0, "FT_Get_Name_Index" };
__asm__(".text\n.align 2\n.globl _FT_Get_Name_Index\n_FT_Get_Name_Index:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Name_Index$pb\nLFT_Get_Name_Index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Name_Index-LFT_Get_Name_Index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Name_Index-LFT_Get_Name_Index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Name_Index() {
	__asm__(".symbol_resolver _FT_Get_Name_Index");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Name_Index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Name_Index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Next_Char = { 0, "FT_Get_Next_Char" };
extern void __elf_lazy_FT_Get_Next_Char(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Next_Char\n___elf_lazy_FT_Get_Next_Char:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Next_Char@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Next_Char@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Next_Char = { 0, "FT_Get_Next_Char" };
__asm__(".text\n.align 2\n.globl _FT_Get_Next_Char\n_FT_Get_Next_Char:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Next_Char$pb\nLFT_Get_Next_Char$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Next_Char-LFT_Get_Next_Char$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Next_Char-LFT_Get_Next_Char$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Next_Char() {
	__asm__(".symbol_resolver _FT_Get_Next_Char");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Next_Char;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Next_Char");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_PFR_Advance = { 0, "FT_Get_PFR_Advance" };
extern void __elf_lazy_FT_Get_PFR_Advance(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_PFR_Advance\n___elf_lazy_FT_Get_PFR_Advance:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_PFR_Advance@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_PFR_Advance@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_PFR_Advance = { 0, "FT_Get_PFR_Advance" };
__asm__(".text\n.align 2\n.globl _FT_Get_PFR_Advance\n_FT_Get_PFR_Advance:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_PFR_Advance$pb\nLFT_Get_PFR_Advance$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_PFR_Advance-LFT_Get_PFR_Advance$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_PFR_Advance-LFT_Get_PFR_Advance$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_PFR_Advance() {
	__asm__(".symbol_resolver _FT_Get_PFR_Advance");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_PFR_Advance;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_PFR_Advance");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_PFR_Kerning = { 0, "FT_Get_PFR_Kerning" };
extern void __elf_lazy_FT_Get_PFR_Kerning(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_PFR_Kerning\n___elf_lazy_FT_Get_PFR_Kerning:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_PFR_Kerning@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_PFR_Kerning@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_PFR_Kerning = { 0, "FT_Get_PFR_Kerning" };
__asm__(".text\n.align 2\n.globl _FT_Get_PFR_Kerning\n_FT_Get_PFR_Kerning:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_PFR_Kerning$pb\nLFT_Get_PFR_Kerning$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_PFR_Kerning-LFT_Get_PFR_Kerning$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_PFR_Kerning-LFT_Get_PFR_Kerning$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_PFR_Kerning() {
	__asm__(".symbol_resolver _FT_Get_PFR_Kerning");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_PFR_Kerning;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_PFR_Kerning");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_PFR_Metrics = { 0, "FT_Get_PFR_Metrics" };
extern void __elf_lazy_FT_Get_PFR_Metrics(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_PFR_Metrics\n___elf_lazy_FT_Get_PFR_Metrics:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_PFR_Metrics@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_PFR_Metrics@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_PFR_Metrics = { 0, "FT_Get_PFR_Metrics" };
__asm__(".text\n.align 2\n.globl _FT_Get_PFR_Metrics\n_FT_Get_PFR_Metrics:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_PFR_Metrics$pb\nLFT_Get_PFR_Metrics$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_PFR_Metrics-LFT_Get_PFR_Metrics$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_PFR_Metrics-LFT_Get_PFR_Metrics$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_PFR_Metrics() {
	__asm__(".symbol_resolver _FT_Get_PFR_Metrics");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_PFR_Metrics;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_PFR_Metrics");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_PS_Font_Info = { 0, "FT_Get_PS_Font_Info" };
extern void __elf_lazy_FT_Get_PS_Font_Info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_PS_Font_Info\n___elf_lazy_FT_Get_PS_Font_Info:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_PS_Font_Info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_PS_Font_Info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_PS_Font_Info = { 0, "FT_Get_PS_Font_Info" };
__asm__(".text\n.align 2\n.globl _FT_Get_PS_Font_Info\n_FT_Get_PS_Font_Info:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_PS_Font_Info$pb\nLFT_Get_PS_Font_Info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_PS_Font_Info-LFT_Get_PS_Font_Info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_PS_Font_Info-LFT_Get_PS_Font_Info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_PS_Font_Info() {
	__asm__(".symbol_resolver _FT_Get_PS_Font_Info");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_PS_Font_Info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_PS_Font_Info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_PS_Font_Private = { 0, "FT_Get_PS_Font_Private" };
extern void __elf_lazy_FT_Get_PS_Font_Private(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_PS_Font_Private\n___elf_lazy_FT_Get_PS_Font_Private:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_PS_Font_Private@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_PS_Font_Private@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_PS_Font_Private = { 0, "FT_Get_PS_Font_Private" };
__asm__(".text\n.align 2\n.globl _FT_Get_PS_Font_Private\n_FT_Get_PS_Font_Private:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_PS_Font_Private$pb\nLFT_Get_PS_Font_Private$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_PS_Font_Private-LFT_Get_PS_Font_Private$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_PS_Font_Private-LFT_Get_PS_Font_Private$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_PS_Font_Private() {
	__asm__(".symbol_resolver _FT_Get_PS_Font_Private");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_PS_Font_Private;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_PS_Font_Private");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_PS_Font_Value = { 0, "FT_Get_PS_Font_Value" };
extern void __elf_lazy_FT_Get_PS_Font_Value(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_PS_Font_Value\n___elf_lazy_FT_Get_PS_Font_Value:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_PS_Font_Value@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_PS_Font_Value@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_PS_Font_Value = { 0, "FT_Get_PS_Font_Value" };
__asm__(".text\n.align 2\n.globl _FT_Get_PS_Font_Value\n_FT_Get_PS_Font_Value:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_PS_Font_Value$pb\nLFT_Get_PS_Font_Value$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_PS_Font_Value-LFT_Get_PS_Font_Value$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_PS_Font_Value-LFT_Get_PS_Font_Value$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_PS_Font_Value() {
	__asm__(".symbol_resolver _FT_Get_PS_Font_Value");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_PS_Font_Value;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_PS_Font_Value");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Paint = { 0, "FT_Get_Paint" };
extern void __elf_lazy_FT_Get_Paint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Paint\n___elf_lazy_FT_Get_Paint:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Paint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Paint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Paint = { 0, "FT_Get_Paint" };
__asm__(".text\n.align 2\n.globl _FT_Get_Paint\n_FT_Get_Paint:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Paint$pb\nLFT_Get_Paint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Paint-LFT_Get_Paint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Paint-LFT_Get_Paint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Paint() {
	__asm__(".symbol_resolver _FT_Get_Paint");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Paint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Paint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Paint_Layers = { 0, "FT_Get_Paint_Layers" };
extern void __elf_lazy_FT_Get_Paint_Layers(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Paint_Layers\n___elf_lazy_FT_Get_Paint_Layers:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Paint_Layers@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Paint_Layers@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Paint_Layers = { 0, "FT_Get_Paint_Layers" };
__asm__(".text\n.align 2\n.globl _FT_Get_Paint_Layers\n_FT_Get_Paint_Layers:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Paint_Layers$pb\nLFT_Get_Paint_Layers$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Paint_Layers-LFT_Get_Paint_Layers$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Paint_Layers-LFT_Get_Paint_Layers$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Paint_Layers() {
	__asm__(".symbol_resolver _FT_Get_Paint_Layers");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Paint_Layers;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Paint_Layers");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Postscript_Name = { 0, "FT_Get_Postscript_Name" };
extern void __elf_lazy_FT_Get_Postscript_Name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Postscript_Name\n___elf_lazy_FT_Get_Postscript_Name:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Postscript_Name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Postscript_Name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Postscript_Name = { 0, "FT_Get_Postscript_Name" };
__asm__(".text\n.align 2\n.globl _FT_Get_Postscript_Name\n_FT_Get_Postscript_Name:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Postscript_Name$pb\nLFT_Get_Postscript_Name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Postscript_Name-LFT_Get_Postscript_Name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Postscript_Name-LFT_Get_Postscript_Name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Postscript_Name() {
	__asm__(".symbol_resolver _FT_Get_Postscript_Name");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Postscript_Name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Postscript_Name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Renderer = { 0, "FT_Get_Renderer" };
extern void __elf_lazy_FT_Get_Renderer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Renderer\n___elf_lazy_FT_Get_Renderer:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Renderer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Renderer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Renderer = { 0, "FT_Get_Renderer" };
__asm__(".text\n.align 2\n.globl _FT_Get_Renderer\n_FT_Get_Renderer:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Renderer$pb\nLFT_Get_Renderer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Renderer-LFT_Get_Renderer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Renderer-LFT_Get_Renderer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Renderer() {
	__asm__(".symbol_resolver _FT_Get_Renderer");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Renderer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Renderer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Sfnt_LangTag = { 0, "FT_Get_Sfnt_LangTag" };
extern void __elf_lazy_FT_Get_Sfnt_LangTag(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Sfnt_LangTag\n___elf_lazy_FT_Get_Sfnt_LangTag:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Sfnt_LangTag@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Sfnt_LangTag@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Sfnt_LangTag = { 0, "FT_Get_Sfnt_LangTag" };
__asm__(".text\n.align 2\n.globl _FT_Get_Sfnt_LangTag\n_FT_Get_Sfnt_LangTag:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Sfnt_LangTag$pb\nLFT_Get_Sfnt_LangTag$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Sfnt_LangTag-LFT_Get_Sfnt_LangTag$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Sfnt_LangTag-LFT_Get_Sfnt_LangTag$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Sfnt_LangTag() {
	__asm__(".symbol_resolver _FT_Get_Sfnt_LangTag");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Sfnt_LangTag;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Sfnt_LangTag");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Sfnt_Name = { 0, "FT_Get_Sfnt_Name" };
extern void __elf_lazy_FT_Get_Sfnt_Name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Sfnt_Name\n___elf_lazy_FT_Get_Sfnt_Name:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Sfnt_Name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Sfnt_Name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Sfnt_Name = { 0, "FT_Get_Sfnt_Name" };
__asm__(".text\n.align 2\n.globl _FT_Get_Sfnt_Name\n_FT_Get_Sfnt_Name:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Sfnt_Name$pb\nLFT_Get_Sfnt_Name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Sfnt_Name-LFT_Get_Sfnt_Name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Sfnt_Name-LFT_Get_Sfnt_Name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Sfnt_Name() {
	__asm__(".symbol_resolver _FT_Get_Sfnt_Name");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Sfnt_Name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Sfnt_Name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Sfnt_Name_Count = { 0, "FT_Get_Sfnt_Name_Count" };
extern void __elf_lazy_FT_Get_Sfnt_Name_Count(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Sfnt_Name_Count\n___elf_lazy_FT_Get_Sfnt_Name_Count:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Sfnt_Name_Count@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Sfnt_Name_Count@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Sfnt_Name_Count = { 0, "FT_Get_Sfnt_Name_Count" };
__asm__(".text\n.align 2\n.globl _FT_Get_Sfnt_Name_Count\n_FT_Get_Sfnt_Name_Count:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Sfnt_Name_Count$pb\nLFT_Get_Sfnt_Name_Count$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Sfnt_Name_Count-LFT_Get_Sfnt_Name_Count$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Sfnt_Name_Count-LFT_Get_Sfnt_Name_Count$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Sfnt_Name_Count() {
	__asm__(".symbol_resolver _FT_Get_Sfnt_Name_Count");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Sfnt_Name_Count;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Sfnt_Name_Count");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Sfnt_Table = { 0, "FT_Get_Sfnt_Table" };
extern void __elf_lazy_FT_Get_Sfnt_Table(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Sfnt_Table\n___elf_lazy_FT_Get_Sfnt_Table:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Sfnt_Table@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Sfnt_Table@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Sfnt_Table = { 0, "FT_Get_Sfnt_Table" };
__asm__(".text\n.align 2\n.globl _FT_Get_Sfnt_Table\n_FT_Get_Sfnt_Table:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Sfnt_Table$pb\nLFT_Get_Sfnt_Table$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Sfnt_Table-LFT_Get_Sfnt_Table$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Sfnt_Table-LFT_Get_Sfnt_Table$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Sfnt_Table() {
	__asm__(".symbol_resolver _FT_Get_Sfnt_Table");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Sfnt_Table;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Sfnt_Table");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_SubGlyph_Info = { 0, "FT_Get_SubGlyph_Info" };
extern void __elf_lazy_FT_Get_SubGlyph_Info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_SubGlyph_Info\n___elf_lazy_FT_Get_SubGlyph_Info:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_SubGlyph_Info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_SubGlyph_Info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_SubGlyph_Info = { 0, "FT_Get_SubGlyph_Info" };
__asm__(".text\n.align 2\n.globl _FT_Get_SubGlyph_Info\n_FT_Get_SubGlyph_Info:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_SubGlyph_Info$pb\nLFT_Get_SubGlyph_Info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_SubGlyph_Info-LFT_Get_SubGlyph_Info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_SubGlyph_Info-LFT_Get_SubGlyph_Info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_SubGlyph_Info() {
	__asm__(".symbol_resolver _FT_Get_SubGlyph_Info");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_SubGlyph_Info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_SubGlyph_Info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Track_Kerning = { 0, "FT_Get_Track_Kerning" };
extern void __elf_lazy_FT_Get_Track_Kerning(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Track_Kerning\n___elf_lazy_FT_Get_Track_Kerning:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Track_Kerning@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Track_Kerning@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Track_Kerning = { 0, "FT_Get_Track_Kerning" };
__asm__(".text\n.align 2\n.globl _FT_Get_Track_Kerning\n_FT_Get_Track_Kerning:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Track_Kerning$pb\nLFT_Get_Track_Kerning$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Track_Kerning-LFT_Get_Track_Kerning$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Track_Kerning-LFT_Get_Track_Kerning$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Track_Kerning() {
	__asm__(".symbol_resolver _FT_Get_Track_Kerning");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Track_Kerning;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Track_Kerning");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Transform = { 0, "FT_Get_Transform" };
extern void __elf_lazy_FT_Get_Transform(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Transform\n___elf_lazy_FT_Get_Transform:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Transform@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Transform@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Transform = { 0, "FT_Get_Transform" };
__asm__(".text\n.align 2\n.globl _FT_Get_Transform\n_FT_Get_Transform:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Transform$pb\nLFT_Get_Transform$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Transform-LFT_Get_Transform$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Transform-LFT_Get_Transform$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Transform() {
	__asm__(".symbol_resolver _FT_Get_Transform");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Transform;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Transform");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_TrueType_Engine_Type = { 0, "FT_Get_TrueType_Engine_Type" };
extern void __elf_lazy_FT_Get_TrueType_Engine_Type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_TrueType_Engine_Type\n___elf_lazy_FT_Get_TrueType_Engine_Type:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_TrueType_Engine_Type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_TrueType_Engine_Type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_TrueType_Engine_Type = { 0, "FT_Get_TrueType_Engine_Type" };
__asm__(".text\n.align 2\n.globl _FT_Get_TrueType_Engine_Type\n_FT_Get_TrueType_Engine_Type:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_TrueType_Engine_Type$pb\nLFT_Get_TrueType_Engine_Type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_TrueType_Engine_Type-LFT_Get_TrueType_Engine_Type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_TrueType_Engine_Type-LFT_Get_TrueType_Engine_Type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_TrueType_Engine_Type() {
	__asm__(".symbol_resolver _FT_Get_TrueType_Engine_Type");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_TrueType_Engine_Type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_TrueType_Engine_Type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Var_Axis_Flags = { 0, "FT_Get_Var_Axis_Flags" };
extern void __elf_lazy_FT_Get_Var_Axis_Flags(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Var_Axis_Flags\n___elf_lazy_FT_Get_Var_Axis_Flags:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Var_Axis_Flags@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Var_Axis_Flags@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Var_Axis_Flags = { 0, "FT_Get_Var_Axis_Flags" };
__asm__(".text\n.align 2\n.globl _FT_Get_Var_Axis_Flags\n_FT_Get_Var_Axis_Flags:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Var_Axis_Flags$pb\nLFT_Get_Var_Axis_Flags$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Var_Axis_Flags-LFT_Get_Var_Axis_Flags$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Var_Axis_Flags-LFT_Get_Var_Axis_Flags$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Var_Axis_Flags() {
	__asm__(".symbol_resolver _FT_Get_Var_Axis_Flags");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Var_Axis_Flags;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Var_Axis_Flags");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Var_Blend_Coordinates = { 0, "FT_Get_Var_Blend_Coordinates" };
extern void __elf_lazy_FT_Get_Var_Blend_Coordinates(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Var_Blend_Coordinates\n___elf_lazy_FT_Get_Var_Blend_Coordinates:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Var_Blend_Coordinates@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Var_Blend_Coordinates@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Var_Blend_Coordinates = { 0, "FT_Get_Var_Blend_Coordinates" };
__asm__(".text\n.align 2\n.globl _FT_Get_Var_Blend_Coordinates\n_FT_Get_Var_Blend_Coordinates:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Var_Blend_Coordinates$pb\nLFT_Get_Var_Blend_Coordinates$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Var_Blend_Coordinates-LFT_Get_Var_Blend_Coordinates$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Var_Blend_Coordinates-LFT_Get_Var_Blend_Coordinates$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Var_Blend_Coordinates() {
	__asm__(".symbol_resolver _FT_Get_Var_Blend_Coordinates");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Var_Blend_Coordinates;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Var_Blend_Coordinates");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Var_Design_Coordinates = { 0, "FT_Get_Var_Design_Coordinates" };
extern void __elf_lazy_FT_Get_Var_Design_Coordinates(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_Var_Design_Coordinates\n___elf_lazy_FT_Get_Var_Design_Coordinates:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_Var_Design_Coordinates@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_Var_Design_Coordinates@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_Var_Design_Coordinates = { 0, "FT_Get_Var_Design_Coordinates" };
__asm__(".text\n.align 2\n.globl _FT_Get_Var_Design_Coordinates\n_FT_Get_Var_Design_Coordinates:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_Var_Design_Coordinates$pb\nLFT_Get_Var_Design_Coordinates$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_Var_Design_Coordinates-LFT_Get_Var_Design_Coordinates$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_Var_Design_Coordinates-LFT_Get_Var_Design_Coordinates$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_Var_Design_Coordinates() {
	__asm__(".symbol_resolver _FT_Get_Var_Design_Coordinates");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_Var_Design_Coordinates;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_Var_Design_Coordinates");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_WinFNT_Header = { 0, "FT_Get_WinFNT_Header" };
extern void __elf_lazy_FT_Get_WinFNT_Header(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_WinFNT_Header\n___elf_lazy_FT_Get_WinFNT_Header:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_WinFNT_Header@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_WinFNT_Header@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_WinFNT_Header = { 0, "FT_Get_WinFNT_Header" };
__asm__(".text\n.align 2\n.globl _FT_Get_WinFNT_Header\n_FT_Get_WinFNT_Header:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_WinFNT_Header$pb\nLFT_Get_WinFNT_Header$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_WinFNT_Header-LFT_Get_WinFNT_Header$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_WinFNT_Header-LFT_Get_WinFNT_Header$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_WinFNT_Header() {
	__asm__(".symbol_resolver _FT_Get_WinFNT_Header");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_WinFNT_Header;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_WinFNT_Header");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_X11_Font_Format = { 0, "FT_Get_X11_Font_Format" };
extern void __elf_lazy_FT_Get_X11_Font_Format(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Get_X11_Font_Format\n___elf_lazy_FT_Get_X11_Font_Format:\n\tadrp x16, ___elf_lazy_symbol_FT_Get_X11_Font_Format@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Get_X11_Font_Format@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Get_X11_Font_Format = { 0, "FT_Get_X11_Font_Format" };
__asm__(".text\n.align 2\n.globl _FT_Get_X11_Font_Format\n_FT_Get_X11_Font_Format:\n\tmflr r0\n\tbcl 20, 31, LFT_Get_X11_Font_Format$pb\nLFT_Get_X11_Font_Format$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Get_X11_Font_Format-LFT_Get_X11_Font_Format$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Get_X11_Font_Format-LFT_Get_X11_Font_Format$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Get_X11_Font_Format() {
	__asm__(".symbol_resolver _FT_Get_X11_Font_Format");
#if defined(__arm64__)
	return __elf_lazy_FT_Get_X11_Font_Format;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Get_X11_Font_Format");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_GlyphSlot_AdjustWeight = { 0, "FT_GlyphSlot_AdjustWeight" };
extern void __elf_lazy_FT_GlyphSlot_AdjustWeight(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_GlyphSlot_AdjustWeight\n___elf_lazy_FT_GlyphSlot_AdjustWeight:\n\tadrp x16, ___elf_lazy_symbol_FT_GlyphSlot_AdjustWeight@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_GlyphSlot_AdjustWeight@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_GlyphSlot_AdjustWeight = { 0, "FT_GlyphSlot_AdjustWeight" };
__asm__(".text\n.align 2\n.globl _FT_GlyphSlot_AdjustWeight\n_FT_GlyphSlot_AdjustWeight:\n\tmflr r0\n\tbcl 20, 31, LFT_GlyphSlot_AdjustWeight$pb\nLFT_GlyphSlot_AdjustWeight$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_GlyphSlot_AdjustWeight-LFT_GlyphSlot_AdjustWeight$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_GlyphSlot_AdjustWeight-LFT_GlyphSlot_AdjustWeight$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_GlyphSlot_AdjustWeight() {
	__asm__(".symbol_resolver _FT_GlyphSlot_AdjustWeight");
#if defined(__arm64__)
	return __elf_lazy_FT_GlyphSlot_AdjustWeight;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_GlyphSlot_AdjustWeight");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_GlyphSlot_Embolden = { 0, "FT_GlyphSlot_Embolden" };
extern void __elf_lazy_FT_GlyphSlot_Embolden(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_GlyphSlot_Embolden\n___elf_lazy_FT_GlyphSlot_Embolden:\n\tadrp x16, ___elf_lazy_symbol_FT_GlyphSlot_Embolden@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_GlyphSlot_Embolden@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_GlyphSlot_Embolden = { 0, "FT_GlyphSlot_Embolden" };
__asm__(".text\n.align 2\n.globl _FT_GlyphSlot_Embolden\n_FT_GlyphSlot_Embolden:\n\tmflr r0\n\tbcl 20, 31, LFT_GlyphSlot_Embolden$pb\nLFT_GlyphSlot_Embolden$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_GlyphSlot_Embolden-LFT_GlyphSlot_Embolden$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_GlyphSlot_Embolden-LFT_GlyphSlot_Embolden$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_GlyphSlot_Embolden() {
	__asm__(".symbol_resolver _FT_GlyphSlot_Embolden");
#if defined(__arm64__)
	return __elf_lazy_FT_GlyphSlot_Embolden;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_GlyphSlot_Embolden");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_GlyphSlot_Oblique = { 0, "FT_GlyphSlot_Oblique" };
extern void __elf_lazy_FT_GlyphSlot_Oblique(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_GlyphSlot_Oblique\n___elf_lazy_FT_GlyphSlot_Oblique:\n\tadrp x16, ___elf_lazy_symbol_FT_GlyphSlot_Oblique@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_GlyphSlot_Oblique@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_GlyphSlot_Oblique = { 0, "FT_GlyphSlot_Oblique" };
__asm__(".text\n.align 2\n.globl _FT_GlyphSlot_Oblique\n_FT_GlyphSlot_Oblique:\n\tmflr r0\n\tbcl 20, 31, LFT_GlyphSlot_Oblique$pb\nLFT_GlyphSlot_Oblique$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_GlyphSlot_Oblique-LFT_GlyphSlot_Oblique$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_GlyphSlot_Oblique-LFT_GlyphSlot_Oblique$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_GlyphSlot_Oblique() {
	__asm__(".symbol_resolver _FT_GlyphSlot_Oblique");
#if defined(__arm64__)
	return __elf_lazy_FT_GlyphSlot_Oblique;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_GlyphSlot_Oblique");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_GlyphSlot_Own_Bitmap = { 0, "FT_GlyphSlot_Own_Bitmap" };
extern void __elf_lazy_FT_GlyphSlot_Own_Bitmap(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_GlyphSlot_Own_Bitmap\n___elf_lazy_FT_GlyphSlot_Own_Bitmap:\n\tadrp x16, ___elf_lazy_symbol_FT_GlyphSlot_Own_Bitmap@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_GlyphSlot_Own_Bitmap@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_GlyphSlot_Own_Bitmap = { 0, "FT_GlyphSlot_Own_Bitmap" };
__asm__(".text\n.align 2\n.globl _FT_GlyphSlot_Own_Bitmap\n_FT_GlyphSlot_Own_Bitmap:\n\tmflr r0\n\tbcl 20, 31, LFT_GlyphSlot_Own_Bitmap$pb\nLFT_GlyphSlot_Own_Bitmap$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_GlyphSlot_Own_Bitmap-LFT_GlyphSlot_Own_Bitmap$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_GlyphSlot_Own_Bitmap-LFT_GlyphSlot_Own_Bitmap$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_GlyphSlot_Own_Bitmap() {
	__asm__(".symbol_resolver _FT_GlyphSlot_Own_Bitmap");
#if defined(__arm64__)
	return __elf_lazy_FT_GlyphSlot_Own_Bitmap;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_GlyphSlot_Own_Bitmap");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_GlyphSlot_Slant = { 0, "FT_GlyphSlot_Slant" };
extern void __elf_lazy_FT_GlyphSlot_Slant(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_GlyphSlot_Slant\n___elf_lazy_FT_GlyphSlot_Slant:\n\tadrp x16, ___elf_lazy_symbol_FT_GlyphSlot_Slant@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_GlyphSlot_Slant@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_GlyphSlot_Slant = { 0, "FT_GlyphSlot_Slant" };
__asm__(".text\n.align 2\n.globl _FT_GlyphSlot_Slant\n_FT_GlyphSlot_Slant:\n\tmflr r0\n\tbcl 20, 31, LFT_GlyphSlot_Slant$pb\nLFT_GlyphSlot_Slant$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_GlyphSlot_Slant-LFT_GlyphSlot_Slant$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_GlyphSlot_Slant-LFT_GlyphSlot_Slant$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_GlyphSlot_Slant() {
	__asm__(".symbol_resolver _FT_GlyphSlot_Slant");
#if defined(__arm64__)
	return __elf_lazy_FT_GlyphSlot_Slant;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_GlyphSlot_Slant");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Glyph_Copy = { 0, "FT_Glyph_Copy" };
extern void __elf_lazy_FT_Glyph_Copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Glyph_Copy\n___elf_lazy_FT_Glyph_Copy:\n\tadrp x16, ___elf_lazy_symbol_FT_Glyph_Copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Glyph_Copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Glyph_Copy = { 0, "FT_Glyph_Copy" };
__asm__(".text\n.align 2\n.globl _FT_Glyph_Copy\n_FT_Glyph_Copy:\n\tmflr r0\n\tbcl 20, 31, LFT_Glyph_Copy$pb\nLFT_Glyph_Copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Glyph_Copy-LFT_Glyph_Copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Glyph_Copy-LFT_Glyph_Copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Glyph_Copy() {
	__asm__(".symbol_resolver _FT_Glyph_Copy");
#if defined(__arm64__)
	return __elf_lazy_FT_Glyph_Copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Glyph_Copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Glyph_Get_CBox = { 0, "FT_Glyph_Get_CBox" };
extern void __elf_lazy_FT_Glyph_Get_CBox(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Glyph_Get_CBox\n___elf_lazy_FT_Glyph_Get_CBox:\n\tadrp x16, ___elf_lazy_symbol_FT_Glyph_Get_CBox@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Glyph_Get_CBox@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Glyph_Get_CBox = { 0, "FT_Glyph_Get_CBox" };
__asm__(".text\n.align 2\n.globl _FT_Glyph_Get_CBox\n_FT_Glyph_Get_CBox:\n\tmflr r0\n\tbcl 20, 31, LFT_Glyph_Get_CBox$pb\nLFT_Glyph_Get_CBox$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Glyph_Get_CBox-LFT_Glyph_Get_CBox$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Glyph_Get_CBox-LFT_Glyph_Get_CBox$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Glyph_Get_CBox() {
	__asm__(".symbol_resolver _FT_Glyph_Get_CBox");
#if defined(__arm64__)
	return __elf_lazy_FT_Glyph_Get_CBox;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Glyph_Get_CBox");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Glyph_Stroke = { 0, "FT_Glyph_Stroke" };
extern void __elf_lazy_FT_Glyph_Stroke(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Glyph_Stroke\n___elf_lazy_FT_Glyph_Stroke:\n\tadrp x16, ___elf_lazy_symbol_FT_Glyph_Stroke@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Glyph_Stroke@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Glyph_Stroke = { 0, "FT_Glyph_Stroke" };
__asm__(".text\n.align 2\n.globl _FT_Glyph_Stroke\n_FT_Glyph_Stroke:\n\tmflr r0\n\tbcl 20, 31, LFT_Glyph_Stroke$pb\nLFT_Glyph_Stroke$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Glyph_Stroke-LFT_Glyph_Stroke$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Glyph_Stroke-LFT_Glyph_Stroke$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Glyph_Stroke() {
	__asm__(".symbol_resolver _FT_Glyph_Stroke");
#if defined(__arm64__)
	return __elf_lazy_FT_Glyph_Stroke;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Glyph_Stroke");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Glyph_StrokeBorder = { 0, "FT_Glyph_StrokeBorder" };
extern void __elf_lazy_FT_Glyph_StrokeBorder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Glyph_StrokeBorder\n___elf_lazy_FT_Glyph_StrokeBorder:\n\tadrp x16, ___elf_lazy_symbol_FT_Glyph_StrokeBorder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Glyph_StrokeBorder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Glyph_StrokeBorder = { 0, "FT_Glyph_StrokeBorder" };
__asm__(".text\n.align 2\n.globl _FT_Glyph_StrokeBorder\n_FT_Glyph_StrokeBorder:\n\tmflr r0\n\tbcl 20, 31, LFT_Glyph_StrokeBorder$pb\nLFT_Glyph_StrokeBorder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Glyph_StrokeBorder-LFT_Glyph_StrokeBorder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Glyph_StrokeBorder-LFT_Glyph_StrokeBorder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Glyph_StrokeBorder() {
	__asm__(".symbol_resolver _FT_Glyph_StrokeBorder");
#if defined(__arm64__)
	return __elf_lazy_FT_Glyph_StrokeBorder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Glyph_StrokeBorder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Glyph_To_Bitmap = { 0, "FT_Glyph_To_Bitmap" };
extern void __elf_lazy_FT_Glyph_To_Bitmap(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Glyph_To_Bitmap\n___elf_lazy_FT_Glyph_To_Bitmap:\n\tadrp x16, ___elf_lazy_symbol_FT_Glyph_To_Bitmap@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Glyph_To_Bitmap@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Glyph_To_Bitmap = { 0, "FT_Glyph_To_Bitmap" };
__asm__(".text\n.align 2\n.globl _FT_Glyph_To_Bitmap\n_FT_Glyph_To_Bitmap:\n\tmflr r0\n\tbcl 20, 31, LFT_Glyph_To_Bitmap$pb\nLFT_Glyph_To_Bitmap$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Glyph_To_Bitmap-LFT_Glyph_To_Bitmap$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Glyph_To_Bitmap-LFT_Glyph_To_Bitmap$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Glyph_To_Bitmap() {
	__asm__(".symbol_resolver _FT_Glyph_To_Bitmap");
#if defined(__arm64__)
	return __elf_lazy_FT_Glyph_To_Bitmap;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Glyph_To_Bitmap");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Glyph_Transform = { 0, "FT_Glyph_Transform" };
extern void __elf_lazy_FT_Glyph_Transform(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Glyph_Transform\n___elf_lazy_FT_Glyph_Transform:\n\tadrp x16, ___elf_lazy_symbol_FT_Glyph_Transform@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Glyph_Transform@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Glyph_Transform = { 0, "FT_Glyph_Transform" };
__asm__(".text\n.align 2\n.globl _FT_Glyph_Transform\n_FT_Glyph_Transform:\n\tmflr r0\n\tbcl 20, 31, LFT_Glyph_Transform$pb\nLFT_Glyph_Transform$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Glyph_Transform-LFT_Glyph_Transform$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Glyph_Transform-LFT_Glyph_Transform$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Glyph_Transform() {
	__asm__(".symbol_resolver _FT_Glyph_Transform");
#if defined(__arm64__)
	return __elf_lazy_FT_Glyph_Transform;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Glyph_Transform");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Gzip_Uncompress = { 0, "FT_Gzip_Uncompress" };
extern void __elf_lazy_FT_Gzip_Uncompress(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Gzip_Uncompress\n___elf_lazy_FT_Gzip_Uncompress:\n\tadrp x16, ___elf_lazy_symbol_FT_Gzip_Uncompress@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Gzip_Uncompress@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Gzip_Uncompress = { 0, "FT_Gzip_Uncompress" };
__asm__(".text\n.align 2\n.globl _FT_Gzip_Uncompress\n_FT_Gzip_Uncompress:\n\tmflr r0\n\tbcl 20, 31, LFT_Gzip_Uncompress$pb\nLFT_Gzip_Uncompress$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Gzip_Uncompress-LFT_Gzip_Uncompress$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Gzip_Uncompress-LFT_Gzip_Uncompress$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Gzip_Uncompress() {
	__asm__(".symbol_resolver _FT_Gzip_Uncompress");
#if defined(__arm64__)
	return __elf_lazy_FT_Gzip_Uncompress;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Gzip_Uncompress");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Has_PS_Glyph_Names = { 0, "FT_Has_PS_Glyph_Names" };
extern void __elf_lazy_FT_Has_PS_Glyph_Names(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Has_PS_Glyph_Names\n___elf_lazy_FT_Has_PS_Glyph_Names:\n\tadrp x16, ___elf_lazy_symbol_FT_Has_PS_Glyph_Names@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Has_PS_Glyph_Names@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Has_PS_Glyph_Names = { 0, "FT_Has_PS_Glyph_Names" };
__asm__(".text\n.align 2\n.globl _FT_Has_PS_Glyph_Names\n_FT_Has_PS_Glyph_Names:\n\tmflr r0\n\tbcl 20, 31, LFT_Has_PS_Glyph_Names$pb\nLFT_Has_PS_Glyph_Names$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Has_PS_Glyph_Names-LFT_Has_PS_Glyph_Names$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Has_PS_Glyph_Names-LFT_Has_PS_Glyph_Names$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Has_PS_Glyph_Names() {
	__asm__(".symbol_resolver _FT_Has_PS_Glyph_Names");
#if defined(__arm64__)
	return __elf_lazy_FT_Has_PS_Glyph_Names;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Has_PS_Glyph_Names");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Init_FreeType = { 0, "FT_Init_FreeType" };
extern void __elf_lazy_FT_Init_FreeType(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Init_FreeType\n___elf_lazy_FT_Init_FreeType:\n\tadrp x16, ___elf_lazy_symbol_FT_Init_FreeType@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Init_FreeType@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Init_FreeType = { 0, "FT_Init_FreeType" };
__asm__(".text\n.align 2\n.globl _FT_Init_FreeType\n_FT_Init_FreeType:\n\tmflr r0\n\tbcl 20, 31, LFT_Init_FreeType$pb\nLFT_Init_FreeType$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Init_FreeType-LFT_Init_FreeType$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Init_FreeType-LFT_Init_FreeType$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Init_FreeType() {
	__asm__(".symbol_resolver _FT_Init_FreeType");
#if defined(__arm64__)
	return __elf_lazy_FT_Init_FreeType;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Init_FreeType");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Library_SetLcdFilter = { 0, "FT_Library_SetLcdFilter" };
extern void __elf_lazy_FT_Library_SetLcdFilter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Library_SetLcdFilter\n___elf_lazy_FT_Library_SetLcdFilter:\n\tadrp x16, ___elf_lazy_symbol_FT_Library_SetLcdFilter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Library_SetLcdFilter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Library_SetLcdFilter = { 0, "FT_Library_SetLcdFilter" };
__asm__(".text\n.align 2\n.globl _FT_Library_SetLcdFilter\n_FT_Library_SetLcdFilter:\n\tmflr r0\n\tbcl 20, 31, LFT_Library_SetLcdFilter$pb\nLFT_Library_SetLcdFilter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Library_SetLcdFilter-LFT_Library_SetLcdFilter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Library_SetLcdFilter-LFT_Library_SetLcdFilter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Library_SetLcdFilter() {
	__asm__(".symbol_resolver _FT_Library_SetLcdFilter");
#if defined(__arm64__)
	return __elf_lazy_FT_Library_SetLcdFilter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Library_SetLcdFilter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Library_SetLcdFilterWeights = { 0, "FT_Library_SetLcdFilterWeights" };
extern void __elf_lazy_FT_Library_SetLcdFilterWeights(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Library_SetLcdFilterWeights\n___elf_lazy_FT_Library_SetLcdFilterWeights:\n\tadrp x16, ___elf_lazy_symbol_FT_Library_SetLcdFilterWeights@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Library_SetLcdFilterWeights@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Library_SetLcdFilterWeights = { 0, "FT_Library_SetLcdFilterWeights" };
__asm__(".text\n.align 2\n.globl _FT_Library_SetLcdFilterWeights\n_FT_Library_SetLcdFilterWeights:\n\tmflr r0\n\tbcl 20, 31, LFT_Library_SetLcdFilterWeights$pb\nLFT_Library_SetLcdFilterWeights$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Library_SetLcdFilterWeights-LFT_Library_SetLcdFilterWeights$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Library_SetLcdFilterWeights-LFT_Library_SetLcdFilterWeights$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Library_SetLcdFilterWeights() {
	__asm__(".symbol_resolver _FT_Library_SetLcdFilterWeights");
#if defined(__arm64__)
	return __elf_lazy_FT_Library_SetLcdFilterWeights;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Library_SetLcdFilterWeights");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Library_SetLcdGeometry = { 0, "FT_Library_SetLcdGeometry" };
extern void __elf_lazy_FT_Library_SetLcdGeometry(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Library_SetLcdGeometry\n___elf_lazy_FT_Library_SetLcdGeometry:\n\tadrp x16, ___elf_lazy_symbol_FT_Library_SetLcdGeometry@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Library_SetLcdGeometry@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Library_SetLcdGeometry = { 0, "FT_Library_SetLcdGeometry" };
__asm__(".text\n.align 2\n.globl _FT_Library_SetLcdGeometry\n_FT_Library_SetLcdGeometry:\n\tmflr r0\n\tbcl 20, 31, LFT_Library_SetLcdGeometry$pb\nLFT_Library_SetLcdGeometry$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Library_SetLcdGeometry-LFT_Library_SetLcdGeometry$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Library_SetLcdGeometry-LFT_Library_SetLcdGeometry$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Library_SetLcdGeometry() {
	__asm__(".symbol_resolver _FT_Library_SetLcdGeometry");
#if defined(__arm64__)
	return __elf_lazy_FT_Library_SetLcdGeometry;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Library_SetLcdGeometry");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Library_Version = { 0, "FT_Library_Version" };
extern void __elf_lazy_FT_Library_Version(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Library_Version\n___elf_lazy_FT_Library_Version:\n\tadrp x16, ___elf_lazy_symbol_FT_Library_Version@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Library_Version@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Library_Version = { 0, "FT_Library_Version" };
__asm__(".text\n.align 2\n.globl _FT_Library_Version\n_FT_Library_Version:\n\tmflr r0\n\tbcl 20, 31, LFT_Library_Version$pb\nLFT_Library_Version$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Library_Version-LFT_Library_Version$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Library_Version-LFT_Library_Version$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Library_Version() {
	__asm__(".symbol_resolver _FT_Library_Version");
#if defined(__arm64__)
	return __elf_lazy_FT_Library_Version;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Library_Version");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_List_Add = { 0, "FT_List_Add" };
extern void __elf_lazy_FT_List_Add(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_List_Add\n___elf_lazy_FT_List_Add:\n\tadrp x16, ___elf_lazy_symbol_FT_List_Add@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_List_Add@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_List_Add = { 0, "FT_List_Add" };
__asm__(".text\n.align 2\n.globl _FT_List_Add\n_FT_List_Add:\n\tmflr r0\n\tbcl 20, 31, LFT_List_Add$pb\nLFT_List_Add$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_List_Add-LFT_List_Add$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_List_Add-LFT_List_Add$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_List_Add() {
	__asm__(".symbol_resolver _FT_List_Add");
#if defined(__arm64__)
	return __elf_lazy_FT_List_Add;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_List_Add");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_List_Finalize = { 0, "FT_List_Finalize" };
extern void __elf_lazy_FT_List_Finalize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_List_Finalize\n___elf_lazy_FT_List_Finalize:\n\tadrp x16, ___elf_lazy_symbol_FT_List_Finalize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_List_Finalize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_List_Finalize = { 0, "FT_List_Finalize" };
__asm__(".text\n.align 2\n.globl _FT_List_Finalize\n_FT_List_Finalize:\n\tmflr r0\n\tbcl 20, 31, LFT_List_Finalize$pb\nLFT_List_Finalize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_List_Finalize-LFT_List_Finalize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_List_Finalize-LFT_List_Finalize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_List_Finalize() {
	__asm__(".symbol_resolver _FT_List_Finalize");
#if defined(__arm64__)
	return __elf_lazy_FT_List_Finalize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_List_Finalize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_List_Find = { 0, "FT_List_Find" };
extern void __elf_lazy_FT_List_Find(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_List_Find\n___elf_lazy_FT_List_Find:\n\tadrp x16, ___elf_lazy_symbol_FT_List_Find@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_List_Find@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_List_Find = { 0, "FT_List_Find" };
__asm__(".text\n.align 2\n.globl _FT_List_Find\n_FT_List_Find:\n\tmflr r0\n\tbcl 20, 31, LFT_List_Find$pb\nLFT_List_Find$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_List_Find-LFT_List_Find$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_List_Find-LFT_List_Find$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_List_Find() {
	__asm__(".symbol_resolver _FT_List_Find");
#if defined(__arm64__)
	return __elf_lazy_FT_List_Find;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_List_Find");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_List_Insert = { 0, "FT_List_Insert" };
extern void __elf_lazy_FT_List_Insert(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_List_Insert\n___elf_lazy_FT_List_Insert:\n\tadrp x16, ___elf_lazy_symbol_FT_List_Insert@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_List_Insert@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_List_Insert = { 0, "FT_List_Insert" };
__asm__(".text\n.align 2\n.globl _FT_List_Insert\n_FT_List_Insert:\n\tmflr r0\n\tbcl 20, 31, LFT_List_Insert$pb\nLFT_List_Insert$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_List_Insert-LFT_List_Insert$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_List_Insert-LFT_List_Insert$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_List_Insert() {
	__asm__(".symbol_resolver _FT_List_Insert");
#if defined(__arm64__)
	return __elf_lazy_FT_List_Insert;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_List_Insert");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_List_Iterate = { 0, "FT_List_Iterate" };
extern void __elf_lazy_FT_List_Iterate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_List_Iterate\n___elf_lazy_FT_List_Iterate:\n\tadrp x16, ___elf_lazy_symbol_FT_List_Iterate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_List_Iterate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_List_Iterate = { 0, "FT_List_Iterate" };
__asm__(".text\n.align 2\n.globl _FT_List_Iterate\n_FT_List_Iterate:\n\tmflr r0\n\tbcl 20, 31, LFT_List_Iterate$pb\nLFT_List_Iterate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_List_Iterate-LFT_List_Iterate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_List_Iterate-LFT_List_Iterate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_List_Iterate() {
	__asm__(".symbol_resolver _FT_List_Iterate");
#if defined(__arm64__)
	return __elf_lazy_FT_List_Iterate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_List_Iterate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_List_Remove = { 0, "FT_List_Remove" };
extern void __elf_lazy_FT_List_Remove(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_List_Remove\n___elf_lazy_FT_List_Remove:\n\tadrp x16, ___elf_lazy_symbol_FT_List_Remove@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_List_Remove@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_List_Remove = { 0, "FT_List_Remove" };
__asm__(".text\n.align 2\n.globl _FT_List_Remove\n_FT_List_Remove:\n\tmflr r0\n\tbcl 20, 31, LFT_List_Remove$pb\nLFT_List_Remove$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_List_Remove-LFT_List_Remove$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_List_Remove-LFT_List_Remove$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_List_Remove() {
	__asm__(".symbol_resolver _FT_List_Remove");
#if defined(__arm64__)
	return __elf_lazy_FT_List_Remove;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_List_Remove");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_List_Up = { 0, "FT_List_Up" };
extern void __elf_lazy_FT_List_Up(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_List_Up\n___elf_lazy_FT_List_Up:\n\tadrp x16, ___elf_lazy_symbol_FT_List_Up@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_List_Up@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_List_Up = { 0, "FT_List_Up" };
__asm__(".text\n.align 2\n.globl _FT_List_Up\n_FT_List_Up:\n\tmflr r0\n\tbcl 20, 31, LFT_List_Up$pb\nLFT_List_Up$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_List_Up-LFT_List_Up$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_List_Up-LFT_List_Up$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_List_Up() {
	__asm__(".symbol_resolver _FT_List_Up");
#if defined(__arm64__)
	return __elf_lazy_FT_List_Up;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_List_Up");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Load_Char = { 0, "FT_Load_Char" };
extern void __elf_lazy_FT_Load_Char(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Load_Char\n___elf_lazy_FT_Load_Char:\n\tadrp x16, ___elf_lazy_symbol_FT_Load_Char@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Load_Char@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Load_Char = { 0, "FT_Load_Char" };
__asm__(".text\n.align 2\n.globl _FT_Load_Char\n_FT_Load_Char:\n\tmflr r0\n\tbcl 20, 31, LFT_Load_Char$pb\nLFT_Load_Char$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Load_Char-LFT_Load_Char$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Load_Char-LFT_Load_Char$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Load_Char() {
	__asm__(".symbol_resolver _FT_Load_Char");
#if defined(__arm64__)
	return __elf_lazy_FT_Load_Char;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Load_Char");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Load_Glyph = { 0, "FT_Load_Glyph" };
extern void __elf_lazy_FT_Load_Glyph(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Load_Glyph\n___elf_lazy_FT_Load_Glyph:\n\tadrp x16, ___elf_lazy_symbol_FT_Load_Glyph@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Load_Glyph@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Load_Glyph = { 0, "FT_Load_Glyph" };
__asm__(".text\n.align 2\n.globl _FT_Load_Glyph\n_FT_Load_Glyph:\n\tmflr r0\n\tbcl 20, 31, LFT_Load_Glyph$pb\nLFT_Load_Glyph$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Load_Glyph-LFT_Load_Glyph$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Load_Glyph-LFT_Load_Glyph$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Load_Glyph() {
	__asm__(".symbol_resolver _FT_Load_Glyph");
#if defined(__arm64__)
	return __elf_lazy_FT_Load_Glyph;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Load_Glyph");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Load_Sfnt_Table = { 0, "FT_Load_Sfnt_Table" };
extern void __elf_lazy_FT_Load_Sfnt_Table(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Load_Sfnt_Table\n___elf_lazy_FT_Load_Sfnt_Table:\n\tadrp x16, ___elf_lazy_symbol_FT_Load_Sfnt_Table@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Load_Sfnt_Table@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Load_Sfnt_Table = { 0, "FT_Load_Sfnt_Table" };
__asm__(".text\n.align 2\n.globl _FT_Load_Sfnt_Table\n_FT_Load_Sfnt_Table:\n\tmflr r0\n\tbcl 20, 31, LFT_Load_Sfnt_Table$pb\nLFT_Load_Sfnt_Table$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Load_Sfnt_Table-LFT_Load_Sfnt_Table$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Load_Sfnt_Table-LFT_Load_Sfnt_Table$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Load_Sfnt_Table() {
	__asm__(".symbol_resolver _FT_Load_Sfnt_Table");
#if defined(__arm64__)
	return __elf_lazy_FT_Load_Sfnt_Table;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Load_Sfnt_Table");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Matrix_Invert = { 0, "FT_Matrix_Invert" };
extern void __elf_lazy_FT_Matrix_Invert(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Matrix_Invert\n___elf_lazy_FT_Matrix_Invert:\n\tadrp x16, ___elf_lazy_symbol_FT_Matrix_Invert@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Matrix_Invert@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Matrix_Invert = { 0, "FT_Matrix_Invert" };
__asm__(".text\n.align 2\n.globl _FT_Matrix_Invert\n_FT_Matrix_Invert:\n\tmflr r0\n\tbcl 20, 31, LFT_Matrix_Invert$pb\nLFT_Matrix_Invert$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Matrix_Invert-LFT_Matrix_Invert$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Matrix_Invert-LFT_Matrix_Invert$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Matrix_Invert() {
	__asm__(".symbol_resolver _FT_Matrix_Invert");
#if defined(__arm64__)
	return __elf_lazy_FT_Matrix_Invert;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Matrix_Invert");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Matrix_Multiply = { 0, "FT_Matrix_Multiply" };
extern void __elf_lazy_FT_Matrix_Multiply(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Matrix_Multiply\n___elf_lazy_FT_Matrix_Multiply:\n\tadrp x16, ___elf_lazy_symbol_FT_Matrix_Multiply@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Matrix_Multiply@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Matrix_Multiply = { 0, "FT_Matrix_Multiply" };
__asm__(".text\n.align 2\n.globl _FT_Matrix_Multiply\n_FT_Matrix_Multiply:\n\tmflr r0\n\tbcl 20, 31, LFT_Matrix_Multiply$pb\nLFT_Matrix_Multiply$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Matrix_Multiply-LFT_Matrix_Multiply$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Matrix_Multiply-LFT_Matrix_Multiply$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Matrix_Multiply() {
	__asm__(".symbol_resolver _FT_Matrix_Multiply");
#if defined(__arm64__)
	return __elf_lazy_FT_Matrix_Multiply;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Matrix_Multiply");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_MulDiv = { 0, "FT_MulDiv" };
extern void __elf_lazy_FT_MulDiv(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_MulDiv\n___elf_lazy_FT_MulDiv:\n\tadrp x16, ___elf_lazy_symbol_FT_MulDiv@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_MulDiv@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_MulDiv = { 0, "FT_MulDiv" };
__asm__(".text\n.align 2\n.globl _FT_MulDiv\n_FT_MulDiv:\n\tmflr r0\n\tbcl 20, 31, LFT_MulDiv$pb\nLFT_MulDiv$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_MulDiv-LFT_MulDiv$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_MulDiv-LFT_MulDiv$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_MulDiv() {
	__asm__(".symbol_resolver _FT_MulDiv");
#if defined(__arm64__)
	return __elf_lazy_FT_MulDiv;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_MulDiv");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_MulFix = { 0, "FT_MulFix" };
extern void __elf_lazy_FT_MulFix(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_MulFix\n___elf_lazy_FT_MulFix:\n\tadrp x16, ___elf_lazy_symbol_FT_MulFix@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_MulFix@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_MulFix = { 0, "FT_MulFix" };
__asm__(".text\n.align 2\n.globl _FT_MulFix\n_FT_MulFix:\n\tmflr r0\n\tbcl 20, 31, LFT_MulFix$pb\nLFT_MulFix$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_MulFix-LFT_MulFix$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_MulFix-LFT_MulFix$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_MulFix() {
	__asm__(".symbol_resolver _FT_MulFix");
#if defined(__arm64__)
	return __elf_lazy_FT_MulFix;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_MulFix");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_New_Face = { 0, "FT_New_Face" };
extern void __elf_lazy_FT_New_Face(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_New_Face\n___elf_lazy_FT_New_Face:\n\tadrp x16, ___elf_lazy_symbol_FT_New_Face@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_New_Face@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_New_Face = { 0, "FT_New_Face" };
__asm__(".text\n.align 2\n.globl _FT_New_Face\n_FT_New_Face:\n\tmflr r0\n\tbcl 20, 31, LFT_New_Face$pb\nLFT_New_Face$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_New_Face-LFT_New_Face$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_New_Face-LFT_New_Face$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_New_Face() {
	__asm__(".symbol_resolver _FT_New_Face");
#if defined(__arm64__)
	return __elf_lazy_FT_New_Face;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_New_Face");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_New_Glyph = { 0, "FT_New_Glyph" };
extern void __elf_lazy_FT_New_Glyph(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_New_Glyph\n___elf_lazy_FT_New_Glyph:\n\tadrp x16, ___elf_lazy_symbol_FT_New_Glyph@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_New_Glyph@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_New_Glyph = { 0, "FT_New_Glyph" };
__asm__(".text\n.align 2\n.globl _FT_New_Glyph\n_FT_New_Glyph:\n\tmflr r0\n\tbcl 20, 31, LFT_New_Glyph$pb\nLFT_New_Glyph$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_New_Glyph-LFT_New_Glyph$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_New_Glyph-LFT_New_Glyph$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_New_Glyph() {
	__asm__(".symbol_resolver _FT_New_Glyph");
#if defined(__arm64__)
	return __elf_lazy_FT_New_Glyph;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_New_Glyph");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_New_Library = { 0, "FT_New_Library" };
extern void __elf_lazy_FT_New_Library(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_New_Library\n___elf_lazy_FT_New_Library:\n\tadrp x16, ___elf_lazy_symbol_FT_New_Library@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_New_Library@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_New_Library = { 0, "FT_New_Library" };
__asm__(".text\n.align 2\n.globl _FT_New_Library\n_FT_New_Library:\n\tmflr r0\n\tbcl 20, 31, LFT_New_Library$pb\nLFT_New_Library$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_New_Library-LFT_New_Library$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_New_Library-LFT_New_Library$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_New_Library() {
	__asm__(".symbol_resolver _FT_New_Library");
#if defined(__arm64__)
	return __elf_lazy_FT_New_Library;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_New_Library");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_New_Memory_Face = { 0, "FT_New_Memory_Face" };
extern void __elf_lazy_FT_New_Memory_Face(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_New_Memory_Face\n___elf_lazy_FT_New_Memory_Face:\n\tadrp x16, ___elf_lazy_symbol_FT_New_Memory_Face@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_New_Memory_Face@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_New_Memory_Face = { 0, "FT_New_Memory_Face" };
__asm__(".text\n.align 2\n.globl _FT_New_Memory_Face\n_FT_New_Memory_Face:\n\tmflr r0\n\tbcl 20, 31, LFT_New_Memory_Face$pb\nLFT_New_Memory_Face$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_New_Memory_Face-LFT_New_Memory_Face$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_New_Memory_Face-LFT_New_Memory_Face$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_New_Memory_Face() {
	__asm__(".symbol_resolver _FT_New_Memory_Face");
#if defined(__arm64__)
	return __elf_lazy_FT_New_Memory_Face;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_New_Memory_Face");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_New_Size = { 0, "FT_New_Size" };
extern void __elf_lazy_FT_New_Size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_New_Size\n___elf_lazy_FT_New_Size:\n\tadrp x16, ___elf_lazy_symbol_FT_New_Size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_New_Size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_New_Size = { 0, "FT_New_Size" };
__asm__(".text\n.align 2\n.globl _FT_New_Size\n_FT_New_Size:\n\tmflr r0\n\tbcl 20, 31, LFT_New_Size$pb\nLFT_New_Size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_New_Size-LFT_New_Size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_New_Size-LFT_New_Size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_New_Size() {
	__asm__(".symbol_resolver _FT_New_Size");
#if defined(__arm64__)
	return __elf_lazy_FT_New_Size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_New_Size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_OpenType_Free = { 0, "FT_OpenType_Free" };
extern void __elf_lazy_FT_OpenType_Free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_OpenType_Free\n___elf_lazy_FT_OpenType_Free:\n\tadrp x16, ___elf_lazy_symbol_FT_OpenType_Free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_OpenType_Free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_OpenType_Free = { 0, "FT_OpenType_Free" };
__asm__(".text\n.align 2\n.globl _FT_OpenType_Free\n_FT_OpenType_Free:\n\tmflr r0\n\tbcl 20, 31, LFT_OpenType_Free$pb\nLFT_OpenType_Free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_OpenType_Free-LFT_OpenType_Free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_OpenType_Free-LFT_OpenType_Free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_OpenType_Free() {
	__asm__(".symbol_resolver _FT_OpenType_Free");
#if defined(__arm64__)
	return __elf_lazy_FT_OpenType_Free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_OpenType_Free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_OpenType_Validate = { 0, "FT_OpenType_Validate" };
extern void __elf_lazy_FT_OpenType_Validate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_OpenType_Validate\n___elf_lazy_FT_OpenType_Validate:\n\tadrp x16, ___elf_lazy_symbol_FT_OpenType_Validate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_OpenType_Validate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_OpenType_Validate = { 0, "FT_OpenType_Validate" };
__asm__(".text\n.align 2\n.globl _FT_OpenType_Validate\n_FT_OpenType_Validate:\n\tmflr r0\n\tbcl 20, 31, LFT_OpenType_Validate$pb\nLFT_OpenType_Validate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_OpenType_Validate-LFT_OpenType_Validate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_OpenType_Validate-LFT_OpenType_Validate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_OpenType_Validate() {
	__asm__(".symbol_resolver _FT_OpenType_Validate");
#if defined(__arm64__)
	return __elf_lazy_FT_OpenType_Validate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_OpenType_Validate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Open_Face = { 0, "FT_Open_Face" };
extern void __elf_lazy_FT_Open_Face(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Open_Face\n___elf_lazy_FT_Open_Face:\n\tadrp x16, ___elf_lazy_symbol_FT_Open_Face@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Open_Face@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Open_Face = { 0, "FT_Open_Face" };
__asm__(".text\n.align 2\n.globl _FT_Open_Face\n_FT_Open_Face:\n\tmflr r0\n\tbcl 20, 31, LFT_Open_Face$pb\nLFT_Open_Face$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Open_Face-LFT_Open_Face$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Open_Face-LFT_Open_Face$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Open_Face() {
	__asm__(".symbol_resolver _FT_Open_Face");
#if defined(__arm64__)
	return __elf_lazy_FT_Open_Face;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Open_Face");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Check = { 0, "FT_Outline_Check" };
extern void __elf_lazy_FT_Outline_Check(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_Check\n___elf_lazy_FT_Outline_Check:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_Check@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_Check@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Check = { 0, "FT_Outline_Check" };
__asm__(".text\n.align 2\n.globl _FT_Outline_Check\n_FT_Outline_Check:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_Check$pb\nLFT_Outline_Check$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_Check-LFT_Outline_Check$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_Check-LFT_Outline_Check$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_Check() {
	__asm__(".symbol_resolver _FT_Outline_Check");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_Check;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_Check");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Copy = { 0, "FT_Outline_Copy" };
extern void __elf_lazy_FT_Outline_Copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_Copy\n___elf_lazy_FT_Outline_Copy:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_Copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_Copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Copy = { 0, "FT_Outline_Copy" };
__asm__(".text\n.align 2\n.globl _FT_Outline_Copy\n_FT_Outline_Copy:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_Copy$pb\nLFT_Outline_Copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_Copy-LFT_Outline_Copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_Copy-LFT_Outline_Copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_Copy() {
	__asm__(".symbol_resolver _FT_Outline_Copy");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_Copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_Copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Decompose = { 0, "FT_Outline_Decompose" };
extern void __elf_lazy_FT_Outline_Decompose(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_Decompose\n___elf_lazy_FT_Outline_Decompose:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_Decompose@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_Decompose@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Decompose = { 0, "FT_Outline_Decompose" };
__asm__(".text\n.align 2\n.globl _FT_Outline_Decompose\n_FT_Outline_Decompose:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_Decompose$pb\nLFT_Outline_Decompose$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_Decompose-LFT_Outline_Decompose$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_Decompose-LFT_Outline_Decompose$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_Decompose() {
	__asm__(".symbol_resolver _FT_Outline_Decompose");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_Decompose;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_Decompose");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Done = { 0, "FT_Outline_Done" };
extern void __elf_lazy_FT_Outline_Done(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_Done\n___elf_lazy_FT_Outline_Done:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_Done@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_Done@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Done = { 0, "FT_Outline_Done" };
__asm__(".text\n.align 2\n.globl _FT_Outline_Done\n_FT_Outline_Done:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_Done$pb\nLFT_Outline_Done$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_Done-LFT_Outline_Done$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_Done-LFT_Outline_Done$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_Done() {
	__asm__(".symbol_resolver _FT_Outline_Done");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_Done;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_Done");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Done_Internal = { 0, "FT_Outline_Done_Internal" };
extern void __elf_lazy_FT_Outline_Done_Internal(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_Done_Internal\n___elf_lazy_FT_Outline_Done_Internal:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_Done_Internal@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_Done_Internal@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Done_Internal = { 0, "FT_Outline_Done_Internal" };
__asm__(".text\n.align 2\n.globl _FT_Outline_Done_Internal\n_FT_Outline_Done_Internal:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_Done_Internal$pb\nLFT_Outline_Done_Internal$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_Done_Internal-LFT_Outline_Done_Internal$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_Done_Internal-LFT_Outline_Done_Internal$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_Done_Internal() {
	__asm__(".symbol_resolver _FT_Outline_Done_Internal");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_Done_Internal;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_Done_Internal");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Embolden = { 0, "FT_Outline_Embolden" };
extern void __elf_lazy_FT_Outline_Embolden(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_Embolden\n___elf_lazy_FT_Outline_Embolden:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_Embolden@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_Embolden@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Embolden = { 0, "FT_Outline_Embolden" };
__asm__(".text\n.align 2\n.globl _FT_Outline_Embolden\n_FT_Outline_Embolden:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_Embolden$pb\nLFT_Outline_Embolden$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_Embolden-LFT_Outline_Embolden$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_Embolden-LFT_Outline_Embolden$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_Embolden() {
	__asm__(".symbol_resolver _FT_Outline_Embolden");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_Embolden;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_Embolden");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_EmboldenXY = { 0, "FT_Outline_EmboldenXY" };
extern void __elf_lazy_FT_Outline_EmboldenXY(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_EmboldenXY\n___elf_lazy_FT_Outline_EmboldenXY:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_EmboldenXY@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_EmboldenXY@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_EmboldenXY = { 0, "FT_Outline_EmboldenXY" };
__asm__(".text\n.align 2\n.globl _FT_Outline_EmboldenXY\n_FT_Outline_EmboldenXY:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_EmboldenXY$pb\nLFT_Outline_EmboldenXY$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_EmboldenXY-LFT_Outline_EmboldenXY$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_EmboldenXY-LFT_Outline_EmboldenXY$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_EmboldenXY() {
	__asm__(".symbol_resolver _FT_Outline_EmboldenXY");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_EmboldenXY;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_EmboldenXY");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_GetInsideBorder = { 0, "FT_Outline_GetInsideBorder" };
extern void __elf_lazy_FT_Outline_GetInsideBorder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_GetInsideBorder\n___elf_lazy_FT_Outline_GetInsideBorder:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_GetInsideBorder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_GetInsideBorder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_GetInsideBorder = { 0, "FT_Outline_GetInsideBorder" };
__asm__(".text\n.align 2\n.globl _FT_Outline_GetInsideBorder\n_FT_Outline_GetInsideBorder:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_GetInsideBorder$pb\nLFT_Outline_GetInsideBorder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_GetInsideBorder-LFT_Outline_GetInsideBorder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_GetInsideBorder-LFT_Outline_GetInsideBorder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_GetInsideBorder() {
	__asm__(".symbol_resolver _FT_Outline_GetInsideBorder");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_GetInsideBorder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_GetInsideBorder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_GetOutsideBorder = { 0, "FT_Outline_GetOutsideBorder" };
extern void __elf_lazy_FT_Outline_GetOutsideBorder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_GetOutsideBorder\n___elf_lazy_FT_Outline_GetOutsideBorder:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_GetOutsideBorder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_GetOutsideBorder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_GetOutsideBorder = { 0, "FT_Outline_GetOutsideBorder" };
__asm__(".text\n.align 2\n.globl _FT_Outline_GetOutsideBorder\n_FT_Outline_GetOutsideBorder:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_GetOutsideBorder$pb\nLFT_Outline_GetOutsideBorder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_GetOutsideBorder-LFT_Outline_GetOutsideBorder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_GetOutsideBorder-LFT_Outline_GetOutsideBorder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_GetOutsideBorder() {
	__asm__(".symbol_resolver _FT_Outline_GetOutsideBorder");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_GetOutsideBorder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_GetOutsideBorder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Get_BBox = { 0, "FT_Outline_Get_BBox" };
extern void __elf_lazy_FT_Outline_Get_BBox(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_Get_BBox\n___elf_lazy_FT_Outline_Get_BBox:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_Get_BBox@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_Get_BBox@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Get_BBox = { 0, "FT_Outline_Get_BBox" };
__asm__(".text\n.align 2\n.globl _FT_Outline_Get_BBox\n_FT_Outline_Get_BBox:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_Get_BBox$pb\nLFT_Outline_Get_BBox$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_Get_BBox-LFT_Outline_Get_BBox$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_Get_BBox-LFT_Outline_Get_BBox$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_Get_BBox() {
	__asm__(".symbol_resolver _FT_Outline_Get_BBox");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_Get_BBox;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_Get_BBox");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Get_Bitmap = { 0, "FT_Outline_Get_Bitmap" };
extern void __elf_lazy_FT_Outline_Get_Bitmap(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_Get_Bitmap\n___elf_lazy_FT_Outline_Get_Bitmap:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_Get_Bitmap@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_Get_Bitmap@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Get_Bitmap = { 0, "FT_Outline_Get_Bitmap" };
__asm__(".text\n.align 2\n.globl _FT_Outline_Get_Bitmap\n_FT_Outline_Get_Bitmap:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_Get_Bitmap$pb\nLFT_Outline_Get_Bitmap$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_Get_Bitmap-LFT_Outline_Get_Bitmap$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_Get_Bitmap-LFT_Outline_Get_Bitmap$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_Get_Bitmap() {
	__asm__(".symbol_resolver _FT_Outline_Get_Bitmap");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_Get_Bitmap;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_Get_Bitmap");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Get_CBox = { 0, "FT_Outline_Get_CBox" };
extern void __elf_lazy_FT_Outline_Get_CBox(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_Get_CBox\n___elf_lazy_FT_Outline_Get_CBox:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_Get_CBox@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_Get_CBox@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Get_CBox = { 0, "FT_Outline_Get_CBox" };
__asm__(".text\n.align 2\n.globl _FT_Outline_Get_CBox\n_FT_Outline_Get_CBox:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_Get_CBox$pb\nLFT_Outline_Get_CBox$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_Get_CBox-LFT_Outline_Get_CBox$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_Get_CBox-LFT_Outline_Get_CBox$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_Get_CBox() {
	__asm__(".symbol_resolver _FT_Outline_Get_CBox");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_Get_CBox;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_Get_CBox");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Get_Orientation = { 0, "FT_Outline_Get_Orientation" };
extern void __elf_lazy_FT_Outline_Get_Orientation(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_Get_Orientation\n___elf_lazy_FT_Outline_Get_Orientation:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_Get_Orientation@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_Get_Orientation@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Get_Orientation = { 0, "FT_Outline_Get_Orientation" };
__asm__(".text\n.align 2\n.globl _FT_Outline_Get_Orientation\n_FT_Outline_Get_Orientation:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_Get_Orientation$pb\nLFT_Outline_Get_Orientation$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_Get_Orientation-LFT_Outline_Get_Orientation$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_Get_Orientation-LFT_Outline_Get_Orientation$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_Get_Orientation() {
	__asm__(".symbol_resolver _FT_Outline_Get_Orientation");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_Get_Orientation;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_Get_Orientation");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_New = { 0, "FT_Outline_New" };
extern void __elf_lazy_FT_Outline_New(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_New\n___elf_lazy_FT_Outline_New:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_New@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_New@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_New = { 0, "FT_Outline_New" };
__asm__(".text\n.align 2\n.globl _FT_Outline_New\n_FT_Outline_New:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_New$pb\nLFT_Outline_New$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_New-LFT_Outline_New$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_New-LFT_Outline_New$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_New() {
	__asm__(".symbol_resolver _FT_Outline_New");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_New;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_New");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_New_Internal = { 0, "FT_Outline_New_Internal" };
extern void __elf_lazy_FT_Outline_New_Internal(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_New_Internal\n___elf_lazy_FT_Outline_New_Internal:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_New_Internal@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_New_Internal@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_New_Internal = { 0, "FT_Outline_New_Internal" };
__asm__(".text\n.align 2\n.globl _FT_Outline_New_Internal\n_FT_Outline_New_Internal:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_New_Internal$pb\nLFT_Outline_New_Internal$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_New_Internal-LFT_Outline_New_Internal$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_New_Internal-LFT_Outline_New_Internal$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_New_Internal() {
	__asm__(".symbol_resolver _FT_Outline_New_Internal");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_New_Internal;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_New_Internal");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Render = { 0, "FT_Outline_Render" };
extern void __elf_lazy_FT_Outline_Render(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_Render\n___elf_lazy_FT_Outline_Render:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_Render@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_Render@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Render = { 0, "FT_Outline_Render" };
__asm__(".text\n.align 2\n.globl _FT_Outline_Render\n_FT_Outline_Render:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_Render$pb\nLFT_Outline_Render$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_Render-LFT_Outline_Render$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_Render-LFT_Outline_Render$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_Render() {
	__asm__(".symbol_resolver _FT_Outline_Render");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_Render;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_Render");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Reverse = { 0, "FT_Outline_Reverse" };
extern void __elf_lazy_FT_Outline_Reverse(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_Reverse\n___elf_lazy_FT_Outline_Reverse:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_Reverse@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_Reverse@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Reverse = { 0, "FT_Outline_Reverse" };
__asm__(".text\n.align 2\n.globl _FT_Outline_Reverse\n_FT_Outline_Reverse:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_Reverse$pb\nLFT_Outline_Reverse$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_Reverse-LFT_Outline_Reverse$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_Reverse-LFT_Outline_Reverse$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_Reverse() {
	__asm__(".symbol_resolver _FT_Outline_Reverse");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_Reverse;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_Reverse");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Transform = { 0, "FT_Outline_Transform" };
extern void __elf_lazy_FT_Outline_Transform(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_Transform\n___elf_lazy_FT_Outline_Transform:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_Transform@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_Transform@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Transform = { 0, "FT_Outline_Transform" };
__asm__(".text\n.align 2\n.globl _FT_Outline_Transform\n_FT_Outline_Transform:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_Transform$pb\nLFT_Outline_Transform$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_Transform-LFT_Outline_Transform$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_Transform-LFT_Outline_Transform$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_Transform() {
	__asm__(".symbol_resolver _FT_Outline_Transform");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_Transform;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_Transform");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Translate = { 0, "FT_Outline_Translate" };
extern void __elf_lazy_FT_Outline_Translate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Outline_Translate\n___elf_lazy_FT_Outline_Translate:\n\tadrp x16, ___elf_lazy_symbol_FT_Outline_Translate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Outline_Translate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Outline_Translate = { 0, "FT_Outline_Translate" };
__asm__(".text\n.align 2\n.globl _FT_Outline_Translate\n_FT_Outline_Translate:\n\tmflr r0\n\tbcl 20, 31, LFT_Outline_Translate$pb\nLFT_Outline_Translate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Outline_Translate-LFT_Outline_Translate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Outline_Translate-LFT_Outline_Translate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Outline_Translate() {
	__asm__(".symbol_resolver _FT_Outline_Translate");
#if defined(__arm64__)
	return __elf_lazy_FT_Outline_Translate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Outline_Translate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Palette_Data_Get = { 0, "FT_Palette_Data_Get" };
extern void __elf_lazy_FT_Palette_Data_Get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Palette_Data_Get\n___elf_lazy_FT_Palette_Data_Get:\n\tadrp x16, ___elf_lazy_symbol_FT_Palette_Data_Get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Palette_Data_Get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Palette_Data_Get = { 0, "FT_Palette_Data_Get" };
__asm__(".text\n.align 2\n.globl _FT_Palette_Data_Get\n_FT_Palette_Data_Get:\n\tmflr r0\n\tbcl 20, 31, LFT_Palette_Data_Get$pb\nLFT_Palette_Data_Get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Palette_Data_Get-LFT_Palette_Data_Get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Palette_Data_Get-LFT_Palette_Data_Get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Palette_Data_Get() {
	__asm__(".symbol_resolver _FT_Palette_Data_Get");
#if defined(__arm64__)
	return __elf_lazy_FT_Palette_Data_Get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Palette_Data_Get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Palette_Select = { 0, "FT_Palette_Select" };
extern void __elf_lazy_FT_Palette_Select(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Palette_Select\n___elf_lazy_FT_Palette_Select:\n\tadrp x16, ___elf_lazy_symbol_FT_Palette_Select@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Palette_Select@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Palette_Select = { 0, "FT_Palette_Select" };
__asm__(".text\n.align 2\n.globl _FT_Palette_Select\n_FT_Palette_Select:\n\tmflr r0\n\tbcl 20, 31, LFT_Palette_Select$pb\nLFT_Palette_Select$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Palette_Select-LFT_Palette_Select$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Palette_Select-LFT_Palette_Select$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Palette_Select() {
	__asm__(".symbol_resolver _FT_Palette_Select");
#if defined(__arm64__)
	return __elf_lazy_FT_Palette_Select;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Palette_Select");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Palette_Set_Foreground_Color = { 0, "FT_Palette_Set_Foreground_Color" };
extern void __elf_lazy_FT_Palette_Set_Foreground_Color(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Palette_Set_Foreground_Color\n___elf_lazy_FT_Palette_Set_Foreground_Color:\n\tadrp x16, ___elf_lazy_symbol_FT_Palette_Set_Foreground_Color@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Palette_Set_Foreground_Color@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Palette_Set_Foreground_Color = { 0, "FT_Palette_Set_Foreground_Color" };
__asm__(".text\n.align 2\n.globl _FT_Palette_Set_Foreground_Color\n_FT_Palette_Set_Foreground_Color:\n\tmflr r0\n\tbcl 20, 31, LFT_Palette_Set_Foreground_Color$pb\nLFT_Palette_Set_Foreground_Color$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Palette_Set_Foreground_Color-LFT_Palette_Set_Foreground_Color$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Palette_Set_Foreground_Color-LFT_Palette_Set_Foreground_Color$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Palette_Set_Foreground_Color() {
	__asm__(".symbol_resolver _FT_Palette_Set_Foreground_Color");
#if defined(__arm64__)
	return __elf_lazy_FT_Palette_Set_Foreground_Color;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Palette_Set_Foreground_Color");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Property_Get = { 0, "FT_Property_Get" };
extern void __elf_lazy_FT_Property_Get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Property_Get\n___elf_lazy_FT_Property_Get:\n\tadrp x16, ___elf_lazy_symbol_FT_Property_Get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Property_Get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Property_Get = { 0, "FT_Property_Get" };
__asm__(".text\n.align 2\n.globl _FT_Property_Get\n_FT_Property_Get:\n\tmflr r0\n\tbcl 20, 31, LFT_Property_Get$pb\nLFT_Property_Get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Property_Get-LFT_Property_Get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Property_Get-LFT_Property_Get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Property_Get() {
	__asm__(".symbol_resolver _FT_Property_Get");
#if defined(__arm64__)
	return __elf_lazy_FT_Property_Get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Property_Get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Property_Set = { 0, "FT_Property_Set" };
extern void __elf_lazy_FT_Property_Set(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Property_Set\n___elf_lazy_FT_Property_Set:\n\tadrp x16, ___elf_lazy_symbol_FT_Property_Set@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Property_Set@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Property_Set = { 0, "FT_Property_Set" };
__asm__(".text\n.align 2\n.globl _FT_Property_Set\n_FT_Property_Set:\n\tmflr r0\n\tbcl 20, 31, LFT_Property_Set$pb\nLFT_Property_Set$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Property_Set-LFT_Property_Set$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Property_Set-LFT_Property_Set$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Property_Set() {
	__asm__(".symbol_resolver _FT_Property_Set");
#if defined(__arm64__)
	return __elf_lazy_FT_Property_Set;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Property_Set");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Reference_Face = { 0, "FT_Reference_Face" };
extern void __elf_lazy_FT_Reference_Face(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Reference_Face\n___elf_lazy_FT_Reference_Face:\n\tadrp x16, ___elf_lazy_symbol_FT_Reference_Face@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Reference_Face@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Reference_Face = { 0, "FT_Reference_Face" };
__asm__(".text\n.align 2\n.globl _FT_Reference_Face\n_FT_Reference_Face:\n\tmflr r0\n\tbcl 20, 31, LFT_Reference_Face$pb\nLFT_Reference_Face$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Reference_Face-LFT_Reference_Face$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Reference_Face-LFT_Reference_Face$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Reference_Face() {
	__asm__(".symbol_resolver _FT_Reference_Face");
#if defined(__arm64__)
	return __elf_lazy_FT_Reference_Face;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Reference_Face");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Reference_Library = { 0, "FT_Reference_Library" };
extern void __elf_lazy_FT_Reference_Library(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Reference_Library\n___elf_lazy_FT_Reference_Library:\n\tadrp x16, ___elf_lazy_symbol_FT_Reference_Library@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Reference_Library@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Reference_Library = { 0, "FT_Reference_Library" };
__asm__(".text\n.align 2\n.globl _FT_Reference_Library\n_FT_Reference_Library:\n\tmflr r0\n\tbcl 20, 31, LFT_Reference_Library$pb\nLFT_Reference_Library$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Reference_Library-LFT_Reference_Library$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Reference_Library-LFT_Reference_Library$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Reference_Library() {
	__asm__(".symbol_resolver _FT_Reference_Library");
#if defined(__arm64__)
	return __elf_lazy_FT_Reference_Library;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Reference_Library");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Remove_Module = { 0, "FT_Remove_Module" };
extern void __elf_lazy_FT_Remove_Module(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Remove_Module\n___elf_lazy_FT_Remove_Module:\n\tadrp x16, ___elf_lazy_symbol_FT_Remove_Module@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Remove_Module@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Remove_Module = { 0, "FT_Remove_Module" };
__asm__(".text\n.align 2\n.globl _FT_Remove_Module\n_FT_Remove_Module:\n\tmflr r0\n\tbcl 20, 31, LFT_Remove_Module$pb\nLFT_Remove_Module$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Remove_Module-LFT_Remove_Module$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Remove_Module-LFT_Remove_Module$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Remove_Module() {
	__asm__(".symbol_resolver _FT_Remove_Module");
#if defined(__arm64__)
	return __elf_lazy_FT_Remove_Module;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Remove_Module");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Render_Glyph = { 0, "FT_Render_Glyph" };
extern void __elf_lazy_FT_Render_Glyph(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Render_Glyph\n___elf_lazy_FT_Render_Glyph:\n\tadrp x16, ___elf_lazy_symbol_FT_Render_Glyph@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Render_Glyph@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Render_Glyph = { 0, "FT_Render_Glyph" };
__asm__(".text\n.align 2\n.globl _FT_Render_Glyph\n_FT_Render_Glyph:\n\tmflr r0\n\tbcl 20, 31, LFT_Render_Glyph$pb\nLFT_Render_Glyph$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Render_Glyph-LFT_Render_Glyph$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Render_Glyph-LFT_Render_Glyph$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Render_Glyph() {
	__asm__(".symbol_resolver _FT_Render_Glyph");
#if defined(__arm64__)
	return __elf_lazy_FT_Render_Glyph;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Render_Glyph");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Request_Size = { 0, "FT_Request_Size" };
extern void __elf_lazy_FT_Request_Size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Request_Size\n___elf_lazy_FT_Request_Size:\n\tadrp x16, ___elf_lazy_symbol_FT_Request_Size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Request_Size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Request_Size = { 0, "FT_Request_Size" };
__asm__(".text\n.align 2\n.globl _FT_Request_Size\n_FT_Request_Size:\n\tmflr r0\n\tbcl 20, 31, LFT_Request_Size$pb\nLFT_Request_Size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Request_Size-LFT_Request_Size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Request_Size-LFT_Request_Size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Request_Size() {
	__asm__(".symbol_resolver _FT_Request_Size");
#if defined(__arm64__)
	return __elf_lazy_FT_Request_Size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Request_Size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_RoundFix = { 0, "FT_RoundFix" };
extern void __elf_lazy_FT_RoundFix(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_RoundFix\n___elf_lazy_FT_RoundFix:\n\tadrp x16, ___elf_lazy_symbol_FT_RoundFix@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_RoundFix@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_RoundFix = { 0, "FT_RoundFix" };
__asm__(".text\n.align 2\n.globl _FT_RoundFix\n_FT_RoundFix:\n\tmflr r0\n\tbcl 20, 31, LFT_RoundFix$pb\nLFT_RoundFix$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_RoundFix-LFT_RoundFix$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_RoundFix-LFT_RoundFix$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_RoundFix() {
	__asm__(".symbol_resolver _FT_RoundFix");
#if defined(__arm64__)
	return __elf_lazy_FT_RoundFix;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_RoundFix");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Select_Charmap = { 0, "FT_Select_Charmap" };
extern void __elf_lazy_FT_Select_Charmap(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Select_Charmap\n___elf_lazy_FT_Select_Charmap:\n\tadrp x16, ___elf_lazy_symbol_FT_Select_Charmap@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Select_Charmap@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Select_Charmap = { 0, "FT_Select_Charmap" };
__asm__(".text\n.align 2\n.globl _FT_Select_Charmap\n_FT_Select_Charmap:\n\tmflr r0\n\tbcl 20, 31, LFT_Select_Charmap$pb\nLFT_Select_Charmap$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Select_Charmap-LFT_Select_Charmap$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Select_Charmap-LFT_Select_Charmap$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Select_Charmap() {
	__asm__(".symbol_resolver _FT_Select_Charmap");
#if defined(__arm64__)
	return __elf_lazy_FT_Select_Charmap;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Select_Charmap");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Select_Size = { 0, "FT_Select_Size" };
extern void __elf_lazy_FT_Select_Size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Select_Size\n___elf_lazy_FT_Select_Size:\n\tadrp x16, ___elf_lazy_symbol_FT_Select_Size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Select_Size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Select_Size = { 0, "FT_Select_Size" };
__asm__(".text\n.align 2\n.globl _FT_Select_Size\n_FT_Select_Size:\n\tmflr r0\n\tbcl 20, 31, LFT_Select_Size$pb\nLFT_Select_Size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Select_Size-LFT_Select_Size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Select_Size-LFT_Select_Size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Select_Size() {
	__asm__(".symbol_resolver _FT_Select_Size");
#if defined(__arm64__)
	return __elf_lazy_FT_Select_Size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Select_Size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Char_Size = { 0, "FT_Set_Char_Size" };
extern void __elf_lazy_FT_Set_Char_Size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Set_Char_Size\n___elf_lazy_FT_Set_Char_Size:\n\tadrp x16, ___elf_lazy_symbol_FT_Set_Char_Size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Set_Char_Size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Char_Size = { 0, "FT_Set_Char_Size" };
__asm__(".text\n.align 2\n.globl _FT_Set_Char_Size\n_FT_Set_Char_Size:\n\tmflr r0\n\tbcl 20, 31, LFT_Set_Char_Size$pb\nLFT_Set_Char_Size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Set_Char_Size-LFT_Set_Char_Size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Set_Char_Size-LFT_Set_Char_Size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Set_Char_Size() {
	__asm__(".symbol_resolver _FT_Set_Char_Size");
#if defined(__arm64__)
	return __elf_lazy_FT_Set_Char_Size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Set_Char_Size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Charmap = { 0, "FT_Set_Charmap" };
extern void __elf_lazy_FT_Set_Charmap(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Set_Charmap\n___elf_lazy_FT_Set_Charmap:\n\tadrp x16, ___elf_lazy_symbol_FT_Set_Charmap@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Set_Charmap@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Charmap = { 0, "FT_Set_Charmap" };
__asm__(".text\n.align 2\n.globl _FT_Set_Charmap\n_FT_Set_Charmap:\n\tmflr r0\n\tbcl 20, 31, LFT_Set_Charmap$pb\nLFT_Set_Charmap$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Set_Charmap-LFT_Set_Charmap$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Set_Charmap-LFT_Set_Charmap$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Set_Charmap() {
	__asm__(".symbol_resolver _FT_Set_Charmap");
#if defined(__arm64__)
	return __elf_lazy_FT_Set_Charmap;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Set_Charmap");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Debug_Hook = { 0, "FT_Set_Debug_Hook" };
extern void __elf_lazy_FT_Set_Debug_Hook(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Set_Debug_Hook\n___elf_lazy_FT_Set_Debug_Hook:\n\tadrp x16, ___elf_lazy_symbol_FT_Set_Debug_Hook@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Set_Debug_Hook@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Debug_Hook = { 0, "FT_Set_Debug_Hook" };
__asm__(".text\n.align 2\n.globl _FT_Set_Debug_Hook\n_FT_Set_Debug_Hook:\n\tmflr r0\n\tbcl 20, 31, LFT_Set_Debug_Hook$pb\nLFT_Set_Debug_Hook$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Set_Debug_Hook-LFT_Set_Debug_Hook$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Set_Debug_Hook-LFT_Set_Debug_Hook$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Set_Debug_Hook() {
	__asm__(".symbol_resolver _FT_Set_Debug_Hook");
#if defined(__arm64__)
	return __elf_lazy_FT_Set_Debug_Hook;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Set_Debug_Hook");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Default_Log_Handler = { 0, "FT_Set_Default_Log_Handler" };
extern void __elf_lazy_FT_Set_Default_Log_Handler(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Set_Default_Log_Handler\n___elf_lazy_FT_Set_Default_Log_Handler:\n\tadrp x16, ___elf_lazy_symbol_FT_Set_Default_Log_Handler@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Set_Default_Log_Handler@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Default_Log_Handler = { 0, "FT_Set_Default_Log_Handler" };
__asm__(".text\n.align 2\n.globl _FT_Set_Default_Log_Handler\n_FT_Set_Default_Log_Handler:\n\tmflr r0\n\tbcl 20, 31, LFT_Set_Default_Log_Handler$pb\nLFT_Set_Default_Log_Handler$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Set_Default_Log_Handler-LFT_Set_Default_Log_Handler$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Set_Default_Log_Handler-LFT_Set_Default_Log_Handler$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Set_Default_Log_Handler() {
	__asm__(".symbol_resolver _FT_Set_Default_Log_Handler");
#if defined(__arm64__)
	return __elf_lazy_FT_Set_Default_Log_Handler;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Set_Default_Log_Handler");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Default_Properties = { 0, "FT_Set_Default_Properties" };
extern void __elf_lazy_FT_Set_Default_Properties(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Set_Default_Properties\n___elf_lazy_FT_Set_Default_Properties:\n\tadrp x16, ___elf_lazy_symbol_FT_Set_Default_Properties@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Set_Default_Properties@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Default_Properties = { 0, "FT_Set_Default_Properties" };
__asm__(".text\n.align 2\n.globl _FT_Set_Default_Properties\n_FT_Set_Default_Properties:\n\tmflr r0\n\tbcl 20, 31, LFT_Set_Default_Properties$pb\nLFT_Set_Default_Properties$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Set_Default_Properties-LFT_Set_Default_Properties$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Set_Default_Properties-LFT_Set_Default_Properties$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Set_Default_Properties() {
	__asm__(".symbol_resolver _FT_Set_Default_Properties");
#if defined(__arm64__)
	return __elf_lazy_FT_Set_Default_Properties;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Set_Default_Properties");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Log_Handler = { 0, "FT_Set_Log_Handler" };
extern void __elf_lazy_FT_Set_Log_Handler(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Set_Log_Handler\n___elf_lazy_FT_Set_Log_Handler:\n\tadrp x16, ___elf_lazy_symbol_FT_Set_Log_Handler@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Set_Log_Handler@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Log_Handler = { 0, "FT_Set_Log_Handler" };
__asm__(".text\n.align 2\n.globl _FT_Set_Log_Handler\n_FT_Set_Log_Handler:\n\tmflr r0\n\tbcl 20, 31, LFT_Set_Log_Handler$pb\nLFT_Set_Log_Handler$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Set_Log_Handler-LFT_Set_Log_Handler$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Set_Log_Handler-LFT_Set_Log_Handler$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Set_Log_Handler() {
	__asm__(".symbol_resolver _FT_Set_Log_Handler");
#if defined(__arm64__)
	return __elf_lazy_FT_Set_Log_Handler;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Set_Log_Handler");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_MM_Blend_Coordinates = { 0, "FT_Set_MM_Blend_Coordinates" };
extern void __elf_lazy_FT_Set_MM_Blend_Coordinates(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Set_MM_Blend_Coordinates\n___elf_lazy_FT_Set_MM_Blend_Coordinates:\n\tadrp x16, ___elf_lazy_symbol_FT_Set_MM_Blend_Coordinates@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Set_MM_Blend_Coordinates@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_MM_Blend_Coordinates = { 0, "FT_Set_MM_Blend_Coordinates" };
__asm__(".text\n.align 2\n.globl _FT_Set_MM_Blend_Coordinates\n_FT_Set_MM_Blend_Coordinates:\n\tmflr r0\n\tbcl 20, 31, LFT_Set_MM_Blend_Coordinates$pb\nLFT_Set_MM_Blend_Coordinates$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Set_MM_Blend_Coordinates-LFT_Set_MM_Blend_Coordinates$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Set_MM_Blend_Coordinates-LFT_Set_MM_Blend_Coordinates$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Set_MM_Blend_Coordinates() {
	__asm__(".symbol_resolver _FT_Set_MM_Blend_Coordinates");
#if defined(__arm64__)
	return __elf_lazy_FT_Set_MM_Blend_Coordinates;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Set_MM_Blend_Coordinates");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_MM_Design_Coordinates = { 0, "FT_Set_MM_Design_Coordinates" };
extern void __elf_lazy_FT_Set_MM_Design_Coordinates(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Set_MM_Design_Coordinates\n___elf_lazy_FT_Set_MM_Design_Coordinates:\n\tadrp x16, ___elf_lazy_symbol_FT_Set_MM_Design_Coordinates@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Set_MM_Design_Coordinates@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_MM_Design_Coordinates = { 0, "FT_Set_MM_Design_Coordinates" };
__asm__(".text\n.align 2\n.globl _FT_Set_MM_Design_Coordinates\n_FT_Set_MM_Design_Coordinates:\n\tmflr r0\n\tbcl 20, 31, LFT_Set_MM_Design_Coordinates$pb\nLFT_Set_MM_Design_Coordinates$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Set_MM_Design_Coordinates-LFT_Set_MM_Design_Coordinates$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Set_MM_Design_Coordinates-LFT_Set_MM_Design_Coordinates$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Set_MM_Design_Coordinates() {
	__asm__(".symbol_resolver _FT_Set_MM_Design_Coordinates");
#if defined(__arm64__)
	return __elf_lazy_FT_Set_MM_Design_Coordinates;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Set_MM_Design_Coordinates");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_MM_WeightVector = { 0, "FT_Set_MM_WeightVector" };
extern void __elf_lazy_FT_Set_MM_WeightVector(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Set_MM_WeightVector\n___elf_lazy_FT_Set_MM_WeightVector:\n\tadrp x16, ___elf_lazy_symbol_FT_Set_MM_WeightVector@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Set_MM_WeightVector@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_MM_WeightVector = { 0, "FT_Set_MM_WeightVector" };
__asm__(".text\n.align 2\n.globl _FT_Set_MM_WeightVector\n_FT_Set_MM_WeightVector:\n\tmflr r0\n\tbcl 20, 31, LFT_Set_MM_WeightVector$pb\nLFT_Set_MM_WeightVector$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Set_MM_WeightVector-LFT_Set_MM_WeightVector$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Set_MM_WeightVector-LFT_Set_MM_WeightVector$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Set_MM_WeightVector() {
	__asm__(".symbol_resolver _FT_Set_MM_WeightVector");
#if defined(__arm64__)
	return __elf_lazy_FT_Set_MM_WeightVector;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Set_MM_WeightVector");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Named_Instance = { 0, "FT_Set_Named_Instance" };
extern void __elf_lazy_FT_Set_Named_Instance(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Set_Named_Instance\n___elf_lazy_FT_Set_Named_Instance:\n\tadrp x16, ___elf_lazy_symbol_FT_Set_Named_Instance@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Set_Named_Instance@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Named_Instance = { 0, "FT_Set_Named_Instance" };
__asm__(".text\n.align 2\n.globl _FT_Set_Named_Instance\n_FT_Set_Named_Instance:\n\tmflr r0\n\tbcl 20, 31, LFT_Set_Named_Instance$pb\nLFT_Set_Named_Instance$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Set_Named_Instance-LFT_Set_Named_Instance$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Set_Named_Instance-LFT_Set_Named_Instance$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Set_Named_Instance() {
	__asm__(".symbol_resolver _FT_Set_Named_Instance");
#if defined(__arm64__)
	return __elf_lazy_FT_Set_Named_Instance;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Set_Named_Instance");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Pixel_Sizes = { 0, "FT_Set_Pixel_Sizes" };
extern void __elf_lazy_FT_Set_Pixel_Sizes(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Set_Pixel_Sizes\n___elf_lazy_FT_Set_Pixel_Sizes:\n\tadrp x16, ___elf_lazy_symbol_FT_Set_Pixel_Sizes@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Set_Pixel_Sizes@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Pixel_Sizes = { 0, "FT_Set_Pixel_Sizes" };
__asm__(".text\n.align 2\n.globl _FT_Set_Pixel_Sizes\n_FT_Set_Pixel_Sizes:\n\tmflr r0\n\tbcl 20, 31, LFT_Set_Pixel_Sizes$pb\nLFT_Set_Pixel_Sizes$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Set_Pixel_Sizes-LFT_Set_Pixel_Sizes$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Set_Pixel_Sizes-LFT_Set_Pixel_Sizes$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Set_Pixel_Sizes() {
	__asm__(".symbol_resolver _FT_Set_Pixel_Sizes");
#if defined(__arm64__)
	return __elf_lazy_FT_Set_Pixel_Sizes;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Set_Pixel_Sizes");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Renderer = { 0, "FT_Set_Renderer" };
extern void __elf_lazy_FT_Set_Renderer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Set_Renderer\n___elf_lazy_FT_Set_Renderer:\n\tadrp x16, ___elf_lazy_symbol_FT_Set_Renderer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Set_Renderer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Renderer = { 0, "FT_Set_Renderer" };
__asm__(".text\n.align 2\n.globl _FT_Set_Renderer\n_FT_Set_Renderer:\n\tmflr r0\n\tbcl 20, 31, LFT_Set_Renderer$pb\nLFT_Set_Renderer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Set_Renderer-LFT_Set_Renderer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Set_Renderer-LFT_Set_Renderer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Set_Renderer() {
	__asm__(".symbol_resolver _FT_Set_Renderer");
#if defined(__arm64__)
	return __elf_lazy_FT_Set_Renderer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Set_Renderer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Transform = { 0, "FT_Set_Transform" };
extern void __elf_lazy_FT_Set_Transform(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Set_Transform\n___elf_lazy_FT_Set_Transform:\n\tadrp x16, ___elf_lazy_symbol_FT_Set_Transform@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Set_Transform@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Transform = { 0, "FT_Set_Transform" };
__asm__(".text\n.align 2\n.globl _FT_Set_Transform\n_FT_Set_Transform:\n\tmflr r0\n\tbcl 20, 31, LFT_Set_Transform$pb\nLFT_Set_Transform$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Set_Transform-LFT_Set_Transform$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Set_Transform-LFT_Set_Transform$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Set_Transform() {
	__asm__(".symbol_resolver _FT_Set_Transform");
#if defined(__arm64__)
	return __elf_lazy_FT_Set_Transform;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Set_Transform");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Var_Blend_Coordinates = { 0, "FT_Set_Var_Blend_Coordinates" };
extern void __elf_lazy_FT_Set_Var_Blend_Coordinates(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Set_Var_Blend_Coordinates\n___elf_lazy_FT_Set_Var_Blend_Coordinates:\n\tadrp x16, ___elf_lazy_symbol_FT_Set_Var_Blend_Coordinates@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Set_Var_Blend_Coordinates@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Var_Blend_Coordinates = { 0, "FT_Set_Var_Blend_Coordinates" };
__asm__(".text\n.align 2\n.globl _FT_Set_Var_Blend_Coordinates\n_FT_Set_Var_Blend_Coordinates:\n\tmflr r0\n\tbcl 20, 31, LFT_Set_Var_Blend_Coordinates$pb\nLFT_Set_Var_Blend_Coordinates$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Set_Var_Blend_Coordinates-LFT_Set_Var_Blend_Coordinates$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Set_Var_Blend_Coordinates-LFT_Set_Var_Blend_Coordinates$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Set_Var_Blend_Coordinates() {
	__asm__(".symbol_resolver _FT_Set_Var_Blend_Coordinates");
#if defined(__arm64__)
	return __elf_lazy_FT_Set_Var_Blend_Coordinates;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Set_Var_Blend_Coordinates");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Var_Design_Coordinates = { 0, "FT_Set_Var_Design_Coordinates" };
extern void __elf_lazy_FT_Set_Var_Design_Coordinates(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Set_Var_Design_Coordinates\n___elf_lazy_FT_Set_Var_Design_Coordinates:\n\tadrp x16, ___elf_lazy_symbol_FT_Set_Var_Design_Coordinates@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Set_Var_Design_Coordinates@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Set_Var_Design_Coordinates = { 0, "FT_Set_Var_Design_Coordinates" };
__asm__(".text\n.align 2\n.globl _FT_Set_Var_Design_Coordinates\n_FT_Set_Var_Design_Coordinates:\n\tmflr r0\n\tbcl 20, 31, LFT_Set_Var_Design_Coordinates$pb\nLFT_Set_Var_Design_Coordinates$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Set_Var_Design_Coordinates-LFT_Set_Var_Design_Coordinates$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Set_Var_Design_Coordinates-LFT_Set_Var_Design_Coordinates$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Set_Var_Design_Coordinates() {
	__asm__(".symbol_resolver _FT_Set_Var_Design_Coordinates");
#if defined(__arm64__)
	return __elf_lazy_FT_Set_Var_Design_Coordinates;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Set_Var_Design_Coordinates");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Sfnt_Table_Info = { 0, "FT_Sfnt_Table_Info" };
extern void __elf_lazy_FT_Sfnt_Table_Info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Sfnt_Table_Info\n___elf_lazy_FT_Sfnt_Table_Info:\n\tadrp x16, ___elf_lazy_symbol_FT_Sfnt_Table_Info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Sfnt_Table_Info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Sfnt_Table_Info = { 0, "FT_Sfnt_Table_Info" };
__asm__(".text\n.align 2\n.globl _FT_Sfnt_Table_Info\n_FT_Sfnt_Table_Info:\n\tmflr r0\n\tbcl 20, 31, LFT_Sfnt_Table_Info$pb\nLFT_Sfnt_Table_Info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Sfnt_Table_Info-LFT_Sfnt_Table_Info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Sfnt_Table_Info-LFT_Sfnt_Table_Info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Sfnt_Table_Info() {
	__asm__(".symbol_resolver _FT_Sfnt_Table_Info");
#if defined(__arm64__)
	return __elf_lazy_FT_Sfnt_Table_Info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Sfnt_Table_Info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Sin = { 0, "FT_Sin" };
extern void __elf_lazy_FT_Sin(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Sin\n___elf_lazy_FT_Sin:\n\tadrp x16, ___elf_lazy_symbol_FT_Sin@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Sin@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Sin = { 0, "FT_Sin" };
__asm__(".text\n.align 2\n.globl _FT_Sin\n_FT_Sin:\n\tmflr r0\n\tbcl 20, 31, LFT_Sin$pb\nLFT_Sin$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Sin-LFT_Sin$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Sin-LFT_Sin$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Sin() {
	__asm__(".symbol_resolver _FT_Sin");
#if defined(__arm64__)
	return __elf_lazy_FT_Sin;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Sin");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stream_OpenBzip2 = { 0, "FT_Stream_OpenBzip2" };
extern void __elf_lazy_FT_Stream_OpenBzip2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stream_OpenBzip2\n___elf_lazy_FT_Stream_OpenBzip2:\n\tadrp x16, ___elf_lazy_symbol_FT_Stream_OpenBzip2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stream_OpenBzip2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stream_OpenBzip2 = { 0, "FT_Stream_OpenBzip2" };
__asm__(".text\n.align 2\n.globl _FT_Stream_OpenBzip2\n_FT_Stream_OpenBzip2:\n\tmflr r0\n\tbcl 20, 31, LFT_Stream_OpenBzip2$pb\nLFT_Stream_OpenBzip2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stream_OpenBzip2-LFT_Stream_OpenBzip2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stream_OpenBzip2-LFT_Stream_OpenBzip2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stream_OpenBzip2() {
	__asm__(".symbol_resolver _FT_Stream_OpenBzip2");
#if defined(__arm64__)
	return __elf_lazy_FT_Stream_OpenBzip2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stream_OpenBzip2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stream_OpenGzip = { 0, "FT_Stream_OpenGzip" };
extern void __elf_lazy_FT_Stream_OpenGzip(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stream_OpenGzip\n___elf_lazy_FT_Stream_OpenGzip:\n\tadrp x16, ___elf_lazy_symbol_FT_Stream_OpenGzip@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stream_OpenGzip@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stream_OpenGzip = { 0, "FT_Stream_OpenGzip" };
__asm__(".text\n.align 2\n.globl _FT_Stream_OpenGzip\n_FT_Stream_OpenGzip:\n\tmflr r0\n\tbcl 20, 31, LFT_Stream_OpenGzip$pb\nLFT_Stream_OpenGzip$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stream_OpenGzip-LFT_Stream_OpenGzip$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stream_OpenGzip-LFT_Stream_OpenGzip$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stream_OpenGzip() {
	__asm__(".symbol_resolver _FT_Stream_OpenGzip");
#if defined(__arm64__)
	return __elf_lazy_FT_Stream_OpenGzip;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stream_OpenGzip");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stream_OpenLZW = { 0, "FT_Stream_OpenLZW" };
extern void __elf_lazy_FT_Stream_OpenLZW(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stream_OpenLZW\n___elf_lazy_FT_Stream_OpenLZW:\n\tadrp x16, ___elf_lazy_symbol_FT_Stream_OpenLZW@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stream_OpenLZW@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stream_OpenLZW = { 0, "FT_Stream_OpenLZW" };
__asm__(".text\n.align 2\n.globl _FT_Stream_OpenLZW\n_FT_Stream_OpenLZW:\n\tmflr r0\n\tbcl 20, 31, LFT_Stream_OpenLZW$pb\nLFT_Stream_OpenLZW$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stream_OpenLZW-LFT_Stream_OpenLZW$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stream_OpenLZW-LFT_Stream_OpenLZW$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stream_OpenLZW() {
	__asm__(".symbol_resolver _FT_Stream_OpenLZW");
#if defined(__arm64__)
	return __elf_lazy_FT_Stream_OpenLZW;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stream_OpenLZW");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_BeginSubPath = { 0, "FT_Stroker_BeginSubPath" };
extern void __elf_lazy_FT_Stroker_BeginSubPath(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stroker_BeginSubPath\n___elf_lazy_FT_Stroker_BeginSubPath:\n\tadrp x16, ___elf_lazy_symbol_FT_Stroker_BeginSubPath@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stroker_BeginSubPath@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_BeginSubPath = { 0, "FT_Stroker_BeginSubPath" };
__asm__(".text\n.align 2\n.globl _FT_Stroker_BeginSubPath\n_FT_Stroker_BeginSubPath:\n\tmflr r0\n\tbcl 20, 31, LFT_Stroker_BeginSubPath$pb\nLFT_Stroker_BeginSubPath$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stroker_BeginSubPath-LFT_Stroker_BeginSubPath$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stroker_BeginSubPath-LFT_Stroker_BeginSubPath$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stroker_BeginSubPath() {
	__asm__(".symbol_resolver _FT_Stroker_BeginSubPath");
#if defined(__arm64__)
	return __elf_lazy_FT_Stroker_BeginSubPath;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stroker_BeginSubPath");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_ConicTo = { 0, "FT_Stroker_ConicTo" };
extern void __elf_lazy_FT_Stroker_ConicTo(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stroker_ConicTo\n___elf_lazy_FT_Stroker_ConicTo:\n\tadrp x16, ___elf_lazy_symbol_FT_Stroker_ConicTo@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stroker_ConicTo@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_ConicTo = { 0, "FT_Stroker_ConicTo" };
__asm__(".text\n.align 2\n.globl _FT_Stroker_ConicTo\n_FT_Stroker_ConicTo:\n\tmflr r0\n\tbcl 20, 31, LFT_Stroker_ConicTo$pb\nLFT_Stroker_ConicTo$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stroker_ConicTo-LFT_Stroker_ConicTo$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stroker_ConicTo-LFT_Stroker_ConicTo$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stroker_ConicTo() {
	__asm__(".symbol_resolver _FT_Stroker_ConicTo");
#if defined(__arm64__)
	return __elf_lazy_FT_Stroker_ConicTo;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stroker_ConicTo");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_CubicTo = { 0, "FT_Stroker_CubicTo" };
extern void __elf_lazy_FT_Stroker_CubicTo(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stroker_CubicTo\n___elf_lazy_FT_Stroker_CubicTo:\n\tadrp x16, ___elf_lazy_symbol_FT_Stroker_CubicTo@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stroker_CubicTo@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_CubicTo = { 0, "FT_Stroker_CubicTo" };
__asm__(".text\n.align 2\n.globl _FT_Stroker_CubicTo\n_FT_Stroker_CubicTo:\n\tmflr r0\n\tbcl 20, 31, LFT_Stroker_CubicTo$pb\nLFT_Stroker_CubicTo$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stroker_CubicTo-LFT_Stroker_CubicTo$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stroker_CubicTo-LFT_Stroker_CubicTo$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stroker_CubicTo() {
	__asm__(".symbol_resolver _FT_Stroker_CubicTo");
#if defined(__arm64__)
	return __elf_lazy_FT_Stroker_CubicTo;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stroker_CubicTo");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_Done = { 0, "FT_Stroker_Done" };
extern void __elf_lazy_FT_Stroker_Done(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stroker_Done\n___elf_lazy_FT_Stroker_Done:\n\tadrp x16, ___elf_lazy_symbol_FT_Stroker_Done@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stroker_Done@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_Done = { 0, "FT_Stroker_Done" };
__asm__(".text\n.align 2\n.globl _FT_Stroker_Done\n_FT_Stroker_Done:\n\tmflr r0\n\tbcl 20, 31, LFT_Stroker_Done$pb\nLFT_Stroker_Done$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stroker_Done-LFT_Stroker_Done$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stroker_Done-LFT_Stroker_Done$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stroker_Done() {
	__asm__(".symbol_resolver _FT_Stroker_Done");
#if defined(__arm64__)
	return __elf_lazy_FT_Stroker_Done;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stroker_Done");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_EndSubPath = { 0, "FT_Stroker_EndSubPath" };
extern void __elf_lazy_FT_Stroker_EndSubPath(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stroker_EndSubPath\n___elf_lazy_FT_Stroker_EndSubPath:\n\tadrp x16, ___elf_lazy_symbol_FT_Stroker_EndSubPath@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stroker_EndSubPath@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_EndSubPath = { 0, "FT_Stroker_EndSubPath" };
__asm__(".text\n.align 2\n.globl _FT_Stroker_EndSubPath\n_FT_Stroker_EndSubPath:\n\tmflr r0\n\tbcl 20, 31, LFT_Stroker_EndSubPath$pb\nLFT_Stroker_EndSubPath$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stroker_EndSubPath-LFT_Stroker_EndSubPath$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stroker_EndSubPath-LFT_Stroker_EndSubPath$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stroker_EndSubPath() {
	__asm__(".symbol_resolver _FT_Stroker_EndSubPath");
#if defined(__arm64__)
	return __elf_lazy_FT_Stroker_EndSubPath;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stroker_EndSubPath");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_Export = { 0, "FT_Stroker_Export" };
extern void __elf_lazy_FT_Stroker_Export(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stroker_Export\n___elf_lazy_FT_Stroker_Export:\n\tadrp x16, ___elf_lazy_symbol_FT_Stroker_Export@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stroker_Export@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_Export = { 0, "FT_Stroker_Export" };
__asm__(".text\n.align 2\n.globl _FT_Stroker_Export\n_FT_Stroker_Export:\n\tmflr r0\n\tbcl 20, 31, LFT_Stroker_Export$pb\nLFT_Stroker_Export$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stroker_Export-LFT_Stroker_Export$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stroker_Export-LFT_Stroker_Export$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stroker_Export() {
	__asm__(".symbol_resolver _FT_Stroker_Export");
#if defined(__arm64__)
	return __elf_lazy_FT_Stroker_Export;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stroker_Export");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_ExportBorder = { 0, "FT_Stroker_ExportBorder" };
extern void __elf_lazy_FT_Stroker_ExportBorder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stroker_ExportBorder\n___elf_lazy_FT_Stroker_ExportBorder:\n\tadrp x16, ___elf_lazy_symbol_FT_Stroker_ExportBorder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stroker_ExportBorder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_ExportBorder = { 0, "FT_Stroker_ExportBorder" };
__asm__(".text\n.align 2\n.globl _FT_Stroker_ExportBorder\n_FT_Stroker_ExportBorder:\n\tmflr r0\n\tbcl 20, 31, LFT_Stroker_ExportBorder$pb\nLFT_Stroker_ExportBorder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stroker_ExportBorder-LFT_Stroker_ExportBorder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stroker_ExportBorder-LFT_Stroker_ExportBorder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stroker_ExportBorder() {
	__asm__(".symbol_resolver _FT_Stroker_ExportBorder");
#if defined(__arm64__)
	return __elf_lazy_FT_Stroker_ExportBorder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stroker_ExportBorder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_GetBorderCounts = { 0, "FT_Stroker_GetBorderCounts" };
extern void __elf_lazy_FT_Stroker_GetBorderCounts(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stroker_GetBorderCounts\n___elf_lazy_FT_Stroker_GetBorderCounts:\n\tadrp x16, ___elf_lazy_symbol_FT_Stroker_GetBorderCounts@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stroker_GetBorderCounts@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_GetBorderCounts = { 0, "FT_Stroker_GetBorderCounts" };
__asm__(".text\n.align 2\n.globl _FT_Stroker_GetBorderCounts\n_FT_Stroker_GetBorderCounts:\n\tmflr r0\n\tbcl 20, 31, LFT_Stroker_GetBorderCounts$pb\nLFT_Stroker_GetBorderCounts$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stroker_GetBorderCounts-LFT_Stroker_GetBorderCounts$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stroker_GetBorderCounts-LFT_Stroker_GetBorderCounts$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stroker_GetBorderCounts() {
	__asm__(".symbol_resolver _FT_Stroker_GetBorderCounts");
#if defined(__arm64__)
	return __elf_lazy_FT_Stroker_GetBorderCounts;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stroker_GetBorderCounts");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_GetCounts = { 0, "FT_Stroker_GetCounts" };
extern void __elf_lazy_FT_Stroker_GetCounts(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stroker_GetCounts\n___elf_lazy_FT_Stroker_GetCounts:\n\tadrp x16, ___elf_lazy_symbol_FT_Stroker_GetCounts@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stroker_GetCounts@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_GetCounts = { 0, "FT_Stroker_GetCounts" };
__asm__(".text\n.align 2\n.globl _FT_Stroker_GetCounts\n_FT_Stroker_GetCounts:\n\tmflr r0\n\tbcl 20, 31, LFT_Stroker_GetCounts$pb\nLFT_Stroker_GetCounts$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stroker_GetCounts-LFT_Stroker_GetCounts$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stroker_GetCounts-LFT_Stroker_GetCounts$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stroker_GetCounts() {
	__asm__(".symbol_resolver _FT_Stroker_GetCounts");
#if defined(__arm64__)
	return __elf_lazy_FT_Stroker_GetCounts;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stroker_GetCounts");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_LineTo = { 0, "FT_Stroker_LineTo" };
extern void __elf_lazy_FT_Stroker_LineTo(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stroker_LineTo\n___elf_lazy_FT_Stroker_LineTo:\n\tadrp x16, ___elf_lazy_symbol_FT_Stroker_LineTo@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stroker_LineTo@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_LineTo = { 0, "FT_Stroker_LineTo" };
__asm__(".text\n.align 2\n.globl _FT_Stroker_LineTo\n_FT_Stroker_LineTo:\n\tmflr r0\n\tbcl 20, 31, LFT_Stroker_LineTo$pb\nLFT_Stroker_LineTo$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stroker_LineTo-LFT_Stroker_LineTo$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stroker_LineTo-LFT_Stroker_LineTo$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stroker_LineTo() {
	__asm__(".symbol_resolver _FT_Stroker_LineTo");
#if defined(__arm64__)
	return __elf_lazy_FT_Stroker_LineTo;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stroker_LineTo");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_New = { 0, "FT_Stroker_New" };
extern void __elf_lazy_FT_Stroker_New(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stroker_New\n___elf_lazy_FT_Stroker_New:\n\tadrp x16, ___elf_lazy_symbol_FT_Stroker_New@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stroker_New@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_New = { 0, "FT_Stroker_New" };
__asm__(".text\n.align 2\n.globl _FT_Stroker_New\n_FT_Stroker_New:\n\tmflr r0\n\tbcl 20, 31, LFT_Stroker_New$pb\nLFT_Stroker_New$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stroker_New-LFT_Stroker_New$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stroker_New-LFT_Stroker_New$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stroker_New() {
	__asm__(".symbol_resolver _FT_Stroker_New");
#if defined(__arm64__)
	return __elf_lazy_FT_Stroker_New;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stroker_New");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_ParseOutline = { 0, "FT_Stroker_ParseOutline" };
extern void __elf_lazy_FT_Stroker_ParseOutline(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stroker_ParseOutline\n___elf_lazy_FT_Stroker_ParseOutline:\n\tadrp x16, ___elf_lazy_symbol_FT_Stroker_ParseOutline@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stroker_ParseOutline@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_ParseOutline = { 0, "FT_Stroker_ParseOutline" };
__asm__(".text\n.align 2\n.globl _FT_Stroker_ParseOutline\n_FT_Stroker_ParseOutline:\n\tmflr r0\n\tbcl 20, 31, LFT_Stroker_ParseOutline$pb\nLFT_Stroker_ParseOutline$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stroker_ParseOutline-LFT_Stroker_ParseOutline$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stroker_ParseOutline-LFT_Stroker_ParseOutline$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stroker_ParseOutline() {
	__asm__(".symbol_resolver _FT_Stroker_ParseOutline");
#if defined(__arm64__)
	return __elf_lazy_FT_Stroker_ParseOutline;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stroker_ParseOutline");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_Rewind = { 0, "FT_Stroker_Rewind" };
extern void __elf_lazy_FT_Stroker_Rewind(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stroker_Rewind\n___elf_lazy_FT_Stroker_Rewind:\n\tadrp x16, ___elf_lazy_symbol_FT_Stroker_Rewind@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stroker_Rewind@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_Rewind = { 0, "FT_Stroker_Rewind" };
__asm__(".text\n.align 2\n.globl _FT_Stroker_Rewind\n_FT_Stroker_Rewind:\n\tmflr r0\n\tbcl 20, 31, LFT_Stroker_Rewind$pb\nLFT_Stroker_Rewind$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stroker_Rewind-LFT_Stroker_Rewind$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stroker_Rewind-LFT_Stroker_Rewind$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stroker_Rewind() {
	__asm__(".symbol_resolver _FT_Stroker_Rewind");
#if defined(__arm64__)
	return __elf_lazy_FT_Stroker_Rewind;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stroker_Rewind");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_Set = { 0, "FT_Stroker_Set" };
extern void __elf_lazy_FT_Stroker_Set(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Stroker_Set\n___elf_lazy_FT_Stroker_Set:\n\tadrp x16, ___elf_lazy_symbol_FT_Stroker_Set@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Stroker_Set@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Stroker_Set = { 0, "FT_Stroker_Set" };
__asm__(".text\n.align 2\n.globl _FT_Stroker_Set\n_FT_Stroker_Set:\n\tmflr r0\n\tbcl 20, 31, LFT_Stroker_Set$pb\nLFT_Stroker_Set$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Stroker_Set-LFT_Stroker_Set$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Stroker_Set-LFT_Stroker_Set$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Stroker_Set() {
	__asm__(".symbol_resolver _FT_Stroker_Set");
#if defined(__arm64__)
	return __elf_lazy_FT_Stroker_Set;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Stroker_Set");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Tan = { 0, "FT_Tan" };
extern void __elf_lazy_FT_Tan(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Tan\n___elf_lazy_FT_Tan:\n\tadrp x16, ___elf_lazy_symbol_FT_Tan@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Tan@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Tan = { 0, "FT_Tan" };
__asm__(".text\n.align 2\n.globl _FT_Tan\n_FT_Tan:\n\tmflr r0\n\tbcl 20, 31, LFT_Tan$pb\nLFT_Tan$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Tan-LFT_Tan$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Tan-LFT_Tan$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Tan() {
	__asm__(".symbol_resolver _FT_Tan");
#if defined(__arm64__)
	return __elf_lazy_FT_Tan;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Tan");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Trace_Set_Default_Level = { 0, "FT_Trace_Set_Default_Level" };
extern void __elf_lazy_FT_Trace_Set_Default_Level(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Trace_Set_Default_Level\n___elf_lazy_FT_Trace_Set_Default_Level:\n\tadrp x16, ___elf_lazy_symbol_FT_Trace_Set_Default_Level@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Trace_Set_Default_Level@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Trace_Set_Default_Level = { 0, "FT_Trace_Set_Default_Level" };
__asm__(".text\n.align 2\n.globl _FT_Trace_Set_Default_Level\n_FT_Trace_Set_Default_Level:\n\tmflr r0\n\tbcl 20, 31, LFT_Trace_Set_Default_Level$pb\nLFT_Trace_Set_Default_Level$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Trace_Set_Default_Level-LFT_Trace_Set_Default_Level$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Trace_Set_Default_Level-LFT_Trace_Set_Default_Level$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Trace_Set_Default_Level() {
	__asm__(".symbol_resolver _FT_Trace_Set_Default_Level");
#if defined(__arm64__)
	return __elf_lazy_FT_Trace_Set_Default_Level;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Trace_Set_Default_Level");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Trace_Set_Level = { 0, "FT_Trace_Set_Level" };
extern void __elf_lazy_FT_Trace_Set_Level(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Trace_Set_Level\n___elf_lazy_FT_Trace_Set_Level:\n\tadrp x16, ___elf_lazy_symbol_FT_Trace_Set_Level@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Trace_Set_Level@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Trace_Set_Level = { 0, "FT_Trace_Set_Level" };
__asm__(".text\n.align 2\n.globl _FT_Trace_Set_Level\n_FT_Trace_Set_Level:\n\tmflr r0\n\tbcl 20, 31, LFT_Trace_Set_Level$pb\nLFT_Trace_Set_Level$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Trace_Set_Level-LFT_Trace_Set_Level$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Trace_Set_Level-LFT_Trace_Set_Level$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Trace_Set_Level() {
	__asm__(".symbol_resolver _FT_Trace_Set_Level");
#if defined(__arm64__)
	return __elf_lazy_FT_Trace_Set_Level;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Trace_Set_Level");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_TrueTypeGX_Free = { 0, "FT_TrueTypeGX_Free" };
extern void __elf_lazy_FT_TrueTypeGX_Free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_TrueTypeGX_Free\n___elf_lazy_FT_TrueTypeGX_Free:\n\tadrp x16, ___elf_lazy_symbol_FT_TrueTypeGX_Free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_TrueTypeGX_Free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_TrueTypeGX_Free = { 0, "FT_TrueTypeGX_Free" };
__asm__(".text\n.align 2\n.globl _FT_TrueTypeGX_Free\n_FT_TrueTypeGX_Free:\n\tmflr r0\n\tbcl 20, 31, LFT_TrueTypeGX_Free$pb\nLFT_TrueTypeGX_Free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_TrueTypeGX_Free-LFT_TrueTypeGX_Free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_TrueTypeGX_Free-LFT_TrueTypeGX_Free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_TrueTypeGX_Free() {
	__asm__(".symbol_resolver _FT_TrueTypeGX_Free");
#if defined(__arm64__)
	return __elf_lazy_FT_TrueTypeGX_Free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_TrueTypeGX_Free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_TrueTypeGX_Validate = { 0, "FT_TrueTypeGX_Validate" };
extern void __elf_lazy_FT_TrueTypeGX_Validate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_TrueTypeGX_Validate\n___elf_lazy_FT_TrueTypeGX_Validate:\n\tadrp x16, ___elf_lazy_symbol_FT_TrueTypeGX_Validate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_TrueTypeGX_Validate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_TrueTypeGX_Validate = { 0, "FT_TrueTypeGX_Validate" };
__asm__(".text\n.align 2\n.globl _FT_TrueTypeGX_Validate\n_FT_TrueTypeGX_Validate:\n\tmflr r0\n\tbcl 20, 31, LFT_TrueTypeGX_Validate$pb\nLFT_TrueTypeGX_Validate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_TrueTypeGX_Validate-LFT_TrueTypeGX_Validate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_TrueTypeGX_Validate-LFT_TrueTypeGX_Validate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_TrueTypeGX_Validate() {
	__asm__(".symbol_resolver _FT_TrueTypeGX_Validate");
#if defined(__arm64__)
	return __elf_lazy_FT_TrueTypeGX_Validate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_TrueTypeGX_Validate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Vector_From_Polar = { 0, "FT_Vector_From_Polar" };
extern void __elf_lazy_FT_Vector_From_Polar(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Vector_From_Polar\n___elf_lazy_FT_Vector_From_Polar:\n\tadrp x16, ___elf_lazy_symbol_FT_Vector_From_Polar@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Vector_From_Polar@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Vector_From_Polar = { 0, "FT_Vector_From_Polar" };
__asm__(".text\n.align 2\n.globl _FT_Vector_From_Polar\n_FT_Vector_From_Polar:\n\tmflr r0\n\tbcl 20, 31, LFT_Vector_From_Polar$pb\nLFT_Vector_From_Polar$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Vector_From_Polar-LFT_Vector_From_Polar$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Vector_From_Polar-LFT_Vector_From_Polar$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Vector_From_Polar() {
	__asm__(".symbol_resolver _FT_Vector_From_Polar");
#if defined(__arm64__)
	return __elf_lazy_FT_Vector_From_Polar;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Vector_From_Polar");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Vector_Length = { 0, "FT_Vector_Length" };
extern void __elf_lazy_FT_Vector_Length(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Vector_Length\n___elf_lazy_FT_Vector_Length:\n\tadrp x16, ___elf_lazy_symbol_FT_Vector_Length@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Vector_Length@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Vector_Length = { 0, "FT_Vector_Length" };
__asm__(".text\n.align 2\n.globl _FT_Vector_Length\n_FT_Vector_Length:\n\tmflr r0\n\tbcl 20, 31, LFT_Vector_Length$pb\nLFT_Vector_Length$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Vector_Length-LFT_Vector_Length$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Vector_Length-LFT_Vector_Length$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Vector_Length() {
	__asm__(".symbol_resolver _FT_Vector_Length");
#if defined(__arm64__)
	return __elf_lazy_FT_Vector_Length;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Vector_Length");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Vector_Polarize = { 0, "FT_Vector_Polarize" };
extern void __elf_lazy_FT_Vector_Polarize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Vector_Polarize\n___elf_lazy_FT_Vector_Polarize:\n\tadrp x16, ___elf_lazy_symbol_FT_Vector_Polarize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Vector_Polarize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Vector_Polarize = { 0, "FT_Vector_Polarize" };
__asm__(".text\n.align 2\n.globl _FT_Vector_Polarize\n_FT_Vector_Polarize:\n\tmflr r0\n\tbcl 20, 31, LFT_Vector_Polarize$pb\nLFT_Vector_Polarize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Vector_Polarize-LFT_Vector_Polarize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Vector_Polarize-LFT_Vector_Polarize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Vector_Polarize() {
	__asm__(".symbol_resolver _FT_Vector_Polarize");
#if defined(__arm64__)
	return __elf_lazy_FT_Vector_Polarize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Vector_Polarize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Vector_Rotate = { 0, "FT_Vector_Rotate" };
extern void __elf_lazy_FT_Vector_Rotate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Vector_Rotate\n___elf_lazy_FT_Vector_Rotate:\n\tadrp x16, ___elf_lazy_symbol_FT_Vector_Rotate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Vector_Rotate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Vector_Rotate = { 0, "FT_Vector_Rotate" };
__asm__(".text\n.align 2\n.globl _FT_Vector_Rotate\n_FT_Vector_Rotate:\n\tmflr r0\n\tbcl 20, 31, LFT_Vector_Rotate$pb\nLFT_Vector_Rotate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Vector_Rotate-LFT_Vector_Rotate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Vector_Rotate-LFT_Vector_Rotate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Vector_Rotate() {
	__asm__(".symbol_resolver _FT_Vector_Rotate");
#if defined(__arm64__)
	return __elf_lazy_FT_Vector_Rotate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Vector_Rotate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Vector_Transform = { 0, "FT_Vector_Transform" };
extern void __elf_lazy_FT_Vector_Transform(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Vector_Transform\n___elf_lazy_FT_Vector_Transform:\n\tadrp x16, ___elf_lazy_symbol_FT_Vector_Transform@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Vector_Transform@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Vector_Transform = { 0, "FT_Vector_Transform" };
__asm__(".text\n.align 2\n.globl _FT_Vector_Transform\n_FT_Vector_Transform:\n\tmflr r0\n\tbcl 20, 31, LFT_Vector_Transform$pb\nLFT_Vector_Transform$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Vector_Transform-LFT_Vector_Transform$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Vector_Transform-LFT_Vector_Transform$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Vector_Transform() {
	__asm__(".symbol_resolver _FT_Vector_Transform");
#if defined(__arm64__)
	return __elf_lazy_FT_Vector_Transform;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Vector_Transform");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Vector_Unit = { 0, "FT_Vector_Unit" };
extern void __elf_lazy_FT_Vector_Unit(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_FT_Vector_Unit\n___elf_lazy_FT_Vector_Unit:\n\tadrp x16, ___elf_lazy_symbol_FT_Vector_Unit@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_FT_Vector_Unit@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_FT_Vector_Unit = { 0, "FT_Vector_Unit" };
__asm__(".text\n.align 2\n.globl _FT_Vector_Unit\n_FT_Vector_Unit:\n\tmflr r0\n\tbcl 20, 31, LFT_Vector_Unit$pb\nLFT_Vector_Unit$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_FT_Vector_Unit-LFT_Vector_Unit$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_FT_Vector_Unit-LFT_Vector_Unit$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* FT_Vector_Unit() {
	__asm__(".symbol_resolver _FT_Vector_Unit");
#if defined(__arm64__)
	return __elf_lazy_FT_Vector_Unit;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "FT_Vector_Unit");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TT_New_Context = { 0, "TT_New_Context" };
extern void __elf_lazy_TT_New_Context(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TT_New_Context\n___elf_lazy_TT_New_Context:\n\tadrp x16, ___elf_lazy_symbol_TT_New_Context@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TT_New_Context@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TT_New_Context = { 0, "TT_New_Context" };
__asm__(".text\n.align 2\n.globl _TT_New_Context\n_TT_New_Context:\n\tmflr r0\n\tbcl 20, 31, LTT_New_Context$pb\nLTT_New_Context$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TT_New_Context-LTT_New_Context$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TT_New_Context-LTT_New_Context$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TT_New_Context() {
	__asm__(".symbol_resolver _TT_New_Context");
#if defined(__arm64__)
	return __elf_lazy_TT_New_Context;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TT_New_Context");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TT_RunIns = { 0, "TT_RunIns" };
extern void __elf_lazy_TT_RunIns(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_TT_RunIns\n___elf_lazy_TT_RunIns:\n\tadrp x16, ___elf_lazy_symbol_TT_RunIns@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_TT_RunIns@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_TT_RunIns = { 0, "TT_RunIns" };
__asm__(".text\n.align 2\n.globl _TT_RunIns\n_TT_RunIns:\n\tmflr r0\n\tbcl 20, 31, LTT_RunIns$pb\nLTT_RunIns$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_TT_RunIns-LTT_RunIns$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_TT_RunIns-LTT_RunIns$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* TT_RunIns() {
	__asm__(".symbol_resolver _TT_RunIns");
#if defined(__arm64__)
	return __elf_lazy_TT_RunIns;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "TT_RunIns");
}
#endif

asm(".section __TEXT,__elfname\n.private_extern ___elfname\n___elfname: .asciz \"libfreetype.so.6\"");
