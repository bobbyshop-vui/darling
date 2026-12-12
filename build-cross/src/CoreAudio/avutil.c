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

__attribute__((constructor)) static void initializer() {
	lib_handle = _elfcalls->dlopen(__elfname);
}

__attribute__((visibility("default"))) int darling_avutil_available(void) {
	return lib_handle != 0;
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
struct lazy_symbol __elf_lazy_symbol_av_add_i = { 0, "av_add_i" };
extern void __elf_lazy_av_add_i(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_add_i\n___elf_lazy_av_add_i:\n\tadrp x16, ___elf_lazy_symbol_av_add_i@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_add_i@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_add_i = { 0, "av_add_i" };
__asm__(".text\n.align 2\n.globl _av_add_i\n_av_add_i:\n\tmflr r0\n\tbcl 20, 31, Lav_add_i$pb\nLav_add_i$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_add_i-Lav_add_i$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_add_i-Lav_add_i$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_add_i() {
	__asm__(".symbol_resolver _av_add_i");
#if defined(__arm64__)
	return __elf_lazy_av_add_i;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_add_i");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_add_q = { 0, "av_add_q" };
extern void __elf_lazy_av_add_q(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_add_q\n___elf_lazy_av_add_q:\n\tadrp x16, ___elf_lazy_symbol_av_add_q@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_add_q@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_add_q = { 0, "av_add_q" };
__asm__(".text\n.align 2\n.globl _av_add_q\n_av_add_q:\n\tmflr r0\n\tbcl 20, 31, Lav_add_q$pb\nLav_add_q$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_add_q-Lav_add_q$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_add_q-Lav_add_q$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_add_q() {
	__asm__(".symbol_resolver _av_add_q");
#if defined(__arm64__)
	return __elf_lazy_av_add_q;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_add_q");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_add_stable = { 0, "av_add_stable" };
extern void __elf_lazy_av_add_stable(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_add_stable\n___elf_lazy_av_add_stable:\n\tadrp x16, ___elf_lazy_symbol_av_add_stable@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_add_stable@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_add_stable = { 0, "av_add_stable" };
__asm__(".text\n.align 2\n.globl _av_add_stable\n_av_add_stable:\n\tmflr r0\n\tbcl 20, 31, Lav_add_stable$pb\nLav_add_stable$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_add_stable-Lav_add_stable$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_add_stable-Lav_add_stable$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_add_stable() {
	__asm__(".symbol_resolver _av_add_stable");
#if defined(__arm64__)
	return __elf_lazy_av_add_stable;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_add_stable");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_adler32_update = { 0, "av_adler32_update" };
extern void __elf_lazy_av_adler32_update(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_adler32_update\n___elf_lazy_av_adler32_update:\n\tadrp x16, ___elf_lazy_symbol_av_adler32_update@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_adler32_update@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_adler32_update = { 0, "av_adler32_update" };
__asm__(".text\n.align 2\n.globl _av_adler32_update\n_av_adler32_update:\n\tmflr r0\n\tbcl 20, 31, Lav_adler32_update$pb\nLav_adler32_update$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_adler32_update-Lav_adler32_update$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_adler32_update-Lav_adler32_update$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_adler32_update() {
	__asm__(".symbol_resolver _av_adler32_update");
#if defined(__arm64__)
	return __elf_lazy_av_adler32_update;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_adler32_update");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_alloc = { 0, "av_aes_alloc" };
extern void __elf_lazy_av_aes_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_aes_alloc\n___elf_lazy_av_aes_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_aes_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_aes_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_alloc = { 0, "av_aes_alloc" };
__asm__(".text\n.align 2\n.globl _av_aes_alloc\n_av_aes_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_aes_alloc$pb\nLav_aes_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_aes_alloc-Lav_aes_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_aes_alloc-Lav_aes_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_aes_alloc() {
	__asm__(".symbol_resolver _av_aes_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_aes_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_aes_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_crypt = { 0, "av_aes_crypt" };
extern void __elf_lazy_av_aes_crypt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_aes_crypt\n___elf_lazy_av_aes_crypt:\n\tadrp x16, ___elf_lazy_symbol_av_aes_crypt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_aes_crypt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_crypt = { 0, "av_aes_crypt" };
__asm__(".text\n.align 2\n.globl _av_aes_crypt\n_av_aes_crypt:\n\tmflr r0\n\tbcl 20, 31, Lav_aes_crypt$pb\nLav_aes_crypt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_aes_crypt-Lav_aes_crypt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_aes_crypt-Lav_aes_crypt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_aes_crypt() {
	__asm__(".symbol_resolver _av_aes_crypt");
#if defined(__arm64__)
	return __elf_lazy_av_aes_crypt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_aes_crypt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_alloc = { 0, "av_aes_ctr_alloc" };
extern void __elf_lazy_av_aes_ctr_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_aes_ctr_alloc\n___elf_lazy_av_aes_ctr_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_aes_ctr_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_aes_ctr_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_alloc = { 0, "av_aes_ctr_alloc" };
__asm__(".text\n.align 2\n.globl _av_aes_ctr_alloc\n_av_aes_ctr_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_aes_ctr_alloc$pb\nLav_aes_ctr_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_aes_ctr_alloc-Lav_aes_ctr_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_aes_ctr_alloc-Lav_aes_ctr_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_aes_ctr_alloc() {
	__asm__(".symbol_resolver _av_aes_ctr_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_aes_ctr_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_aes_ctr_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_crypt = { 0, "av_aes_ctr_crypt" };
extern void __elf_lazy_av_aes_ctr_crypt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_aes_ctr_crypt\n___elf_lazy_av_aes_ctr_crypt:\n\tadrp x16, ___elf_lazy_symbol_av_aes_ctr_crypt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_aes_ctr_crypt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_crypt = { 0, "av_aes_ctr_crypt" };
__asm__(".text\n.align 2\n.globl _av_aes_ctr_crypt\n_av_aes_ctr_crypt:\n\tmflr r0\n\tbcl 20, 31, Lav_aes_ctr_crypt$pb\nLav_aes_ctr_crypt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_aes_ctr_crypt-Lav_aes_ctr_crypt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_aes_ctr_crypt-Lav_aes_ctr_crypt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_aes_ctr_crypt() {
	__asm__(".symbol_resolver _av_aes_ctr_crypt");
#if defined(__arm64__)
	return __elf_lazy_av_aes_ctr_crypt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_aes_ctr_crypt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_free = { 0, "av_aes_ctr_free" };
extern void __elf_lazy_av_aes_ctr_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_aes_ctr_free\n___elf_lazy_av_aes_ctr_free:\n\tadrp x16, ___elf_lazy_symbol_av_aes_ctr_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_aes_ctr_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_free = { 0, "av_aes_ctr_free" };
__asm__(".text\n.align 2\n.globl _av_aes_ctr_free\n_av_aes_ctr_free:\n\tmflr r0\n\tbcl 20, 31, Lav_aes_ctr_free$pb\nLav_aes_ctr_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_aes_ctr_free-Lav_aes_ctr_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_aes_ctr_free-Lav_aes_ctr_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_aes_ctr_free() {
	__asm__(".symbol_resolver _av_aes_ctr_free");
#if defined(__arm64__)
	return __elf_lazy_av_aes_ctr_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_aes_ctr_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_get_iv = { 0, "av_aes_ctr_get_iv" };
extern void __elf_lazy_av_aes_ctr_get_iv(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_aes_ctr_get_iv\n___elf_lazy_av_aes_ctr_get_iv:\n\tadrp x16, ___elf_lazy_symbol_av_aes_ctr_get_iv@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_aes_ctr_get_iv@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_get_iv = { 0, "av_aes_ctr_get_iv" };
__asm__(".text\n.align 2\n.globl _av_aes_ctr_get_iv\n_av_aes_ctr_get_iv:\n\tmflr r0\n\tbcl 20, 31, Lav_aes_ctr_get_iv$pb\nLav_aes_ctr_get_iv$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_aes_ctr_get_iv-Lav_aes_ctr_get_iv$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_aes_ctr_get_iv-Lav_aes_ctr_get_iv$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_aes_ctr_get_iv() {
	__asm__(".symbol_resolver _av_aes_ctr_get_iv");
#if defined(__arm64__)
	return __elf_lazy_av_aes_ctr_get_iv;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_aes_ctr_get_iv");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_increment_iv = { 0, "av_aes_ctr_increment_iv" };
extern void __elf_lazy_av_aes_ctr_increment_iv(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_aes_ctr_increment_iv\n___elf_lazy_av_aes_ctr_increment_iv:\n\tadrp x16, ___elf_lazy_symbol_av_aes_ctr_increment_iv@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_aes_ctr_increment_iv@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_increment_iv = { 0, "av_aes_ctr_increment_iv" };
__asm__(".text\n.align 2\n.globl _av_aes_ctr_increment_iv\n_av_aes_ctr_increment_iv:\n\tmflr r0\n\tbcl 20, 31, Lav_aes_ctr_increment_iv$pb\nLav_aes_ctr_increment_iv$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_aes_ctr_increment_iv-Lav_aes_ctr_increment_iv$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_aes_ctr_increment_iv-Lav_aes_ctr_increment_iv$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_aes_ctr_increment_iv() {
	__asm__(".symbol_resolver _av_aes_ctr_increment_iv");
#if defined(__arm64__)
	return __elf_lazy_av_aes_ctr_increment_iv;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_aes_ctr_increment_iv");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_init = { 0, "av_aes_ctr_init" };
extern void __elf_lazy_av_aes_ctr_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_aes_ctr_init\n___elf_lazy_av_aes_ctr_init:\n\tadrp x16, ___elf_lazy_symbol_av_aes_ctr_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_aes_ctr_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_init = { 0, "av_aes_ctr_init" };
__asm__(".text\n.align 2\n.globl _av_aes_ctr_init\n_av_aes_ctr_init:\n\tmflr r0\n\tbcl 20, 31, Lav_aes_ctr_init$pb\nLav_aes_ctr_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_aes_ctr_init-Lav_aes_ctr_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_aes_ctr_init-Lav_aes_ctr_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_aes_ctr_init() {
	__asm__(".symbol_resolver _av_aes_ctr_init");
#if defined(__arm64__)
	return __elf_lazy_av_aes_ctr_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_aes_ctr_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_set_full_iv = { 0, "av_aes_ctr_set_full_iv" };
extern void __elf_lazy_av_aes_ctr_set_full_iv(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_aes_ctr_set_full_iv\n___elf_lazy_av_aes_ctr_set_full_iv:\n\tadrp x16, ___elf_lazy_symbol_av_aes_ctr_set_full_iv@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_aes_ctr_set_full_iv@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_set_full_iv = { 0, "av_aes_ctr_set_full_iv" };
__asm__(".text\n.align 2\n.globl _av_aes_ctr_set_full_iv\n_av_aes_ctr_set_full_iv:\n\tmflr r0\n\tbcl 20, 31, Lav_aes_ctr_set_full_iv$pb\nLav_aes_ctr_set_full_iv$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_aes_ctr_set_full_iv-Lav_aes_ctr_set_full_iv$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_aes_ctr_set_full_iv-Lav_aes_ctr_set_full_iv$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_aes_ctr_set_full_iv() {
	__asm__(".symbol_resolver _av_aes_ctr_set_full_iv");
#if defined(__arm64__)
	return __elf_lazy_av_aes_ctr_set_full_iv;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_aes_ctr_set_full_iv");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_set_iv = { 0, "av_aes_ctr_set_iv" };
extern void __elf_lazy_av_aes_ctr_set_iv(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_aes_ctr_set_iv\n___elf_lazy_av_aes_ctr_set_iv:\n\tadrp x16, ___elf_lazy_symbol_av_aes_ctr_set_iv@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_aes_ctr_set_iv@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_set_iv = { 0, "av_aes_ctr_set_iv" };
__asm__(".text\n.align 2\n.globl _av_aes_ctr_set_iv\n_av_aes_ctr_set_iv:\n\tmflr r0\n\tbcl 20, 31, Lav_aes_ctr_set_iv$pb\nLav_aes_ctr_set_iv$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_aes_ctr_set_iv-Lav_aes_ctr_set_iv$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_aes_ctr_set_iv-Lav_aes_ctr_set_iv$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_aes_ctr_set_iv() {
	__asm__(".symbol_resolver _av_aes_ctr_set_iv");
#if defined(__arm64__)
	return __elf_lazy_av_aes_ctr_set_iv;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_aes_ctr_set_iv");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_set_random_iv = { 0, "av_aes_ctr_set_random_iv" };
extern void __elf_lazy_av_aes_ctr_set_random_iv(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_aes_ctr_set_random_iv\n___elf_lazy_av_aes_ctr_set_random_iv:\n\tadrp x16, ___elf_lazy_symbol_av_aes_ctr_set_random_iv@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_aes_ctr_set_random_iv@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_ctr_set_random_iv = { 0, "av_aes_ctr_set_random_iv" };
__asm__(".text\n.align 2\n.globl _av_aes_ctr_set_random_iv\n_av_aes_ctr_set_random_iv:\n\tmflr r0\n\tbcl 20, 31, Lav_aes_ctr_set_random_iv$pb\nLav_aes_ctr_set_random_iv$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_aes_ctr_set_random_iv-Lav_aes_ctr_set_random_iv$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_aes_ctr_set_random_iv-Lav_aes_ctr_set_random_iv$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_aes_ctr_set_random_iv() {
	__asm__(".symbol_resolver _av_aes_ctr_set_random_iv");
#if defined(__arm64__)
	return __elf_lazy_av_aes_ctr_set_random_iv;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_aes_ctr_set_random_iv");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_init = { 0, "av_aes_init" };
extern void __elf_lazy_av_aes_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_aes_init\n___elf_lazy_av_aes_init:\n\tadrp x16, ___elf_lazy_symbol_av_aes_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_aes_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_aes_init = { 0, "av_aes_init" };
__asm__(".text\n.align 2\n.globl _av_aes_init\n_av_aes_init:\n\tmflr r0\n\tbcl 20, 31, Lav_aes_init$pb\nLav_aes_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_aes_init-Lav_aes_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_aes_init-Lav_aes_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_aes_init() {
	__asm__(".symbol_resolver _av_aes_init");
#if defined(__arm64__)
	return __elf_lazy_av_aes_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_aes_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_alpha_mode_from_name = { 0, "av_alpha_mode_from_name" };
extern void __elf_lazy_av_alpha_mode_from_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_alpha_mode_from_name\n___elf_lazy_av_alpha_mode_from_name:\n\tadrp x16, ___elf_lazy_symbol_av_alpha_mode_from_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_alpha_mode_from_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_alpha_mode_from_name = { 0, "av_alpha_mode_from_name" };
__asm__(".text\n.align 2\n.globl _av_alpha_mode_from_name\n_av_alpha_mode_from_name:\n\tmflr r0\n\tbcl 20, 31, Lav_alpha_mode_from_name$pb\nLav_alpha_mode_from_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_alpha_mode_from_name-Lav_alpha_mode_from_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_alpha_mode_from_name-Lav_alpha_mode_from_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_alpha_mode_from_name() {
	__asm__(".symbol_resolver _av_alpha_mode_from_name");
#if defined(__arm64__)
	return __elf_lazy_av_alpha_mode_from_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_alpha_mode_from_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_alpha_mode_name = { 0, "av_alpha_mode_name" };
extern void __elf_lazy_av_alpha_mode_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_alpha_mode_name\n___elf_lazy_av_alpha_mode_name:\n\tadrp x16, ___elf_lazy_symbol_av_alpha_mode_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_alpha_mode_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_alpha_mode_name = { 0, "av_alpha_mode_name" };
__asm__(".text\n.align 2\n.globl _av_alpha_mode_name\n_av_alpha_mode_name:\n\tmflr r0\n\tbcl 20, 31, Lav_alpha_mode_name$pb\nLav_alpha_mode_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_alpha_mode_name-Lav_alpha_mode_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_alpha_mode_name-Lav_alpha_mode_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_alpha_mode_name() {
	__asm__(".symbol_resolver _av_alpha_mode_name");
#if defined(__arm64__)
	return __elf_lazy_av_alpha_mode_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_alpha_mode_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_ambient_viewing_environment_alloc = { 0, "av_ambient_viewing_environment_alloc" };
extern void __elf_lazy_av_ambient_viewing_environment_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_ambient_viewing_environment_alloc\n___elf_lazy_av_ambient_viewing_environment_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_ambient_viewing_environment_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_ambient_viewing_environment_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_ambient_viewing_environment_alloc = { 0, "av_ambient_viewing_environment_alloc" };
__asm__(".text\n.align 2\n.globl _av_ambient_viewing_environment_alloc\n_av_ambient_viewing_environment_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_ambient_viewing_environment_alloc$pb\nLav_ambient_viewing_environment_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_ambient_viewing_environment_alloc-Lav_ambient_viewing_environment_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_ambient_viewing_environment_alloc-Lav_ambient_viewing_environment_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_ambient_viewing_environment_alloc() {
	__asm__(".symbol_resolver _av_ambient_viewing_environment_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_ambient_viewing_environment_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_ambient_viewing_environment_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_ambient_viewing_environment_create_side_data = { 0, "av_ambient_viewing_environment_create_side_data" };
extern void __elf_lazy_av_ambient_viewing_environment_create_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_ambient_viewing_environment_create_side_data\n___elf_lazy_av_ambient_viewing_environment_create_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_ambient_viewing_environment_create_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_ambient_viewing_environment_create_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_ambient_viewing_environment_create_side_data = { 0, "av_ambient_viewing_environment_create_side_data" };
__asm__(".text\n.align 2\n.globl _av_ambient_viewing_environment_create_side_data\n_av_ambient_viewing_environment_create_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_ambient_viewing_environment_create_side_data$pb\nLav_ambient_viewing_environment_create_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_ambient_viewing_environment_create_side_data-Lav_ambient_viewing_environment_create_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_ambient_viewing_environment_create_side_data-Lav_ambient_viewing_environment_create_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_ambient_viewing_environment_create_side_data() {
	__asm__(".symbol_resolver _av_ambient_viewing_environment_create_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_ambient_viewing_environment_create_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_ambient_viewing_environment_create_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_amf_to_av_format = { 0, "av_amf_to_av_format" };
extern void __elf_lazy_av_amf_to_av_format(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_amf_to_av_format\n___elf_lazy_av_amf_to_av_format:\n\tadrp x16, ___elf_lazy_symbol_av_amf_to_av_format@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_amf_to_av_format@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_amf_to_av_format = { 0, "av_amf_to_av_format" };
__asm__(".text\n.align 2\n.globl _av_amf_to_av_format\n_av_amf_to_av_format:\n\tmflr r0\n\tbcl 20, 31, Lav_amf_to_av_format$pb\nLav_amf_to_av_format$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_amf_to_av_format-Lav_amf_to_av_format$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_amf_to_av_format-Lav_amf_to_av_format$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_amf_to_av_format() {
	__asm__(".symbol_resolver _av_amf_to_av_format");
#if defined(__arm64__)
	return __elf_lazy_av_amf_to_av_format;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_amf_to_av_format");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_append_path_component = { 0, "av_append_path_component" };
extern void __elf_lazy_av_append_path_component(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_append_path_component\n___elf_lazy_av_append_path_component:\n\tadrp x16, ___elf_lazy_symbol_av_append_path_component@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_append_path_component@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_append_path_component = { 0, "av_append_path_component" };
__asm__(".text\n.align 2\n.globl _av_append_path_component\n_av_append_path_component:\n\tmflr r0\n\tbcl 20, 31, Lav_append_path_component$pb\nLav_append_path_component$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_append_path_component-Lav_append_path_component$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_append_path_component-Lav_append_path_component$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_append_path_component() {
	__asm__(".symbol_resolver _av_append_path_component");
#if defined(__arm64__)
	return __elf_lazy_av_append_path_component;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_append_path_component");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_asprintf = { 0, "av_asprintf" };
extern void __elf_lazy_av_asprintf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_asprintf\n___elf_lazy_av_asprintf:\n\tadrp x16, ___elf_lazy_symbol_av_asprintf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_asprintf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_asprintf = { 0, "av_asprintf" };
__asm__(".text\n.align 2\n.globl _av_asprintf\n_av_asprintf:\n\tmflr r0\n\tbcl 20, 31, Lav_asprintf$pb\nLav_asprintf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_asprintf-Lav_asprintf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_asprintf-Lav_asprintf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_asprintf() {
	__asm__(".symbol_resolver _av_asprintf");
#if defined(__arm64__)
	return __elf_lazy_av_asprintf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_asprintf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_assert0_fpu = { 0, "av_assert0_fpu" };
extern void __elf_lazy_av_assert0_fpu(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_assert0_fpu\n___elf_lazy_av_assert0_fpu:\n\tadrp x16, ___elf_lazy_symbol_av_assert0_fpu@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_assert0_fpu@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_assert0_fpu = { 0, "av_assert0_fpu" };
__asm__(".text\n.align 2\n.globl _av_assert0_fpu\n_av_assert0_fpu:\n\tmflr r0\n\tbcl 20, 31, Lav_assert0_fpu$pb\nLav_assert0_fpu$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_assert0_fpu-Lav_assert0_fpu$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_assert0_fpu-Lav_assert0_fpu$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_assert0_fpu() {
	__asm__(".symbol_resolver _av_assert0_fpu");
#if defined(__arm64__)
	return __elf_lazy_av_assert0_fpu;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_assert0_fpu");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_alloc = { 0, "av_audio_fifo_alloc" };
extern void __elf_lazy_av_audio_fifo_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_audio_fifo_alloc\n___elf_lazy_av_audio_fifo_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_audio_fifo_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_audio_fifo_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_alloc = { 0, "av_audio_fifo_alloc" };
__asm__(".text\n.align 2\n.globl _av_audio_fifo_alloc\n_av_audio_fifo_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_audio_fifo_alloc$pb\nLav_audio_fifo_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_audio_fifo_alloc-Lav_audio_fifo_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_audio_fifo_alloc-Lav_audio_fifo_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_audio_fifo_alloc() {
	__asm__(".symbol_resolver _av_audio_fifo_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_audio_fifo_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_audio_fifo_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_drain = { 0, "av_audio_fifo_drain" };
extern void __elf_lazy_av_audio_fifo_drain(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_audio_fifo_drain\n___elf_lazy_av_audio_fifo_drain:\n\tadrp x16, ___elf_lazy_symbol_av_audio_fifo_drain@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_audio_fifo_drain@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_drain = { 0, "av_audio_fifo_drain" };
__asm__(".text\n.align 2\n.globl _av_audio_fifo_drain\n_av_audio_fifo_drain:\n\tmflr r0\n\tbcl 20, 31, Lav_audio_fifo_drain$pb\nLav_audio_fifo_drain$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_audio_fifo_drain-Lav_audio_fifo_drain$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_audio_fifo_drain-Lav_audio_fifo_drain$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_audio_fifo_drain() {
	__asm__(".symbol_resolver _av_audio_fifo_drain");
#if defined(__arm64__)
	return __elf_lazy_av_audio_fifo_drain;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_audio_fifo_drain");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_free = { 0, "av_audio_fifo_free" };
extern void __elf_lazy_av_audio_fifo_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_audio_fifo_free\n___elf_lazy_av_audio_fifo_free:\n\tadrp x16, ___elf_lazy_symbol_av_audio_fifo_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_audio_fifo_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_free = { 0, "av_audio_fifo_free" };
__asm__(".text\n.align 2\n.globl _av_audio_fifo_free\n_av_audio_fifo_free:\n\tmflr r0\n\tbcl 20, 31, Lav_audio_fifo_free$pb\nLav_audio_fifo_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_audio_fifo_free-Lav_audio_fifo_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_audio_fifo_free-Lav_audio_fifo_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_audio_fifo_free() {
	__asm__(".symbol_resolver _av_audio_fifo_free");
#if defined(__arm64__)
	return __elf_lazy_av_audio_fifo_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_audio_fifo_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_peek = { 0, "av_audio_fifo_peek" };
extern void __elf_lazy_av_audio_fifo_peek(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_audio_fifo_peek\n___elf_lazy_av_audio_fifo_peek:\n\tadrp x16, ___elf_lazy_symbol_av_audio_fifo_peek@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_audio_fifo_peek@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_peek = { 0, "av_audio_fifo_peek" };
__asm__(".text\n.align 2\n.globl _av_audio_fifo_peek\n_av_audio_fifo_peek:\n\tmflr r0\n\tbcl 20, 31, Lav_audio_fifo_peek$pb\nLav_audio_fifo_peek$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_audio_fifo_peek-Lav_audio_fifo_peek$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_audio_fifo_peek-Lav_audio_fifo_peek$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_audio_fifo_peek() {
	__asm__(".symbol_resolver _av_audio_fifo_peek");
#if defined(__arm64__)
	return __elf_lazy_av_audio_fifo_peek;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_audio_fifo_peek");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_peek_at = { 0, "av_audio_fifo_peek_at" };
extern void __elf_lazy_av_audio_fifo_peek_at(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_audio_fifo_peek_at\n___elf_lazy_av_audio_fifo_peek_at:\n\tadrp x16, ___elf_lazy_symbol_av_audio_fifo_peek_at@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_audio_fifo_peek_at@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_peek_at = { 0, "av_audio_fifo_peek_at" };
__asm__(".text\n.align 2\n.globl _av_audio_fifo_peek_at\n_av_audio_fifo_peek_at:\n\tmflr r0\n\tbcl 20, 31, Lav_audio_fifo_peek_at$pb\nLav_audio_fifo_peek_at$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_audio_fifo_peek_at-Lav_audio_fifo_peek_at$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_audio_fifo_peek_at-Lav_audio_fifo_peek_at$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_audio_fifo_peek_at() {
	__asm__(".symbol_resolver _av_audio_fifo_peek_at");
#if defined(__arm64__)
	return __elf_lazy_av_audio_fifo_peek_at;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_audio_fifo_peek_at");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_read = { 0, "av_audio_fifo_read" };
extern void __elf_lazy_av_audio_fifo_read(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_audio_fifo_read\n___elf_lazy_av_audio_fifo_read:\n\tadrp x16, ___elf_lazy_symbol_av_audio_fifo_read@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_audio_fifo_read@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_read = { 0, "av_audio_fifo_read" };
__asm__(".text\n.align 2\n.globl _av_audio_fifo_read\n_av_audio_fifo_read:\n\tmflr r0\n\tbcl 20, 31, Lav_audio_fifo_read$pb\nLav_audio_fifo_read$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_audio_fifo_read-Lav_audio_fifo_read$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_audio_fifo_read-Lav_audio_fifo_read$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_audio_fifo_read() {
	__asm__(".symbol_resolver _av_audio_fifo_read");
#if defined(__arm64__)
	return __elf_lazy_av_audio_fifo_read;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_audio_fifo_read");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_realloc = { 0, "av_audio_fifo_realloc" };
extern void __elf_lazy_av_audio_fifo_realloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_audio_fifo_realloc\n___elf_lazy_av_audio_fifo_realloc:\n\tadrp x16, ___elf_lazy_symbol_av_audio_fifo_realloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_audio_fifo_realloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_realloc = { 0, "av_audio_fifo_realloc" };
__asm__(".text\n.align 2\n.globl _av_audio_fifo_realloc\n_av_audio_fifo_realloc:\n\tmflr r0\n\tbcl 20, 31, Lav_audio_fifo_realloc$pb\nLav_audio_fifo_realloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_audio_fifo_realloc-Lav_audio_fifo_realloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_audio_fifo_realloc-Lav_audio_fifo_realloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_audio_fifo_realloc() {
	__asm__(".symbol_resolver _av_audio_fifo_realloc");
#if defined(__arm64__)
	return __elf_lazy_av_audio_fifo_realloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_audio_fifo_realloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_reset = { 0, "av_audio_fifo_reset" };
extern void __elf_lazy_av_audio_fifo_reset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_audio_fifo_reset\n___elf_lazy_av_audio_fifo_reset:\n\tadrp x16, ___elf_lazy_symbol_av_audio_fifo_reset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_audio_fifo_reset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_reset = { 0, "av_audio_fifo_reset" };
__asm__(".text\n.align 2\n.globl _av_audio_fifo_reset\n_av_audio_fifo_reset:\n\tmflr r0\n\tbcl 20, 31, Lav_audio_fifo_reset$pb\nLav_audio_fifo_reset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_audio_fifo_reset-Lav_audio_fifo_reset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_audio_fifo_reset-Lav_audio_fifo_reset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_audio_fifo_reset() {
	__asm__(".symbol_resolver _av_audio_fifo_reset");
#if defined(__arm64__)
	return __elf_lazy_av_audio_fifo_reset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_audio_fifo_reset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_size = { 0, "av_audio_fifo_size" };
extern void __elf_lazy_av_audio_fifo_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_audio_fifo_size\n___elf_lazy_av_audio_fifo_size:\n\tadrp x16, ___elf_lazy_symbol_av_audio_fifo_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_audio_fifo_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_size = { 0, "av_audio_fifo_size" };
__asm__(".text\n.align 2\n.globl _av_audio_fifo_size\n_av_audio_fifo_size:\n\tmflr r0\n\tbcl 20, 31, Lav_audio_fifo_size$pb\nLav_audio_fifo_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_audio_fifo_size-Lav_audio_fifo_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_audio_fifo_size-Lav_audio_fifo_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_audio_fifo_size() {
	__asm__(".symbol_resolver _av_audio_fifo_size");
#if defined(__arm64__)
	return __elf_lazy_av_audio_fifo_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_audio_fifo_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_space = { 0, "av_audio_fifo_space" };
extern void __elf_lazy_av_audio_fifo_space(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_audio_fifo_space\n___elf_lazy_av_audio_fifo_space:\n\tadrp x16, ___elf_lazy_symbol_av_audio_fifo_space@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_audio_fifo_space@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_space = { 0, "av_audio_fifo_space" };
__asm__(".text\n.align 2\n.globl _av_audio_fifo_space\n_av_audio_fifo_space:\n\tmflr r0\n\tbcl 20, 31, Lav_audio_fifo_space$pb\nLav_audio_fifo_space$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_audio_fifo_space-Lav_audio_fifo_space$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_audio_fifo_space-Lav_audio_fifo_space$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_audio_fifo_space() {
	__asm__(".symbol_resolver _av_audio_fifo_space");
#if defined(__arm64__)
	return __elf_lazy_av_audio_fifo_space;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_audio_fifo_space");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_write = { 0, "av_audio_fifo_write" };
extern void __elf_lazy_av_audio_fifo_write(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_audio_fifo_write\n___elf_lazy_av_audio_fifo_write:\n\tadrp x16, ___elf_lazy_symbol_av_audio_fifo_write@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_audio_fifo_write@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_audio_fifo_write = { 0, "av_audio_fifo_write" };
__asm__(".text\n.align 2\n.globl _av_audio_fifo_write\n_av_audio_fifo_write:\n\tmflr r0\n\tbcl 20, 31, Lav_audio_fifo_write$pb\nLav_audio_fifo_write$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_audio_fifo_write-Lav_audio_fifo_write$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_audio_fifo_write-Lav_audio_fifo_write$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_audio_fifo_write() {
	__asm__(".symbol_resolver _av_audio_fifo_write");
#if defined(__arm64__)
	return __elf_lazy_av_audio_fifo_write;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_audio_fifo_write");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_av_to_amf_format = { 0, "av_av_to_amf_format" };
extern void __elf_lazy_av_av_to_amf_format(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_av_to_amf_format\n___elf_lazy_av_av_to_amf_format:\n\tadrp x16, ___elf_lazy_symbol_av_av_to_amf_format@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_av_to_amf_format@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_av_to_amf_format = { 0, "av_av_to_amf_format" };
__asm__(".text\n.align 2\n.globl _av_av_to_amf_format\n_av_av_to_amf_format:\n\tmflr r0\n\tbcl 20, 31, Lav_av_to_amf_format$pb\nLav_av_to_amf_format$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_av_to_amf_format-Lav_av_to_amf_format$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_av_to_amf_format-Lav_av_to_amf_format$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_av_to_amf_format() {
	__asm__(".symbol_resolver _av_av_to_amf_format");
#if defined(__arm64__)
	return __elf_lazy_av_av_to_amf_format;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_av_to_amf_format");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_base64_decode = { 0, "av_base64_decode" };
extern void __elf_lazy_av_base64_decode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_base64_decode\n___elf_lazy_av_base64_decode:\n\tadrp x16, ___elf_lazy_symbol_av_base64_decode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_base64_decode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_base64_decode = { 0, "av_base64_decode" };
__asm__(".text\n.align 2\n.globl _av_base64_decode\n_av_base64_decode:\n\tmflr r0\n\tbcl 20, 31, Lav_base64_decode$pb\nLav_base64_decode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_base64_decode-Lav_base64_decode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_base64_decode-Lav_base64_decode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_base64_decode() {
	__asm__(".symbol_resolver _av_base64_decode");
#if defined(__arm64__)
	return __elf_lazy_av_base64_decode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_base64_decode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_base64_encode = { 0, "av_base64_encode" };
extern void __elf_lazy_av_base64_encode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_base64_encode\n___elf_lazy_av_base64_encode:\n\tadrp x16, ___elf_lazy_symbol_av_base64_encode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_base64_encode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_base64_encode = { 0, "av_base64_encode" };
__asm__(".text\n.align 2\n.globl _av_base64_encode\n_av_base64_encode:\n\tmflr r0\n\tbcl 20, 31, Lav_base64_encode$pb\nLav_base64_encode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_base64_encode-Lav_base64_encode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_base64_encode-Lav_base64_encode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_base64_encode() {
	__asm__(".symbol_resolver _av_base64_encode");
#if defined(__arm64__)
	return __elf_lazy_av_base64_encode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_base64_encode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_basename = { 0, "av_basename" };
extern void __elf_lazy_av_basename(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_basename\n___elf_lazy_av_basename:\n\tadrp x16, ___elf_lazy_symbol_av_basename@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_basename@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_basename = { 0, "av_basename" };
__asm__(".text\n.align 2\n.globl _av_basename\n_av_basename:\n\tmflr r0\n\tbcl 20, 31, Lav_basename$pb\nLav_basename$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_basename-Lav_basename$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_basename-Lav_basename$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_basename() {
	__asm__(".symbol_resolver _av_basename");
#if defined(__arm64__)
	return __elf_lazy_av_basename;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_basename");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bessel_i0 = { 0, "av_bessel_i0" };
extern void __elf_lazy_av_bessel_i0(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bessel_i0\n___elf_lazy_av_bessel_i0:\n\tadrp x16, ___elf_lazy_symbol_av_bessel_i0@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bessel_i0@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bessel_i0 = { 0, "av_bessel_i0" };
__asm__(".text\n.align 2\n.globl _av_bessel_i0\n_av_bessel_i0:\n\tmflr r0\n\tbcl 20, 31, Lav_bessel_i0$pb\nLav_bessel_i0$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bessel_i0-Lav_bessel_i0$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bessel_i0-Lav_bessel_i0$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bessel_i0() {
	__asm__(".symbol_resolver _av_bessel_i0");
#if defined(__arm64__)
	return __elf_lazy_av_bessel_i0;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bessel_i0");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_blowfish_alloc = { 0, "av_blowfish_alloc" };
extern void __elf_lazy_av_blowfish_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_blowfish_alloc\n___elf_lazy_av_blowfish_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_blowfish_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_blowfish_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_blowfish_alloc = { 0, "av_blowfish_alloc" };
__asm__(".text\n.align 2\n.globl _av_blowfish_alloc\n_av_blowfish_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_blowfish_alloc$pb\nLav_blowfish_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_blowfish_alloc-Lav_blowfish_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_blowfish_alloc-Lav_blowfish_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_blowfish_alloc() {
	__asm__(".symbol_resolver _av_blowfish_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_blowfish_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_blowfish_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_blowfish_crypt = { 0, "av_blowfish_crypt" };
extern void __elf_lazy_av_blowfish_crypt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_blowfish_crypt\n___elf_lazy_av_blowfish_crypt:\n\tadrp x16, ___elf_lazy_symbol_av_blowfish_crypt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_blowfish_crypt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_blowfish_crypt = { 0, "av_blowfish_crypt" };
__asm__(".text\n.align 2\n.globl _av_blowfish_crypt\n_av_blowfish_crypt:\n\tmflr r0\n\tbcl 20, 31, Lav_blowfish_crypt$pb\nLav_blowfish_crypt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_blowfish_crypt-Lav_blowfish_crypt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_blowfish_crypt-Lav_blowfish_crypt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_blowfish_crypt() {
	__asm__(".symbol_resolver _av_blowfish_crypt");
#if defined(__arm64__)
	return __elf_lazy_av_blowfish_crypt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_blowfish_crypt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_blowfish_crypt_ecb = { 0, "av_blowfish_crypt_ecb" };
extern void __elf_lazy_av_blowfish_crypt_ecb(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_blowfish_crypt_ecb\n___elf_lazy_av_blowfish_crypt_ecb:\n\tadrp x16, ___elf_lazy_symbol_av_blowfish_crypt_ecb@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_blowfish_crypt_ecb@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_blowfish_crypt_ecb = { 0, "av_blowfish_crypt_ecb" };
__asm__(".text\n.align 2\n.globl _av_blowfish_crypt_ecb\n_av_blowfish_crypt_ecb:\n\tmflr r0\n\tbcl 20, 31, Lav_blowfish_crypt_ecb$pb\nLav_blowfish_crypt_ecb$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_blowfish_crypt_ecb-Lav_blowfish_crypt_ecb$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_blowfish_crypt_ecb-Lav_blowfish_crypt_ecb$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_blowfish_crypt_ecb() {
	__asm__(".symbol_resolver _av_blowfish_crypt_ecb");
#if defined(__arm64__)
	return __elf_lazy_av_blowfish_crypt_ecb;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_blowfish_crypt_ecb");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_blowfish_init = { 0, "av_blowfish_init" };
extern void __elf_lazy_av_blowfish_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_blowfish_init\n___elf_lazy_av_blowfish_init:\n\tadrp x16, ___elf_lazy_symbol_av_blowfish_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_blowfish_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_blowfish_init = { 0, "av_blowfish_init" };
__asm__(".text\n.align 2\n.globl _av_blowfish_init\n_av_blowfish_init:\n\tmflr r0\n\tbcl 20, 31, Lav_blowfish_init$pb\nLav_blowfish_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_blowfish_init-Lav_blowfish_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_blowfish_init-Lav_blowfish_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_blowfish_init() {
	__asm__(".symbol_resolver _av_blowfish_init");
#if defined(__arm64__)
	return __elf_lazy_av_blowfish_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_blowfish_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bmg_get = { 0, "av_bmg_get" };
extern void __elf_lazy_av_bmg_get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bmg_get\n___elf_lazy_av_bmg_get:\n\tadrp x16, ___elf_lazy_symbol_av_bmg_get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bmg_get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bmg_get = { 0, "av_bmg_get" };
__asm__(".text\n.align 2\n.globl _av_bmg_get\n_av_bmg_get:\n\tmflr r0\n\tbcl 20, 31, Lav_bmg_get$pb\nLav_bmg_get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bmg_get-Lav_bmg_get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bmg_get-Lav_bmg_get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bmg_get() {
	__asm__(".symbol_resolver _av_bmg_get");
#if defined(__arm64__)
	return __elf_lazy_av_bmg_get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bmg_get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_append_data = { 0, "av_bprint_append_data" };
extern void __elf_lazy_av_bprint_append_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bprint_append_data\n___elf_lazy_av_bprint_append_data:\n\tadrp x16, ___elf_lazy_symbol_av_bprint_append_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bprint_append_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_append_data = { 0, "av_bprint_append_data" };
__asm__(".text\n.align 2\n.globl _av_bprint_append_data\n_av_bprint_append_data:\n\tmflr r0\n\tbcl 20, 31, Lav_bprint_append_data$pb\nLav_bprint_append_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bprint_append_data-Lav_bprint_append_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bprint_append_data-Lav_bprint_append_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bprint_append_data() {
	__asm__(".symbol_resolver _av_bprint_append_data");
#if defined(__arm64__)
	return __elf_lazy_av_bprint_append_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bprint_append_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_chars = { 0, "av_bprint_chars" };
extern void __elf_lazy_av_bprint_chars(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bprint_chars\n___elf_lazy_av_bprint_chars:\n\tadrp x16, ___elf_lazy_symbol_av_bprint_chars@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bprint_chars@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_chars = { 0, "av_bprint_chars" };
__asm__(".text\n.align 2\n.globl _av_bprint_chars\n_av_bprint_chars:\n\tmflr r0\n\tbcl 20, 31, Lav_bprint_chars$pb\nLav_bprint_chars$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bprint_chars-Lav_bprint_chars$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bprint_chars-Lav_bprint_chars$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bprint_chars() {
	__asm__(".symbol_resolver _av_bprint_chars");
#if defined(__arm64__)
	return __elf_lazy_av_bprint_chars;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bprint_chars");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_clear = { 0, "av_bprint_clear" };
extern void __elf_lazy_av_bprint_clear(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bprint_clear\n___elf_lazy_av_bprint_clear:\n\tadrp x16, ___elf_lazy_symbol_av_bprint_clear@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bprint_clear@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_clear = { 0, "av_bprint_clear" };
__asm__(".text\n.align 2\n.globl _av_bprint_clear\n_av_bprint_clear:\n\tmflr r0\n\tbcl 20, 31, Lav_bprint_clear$pb\nLav_bprint_clear$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bprint_clear-Lav_bprint_clear$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bprint_clear-Lav_bprint_clear$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bprint_clear() {
	__asm__(".symbol_resolver _av_bprint_clear");
#if defined(__arm64__)
	return __elf_lazy_av_bprint_clear;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bprint_clear");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_escape = { 0, "av_bprint_escape" };
extern void __elf_lazy_av_bprint_escape(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bprint_escape\n___elf_lazy_av_bprint_escape:\n\tadrp x16, ___elf_lazy_symbol_av_bprint_escape@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bprint_escape@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_escape = { 0, "av_bprint_escape" };
__asm__(".text\n.align 2\n.globl _av_bprint_escape\n_av_bprint_escape:\n\tmflr r0\n\tbcl 20, 31, Lav_bprint_escape$pb\nLav_bprint_escape$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bprint_escape-Lav_bprint_escape$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bprint_escape-Lav_bprint_escape$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bprint_escape() {
	__asm__(".symbol_resolver _av_bprint_escape");
#if defined(__arm64__)
	return __elf_lazy_av_bprint_escape;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bprint_escape");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_finalize = { 0, "av_bprint_finalize" };
extern void __elf_lazy_av_bprint_finalize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bprint_finalize\n___elf_lazy_av_bprint_finalize:\n\tadrp x16, ___elf_lazy_symbol_av_bprint_finalize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bprint_finalize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_finalize = { 0, "av_bprint_finalize" };
__asm__(".text\n.align 2\n.globl _av_bprint_finalize\n_av_bprint_finalize:\n\tmflr r0\n\tbcl 20, 31, Lav_bprint_finalize$pb\nLav_bprint_finalize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bprint_finalize-Lav_bprint_finalize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bprint_finalize-Lav_bprint_finalize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bprint_finalize() {
	__asm__(".symbol_resolver _av_bprint_finalize");
#if defined(__arm64__)
	return __elf_lazy_av_bprint_finalize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bprint_finalize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_get_buffer = { 0, "av_bprint_get_buffer" };
extern void __elf_lazy_av_bprint_get_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bprint_get_buffer\n___elf_lazy_av_bprint_get_buffer:\n\tadrp x16, ___elf_lazy_symbol_av_bprint_get_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bprint_get_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_get_buffer = { 0, "av_bprint_get_buffer" };
__asm__(".text\n.align 2\n.globl _av_bprint_get_buffer\n_av_bprint_get_buffer:\n\tmflr r0\n\tbcl 20, 31, Lav_bprint_get_buffer$pb\nLav_bprint_get_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bprint_get_buffer-Lav_bprint_get_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bprint_get_buffer-Lav_bprint_get_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bprint_get_buffer() {
	__asm__(".symbol_resolver _av_bprint_get_buffer");
#if defined(__arm64__)
	return __elf_lazy_av_bprint_get_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bprint_get_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_init = { 0, "av_bprint_init" };
extern void __elf_lazy_av_bprint_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bprint_init\n___elf_lazy_av_bprint_init:\n\tadrp x16, ___elf_lazy_symbol_av_bprint_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bprint_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_init = { 0, "av_bprint_init" };
__asm__(".text\n.align 2\n.globl _av_bprint_init\n_av_bprint_init:\n\tmflr r0\n\tbcl 20, 31, Lav_bprint_init$pb\nLav_bprint_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bprint_init-Lav_bprint_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bprint_init-Lav_bprint_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bprint_init() {
	__asm__(".symbol_resolver _av_bprint_init");
#if defined(__arm64__)
	return __elf_lazy_av_bprint_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bprint_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_init_for_buffer = { 0, "av_bprint_init_for_buffer" };
extern void __elf_lazy_av_bprint_init_for_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bprint_init_for_buffer\n___elf_lazy_av_bprint_init_for_buffer:\n\tadrp x16, ___elf_lazy_symbol_av_bprint_init_for_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bprint_init_for_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_init_for_buffer = { 0, "av_bprint_init_for_buffer" };
__asm__(".text\n.align 2\n.globl _av_bprint_init_for_buffer\n_av_bprint_init_for_buffer:\n\tmflr r0\n\tbcl 20, 31, Lav_bprint_init_for_buffer$pb\nLav_bprint_init_for_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bprint_init_for_buffer-Lav_bprint_init_for_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bprint_init_for_buffer-Lav_bprint_init_for_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bprint_init_for_buffer() {
	__asm__(".symbol_resolver _av_bprint_init_for_buffer");
#if defined(__arm64__)
	return __elf_lazy_av_bprint_init_for_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bprint_init_for_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_strftime = { 0, "av_bprint_strftime" };
extern void __elf_lazy_av_bprint_strftime(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bprint_strftime\n___elf_lazy_av_bprint_strftime:\n\tadrp x16, ___elf_lazy_symbol_av_bprint_strftime@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bprint_strftime@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprint_strftime = { 0, "av_bprint_strftime" };
__asm__(".text\n.align 2\n.globl _av_bprint_strftime\n_av_bprint_strftime:\n\tmflr r0\n\tbcl 20, 31, Lav_bprint_strftime$pb\nLav_bprint_strftime$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bprint_strftime-Lav_bprint_strftime$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bprint_strftime-Lav_bprint_strftime$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bprint_strftime() {
	__asm__(".symbol_resolver _av_bprint_strftime");
#if defined(__arm64__)
	return __elf_lazy_av_bprint_strftime;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bprint_strftime");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprintf = { 0, "av_bprintf" };
extern void __elf_lazy_av_bprintf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bprintf\n___elf_lazy_av_bprintf:\n\tadrp x16, ___elf_lazy_symbol_av_bprintf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bprintf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bprintf = { 0, "av_bprintf" };
__asm__(".text\n.align 2\n.globl _av_bprintf\n_av_bprintf:\n\tmflr r0\n\tbcl 20, 31, Lav_bprintf$pb\nLav_bprintf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bprintf-Lav_bprintf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bprintf-Lav_bprintf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bprintf() {
	__asm__(".symbol_resolver _av_bprintf");
#if defined(__arm64__)
	return __elf_lazy_av_bprintf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bprintf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_alloc = { 0, "av_buffer_alloc" };
extern void __elf_lazy_av_buffer_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_alloc\n___elf_lazy_av_buffer_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_alloc = { 0, "av_buffer_alloc" };
__asm__(".text\n.align 2\n.globl _av_buffer_alloc\n_av_buffer_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_alloc$pb\nLav_buffer_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_alloc-Lav_buffer_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_alloc-Lav_buffer_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_alloc() {
	__asm__(".symbol_resolver _av_buffer_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_allocz = { 0, "av_buffer_allocz" };
extern void __elf_lazy_av_buffer_allocz(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_allocz\n___elf_lazy_av_buffer_allocz:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_allocz@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_allocz@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_allocz = { 0, "av_buffer_allocz" };
__asm__(".text\n.align 2\n.globl _av_buffer_allocz\n_av_buffer_allocz:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_allocz$pb\nLav_buffer_allocz$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_allocz-Lav_buffer_allocz$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_allocz-Lav_buffer_allocz$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_allocz() {
	__asm__(".symbol_resolver _av_buffer_allocz");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_allocz;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_allocz");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_create = { 0, "av_buffer_create" };
extern void __elf_lazy_av_buffer_create(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_create\n___elf_lazy_av_buffer_create:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_create@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_create@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_create = { 0, "av_buffer_create" };
__asm__(".text\n.align 2\n.globl _av_buffer_create\n_av_buffer_create:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_create$pb\nLav_buffer_create$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_create-Lav_buffer_create$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_create-Lav_buffer_create$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_create() {
	__asm__(".symbol_resolver _av_buffer_create");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_create;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_create");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_default_free = { 0, "av_buffer_default_free" };
extern void __elf_lazy_av_buffer_default_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_default_free\n___elf_lazy_av_buffer_default_free:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_default_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_default_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_default_free = { 0, "av_buffer_default_free" };
__asm__(".text\n.align 2\n.globl _av_buffer_default_free\n_av_buffer_default_free:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_default_free$pb\nLav_buffer_default_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_default_free-Lav_buffer_default_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_default_free-Lav_buffer_default_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_default_free() {
	__asm__(".symbol_resolver _av_buffer_default_free");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_default_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_default_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_get_opaque = { 0, "av_buffer_get_opaque" };
extern void __elf_lazy_av_buffer_get_opaque(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_get_opaque\n___elf_lazy_av_buffer_get_opaque:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_get_opaque@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_get_opaque@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_get_opaque = { 0, "av_buffer_get_opaque" };
__asm__(".text\n.align 2\n.globl _av_buffer_get_opaque\n_av_buffer_get_opaque:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_get_opaque$pb\nLav_buffer_get_opaque$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_get_opaque-Lav_buffer_get_opaque$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_get_opaque-Lav_buffer_get_opaque$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_get_opaque() {
	__asm__(".symbol_resolver _av_buffer_get_opaque");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_get_opaque;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_get_opaque");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_get_ref_count = { 0, "av_buffer_get_ref_count" };
extern void __elf_lazy_av_buffer_get_ref_count(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_get_ref_count\n___elf_lazy_av_buffer_get_ref_count:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_get_ref_count@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_get_ref_count@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_get_ref_count = { 0, "av_buffer_get_ref_count" };
__asm__(".text\n.align 2\n.globl _av_buffer_get_ref_count\n_av_buffer_get_ref_count:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_get_ref_count$pb\nLav_buffer_get_ref_count$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_get_ref_count-Lav_buffer_get_ref_count$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_get_ref_count-Lav_buffer_get_ref_count$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_get_ref_count() {
	__asm__(".symbol_resolver _av_buffer_get_ref_count");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_get_ref_count;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_get_ref_count");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_is_writable = { 0, "av_buffer_is_writable" };
extern void __elf_lazy_av_buffer_is_writable(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_is_writable\n___elf_lazy_av_buffer_is_writable:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_is_writable@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_is_writable@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_is_writable = { 0, "av_buffer_is_writable" };
__asm__(".text\n.align 2\n.globl _av_buffer_is_writable\n_av_buffer_is_writable:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_is_writable$pb\nLav_buffer_is_writable$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_is_writable-Lav_buffer_is_writable$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_is_writable-Lav_buffer_is_writable$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_is_writable() {
	__asm__(".symbol_resolver _av_buffer_is_writable");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_is_writable;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_is_writable");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_make_writable = { 0, "av_buffer_make_writable" };
extern void __elf_lazy_av_buffer_make_writable(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_make_writable\n___elf_lazy_av_buffer_make_writable:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_make_writable@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_make_writable@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_make_writable = { 0, "av_buffer_make_writable" };
__asm__(".text\n.align 2\n.globl _av_buffer_make_writable\n_av_buffer_make_writable:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_make_writable$pb\nLav_buffer_make_writable$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_make_writable-Lav_buffer_make_writable$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_make_writable-Lav_buffer_make_writable$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_make_writable() {
	__asm__(".symbol_resolver _av_buffer_make_writable");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_make_writable;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_make_writable");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_pool_buffer_get_opaque = { 0, "av_buffer_pool_buffer_get_opaque" };
extern void __elf_lazy_av_buffer_pool_buffer_get_opaque(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_pool_buffer_get_opaque\n___elf_lazy_av_buffer_pool_buffer_get_opaque:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_pool_buffer_get_opaque@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_pool_buffer_get_opaque@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_pool_buffer_get_opaque = { 0, "av_buffer_pool_buffer_get_opaque" };
__asm__(".text\n.align 2\n.globl _av_buffer_pool_buffer_get_opaque\n_av_buffer_pool_buffer_get_opaque:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_pool_buffer_get_opaque$pb\nLav_buffer_pool_buffer_get_opaque$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_pool_buffer_get_opaque-Lav_buffer_pool_buffer_get_opaque$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_pool_buffer_get_opaque-Lav_buffer_pool_buffer_get_opaque$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_pool_buffer_get_opaque() {
	__asm__(".symbol_resolver _av_buffer_pool_buffer_get_opaque");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_pool_buffer_get_opaque;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_pool_buffer_get_opaque");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_pool_get = { 0, "av_buffer_pool_get" };
extern void __elf_lazy_av_buffer_pool_get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_pool_get\n___elf_lazy_av_buffer_pool_get:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_pool_get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_pool_get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_pool_get = { 0, "av_buffer_pool_get" };
__asm__(".text\n.align 2\n.globl _av_buffer_pool_get\n_av_buffer_pool_get:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_pool_get$pb\nLav_buffer_pool_get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_pool_get-Lav_buffer_pool_get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_pool_get-Lav_buffer_pool_get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_pool_get() {
	__asm__(".symbol_resolver _av_buffer_pool_get");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_pool_get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_pool_get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_pool_init = { 0, "av_buffer_pool_init" };
extern void __elf_lazy_av_buffer_pool_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_pool_init\n___elf_lazy_av_buffer_pool_init:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_pool_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_pool_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_pool_init = { 0, "av_buffer_pool_init" };
__asm__(".text\n.align 2\n.globl _av_buffer_pool_init\n_av_buffer_pool_init:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_pool_init$pb\nLav_buffer_pool_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_pool_init-Lav_buffer_pool_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_pool_init-Lav_buffer_pool_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_pool_init() {
	__asm__(".symbol_resolver _av_buffer_pool_init");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_pool_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_pool_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_pool_init2 = { 0, "av_buffer_pool_init2" };
extern void __elf_lazy_av_buffer_pool_init2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_pool_init2\n___elf_lazy_av_buffer_pool_init2:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_pool_init2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_pool_init2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_pool_init2 = { 0, "av_buffer_pool_init2" };
__asm__(".text\n.align 2\n.globl _av_buffer_pool_init2\n_av_buffer_pool_init2:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_pool_init2$pb\nLav_buffer_pool_init2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_pool_init2-Lav_buffer_pool_init2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_pool_init2-Lav_buffer_pool_init2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_pool_init2() {
	__asm__(".symbol_resolver _av_buffer_pool_init2");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_pool_init2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_pool_init2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_pool_uninit = { 0, "av_buffer_pool_uninit" };
extern void __elf_lazy_av_buffer_pool_uninit(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_pool_uninit\n___elf_lazy_av_buffer_pool_uninit:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_pool_uninit@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_pool_uninit@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_pool_uninit = { 0, "av_buffer_pool_uninit" };
__asm__(".text\n.align 2\n.globl _av_buffer_pool_uninit\n_av_buffer_pool_uninit:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_pool_uninit$pb\nLav_buffer_pool_uninit$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_pool_uninit-Lav_buffer_pool_uninit$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_pool_uninit-Lav_buffer_pool_uninit$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_pool_uninit() {
	__asm__(".symbol_resolver _av_buffer_pool_uninit");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_pool_uninit;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_pool_uninit");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_realloc = { 0, "av_buffer_realloc" };
extern void __elf_lazy_av_buffer_realloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_realloc\n___elf_lazy_av_buffer_realloc:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_realloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_realloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_realloc = { 0, "av_buffer_realloc" };
__asm__(".text\n.align 2\n.globl _av_buffer_realloc\n_av_buffer_realloc:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_realloc$pb\nLav_buffer_realloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_realloc-Lav_buffer_realloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_realloc-Lav_buffer_realloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_realloc() {
	__asm__(".symbol_resolver _av_buffer_realloc");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_realloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_realloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_ref = { 0, "av_buffer_ref" };
extern void __elf_lazy_av_buffer_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_ref\n___elf_lazy_av_buffer_ref:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_ref = { 0, "av_buffer_ref" };
__asm__(".text\n.align 2\n.globl _av_buffer_ref\n_av_buffer_ref:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_ref$pb\nLav_buffer_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_ref-Lav_buffer_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_ref-Lav_buffer_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_ref() {
	__asm__(".symbol_resolver _av_buffer_ref");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_replace = { 0, "av_buffer_replace" };
extern void __elf_lazy_av_buffer_replace(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_replace\n___elf_lazy_av_buffer_replace:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_replace@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_replace@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_replace = { 0, "av_buffer_replace" };
__asm__(".text\n.align 2\n.globl _av_buffer_replace\n_av_buffer_replace:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_replace$pb\nLav_buffer_replace$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_replace-Lav_buffer_replace$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_replace-Lav_buffer_replace$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_replace() {
	__asm__(".symbol_resolver _av_buffer_replace");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_replace;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_replace");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_unref = { 0, "av_buffer_unref" };
extern void __elf_lazy_av_buffer_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_buffer_unref\n___elf_lazy_av_buffer_unref:\n\tadrp x16, ___elf_lazy_symbol_av_buffer_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_buffer_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_buffer_unref = { 0, "av_buffer_unref" };
__asm__(".text\n.align 2\n.globl _av_buffer_unref\n_av_buffer_unref:\n\tmflr r0\n\tbcl 20, 31, Lav_buffer_unref$pb\nLav_buffer_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_buffer_unref-Lav_buffer_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_buffer_unref-Lav_buffer_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_buffer_unref() {
	__asm__(".symbol_resolver _av_buffer_unref");
#if defined(__arm64__)
	return __elf_lazy_av_buffer_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_buffer_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_calloc = { 0, "av_calloc" };
extern void __elf_lazy_av_calloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_calloc\n___elf_lazy_av_calloc:\n\tadrp x16, ___elf_lazy_symbol_av_calloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_calloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_calloc = { 0, "av_calloc" };
__asm__(".text\n.align 2\n.globl _av_calloc\n_av_calloc:\n\tmflr r0\n\tbcl 20, 31, Lav_calloc$pb\nLav_calloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_calloc-Lav_calloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_calloc-Lav_calloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_calloc() {
	__asm__(".symbol_resolver _av_calloc");
#if defined(__arm64__)
	return __elf_lazy_av_calloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_calloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_camellia_alloc = { 0, "av_camellia_alloc" };
extern void __elf_lazy_av_camellia_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_camellia_alloc\n___elf_lazy_av_camellia_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_camellia_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_camellia_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_camellia_alloc = { 0, "av_camellia_alloc" };
__asm__(".text\n.align 2\n.globl _av_camellia_alloc\n_av_camellia_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_camellia_alloc$pb\nLav_camellia_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_camellia_alloc-Lav_camellia_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_camellia_alloc-Lav_camellia_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_camellia_alloc() {
	__asm__(".symbol_resolver _av_camellia_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_camellia_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_camellia_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_camellia_crypt = { 0, "av_camellia_crypt" };
extern void __elf_lazy_av_camellia_crypt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_camellia_crypt\n___elf_lazy_av_camellia_crypt:\n\tadrp x16, ___elf_lazy_symbol_av_camellia_crypt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_camellia_crypt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_camellia_crypt = { 0, "av_camellia_crypt" };
__asm__(".text\n.align 2\n.globl _av_camellia_crypt\n_av_camellia_crypt:\n\tmflr r0\n\tbcl 20, 31, Lav_camellia_crypt$pb\nLav_camellia_crypt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_camellia_crypt-Lav_camellia_crypt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_camellia_crypt-Lav_camellia_crypt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_camellia_crypt() {
	__asm__(".symbol_resolver _av_camellia_crypt");
#if defined(__arm64__)
	return __elf_lazy_av_camellia_crypt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_camellia_crypt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_camellia_init = { 0, "av_camellia_init" };
extern void __elf_lazy_av_camellia_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_camellia_init\n___elf_lazy_av_camellia_init:\n\tadrp x16, ___elf_lazy_symbol_av_camellia_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_camellia_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_camellia_init = { 0, "av_camellia_init" };
__asm__(".text\n.align 2\n.globl _av_camellia_init\n_av_camellia_init:\n\tmflr r0\n\tbcl 20, 31, Lav_camellia_init$pb\nLav_camellia_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_camellia_init-Lav_camellia_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_camellia_init-Lav_camellia_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_camellia_init() {
	__asm__(".symbol_resolver _av_camellia_init");
#if defined(__arm64__)
	return __elf_lazy_av_camellia_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_camellia_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cast5_alloc = { 0, "av_cast5_alloc" };
extern void __elf_lazy_av_cast5_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_cast5_alloc\n___elf_lazy_av_cast5_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_cast5_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_cast5_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cast5_alloc = { 0, "av_cast5_alloc" };
__asm__(".text\n.align 2\n.globl _av_cast5_alloc\n_av_cast5_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_cast5_alloc$pb\nLav_cast5_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_cast5_alloc-Lav_cast5_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_cast5_alloc-Lav_cast5_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_cast5_alloc() {
	__asm__(".symbol_resolver _av_cast5_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_cast5_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_cast5_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cast5_crypt = { 0, "av_cast5_crypt" };
extern void __elf_lazy_av_cast5_crypt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_cast5_crypt\n___elf_lazy_av_cast5_crypt:\n\tadrp x16, ___elf_lazy_symbol_av_cast5_crypt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_cast5_crypt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cast5_crypt = { 0, "av_cast5_crypt" };
__asm__(".text\n.align 2\n.globl _av_cast5_crypt\n_av_cast5_crypt:\n\tmflr r0\n\tbcl 20, 31, Lav_cast5_crypt$pb\nLav_cast5_crypt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_cast5_crypt-Lav_cast5_crypt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_cast5_crypt-Lav_cast5_crypt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_cast5_crypt() {
	__asm__(".symbol_resolver _av_cast5_crypt");
#if defined(__arm64__)
	return __elf_lazy_av_cast5_crypt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_cast5_crypt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cast5_crypt2 = { 0, "av_cast5_crypt2" };
extern void __elf_lazy_av_cast5_crypt2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_cast5_crypt2\n___elf_lazy_av_cast5_crypt2:\n\tadrp x16, ___elf_lazy_symbol_av_cast5_crypt2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_cast5_crypt2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cast5_crypt2 = { 0, "av_cast5_crypt2" };
__asm__(".text\n.align 2\n.globl _av_cast5_crypt2\n_av_cast5_crypt2:\n\tmflr r0\n\tbcl 20, 31, Lav_cast5_crypt2$pb\nLav_cast5_crypt2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_cast5_crypt2-Lav_cast5_crypt2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_cast5_crypt2-Lav_cast5_crypt2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_cast5_crypt2() {
	__asm__(".symbol_resolver _av_cast5_crypt2");
#if defined(__arm64__)
	return __elf_lazy_av_cast5_crypt2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_cast5_crypt2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cast5_init = { 0, "av_cast5_init" };
extern void __elf_lazy_av_cast5_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_cast5_init\n___elf_lazy_av_cast5_init:\n\tadrp x16, ___elf_lazy_symbol_av_cast5_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_cast5_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cast5_init = { 0, "av_cast5_init" };
__asm__(".text\n.align 2\n.globl _av_cast5_init\n_av_cast5_init:\n\tmflr r0\n\tbcl 20, 31, Lav_cast5_init$pb\nLav_cast5_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_cast5_init-Lav_cast5_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_cast5_init-Lav_cast5_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_cast5_init() {
	__asm__(".symbol_resolver _av_cast5_init");
#if defined(__arm64__)
	return __elf_lazy_av_cast5_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_cast5_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_description = { 0, "av_channel_description" };
extern void __elf_lazy_av_channel_description(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_description\n___elf_lazy_av_channel_description:\n\tadrp x16, ___elf_lazy_symbol_av_channel_description@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_description@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_description = { 0, "av_channel_description" };
__asm__(".text\n.align 2\n.globl _av_channel_description\n_av_channel_description:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_description$pb\nLav_channel_description$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_description-Lav_channel_description$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_description-Lav_channel_description$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_description() {
	__asm__(".symbol_resolver _av_channel_description");
#if defined(__arm64__)
	return __elf_lazy_av_channel_description;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_description");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_description_bprint = { 0, "av_channel_description_bprint" };
extern void __elf_lazy_av_channel_description_bprint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_description_bprint\n___elf_lazy_av_channel_description_bprint:\n\tadrp x16, ___elf_lazy_symbol_av_channel_description_bprint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_description_bprint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_description_bprint = { 0, "av_channel_description_bprint" };
__asm__(".text\n.align 2\n.globl _av_channel_description_bprint\n_av_channel_description_bprint:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_description_bprint$pb\nLav_channel_description_bprint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_description_bprint-Lav_channel_description_bprint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_description_bprint-Lav_channel_description_bprint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_description_bprint() {
	__asm__(".symbol_resolver _av_channel_description_bprint");
#if defined(__arm64__)
	return __elf_lazy_av_channel_description_bprint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_description_bprint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_from_string = { 0, "av_channel_from_string" };
extern void __elf_lazy_av_channel_from_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_from_string\n___elf_lazy_av_channel_from_string:\n\tadrp x16, ___elf_lazy_symbol_av_channel_from_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_from_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_from_string = { 0, "av_channel_from_string" };
__asm__(".text\n.align 2\n.globl _av_channel_from_string\n_av_channel_from_string:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_from_string$pb\nLav_channel_from_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_from_string-Lav_channel_from_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_from_string-Lav_channel_from_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_from_string() {
	__asm__(".symbol_resolver _av_channel_from_string");
#if defined(__arm64__)
	return __elf_lazy_av_channel_from_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_from_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_ambisonic_order = { 0, "av_channel_layout_ambisonic_order" };
extern void __elf_lazy_av_channel_layout_ambisonic_order(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_ambisonic_order\n___elf_lazy_av_channel_layout_ambisonic_order:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_ambisonic_order@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_ambisonic_order@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_ambisonic_order = { 0, "av_channel_layout_ambisonic_order" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_ambisonic_order\n_av_channel_layout_ambisonic_order:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_ambisonic_order$pb\nLav_channel_layout_ambisonic_order$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_ambisonic_order-Lav_channel_layout_ambisonic_order$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_ambisonic_order-Lav_channel_layout_ambisonic_order$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_ambisonic_order() {
	__asm__(".symbol_resolver _av_channel_layout_ambisonic_order");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_ambisonic_order;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_ambisonic_order");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_channel_from_index = { 0, "av_channel_layout_channel_from_index" };
extern void __elf_lazy_av_channel_layout_channel_from_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_channel_from_index\n___elf_lazy_av_channel_layout_channel_from_index:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_channel_from_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_channel_from_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_channel_from_index = { 0, "av_channel_layout_channel_from_index" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_channel_from_index\n_av_channel_layout_channel_from_index:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_channel_from_index$pb\nLav_channel_layout_channel_from_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_channel_from_index-Lav_channel_layout_channel_from_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_channel_from_index-Lav_channel_layout_channel_from_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_channel_from_index() {
	__asm__(".symbol_resolver _av_channel_layout_channel_from_index");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_channel_from_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_channel_from_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_channel_from_string = { 0, "av_channel_layout_channel_from_string" };
extern void __elf_lazy_av_channel_layout_channel_from_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_channel_from_string\n___elf_lazy_av_channel_layout_channel_from_string:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_channel_from_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_channel_from_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_channel_from_string = { 0, "av_channel_layout_channel_from_string" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_channel_from_string\n_av_channel_layout_channel_from_string:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_channel_from_string$pb\nLav_channel_layout_channel_from_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_channel_from_string-Lav_channel_layout_channel_from_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_channel_from_string-Lav_channel_layout_channel_from_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_channel_from_string() {
	__asm__(".symbol_resolver _av_channel_layout_channel_from_string");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_channel_from_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_channel_from_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_check = { 0, "av_channel_layout_check" };
extern void __elf_lazy_av_channel_layout_check(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_check\n___elf_lazy_av_channel_layout_check:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_check@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_check@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_check = { 0, "av_channel_layout_check" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_check\n_av_channel_layout_check:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_check$pb\nLav_channel_layout_check$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_check-Lav_channel_layout_check$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_check-Lav_channel_layout_check$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_check() {
	__asm__(".symbol_resolver _av_channel_layout_check");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_check;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_check");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_compare = { 0, "av_channel_layout_compare" };
extern void __elf_lazy_av_channel_layout_compare(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_compare\n___elf_lazy_av_channel_layout_compare:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_compare@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_compare@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_compare = { 0, "av_channel_layout_compare" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_compare\n_av_channel_layout_compare:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_compare$pb\nLav_channel_layout_compare$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_compare-Lav_channel_layout_compare$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_compare-Lav_channel_layout_compare$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_compare() {
	__asm__(".symbol_resolver _av_channel_layout_compare");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_compare;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_compare");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_copy = { 0, "av_channel_layout_copy" };
extern void __elf_lazy_av_channel_layout_copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_copy\n___elf_lazy_av_channel_layout_copy:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_copy = { 0, "av_channel_layout_copy" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_copy\n_av_channel_layout_copy:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_copy$pb\nLav_channel_layout_copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_copy-Lav_channel_layout_copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_copy-Lav_channel_layout_copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_copy() {
	__asm__(".symbol_resolver _av_channel_layout_copy");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_custom_init = { 0, "av_channel_layout_custom_init" };
extern void __elf_lazy_av_channel_layout_custom_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_custom_init\n___elf_lazy_av_channel_layout_custom_init:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_custom_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_custom_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_custom_init = { 0, "av_channel_layout_custom_init" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_custom_init\n_av_channel_layout_custom_init:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_custom_init$pb\nLav_channel_layout_custom_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_custom_init-Lav_channel_layout_custom_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_custom_init-Lav_channel_layout_custom_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_custom_init() {
	__asm__(".symbol_resolver _av_channel_layout_custom_init");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_custom_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_custom_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_default = { 0, "av_channel_layout_default" };
extern void __elf_lazy_av_channel_layout_default(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_default\n___elf_lazy_av_channel_layout_default:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_default@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_default@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_default = { 0, "av_channel_layout_default" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_default\n_av_channel_layout_default:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_default$pb\nLav_channel_layout_default$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_default-Lav_channel_layout_default$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_default-Lav_channel_layout_default$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_default() {
	__asm__(".symbol_resolver _av_channel_layout_default");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_default;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_default");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_describe = { 0, "av_channel_layout_describe" };
extern void __elf_lazy_av_channel_layout_describe(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_describe\n___elf_lazy_av_channel_layout_describe:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_describe@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_describe@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_describe = { 0, "av_channel_layout_describe" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_describe\n_av_channel_layout_describe:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_describe$pb\nLav_channel_layout_describe$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_describe-Lav_channel_layout_describe$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_describe-Lav_channel_layout_describe$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_describe() {
	__asm__(".symbol_resolver _av_channel_layout_describe");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_describe;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_describe");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_describe_bprint = { 0, "av_channel_layout_describe_bprint" };
extern void __elf_lazy_av_channel_layout_describe_bprint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_describe_bprint\n___elf_lazy_av_channel_layout_describe_bprint:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_describe_bprint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_describe_bprint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_describe_bprint = { 0, "av_channel_layout_describe_bprint" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_describe_bprint\n_av_channel_layout_describe_bprint:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_describe_bprint$pb\nLav_channel_layout_describe_bprint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_describe_bprint-Lav_channel_layout_describe_bprint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_describe_bprint-Lav_channel_layout_describe_bprint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_describe_bprint() {
	__asm__(".symbol_resolver _av_channel_layout_describe_bprint");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_describe_bprint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_describe_bprint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_from_mask = { 0, "av_channel_layout_from_mask" };
extern void __elf_lazy_av_channel_layout_from_mask(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_from_mask\n___elf_lazy_av_channel_layout_from_mask:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_from_mask@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_from_mask@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_from_mask = { 0, "av_channel_layout_from_mask" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_from_mask\n_av_channel_layout_from_mask:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_from_mask$pb\nLav_channel_layout_from_mask$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_from_mask-Lav_channel_layout_from_mask$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_from_mask-Lav_channel_layout_from_mask$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_from_mask() {
	__asm__(".symbol_resolver _av_channel_layout_from_mask");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_from_mask;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_from_mask");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_from_string = { 0, "av_channel_layout_from_string" };
extern void __elf_lazy_av_channel_layout_from_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_from_string\n___elf_lazy_av_channel_layout_from_string:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_from_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_from_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_from_string = { 0, "av_channel_layout_from_string" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_from_string\n_av_channel_layout_from_string:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_from_string$pb\nLav_channel_layout_from_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_from_string-Lav_channel_layout_from_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_from_string-Lav_channel_layout_from_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_from_string() {
	__asm__(".symbol_resolver _av_channel_layout_from_string");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_from_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_from_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_index_from_channel = { 0, "av_channel_layout_index_from_channel" };
extern void __elf_lazy_av_channel_layout_index_from_channel(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_index_from_channel\n___elf_lazy_av_channel_layout_index_from_channel:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_index_from_channel@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_index_from_channel@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_index_from_channel = { 0, "av_channel_layout_index_from_channel" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_index_from_channel\n_av_channel_layout_index_from_channel:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_index_from_channel$pb\nLav_channel_layout_index_from_channel$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_index_from_channel-Lav_channel_layout_index_from_channel$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_index_from_channel-Lav_channel_layout_index_from_channel$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_index_from_channel() {
	__asm__(".symbol_resolver _av_channel_layout_index_from_channel");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_index_from_channel;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_index_from_channel");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_index_from_string = { 0, "av_channel_layout_index_from_string" };
extern void __elf_lazy_av_channel_layout_index_from_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_index_from_string\n___elf_lazy_av_channel_layout_index_from_string:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_index_from_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_index_from_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_index_from_string = { 0, "av_channel_layout_index_from_string" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_index_from_string\n_av_channel_layout_index_from_string:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_index_from_string$pb\nLav_channel_layout_index_from_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_index_from_string-Lav_channel_layout_index_from_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_index_from_string-Lav_channel_layout_index_from_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_index_from_string() {
	__asm__(".symbol_resolver _av_channel_layout_index_from_string");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_index_from_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_index_from_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_retype = { 0, "av_channel_layout_retype" };
extern void __elf_lazy_av_channel_layout_retype(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_retype\n___elf_lazy_av_channel_layout_retype:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_retype@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_retype@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_retype = { 0, "av_channel_layout_retype" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_retype\n_av_channel_layout_retype:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_retype$pb\nLav_channel_layout_retype$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_retype-Lav_channel_layout_retype$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_retype-Lav_channel_layout_retype$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_retype() {
	__asm__(".symbol_resolver _av_channel_layout_retype");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_retype;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_retype");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_standard = { 0, "av_channel_layout_standard" };
extern void __elf_lazy_av_channel_layout_standard(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_standard\n___elf_lazy_av_channel_layout_standard:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_standard@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_standard@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_standard = { 0, "av_channel_layout_standard" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_standard\n_av_channel_layout_standard:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_standard$pb\nLav_channel_layout_standard$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_standard-Lav_channel_layout_standard$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_standard-Lav_channel_layout_standard$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_standard() {
	__asm__(".symbol_resolver _av_channel_layout_standard");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_standard;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_standard");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_subset = { 0, "av_channel_layout_subset" };
extern void __elf_lazy_av_channel_layout_subset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_subset\n___elf_lazy_av_channel_layout_subset:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_subset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_subset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_subset = { 0, "av_channel_layout_subset" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_subset\n_av_channel_layout_subset:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_subset$pb\nLav_channel_layout_subset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_subset-Lav_channel_layout_subset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_subset-Lav_channel_layout_subset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_subset() {
	__asm__(".symbol_resolver _av_channel_layout_subset");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_subset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_subset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_uninit = { 0, "av_channel_layout_uninit" };
extern void __elf_lazy_av_channel_layout_uninit(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_layout_uninit\n___elf_lazy_av_channel_layout_uninit:\n\tadrp x16, ___elf_lazy_symbol_av_channel_layout_uninit@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_layout_uninit@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_layout_uninit = { 0, "av_channel_layout_uninit" };
__asm__(".text\n.align 2\n.globl _av_channel_layout_uninit\n_av_channel_layout_uninit:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_layout_uninit$pb\nLav_channel_layout_uninit$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_layout_uninit-Lav_channel_layout_uninit$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_layout_uninit-Lav_channel_layout_uninit$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_layout_uninit() {
	__asm__(".symbol_resolver _av_channel_layout_uninit");
#if defined(__arm64__)
	return __elf_lazy_av_channel_layout_uninit;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_layout_uninit");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_name = { 0, "av_channel_name" };
extern void __elf_lazy_av_channel_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_name\n___elf_lazy_av_channel_name:\n\tadrp x16, ___elf_lazy_symbol_av_channel_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_name = { 0, "av_channel_name" };
__asm__(".text\n.align 2\n.globl _av_channel_name\n_av_channel_name:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_name$pb\nLav_channel_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_name-Lav_channel_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_name-Lav_channel_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_name() {
	__asm__(".symbol_resolver _av_channel_name");
#if defined(__arm64__)
	return __elf_lazy_av_channel_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_name_bprint = { 0, "av_channel_name_bprint" };
extern void __elf_lazy_av_channel_name_bprint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_channel_name_bprint\n___elf_lazy_av_channel_name_bprint:\n\tadrp x16, ___elf_lazy_symbol_av_channel_name_bprint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_channel_name_bprint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_channel_name_bprint = { 0, "av_channel_name_bprint" };
__asm__(".text\n.align 2\n.globl _av_channel_name_bprint\n_av_channel_name_bprint:\n\tmflr r0\n\tbcl 20, 31, Lav_channel_name_bprint$pb\nLav_channel_name_bprint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_channel_name_bprint-Lav_channel_name_bprint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_channel_name_bprint-Lav_channel_name_bprint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_channel_name_bprint() {
	__asm__(".symbol_resolver _av_channel_name_bprint");
#if defined(__arm64__)
	return __elf_lazy_av_channel_name_bprint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_channel_name_bprint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_chroma_location_enum_to_pos = { 0, "av_chroma_location_enum_to_pos" };
extern void __elf_lazy_av_chroma_location_enum_to_pos(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_chroma_location_enum_to_pos\n___elf_lazy_av_chroma_location_enum_to_pos:\n\tadrp x16, ___elf_lazy_symbol_av_chroma_location_enum_to_pos@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_chroma_location_enum_to_pos@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_chroma_location_enum_to_pos = { 0, "av_chroma_location_enum_to_pos" };
__asm__(".text\n.align 2\n.globl _av_chroma_location_enum_to_pos\n_av_chroma_location_enum_to_pos:\n\tmflr r0\n\tbcl 20, 31, Lav_chroma_location_enum_to_pos$pb\nLav_chroma_location_enum_to_pos$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_chroma_location_enum_to_pos-Lav_chroma_location_enum_to_pos$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_chroma_location_enum_to_pos-Lav_chroma_location_enum_to_pos$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_chroma_location_enum_to_pos() {
	__asm__(".symbol_resolver _av_chroma_location_enum_to_pos");
#if defined(__arm64__)
	return __elf_lazy_av_chroma_location_enum_to_pos;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_chroma_location_enum_to_pos");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_chroma_location_from_name = { 0, "av_chroma_location_from_name" };
extern void __elf_lazy_av_chroma_location_from_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_chroma_location_from_name\n___elf_lazy_av_chroma_location_from_name:\n\tadrp x16, ___elf_lazy_symbol_av_chroma_location_from_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_chroma_location_from_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_chroma_location_from_name = { 0, "av_chroma_location_from_name" };
__asm__(".text\n.align 2\n.globl _av_chroma_location_from_name\n_av_chroma_location_from_name:\n\tmflr r0\n\tbcl 20, 31, Lav_chroma_location_from_name$pb\nLav_chroma_location_from_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_chroma_location_from_name-Lav_chroma_location_from_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_chroma_location_from_name-Lav_chroma_location_from_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_chroma_location_from_name() {
	__asm__(".symbol_resolver _av_chroma_location_from_name");
#if defined(__arm64__)
	return __elf_lazy_av_chroma_location_from_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_chroma_location_from_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_chroma_location_name = { 0, "av_chroma_location_name" };
extern void __elf_lazy_av_chroma_location_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_chroma_location_name\n___elf_lazy_av_chroma_location_name:\n\tadrp x16, ___elf_lazy_symbol_av_chroma_location_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_chroma_location_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_chroma_location_name = { 0, "av_chroma_location_name" };
__asm__(".text\n.align 2\n.globl _av_chroma_location_name\n_av_chroma_location_name:\n\tmflr r0\n\tbcl 20, 31, Lav_chroma_location_name$pb\nLav_chroma_location_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_chroma_location_name-Lav_chroma_location_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_chroma_location_name-Lav_chroma_location_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_chroma_location_name() {
	__asm__(".symbol_resolver _av_chroma_location_name");
#if defined(__arm64__)
	return __elf_lazy_av_chroma_location_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_chroma_location_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_chroma_location_pos_to_enum = { 0, "av_chroma_location_pos_to_enum" };
extern void __elf_lazy_av_chroma_location_pos_to_enum(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_chroma_location_pos_to_enum\n___elf_lazy_av_chroma_location_pos_to_enum:\n\tadrp x16, ___elf_lazy_symbol_av_chroma_location_pos_to_enum@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_chroma_location_pos_to_enum@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_chroma_location_pos_to_enum = { 0, "av_chroma_location_pos_to_enum" };
__asm__(".text\n.align 2\n.globl _av_chroma_location_pos_to_enum\n_av_chroma_location_pos_to_enum:\n\tmflr r0\n\tbcl 20, 31, Lav_chroma_location_pos_to_enum$pb\nLav_chroma_location_pos_to_enum$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_chroma_location_pos_to_enum-Lav_chroma_location_pos_to_enum$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_chroma_location_pos_to_enum-Lav_chroma_location_pos_to_enum$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_chroma_location_pos_to_enum() {
	__asm__(".symbol_resolver _av_chroma_location_pos_to_enum");
#if defined(__arm64__)
	return __elf_lazy_av_chroma_location_pos_to_enum;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_chroma_location_pos_to_enum");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cmp_i = { 0, "av_cmp_i" };
extern void __elf_lazy_av_cmp_i(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_cmp_i\n___elf_lazy_av_cmp_i:\n\tadrp x16, ___elf_lazy_symbol_av_cmp_i@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_cmp_i@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cmp_i = { 0, "av_cmp_i" };
__asm__(".text\n.align 2\n.globl _av_cmp_i\n_av_cmp_i:\n\tmflr r0\n\tbcl 20, 31, Lav_cmp_i$pb\nLav_cmp_i$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_cmp_i-Lav_cmp_i$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_cmp_i-Lav_cmp_i$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_cmp_i() {
	__asm__(".symbol_resolver _av_cmp_i");
#if defined(__arm64__)
	return __elf_lazy_av_cmp_i;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_cmp_i");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_primaries_from_name = { 0, "av_color_primaries_from_name" };
extern void __elf_lazy_av_color_primaries_from_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_color_primaries_from_name\n___elf_lazy_av_color_primaries_from_name:\n\tadrp x16, ___elf_lazy_symbol_av_color_primaries_from_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_color_primaries_from_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_primaries_from_name = { 0, "av_color_primaries_from_name" };
__asm__(".text\n.align 2\n.globl _av_color_primaries_from_name\n_av_color_primaries_from_name:\n\tmflr r0\n\tbcl 20, 31, Lav_color_primaries_from_name$pb\nLav_color_primaries_from_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_color_primaries_from_name-Lav_color_primaries_from_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_color_primaries_from_name-Lav_color_primaries_from_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_color_primaries_from_name() {
	__asm__(".symbol_resolver _av_color_primaries_from_name");
#if defined(__arm64__)
	return __elf_lazy_av_color_primaries_from_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_color_primaries_from_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_primaries_name = { 0, "av_color_primaries_name" };
extern void __elf_lazy_av_color_primaries_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_color_primaries_name\n___elf_lazy_av_color_primaries_name:\n\tadrp x16, ___elf_lazy_symbol_av_color_primaries_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_color_primaries_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_primaries_name = { 0, "av_color_primaries_name" };
__asm__(".text\n.align 2\n.globl _av_color_primaries_name\n_av_color_primaries_name:\n\tmflr r0\n\tbcl 20, 31, Lav_color_primaries_name$pb\nLav_color_primaries_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_color_primaries_name-Lav_color_primaries_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_color_primaries_name-Lav_color_primaries_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_color_primaries_name() {
	__asm__(".symbol_resolver _av_color_primaries_name");
#if defined(__arm64__)
	return __elf_lazy_av_color_primaries_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_color_primaries_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_range_from_name = { 0, "av_color_range_from_name" };
extern void __elf_lazy_av_color_range_from_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_color_range_from_name\n___elf_lazy_av_color_range_from_name:\n\tadrp x16, ___elf_lazy_symbol_av_color_range_from_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_color_range_from_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_range_from_name = { 0, "av_color_range_from_name" };
__asm__(".text\n.align 2\n.globl _av_color_range_from_name\n_av_color_range_from_name:\n\tmflr r0\n\tbcl 20, 31, Lav_color_range_from_name$pb\nLav_color_range_from_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_color_range_from_name-Lav_color_range_from_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_color_range_from_name-Lav_color_range_from_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_color_range_from_name() {
	__asm__(".symbol_resolver _av_color_range_from_name");
#if defined(__arm64__)
	return __elf_lazy_av_color_range_from_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_color_range_from_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_range_name = { 0, "av_color_range_name" };
extern void __elf_lazy_av_color_range_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_color_range_name\n___elf_lazy_av_color_range_name:\n\tadrp x16, ___elf_lazy_symbol_av_color_range_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_color_range_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_range_name = { 0, "av_color_range_name" };
__asm__(".text\n.align 2\n.globl _av_color_range_name\n_av_color_range_name:\n\tmflr r0\n\tbcl 20, 31, Lav_color_range_name$pb\nLav_color_range_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_color_range_name-Lav_color_range_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_color_range_name-Lav_color_range_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_color_range_name() {
	__asm__(".symbol_resolver _av_color_range_name");
#if defined(__arm64__)
	return __elf_lazy_av_color_range_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_color_range_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_space_from_name = { 0, "av_color_space_from_name" };
extern void __elf_lazy_av_color_space_from_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_color_space_from_name\n___elf_lazy_av_color_space_from_name:\n\tadrp x16, ___elf_lazy_symbol_av_color_space_from_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_color_space_from_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_space_from_name = { 0, "av_color_space_from_name" };
__asm__(".text\n.align 2\n.globl _av_color_space_from_name\n_av_color_space_from_name:\n\tmflr r0\n\tbcl 20, 31, Lav_color_space_from_name$pb\nLav_color_space_from_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_color_space_from_name-Lav_color_space_from_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_color_space_from_name-Lav_color_space_from_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_color_space_from_name() {
	__asm__(".symbol_resolver _av_color_space_from_name");
#if defined(__arm64__)
	return __elf_lazy_av_color_space_from_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_color_space_from_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_space_name = { 0, "av_color_space_name" };
extern void __elf_lazy_av_color_space_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_color_space_name\n___elf_lazy_av_color_space_name:\n\tadrp x16, ___elf_lazy_symbol_av_color_space_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_color_space_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_space_name = { 0, "av_color_space_name" };
__asm__(".text\n.align 2\n.globl _av_color_space_name\n_av_color_space_name:\n\tmflr r0\n\tbcl 20, 31, Lav_color_space_name$pb\nLav_color_space_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_color_space_name-Lav_color_space_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_color_space_name-Lav_color_space_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_color_space_name() {
	__asm__(".symbol_resolver _av_color_space_name");
#if defined(__arm64__)
	return __elf_lazy_av_color_space_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_color_space_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_transfer_from_name = { 0, "av_color_transfer_from_name" };
extern void __elf_lazy_av_color_transfer_from_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_color_transfer_from_name\n___elf_lazy_av_color_transfer_from_name:\n\tadrp x16, ___elf_lazy_symbol_av_color_transfer_from_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_color_transfer_from_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_transfer_from_name = { 0, "av_color_transfer_from_name" };
__asm__(".text\n.align 2\n.globl _av_color_transfer_from_name\n_av_color_transfer_from_name:\n\tmflr r0\n\tbcl 20, 31, Lav_color_transfer_from_name$pb\nLav_color_transfer_from_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_color_transfer_from_name-Lav_color_transfer_from_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_color_transfer_from_name-Lav_color_transfer_from_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_color_transfer_from_name() {
	__asm__(".symbol_resolver _av_color_transfer_from_name");
#if defined(__arm64__)
	return __elf_lazy_av_color_transfer_from_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_color_transfer_from_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_transfer_name = { 0, "av_color_transfer_name" };
extern void __elf_lazy_av_color_transfer_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_color_transfer_name\n___elf_lazy_av_color_transfer_name:\n\tadrp x16, ___elf_lazy_symbol_av_color_transfer_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_color_transfer_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_color_transfer_name = { 0, "av_color_transfer_name" };
__asm__(".text\n.align 2\n.globl _av_color_transfer_name\n_av_color_transfer_name:\n\tmflr r0\n\tbcl 20, 31, Lav_color_transfer_name$pb\nLav_color_transfer_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_color_transfer_name-Lav_color_transfer_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_color_transfer_name-Lav_color_transfer_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_color_transfer_name() {
	__asm__(".symbol_resolver _av_color_transfer_name");
#if defined(__arm64__)
	return __elf_lazy_av_color_transfer_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_color_transfer_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_compare_mod = { 0, "av_compare_mod" };
extern void __elf_lazy_av_compare_mod(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_compare_mod\n___elf_lazy_av_compare_mod:\n\tadrp x16, ___elf_lazy_symbol_av_compare_mod@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_compare_mod@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_compare_mod = { 0, "av_compare_mod" };
__asm__(".text\n.align 2\n.globl _av_compare_mod\n_av_compare_mod:\n\tmflr r0\n\tbcl 20, 31, Lav_compare_mod$pb\nLav_compare_mod$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_compare_mod-Lav_compare_mod$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_compare_mod-Lav_compare_mod$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_compare_mod() {
	__asm__(".symbol_resolver _av_compare_mod");
#if defined(__arm64__)
	return __elf_lazy_av_compare_mod;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_compare_mod");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_compare_ts = { 0, "av_compare_ts" };
extern void __elf_lazy_av_compare_ts(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_compare_ts\n___elf_lazy_av_compare_ts:\n\tadrp x16, ___elf_lazy_symbol_av_compare_ts@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_compare_ts@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_compare_ts = { 0, "av_compare_ts" };
__asm__(".text\n.align 2\n.globl _av_compare_ts\n_av_compare_ts:\n\tmflr r0\n\tbcl 20, 31, Lav_compare_ts$pb\nLav_compare_ts$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_compare_ts-Lav_compare_ts$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_compare_ts-Lav_compare_ts$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_compare_ts() {
	__asm__(".symbol_resolver _av_compare_ts");
#if defined(__arm64__)
	return __elf_lazy_av_compare_ts;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_compare_ts");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_alloc = { 0, "av_container_fifo_alloc" };
extern void __elf_lazy_av_container_fifo_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_container_fifo_alloc\n___elf_lazy_av_container_fifo_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_container_fifo_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_container_fifo_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_alloc = { 0, "av_container_fifo_alloc" };
__asm__(".text\n.align 2\n.globl _av_container_fifo_alloc\n_av_container_fifo_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_container_fifo_alloc$pb\nLav_container_fifo_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_container_fifo_alloc-Lav_container_fifo_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_container_fifo_alloc-Lav_container_fifo_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_container_fifo_alloc() {
	__asm__(".symbol_resolver _av_container_fifo_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_container_fifo_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_container_fifo_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_alloc_avframe = { 0, "av_container_fifo_alloc_avframe" };
extern void __elf_lazy_av_container_fifo_alloc_avframe(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_container_fifo_alloc_avframe\n___elf_lazy_av_container_fifo_alloc_avframe:\n\tadrp x16, ___elf_lazy_symbol_av_container_fifo_alloc_avframe@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_container_fifo_alloc_avframe@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_alloc_avframe = { 0, "av_container_fifo_alloc_avframe" };
__asm__(".text\n.align 2\n.globl _av_container_fifo_alloc_avframe\n_av_container_fifo_alloc_avframe:\n\tmflr r0\n\tbcl 20, 31, Lav_container_fifo_alloc_avframe$pb\nLav_container_fifo_alloc_avframe$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_container_fifo_alloc_avframe-Lav_container_fifo_alloc_avframe$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_container_fifo_alloc_avframe-Lav_container_fifo_alloc_avframe$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_container_fifo_alloc_avframe() {
	__asm__(".symbol_resolver _av_container_fifo_alloc_avframe");
#if defined(__arm64__)
	return __elf_lazy_av_container_fifo_alloc_avframe;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_container_fifo_alloc_avframe");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_can_read = { 0, "av_container_fifo_can_read" };
extern void __elf_lazy_av_container_fifo_can_read(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_container_fifo_can_read\n___elf_lazy_av_container_fifo_can_read:\n\tadrp x16, ___elf_lazy_symbol_av_container_fifo_can_read@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_container_fifo_can_read@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_can_read = { 0, "av_container_fifo_can_read" };
__asm__(".text\n.align 2\n.globl _av_container_fifo_can_read\n_av_container_fifo_can_read:\n\tmflr r0\n\tbcl 20, 31, Lav_container_fifo_can_read$pb\nLav_container_fifo_can_read$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_container_fifo_can_read-Lav_container_fifo_can_read$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_container_fifo_can_read-Lav_container_fifo_can_read$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_container_fifo_can_read() {
	__asm__(".symbol_resolver _av_container_fifo_can_read");
#if defined(__arm64__)
	return __elf_lazy_av_container_fifo_can_read;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_container_fifo_can_read");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_drain = { 0, "av_container_fifo_drain" };
extern void __elf_lazy_av_container_fifo_drain(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_container_fifo_drain\n___elf_lazy_av_container_fifo_drain:\n\tadrp x16, ___elf_lazy_symbol_av_container_fifo_drain@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_container_fifo_drain@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_drain = { 0, "av_container_fifo_drain" };
__asm__(".text\n.align 2\n.globl _av_container_fifo_drain\n_av_container_fifo_drain:\n\tmflr r0\n\tbcl 20, 31, Lav_container_fifo_drain$pb\nLav_container_fifo_drain$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_container_fifo_drain-Lav_container_fifo_drain$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_container_fifo_drain-Lav_container_fifo_drain$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_container_fifo_drain() {
	__asm__(".symbol_resolver _av_container_fifo_drain");
#if defined(__arm64__)
	return __elf_lazy_av_container_fifo_drain;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_container_fifo_drain");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_free = { 0, "av_container_fifo_free" };
extern void __elf_lazy_av_container_fifo_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_container_fifo_free\n___elf_lazy_av_container_fifo_free:\n\tadrp x16, ___elf_lazy_symbol_av_container_fifo_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_container_fifo_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_free = { 0, "av_container_fifo_free" };
__asm__(".text\n.align 2\n.globl _av_container_fifo_free\n_av_container_fifo_free:\n\tmflr r0\n\tbcl 20, 31, Lav_container_fifo_free$pb\nLav_container_fifo_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_container_fifo_free-Lav_container_fifo_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_container_fifo_free-Lav_container_fifo_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_container_fifo_free() {
	__asm__(".symbol_resolver _av_container_fifo_free");
#if defined(__arm64__)
	return __elf_lazy_av_container_fifo_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_container_fifo_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_peek = { 0, "av_container_fifo_peek" };
extern void __elf_lazy_av_container_fifo_peek(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_container_fifo_peek\n___elf_lazy_av_container_fifo_peek:\n\tadrp x16, ___elf_lazy_symbol_av_container_fifo_peek@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_container_fifo_peek@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_peek = { 0, "av_container_fifo_peek" };
__asm__(".text\n.align 2\n.globl _av_container_fifo_peek\n_av_container_fifo_peek:\n\tmflr r0\n\tbcl 20, 31, Lav_container_fifo_peek$pb\nLav_container_fifo_peek$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_container_fifo_peek-Lav_container_fifo_peek$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_container_fifo_peek-Lav_container_fifo_peek$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_container_fifo_peek() {
	__asm__(".symbol_resolver _av_container_fifo_peek");
#if defined(__arm64__)
	return __elf_lazy_av_container_fifo_peek;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_container_fifo_peek");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_read = { 0, "av_container_fifo_read" };
extern void __elf_lazy_av_container_fifo_read(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_container_fifo_read\n___elf_lazy_av_container_fifo_read:\n\tadrp x16, ___elf_lazy_symbol_av_container_fifo_read@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_container_fifo_read@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_read = { 0, "av_container_fifo_read" };
__asm__(".text\n.align 2\n.globl _av_container_fifo_read\n_av_container_fifo_read:\n\tmflr r0\n\tbcl 20, 31, Lav_container_fifo_read$pb\nLav_container_fifo_read$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_container_fifo_read-Lav_container_fifo_read$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_container_fifo_read-Lav_container_fifo_read$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_container_fifo_read() {
	__asm__(".symbol_resolver _av_container_fifo_read");
#if defined(__arm64__)
	return __elf_lazy_av_container_fifo_read;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_container_fifo_read");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_write = { 0, "av_container_fifo_write" };
extern void __elf_lazy_av_container_fifo_write(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_container_fifo_write\n___elf_lazy_av_container_fifo_write:\n\tadrp x16, ___elf_lazy_symbol_av_container_fifo_write@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_container_fifo_write@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_write = { 0, "av_container_fifo_write" };
__asm__(".text\n.align 2\n.globl _av_container_fifo_write\n_av_container_fifo_write:\n\tmflr r0\n\tbcl 20, 31, Lav_container_fifo_write$pb\nLav_container_fifo_write$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_container_fifo_write-Lav_container_fifo_write$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_container_fifo_write-Lav_container_fifo_write$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_container_fifo_write() {
	__asm__(".symbol_resolver _av_container_fifo_write");
#if defined(__arm64__)
	return __elf_lazy_av_container_fifo_write;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_container_fifo_write");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_content_light_metadata_alloc = { 0, "av_content_light_metadata_alloc" };
extern void __elf_lazy_av_content_light_metadata_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_content_light_metadata_alloc\n___elf_lazy_av_content_light_metadata_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_content_light_metadata_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_content_light_metadata_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_content_light_metadata_alloc = { 0, "av_content_light_metadata_alloc" };
__asm__(".text\n.align 2\n.globl _av_content_light_metadata_alloc\n_av_content_light_metadata_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_content_light_metadata_alloc$pb\nLav_content_light_metadata_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_content_light_metadata_alloc-Lav_content_light_metadata_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_content_light_metadata_alloc-Lav_content_light_metadata_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_content_light_metadata_alloc() {
	__asm__(".symbol_resolver _av_content_light_metadata_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_content_light_metadata_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_content_light_metadata_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_content_light_metadata_create_side_data = { 0, "av_content_light_metadata_create_side_data" };
extern void __elf_lazy_av_content_light_metadata_create_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_content_light_metadata_create_side_data\n___elf_lazy_av_content_light_metadata_create_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_content_light_metadata_create_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_content_light_metadata_create_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_content_light_metadata_create_side_data = { 0, "av_content_light_metadata_create_side_data" };
__asm__(".text\n.align 2\n.globl _av_content_light_metadata_create_side_data\n_av_content_light_metadata_create_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_content_light_metadata_create_side_data$pb\nLav_content_light_metadata_create_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_content_light_metadata_create_side_data-Lav_content_light_metadata_create_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_content_light_metadata_create_side_data-Lav_content_light_metadata_create_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_content_light_metadata_create_side_data() {
	__asm__(".symbol_resolver _av_content_light_metadata_create_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_content_light_metadata_create_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_content_light_metadata_create_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cpu_count = { 0, "av_cpu_count" };
extern void __elf_lazy_av_cpu_count(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_cpu_count\n___elf_lazy_av_cpu_count:\n\tadrp x16, ___elf_lazy_symbol_av_cpu_count@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_cpu_count@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cpu_count = { 0, "av_cpu_count" };
__asm__(".text\n.align 2\n.globl _av_cpu_count\n_av_cpu_count:\n\tmflr r0\n\tbcl 20, 31, Lav_cpu_count$pb\nLav_cpu_count$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_cpu_count-Lav_cpu_count$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_cpu_count-Lav_cpu_count$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_cpu_count() {
	__asm__(".symbol_resolver _av_cpu_count");
#if defined(__arm64__)
	return __elf_lazy_av_cpu_count;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_cpu_count");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cpu_force_count = { 0, "av_cpu_force_count" };
extern void __elf_lazy_av_cpu_force_count(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_cpu_force_count\n___elf_lazy_av_cpu_force_count:\n\tadrp x16, ___elf_lazy_symbol_av_cpu_force_count@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_cpu_force_count@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cpu_force_count = { 0, "av_cpu_force_count" };
__asm__(".text\n.align 2\n.globl _av_cpu_force_count\n_av_cpu_force_count:\n\tmflr r0\n\tbcl 20, 31, Lav_cpu_force_count$pb\nLav_cpu_force_count$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_cpu_force_count-Lav_cpu_force_count$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_cpu_force_count-Lav_cpu_force_count$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_cpu_force_count() {
	__asm__(".symbol_resolver _av_cpu_force_count");
#if defined(__arm64__)
	return __elf_lazy_av_cpu_force_count;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_cpu_force_count");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cpu_max_align = { 0, "av_cpu_max_align" };
extern void __elf_lazy_av_cpu_max_align(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_cpu_max_align\n___elf_lazy_av_cpu_max_align:\n\tadrp x16, ___elf_lazy_symbol_av_cpu_max_align@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_cpu_max_align@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cpu_max_align = { 0, "av_cpu_max_align" };
__asm__(".text\n.align 2\n.globl _av_cpu_max_align\n_av_cpu_max_align:\n\tmflr r0\n\tbcl 20, 31, Lav_cpu_max_align$pb\nLav_cpu_max_align$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_cpu_max_align-Lav_cpu_max_align$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_cpu_max_align-Lav_cpu_max_align$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_cpu_max_align() {
	__asm__(".symbol_resolver _av_cpu_max_align");
#if defined(__arm64__)
	return __elf_lazy_av_cpu_max_align;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_cpu_max_align");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_crc = { 0, "av_crc" };
extern void __elf_lazy_av_crc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_crc\n___elf_lazy_av_crc:\n\tadrp x16, ___elf_lazy_symbol_av_crc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_crc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_crc = { 0, "av_crc" };
__asm__(".text\n.align 2\n.globl _av_crc\n_av_crc:\n\tmflr r0\n\tbcl 20, 31, Lav_crc$pb\nLav_crc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_crc-Lav_crc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_crc-Lav_crc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_crc() {
	__asm__(".symbol_resolver _av_crc");
#if defined(__arm64__)
	return __elf_lazy_av_crc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_crc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_crc_get_table = { 0, "av_crc_get_table" };
extern void __elf_lazy_av_crc_get_table(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_crc_get_table\n___elf_lazy_av_crc_get_table:\n\tadrp x16, ___elf_lazy_symbol_av_crc_get_table@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_crc_get_table@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_crc_get_table = { 0, "av_crc_get_table" };
__asm__(".text\n.align 2\n.globl _av_crc_get_table\n_av_crc_get_table:\n\tmflr r0\n\tbcl 20, 31, Lav_crc_get_table$pb\nLav_crc_get_table$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_crc_get_table-Lav_crc_get_table$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_crc_get_table-Lav_crc_get_table$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_crc_get_table() {
	__asm__(".symbol_resolver _av_crc_get_table");
#if defined(__arm64__)
	return __elf_lazy_av_crc_get_table;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_crc_get_table");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_crc_init = { 0, "av_crc_init" };
extern void __elf_lazy_av_crc_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_crc_init\n___elf_lazy_av_crc_init:\n\tadrp x16, ___elf_lazy_symbol_av_crc_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_crc_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_crc_init = { 0, "av_crc_init" };
__asm__(".text\n.align 2\n.globl _av_crc_init\n_av_crc_init:\n\tmflr r0\n\tbcl 20, 31, Lav_crc_init$pb\nLav_crc_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_crc_init-Lav_crc_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_crc_init-Lav_crc_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_crc_init() {
	__asm__(".symbol_resolver _av_crc_init");
#if defined(__arm64__)
	return __elf_lazy_av_crc_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_crc_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_approximate_eotf_gamma = { 0, "av_csp_approximate_eotf_gamma" };
extern void __elf_lazy_av_csp_approximate_eotf_gamma(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_csp_approximate_eotf_gamma\n___elf_lazy_av_csp_approximate_eotf_gamma:\n\tadrp x16, ___elf_lazy_symbol_av_csp_approximate_eotf_gamma@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_csp_approximate_eotf_gamma@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_approximate_eotf_gamma = { 0, "av_csp_approximate_eotf_gamma" };
__asm__(".text\n.align 2\n.globl _av_csp_approximate_eotf_gamma\n_av_csp_approximate_eotf_gamma:\n\tmflr r0\n\tbcl 20, 31, Lav_csp_approximate_eotf_gamma$pb\nLav_csp_approximate_eotf_gamma$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_csp_approximate_eotf_gamma-Lav_csp_approximate_eotf_gamma$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_csp_approximate_eotf_gamma-Lav_csp_approximate_eotf_gamma$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_csp_approximate_eotf_gamma() {
	__asm__(".symbol_resolver _av_csp_approximate_eotf_gamma");
#if defined(__arm64__)
	return __elf_lazy_av_csp_approximate_eotf_gamma;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_csp_approximate_eotf_gamma");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_approximate_trc_gamma = { 0, "av_csp_approximate_trc_gamma" };
extern void __elf_lazy_av_csp_approximate_trc_gamma(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_csp_approximate_trc_gamma\n___elf_lazy_av_csp_approximate_trc_gamma:\n\tadrp x16, ___elf_lazy_symbol_av_csp_approximate_trc_gamma@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_csp_approximate_trc_gamma@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_approximate_trc_gamma = { 0, "av_csp_approximate_trc_gamma" };
__asm__(".text\n.align 2\n.globl _av_csp_approximate_trc_gamma\n_av_csp_approximate_trc_gamma:\n\tmflr r0\n\tbcl 20, 31, Lav_csp_approximate_trc_gamma$pb\nLav_csp_approximate_trc_gamma$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_csp_approximate_trc_gamma-Lav_csp_approximate_trc_gamma$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_csp_approximate_trc_gamma-Lav_csp_approximate_trc_gamma$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_csp_approximate_trc_gamma() {
	__asm__(".symbol_resolver _av_csp_approximate_trc_gamma");
#if defined(__arm64__)
	return __elf_lazy_av_csp_approximate_trc_gamma;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_csp_approximate_trc_gamma");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_itu_eotf = { 0, "av_csp_itu_eotf" };
extern void __elf_lazy_av_csp_itu_eotf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_csp_itu_eotf\n___elf_lazy_av_csp_itu_eotf:\n\tadrp x16, ___elf_lazy_symbol_av_csp_itu_eotf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_csp_itu_eotf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_itu_eotf = { 0, "av_csp_itu_eotf" };
__asm__(".text\n.align 2\n.globl _av_csp_itu_eotf\n_av_csp_itu_eotf:\n\tmflr r0\n\tbcl 20, 31, Lav_csp_itu_eotf$pb\nLav_csp_itu_eotf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_csp_itu_eotf-Lav_csp_itu_eotf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_csp_itu_eotf-Lav_csp_itu_eotf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_csp_itu_eotf() {
	__asm__(".symbol_resolver _av_csp_itu_eotf");
#if defined(__arm64__)
	return __elf_lazy_av_csp_itu_eotf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_csp_itu_eotf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_itu_eotf_inv = { 0, "av_csp_itu_eotf_inv" };
extern void __elf_lazy_av_csp_itu_eotf_inv(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_csp_itu_eotf_inv\n___elf_lazy_av_csp_itu_eotf_inv:\n\tadrp x16, ___elf_lazy_symbol_av_csp_itu_eotf_inv@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_csp_itu_eotf_inv@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_itu_eotf_inv = { 0, "av_csp_itu_eotf_inv" };
__asm__(".text\n.align 2\n.globl _av_csp_itu_eotf_inv\n_av_csp_itu_eotf_inv:\n\tmflr r0\n\tbcl 20, 31, Lav_csp_itu_eotf_inv$pb\nLav_csp_itu_eotf_inv$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_csp_itu_eotf_inv-Lav_csp_itu_eotf_inv$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_csp_itu_eotf_inv-Lav_csp_itu_eotf_inv$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_csp_itu_eotf_inv() {
	__asm__(".symbol_resolver _av_csp_itu_eotf_inv");
#if defined(__arm64__)
	return __elf_lazy_av_csp_itu_eotf_inv;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_csp_itu_eotf_inv");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_luma_coeffs_from_avcsp = { 0, "av_csp_luma_coeffs_from_avcsp" };
extern void __elf_lazy_av_csp_luma_coeffs_from_avcsp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_csp_luma_coeffs_from_avcsp\n___elf_lazy_av_csp_luma_coeffs_from_avcsp:\n\tadrp x16, ___elf_lazy_symbol_av_csp_luma_coeffs_from_avcsp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_csp_luma_coeffs_from_avcsp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_luma_coeffs_from_avcsp = { 0, "av_csp_luma_coeffs_from_avcsp" };
__asm__(".text\n.align 2\n.globl _av_csp_luma_coeffs_from_avcsp\n_av_csp_luma_coeffs_from_avcsp:\n\tmflr r0\n\tbcl 20, 31, Lav_csp_luma_coeffs_from_avcsp$pb\nLav_csp_luma_coeffs_from_avcsp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_csp_luma_coeffs_from_avcsp-Lav_csp_luma_coeffs_from_avcsp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_csp_luma_coeffs_from_avcsp-Lav_csp_luma_coeffs_from_avcsp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_csp_luma_coeffs_from_avcsp() {
	__asm__(".symbol_resolver _av_csp_luma_coeffs_from_avcsp");
#if defined(__arm64__)
	return __elf_lazy_av_csp_luma_coeffs_from_avcsp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_csp_luma_coeffs_from_avcsp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_primaries_desc_from_id = { 0, "av_csp_primaries_desc_from_id" };
extern void __elf_lazy_av_csp_primaries_desc_from_id(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_csp_primaries_desc_from_id\n___elf_lazy_av_csp_primaries_desc_from_id:\n\tadrp x16, ___elf_lazy_symbol_av_csp_primaries_desc_from_id@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_csp_primaries_desc_from_id@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_primaries_desc_from_id = { 0, "av_csp_primaries_desc_from_id" };
__asm__(".text\n.align 2\n.globl _av_csp_primaries_desc_from_id\n_av_csp_primaries_desc_from_id:\n\tmflr r0\n\tbcl 20, 31, Lav_csp_primaries_desc_from_id$pb\nLav_csp_primaries_desc_from_id$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_csp_primaries_desc_from_id-Lav_csp_primaries_desc_from_id$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_csp_primaries_desc_from_id-Lav_csp_primaries_desc_from_id$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_csp_primaries_desc_from_id() {
	__asm__(".symbol_resolver _av_csp_primaries_desc_from_id");
#if defined(__arm64__)
	return __elf_lazy_av_csp_primaries_desc_from_id;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_csp_primaries_desc_from_id");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_primaries_id_from_desc = { 0, "av_csp_primaries_id_from_desc" };
extern void __elf_lazy_av_csp_primaries_id_from_desc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_csp_primaries_id_from_desc\n___elf_lazy_av_csp_primaries_id_from_desc:\n\tadrp x16, ___elf_lazy_symbol_av_csp_primaries_id_from_desc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_csp_primaries_id_from_desc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_primaries_id_from_desc = { 0, "av_csp_primaries_id_from_desc" };
__asm__(".text\n.align 2\n.globl _av_csp_primaries_id_from_desc\n_av_csp_primaries_id_from_desc:\n\tmflr r0\n\tbcl 20, 31, Lav_csp_primaries_id_from_desc$pb\nLav_csp_primaries_id_from_desc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_csp_primaries_id_from_desc-Lav_csp_primaries_id_from_desc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_csp_primaries_id_from_desc-Lav_csp_primaries_id_from_desc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_csp_primaries_id_from_desc() {
	__asm__(".symbol_resolver _av_csp_primaries_id_from_desc");
#if defined(__arm64__)
	return __elf_lazy_av_csp_primaries_id_from_desc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_csp_primaries_id_from_desc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_trc_func_from_id = { 0, "av_csp_trc_func_from_id" };
extern void __elf_lazy_av_csp_trc_func_from_id(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_csp_trc_func_from_id\n___elf_lazy_av_csp_trc_func_from_id:\n\tadrp x16, ___elf_lazy_symbol_av_csp_trc_func_from_id@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_csp_trc_func_from_id@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_trc_func_from_id = { 0, "av_csp_trc_func_from_id" };
__asm__(".text\n.align 2\n.globl _av_csp_trc_func_from_id\n_av_csp_trc_func_from_id:\n\tmflr r0\n\tbcl 20, 31, Lav_csp_trc_func_from_id$pb\nLav_csp_trc_func_from_id$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_csp_trc_func_from_id-Lav_csp_trc_func_from_id$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_csp_trc_func_from_id-Lav_csp_trc_func_from_id$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_csp_trc_func_from_id() {
	__asm__(".symbol_resolver _av_csp_trc_func_from_id");
#if defined(__arm64__)
	return __elf_lazy_av_csp_trc_func_from_id;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_csp_trc_func_from_id");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_trc_func_inv_from_id = { 0, "av_csp_trc_func_inv_from_id" };
extern void __elf_lazy_av_csp_trc_func_inv_from_id(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_csp_trc_func_inv_from_id\n___elf_lazy_av_csp_trc_func_inv_from_id:\n\tadrp x16, ___elf_lazy_symbol_av_csp_trc_func_inv_from_id@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_csp_trc_func_inv_from_id@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_csp_trc_func_inv_from_id = { 0, "av_csp_trc_func_inv_from_id" };
__asm__(".text\n.align 2\n.globl _av_csp_trc_func_inv_from_id\n_av_csp_trc_func_inv_from_id:\n\tmflr r0\n\tbcl 20, 31, Lav_csp_trc_func_inv_from_id$pb\nLav_csp_trc_func_inv_from_id$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_csp_trc_func_inv_from_id-Lav_csp_trc_func_inv_from_id$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_csp_trc_func_inv_from_id-Lav_csp_trc_func_inv_from_id$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_csp_trc_func_inv_from_id() {
	__asm__(".symbol_resolver _av_csp_trc_func_inv_from_id");
#if defined(__arm64__)
	return __elf_lazy_av_csp_trc_func_inv_from_id;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_csp_trc_func_inv_from_id");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_d2q = { 0, "av_d2q" };
extern void __elf_lazy_av_d2q(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_d2q\n___elf_lazy_av_d2q:\n\tadrp x16, ___elf_lazy_symbol_av_d2q@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_d2q@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_d2q = { 0, "av_d2q" };
__asm__(".text\n.align 2\n.globl _av_d2q\n_av_d2q:\n\tmflr r0\n\tbcl 20, 31, Lav_d2q$pb\nLav_d2q$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_d2q-Lav_d2q$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_d2q-Lav_d2q$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_d2q() {
	__asm__(".symbol_resolver _av_d2q");
#if defined(__arm64__)
	return __elf_lazy_av_d2q;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_d2q");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_default_get_category = { 0, "av_default_get_category" };
extern void __elf_lazy_av_default_get_category(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_default_get_category\n___elf_lazy_av_default_get_category:\n\tadrp x16, ___elf_lazy_symbol_av_default_get_category@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_default_get_category@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_default_get_category = { 0, "av_default_get_category" };
__asm__(".text\n.align 2\n.globl _av_default_get_category\n_av_default_get_category:\n\tmflr r0\n\tbcl 20, 31, Lav_default_get_category$pb\nLav_default_get_category$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_default_get_category-Lav_default_get_category$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_default_get_category-Lav_default_get_category$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_default_get_category() {
	__asm__(".symbol_resolver _av_default_get_category");
#if defined(__arm64__)
	return __elf_lazy_av_default_get_category;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_default_get_category");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_default_item_name = { 0, "av_default_item_name" };
extern void __elf_lazy_av_default_item_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_default_item_name\n___elf_lazy_av_default_item_name:\n\tadrp x16, ___elf_lazy_symbol_av_default_item_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_default_item_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_default_item_name = { 0, "av_default_item_name" };
__asm__(".text\n.align 2\n.globl _av_default_item_name\n_av_default_item_name:\n\tmflr r0\n\tbcl 20, 31, Lav_default_item_name$pb\nLav_default_item_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_default_item_name-Lav_default_item_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_default_item_name-Lav_default_item_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_default_item_name() {
	__asm__(".symbol_resolver _av_default_item_name");
#if defined(__arm64__)
	return __elf_lazy_av_default_item_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_default_item_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_des_alloc = { 0, "av_des_alloc" };
extern void __elf_lazy_av_des_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_des_alloc\n___elf_lazy_av_des_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_des_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_des_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_des_alloc = { 0, "av_des_alloc" };
__asm__(".text\n.align 2\n.globl _av_des_alloc\n_av_des_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_des_alloc$pb\nLav_des_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_des_alloc-Lav_des_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_des_alloc-Lav_des_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_des_alloc() {
	__asm__(".symbol_resolver _av_des_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_des_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_des_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_des_crypt = { 0, "av_des_crypt" };
extern void __elf_lazy_av_des_crypt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_des_crypt\n___elf_lazy_av_des_crypt:\n\tadrp x16, ___elf_lazy_symbol_av_des_crypt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_des_crypt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_des_crypt = { 0, "av_des_crypt" };
__asm__(".text\n.align 2\n.globl _av_des_crypt\n_av_des_crypt:\n\tmflr r0\n\tbcl 20, 31, Lav_des_crypt$pb\nLav_des_crypt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_des_crypt-Lav_des_crypt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_des_crypt-Lav_des_crypt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_des_crypt() {
	__asm__(".symbol_resolver _av_des_crypt");
#if defined(__arm64__)
	return __elf_lazy_av_des_crypt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_des_crypt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_des_init = { 0, "av_des_init" };
extern void __elf_lazy_av_des_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_des_init\n___elf_lazy_av_des_init:\n\tadrp x16, ___elf_lazy_symbol_av_des_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_des_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_des_init = { 0, "av_des_init" };
__asm__(".text\n.align 2\n.globl _av_des_init\n_av_des_init:\n\tmflr r0\n\tbcl 20, 31, Lav_des_init$pb\nLav_des_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_des_init-Lav_des_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_des_init-Lav_des_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_des_init() {
	__asm__(".symbol_resolver _av_des_init");
#if defined(__arm64__)
	return __elf_lazy_av_des_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_des_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_des_mac = { 0, "av_des_mac" };
extern void __elf_lazy_av_des_mac(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_des_mac\n___elf_lazy_av_des_mac:\n\tadrp x16, ___elf_lazy_symbol_av_des_mac@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_des_mac@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_des_mac = { 0, "av_des_mac" };
__asm__(".text\n.align 2\n.globl _av_des_mac\n_av_des_mac:\n\tmflr r0\n\tbcl 20, 31, Lav_des_mac$pb\nLav_des_mac$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_des_mac-Lav_des_mac$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_des_mac-Lav_des_mac$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_des_mac() {
	__asm__(".symbol_resolver _av_des_mac");
#if defined(__arm64__)
	return __elf_lazy_av_des_mac;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_des_mac");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_detection_bbox_alloc = { 0, "av_detection_bbox_alloc" };
extern void __elf_lazy_av_detection_bbox_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_detection_bbox_alloc\n___elf_lazy_av_detection_bbox_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_detection_bbox_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_detection_bbox_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_detection_bbox_alloc = { 0, "av_detection_bbox_alloc" };
__asm__(".text\n.align 2\n.globl _av_detection_bbox_alloc\n_av_detection_bbox_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_detection_bbox_alloc$pb\nLav_detection_bbox_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_detection_bbox_alloc-Lav_detection_bbox_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_detection_bbox_alloc-Lav_detection_bbox_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_detection_bbox_alloc() {
	__asm__(".symbol_resolver _av_detection_bbox_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_detection_bbox_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_detection_bbox_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_detection_bbox_create_side_data = { 0, "av_detection_bbox_create_side_data" };
extern void __elf_lazy_av_detection_bbox_create_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_detection_bbox_create_side_data\n___elf_lazy_av_detection_bbox_create_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_detection_bbox_create_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_detection_bbox_create_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_detection_bbox_create_side_data = { 0, "av_detection_bbox_create_side_data" };
__asm__(".text\n.align 2\n.globl _av_detection_bbox_create_side_data\n_av_detection_bbox_create_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_detection_bbox_create_side_data$pb\nLav_detection_bbox_create_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_detection_bbox_create_side_data-Lav_detection_bbox_create_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_detection_bbox_create_side_data-Lav_detection_bbox_create_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_detection_bbox_create_side_data() {
	__asm__(".symbol_resolver _av_detection_bbox_create_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_detection_bbox_create_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_detection_bbox_create_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_copy = { 0, "av_dict_copy" };
extern void __elf_lazy_av_dict_copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dict_copy\n___elf_lazy_av_dict_copy:\n\tadrp x16, ___elf_lazy_symbol_av_dict_copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dict_copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_copy = { 0, "av_dict_copy" };
__asm__(".text\n.align 2\n.globl _av_dict_copy\n_av_dict_copy:\n\tmflr r0\n\tbcl 20, 31, Lav_dict_copy$pb\nLav_dict_copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dict_copy-Lav_dict_copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dict_copy-Lav_dict_copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dict_copy() {
	__asm__(".symbol_resolver _av_dict_copy");
#if defined(__arm64__)
	return __elf_lazy_av_dict_copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dict_copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_count = { 0, "av_dict_count" };
extern void __elf_lazy_av_dict_count(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dict_count\n___elf_lazy_av_dict_count:\n\tadrp x16, ___elf_lazy_symbol_av_dict_count@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dict_count@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_count = { 0, "av_dict_count" };
__asm__(".text\n.align 2\n.globl _av_dict_count\n_av_dict_count:\n\tmflr r0\n\tbcl 20, 31, Lav_dict_count$pb\nLav_dict_count$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dict_count-Lav_dict_count$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dict_count-Lav_dict_count$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dict_count() {
	__asm__(".symbol_resolver _av_dict_count");
#if defined(__arm64__)
	return __elf_lazy_av_dict_count;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dict_count");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_free = { 0, "av_dict_free" };
extern void __elf_lazy_av_dict_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dict_free\n___elf_lazy_av_dict_free:\n\tadrp x16, ___elf_lazy_symbol_av_dict_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dict_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_free = { 0, "av_dict_free" };
__asm__(".text\n.align 2\n.globl _av_dict_free\n_av_dict_free:\n\tmflr r0\n\tbcl 20, 31, Lav_dict_free$pb\nLav_dict_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dict_free-Lav_dict_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dict_free-Lav_dict_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dict_free() {
	__asm__(".symbol_resolver _av_dict_free");
#if defined(__arm64__)
	return __elf_lazy_av_dict_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dict_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_get = { 0, "av_dict_get" };
extern void __elf_lazy_av_dict_get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dict_get\n___elf_lazy_av_dict_get:\n\tadrp x16, ___elf_lazy_symbol_av_dict_get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dict_get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_get = { 0, "av_dict_get" };
__asm__(".text\n.align 2\n.globl _av_dict_get\n_av_dict_get:\n\tmflr r0\n\tbcl 20, 31, Lav_dict_get$pb\nLav_dict_get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dict_get-Lav_dict_get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dict_get-Lav_dict_get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dict_get() {
	__asm__(".symbol_resolver _av_dict_get");
#if defined(__arm64__)
	return __elf_lazy_av_dict_get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dict_get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_get_string = { 0, "av_dict_get_string" };
extern void __elf_lazy_av_dict_get_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dict_get_string\n___elf_lazy_av_dict_get_string:\n\tadrp x16, ___elf_lazy_symbol_av_dict_get_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dict_get_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_get_string = { 0, "av_dict_get_string" };
__asm__(".text\n.align 2\n.globl _av_dict_get_string\n_av_dict_get_string:\n\tmflr r0\n\tbcl 20, 31, Lav_dict_get_string$pb\nLav_dict_get_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dict_get_string-Lav_dict_get_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dict_get_string-Lav_dict_get_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dict_get_string() {
	__asm__(".symbol_resolver _av_dict_get_string");
#if defined(__arm64__)
	return __elf_lazy_av_dict_get_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dict_get_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_iterate = { 0, "av_dict_iterate" };
extern void __elf_lazy_av_dict_iterate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dict_iterate\n___elf_lazy_av_dict_iterate:\n\tadrp x16, ___elf_lazy_symbol_av_dict_iterate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dict_iterate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_iterate = { 0, "av_dict_iterate" };
__asm__(".text\n.align 2\n.globl _av_dict_iterate\n_av_dict_iterate:\n\tmflr r0\n\tbcl 20, 31, Lav_dict_iterate$pb\nLav_dict_iterate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dict_iterate-Lav_dict_iterate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dict_iterate-Lav_dict_iterate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dict_iterate() {
	__asm__(".symbol_resolver _av_dict_iterate");
#if defined(__arm64__)
	return __elf_lazy_av_dict_iterate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dict_iterate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_parse_string = { 0, "av_dict_parse_string" };
extern void __elf_lazy_av_dict_parse_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dict_parse_string\n___elf_lazy_av_dict_parse_string:\n\tadrp x16, ___elf_lazy_symbol_av_dict_parse_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dict_parse_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_parse_string = { 0, "av_dict_parse_string" };
__asm__(".text\n.align 2\n.globl _av_dict_parse_string\n_av_dict_parse_string:\n\tmflr r0\n\tbcl 20, 31, Lav_dict_parse_string$pb\nLav_dict_parse_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dict_parse_string-Lav_dict_parse_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dict_parse_string-Lav_dict_parse_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dict_parse_string() {
	__asm__(".symbol_resolver _av_dict_parse_string");
#if defined(__arm64__)
	return __elf_lazy_av_dict_parse_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dict_parse_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_set = { 0, "av_dict_set" };
extern void __elf_lazy_av_dict_set(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dict_set\n___elf_lazy_av_dict_set:\n\tadrp x16, ___elf_lazy_symbol_av_dict_set@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dict_set@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_set = { 0, "av_dict_set" };
__asm__(".text\n.align 2\n.globl _av_dict_set\n_av_dict_set:\n\tmflr r0\n\tbcl 20, 31, Lav_dict_set$pb\nLav_dict_set$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dict_set-Lav_dict_set$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dict_set-Lav_dict_set$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dict_set() {
	__asm__(".symbol_resolver _av_dict_set");
#if defined(__arm64__)
	return __elf_lazy_av_dict_set;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dict_set");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_set_int = { 0, "av_dict_set_int" };
extern void __elf_lazy_av_dict_set_int(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dict_set_int\n___elf_lazy_av_dict_set_int:\n\tadrp x16, ___elf_lazy_symbol_av_dict_set_int@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dict_set_int@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dict_set_int = { 0, "av_dict_set_int" };
__asm__(".text\n.align 2\n.globl _av_dict_set_int\n_av_dict_set_int:\n\tmflr r0\n\tbcl 20, 31, Lav_dict_set_int$pb\nLav_dict_set_int$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dict_set_int-Lav_dict_set_int$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dict_set_int-Lav_dict_set_int$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dict_set_int() {
	__asm__(".symbol_resolver _av_dict_set_int");
#if defined(__arm64__)
	return __elf_lazy_av_dict_set_int;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dict_set_int");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dirname = { 0, "av_dirname" };
extern void __elf_lazy_av_dirname(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dirname\n___elf_lazy_av_dirname:\n\tadrp x16, ___elf_lazy_symbol_av_dirname@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dirname@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dirname = { 0, "av_dirname" };
__asm__(".text\n.align 2\n.globl _av_dirname\n_av_dirname:\n\tmflr r0\n\tbcl 20, 31, Lav_dirname$pb\nLav_dirname$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dirname-Lav_dirname$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dirname-Lav_dirname$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dirname() {
	__asm__(".symbol_resolver _av_dirname");
#if defined(__arm64__)
	return __elf_lazy_av_dirname;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dirname");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_display_matrix_flip = { 0, "av_display_matrix_flip" };
extern void __elf_lazy_av_display_matrix_flip(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_display_matrix_flip\n___elf_lazy_av_display_matrix_flip:\n\tadrp x16, ___elf_lazy_symbol_av_display_matrix_flip@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_display_matrix_flip@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_display_matrix_flip = { 0, "av_display_matrix_flip" };
__asm__(".text\n.align 2\n.globl _av_display_matrix_flip\n_av_display_matrix_flip:\n\tmflr r0\n\tbcl 20, 31, Lav_display_matrix_flip$pb\nLav_display_matrix_flip$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_display_matrix_flip-Lav_display_matrix_flip$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_display_matrix_flip-Lav_display_matrix_flip$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_display_matrix_flip() {
	__asm__(".symbol_resolver _av_display_matrix_flip");
#if defined(__arm64__)
	return __elf_lazy_av_display_matrix_flip;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_display_matrix_flip");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_display_rotation_get = { 0, "av_display_rotation_get" };
extern void __elf_lazy_av_display_rotation_get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_display_rotation_get\n___elf_lazy_av_display_rotation_get:\n\tadrp x16, ___elf_lazy_symbol_av_display_rotation_get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_display_rotation_get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_display_rotation_get = { 0, "av_display_rotation_get" };
__asm__(".text\n.align 2\n.globl _av_display_rotation_get\n_av_display_rotation_get:\n\tmflr r0\n\tbcl 20, 31, Lav_display_rotation_get$pb\nLav_display_rotation_get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_display_rotation_get-Lav_display_rotation_get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_display_rotation_get-Lav_display_rotation_get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_display_rotation_get() {
	__asm__(".symbol_resolver _av_display_rotation_get");
#if defined(__arm64__)
	return __elf_lazy_av_display_rotation_get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_display_rotation_get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_display_rotation_set = { 0, "av_display_rotation_set" };
extern void __elf_lazy_av_display_rotation_set(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_display_rotation_set\n___elf_lazy_av_display_rotation_set:\n\tadrp x16, ___elf_lazy_symbol_av_display_rotation_set@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_display_rotation_set@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_display_rotation_set = { 0, "av_display_rotation_set" };
__asm__(".text\n.align 2\n.globl _av_display_rotation_set\n_av_display_rotation_set:\n\tmflr r0\n\tbcl 20, 31, Lav_display_rotation_set$pb\nLav_display_rotation_set$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_display_rotation_set-Lav_display_rotation_set$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_display_rotation_set-Lav_display_rotation_set$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_display_rotation_set() {
	__asm__(".symbol_resolver _av_display_rotation_set");
#if defined(__arm64__)
	return __elf_lazy_av_display_rotation_set;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_display_rotation_set");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_div_i = { 0, "av_div_i" };
extern void __elf_lazy_av_div_i(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_div_i\n___elf_lazy_av_div_i:\n\tadrp x16, ___elf_lazy_symbol_av_div_i@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_div_i@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_div_i = { 0, "av_div_i" };
__asm__(".text\n.align 2\n.globl _av_div_i\n_av_div_i:\n\tmflr r0\n\tbcl 20, 31, Lav_div_i$pb\nLav_div_i$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_div_i-Lav_div_i$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_div_i-Lav_div_i$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_div_i() {
	__asm__(".symbol_resolver _av_div_i");
#if defined(__arm64__)
	return __elf_lazy_av_div_i;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_div_i");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_div_q = { 0, "av_div_q" };
extern void __elf_lazy_av_div_q(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_div_q\n___elf_lazy_av_div_q:\n\tadrp x16, ___elf_lazy_symbol_av_div_q@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_div_q@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_div_q = { 0, "av_div_q" };
__asm__(".text\n.align 2\n.globl _av_div_q\n_av_div_q:\n\tmflr r0\n\tbcl 20, 31, Lav_div_q$pb\nLav_div_q$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_div_q-Lav_div_q$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_div_q-Lav_div_q$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_div_q() {
	__asm__(".symbol_resolver _av_div_q");
#if defined(__arm64__)
	return __elf_lazy_av_div_q;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_div_q");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dovi_alloc = { 0, "av_dovi_alloc" };
extern void __elf_lazy_av_dovi_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dovi_alloc\n___elf_lazy_av_dovi_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_dovi_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dovi_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dovi_alloc = { 0, "av_dovi_alloc" };
__asm__(".text\n.align 2\n.globl _av_dovi_alloc\n_av_dovi_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_dovi_alloc$pb\nLav_dovi_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dovi_alloc-Lav_dovi_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dovi_alloc-Lav_dovi_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dovi_alloc() {
	__asm__(".symbol_resolver _av_dovi_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_dovi_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dovi_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dovi_find_level = { 0, "av_dovi_find_level" };
extern void __elf_lazy_av_dovi_find_level(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dovi_find_level\n___elf_lazy_av_dovi_find_level:\n\tadrp x16, ___elf_lazy_symbol_av_dovi_find_level@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dovi_find_level@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dovi_find_level = { 0, "av_dovi_find_level" };
__asm__(".text\n.align 2\n.globl _av_dovi_find_level\n_av_dovi_find_level:\n\tmflr r0\n\tbcl 20, 31, Lav_dovi_find_level$pb\nLav_dovi_find_level$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dovi_find_level-Lav_dovi_find_level$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dovi_find_level-Lav_dovi_find_level$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dovi_find_level() {
	__asm__(".symbol_resolver _av_dovi_find_level");
#if defined(__arm64__)
	return __elf_lazy_av_dovi_find_level;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dovi_find_level");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dovi_metadata_alloc = { 0, "av_dovi_metadata_alloc" };
extern void __elf_lazy_av_dovi_metadata_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dovi_metadata_alloc\n___elf_lazy_av_dovi_metadata_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_dovi_metadata_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dovi_metadata_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dovi_metadata_alloc = { 0, "av_dovi_metadata_alloc" };
__asm__(".text\n.align 2\n.globl _av_dovi_metadata_alloc\n_av_dovi_metadata_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_dovi_metadata_alloc$pb\nLav_dovi_metadata_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dovi_metadata_alloc-Lav_dovi_metadata_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dovi_metadata_alloc-Lav_dovi_metadata_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dovi_metadata_alloc() {
	__asm__(".symbol_resolver _av_dovi_metadata_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_dovi_metadata_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dovi_metadata_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_downmix_info_update_side_data = { 0, "av_downmix_info_update_side_data" };
extern void __elf_lazy_av_downmix_info_update_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_downmix_info_update_side_data\n___elf_lazy_av_downmix_info_update_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_downmix_info_update_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_downmix_info_update_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_downmix_info_update_side_data = { 0, "av_downmix_info_update_side_data" };
__asm__(".text\n.align 2\n.globl _av_downmix_info_update_side_data\n_av_downmix_info_update_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_downmix_info_update_side_data$pb\nLav_downmix_info_update_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_downmix_info_update_side_data-Lav_downmix_info_update_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_downmix_info_update_side_data-Lav_downmix_info_update_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_downmix_info_update_side_data() {
	__asm__(".symbol_resolver _av_downmix_info_update_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_downmix_info_update_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_downmix_info_update_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynamic_hdr_plus_alloc = { 0, "av_dynamic_hdr_plus_alloc" };
extern void __elf_lazy_av_dynamic_hdr_plus_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dynamic_hdr_plus_alloc\n___elf_lazy_av_dynamic_hdr_plus_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_dynamic_hdr_plus_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dynamic_hdr_plus_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynamic_hdr_plus_alloc = { 0, "av_dynamic_hdr_plus_alloc" };
__asm__(".text\n.align 2\n.globl _av_dynamic_hdr_plus_alloc\n_av_dynamic_hdr_plus_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_dynamic_hdr_plus_alloc$pb\nLav_dynamic_hdr_plus_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dynamic_hdr_plus_alloc-Lav_dynamic_hdr_plus_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dynamic_hdr_plus_alloc-Lav_dynamic_hdr_plus_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dynamic_hdr_plus_alloc() {
	__asm__(".symbol_resolver _av_dynamic_hdr_plus_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_dynamic_hdr_plus_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dynamic_hdr_plus_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynamic_hdr_plus_create_side_data = { 0, "av_dynamic_hdr_plus_create_side_data" };
extern void __elf_lazy_av_dynamic_hdr_plus_create_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dynamic_hdr_plus_create_side_data\n___elf_lazy_av_dynamic_hdr_plus_create_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_dynamic_hdr_plus_create_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dynamic_hdr_plus_create_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynamic_hdr_plus_create_side_data = { 0, "av_dynamic_hdr_plus_create_side_data" };
__asm__(".text\n.align 2\n.globl _av_dynamic_hdr_plus_create_side_data\n_av_dynamic_hdr_plus_create_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_dynamic_hdr_plus_create_side_data$pb\nLav_dynamic_hdr_plus_create_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dynamic_hdr_plus_create_side_data-Lav_dynamic_hdr_plus_create_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dynamic_hdr_plus_create_side_data-Lav_dynamic_hdr_plus_create_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dynamic_hdr_plus_create_side_data() {
	__asm__(".symbol_resolver _av_dynamic_hdr_plus_create_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_dynamic_hdr_plus_create_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dynamic_hdr_plus_create_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynamic_hdr_plus_from_t35 = { 0, "av_dynamic_hdr_plus_from_t35" };
extern void __elf_lazy_av_dynamic_hdr_plus_from_t35(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dynamic_hdr_plus_from_t35\n___elf_lazy_av_dynamic_hdr_plus_from_t35:\n\tadrp x16, ___elf_lazy_symbol_av_dynamic_hdr_plus_from_t35@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dynamic_hdr_plus_from_t35@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynamic_hdr_plus_from_t35 = { 0, "av_dynamic_hdr_plus_from_t35" };
__asm__(".text\n.align 2\n.globl _av_dynamic_hdr_plus_from_t35\n_av_dynamic_hdr_plus_from_t35:\n\tmflr r0\n\tbcl 20, 31, Lav_dynamic_hdr_plus_from_t35$pb\nLav_dynamic_hdr_plus_from_t35$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dynamic_hdr_plus_from_t35-Lav_dynamic_hdr_plus_from_t35$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dynamic_hdr_plus_from_t35-Lav_dynamic_hdr_plus_from_t35$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dynamic_hdr_plus_from_t35() {
	__asm__(".symbol_resolver _av_dynamic_hdr_plus_from_t35");
#if defined(__arm64__)
	return __elf_lazy_av_dynamic_hdr_plus_from_t35;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dynamic_hdr_plus_from_t35");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynamic_hdr_plus_to_t35 = { 0, "av_dynamic_hdr_plus_to_t35" };
extern void __elf_lazy_av_dynamic_hdr_plus_to_t35(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dynamic_hdr_plus_to_t35\n___elf_lazy_av_dynamic_hdr_plus_to_t35:\n\tadrp x16, ___elf_lazy_symbol_av_dynamic_hdr_plus_to_t35@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dynamic_hdr_plus_to_t35@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynamic_hdr_plus_to_t35 = { 0, "av_dynamic_hdr_plus_to_t35" };
__asm__(".text\n.align 2\n.globl _av_dynamic_hdr_plus_to_t35\n_av_dynamic_hdr_plus_to_t35:\n\tmflr r0\n\tbcl 20, 31, Lav_dynamic_hdr_plus_to_t35$pb\nLav_dynamic_hdr_plus_to_t35$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dynamic_hdr_plus_to_t35-Lav_dynamic_hdr_plus_to_t35$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dynamic_hdr_plus_to_t35-Lav_dynamic_hdr_plus_to_t35$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dynamic_hdr_plus_to_t35() {
	__asm__(".symbol_resolver _av_dynamic_hdr_plus_to_t35");
#if defined(__arm64__)
	return __elf_lazy_av_dynamic_hdr_plus_to_t35;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dynamic_hdr_plus_to_t35");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynamic_hdr_vivid_alloc = { 0, "av_dynamic_hdr_vivid_alloc" };
extern void __elf_lazy_av_dynamic_hdr_vivid_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dynamic_hdr_vivid_alloc\n___elf_lazy_av_dynamic_hdr_vivid_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_dynamic_hdr_vivid_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dynamic_hdr_vivid_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynamic_hdr_vivid_alloc = { 0, "av_dynamic_hdr_vivid_alloc" };
__asm__(".text\n.align 2\n.globl _av_dynamic_hdr_vivid_alloc\n_av_dynamic_hdr_vivid_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_dynamic_hdr_vivid_alloc$pb\nLav_dynamic_hdr_vivid_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dynamic_hdr_vivid_alloc-Lav_dynamic_hdr_vivid_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dynamic_hdr_vivid_alloc-Lav_dynamic_hdr_vivid_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dynamic_hdr_vivid_alloc() {
	__asm__(".symbol_resolver _av_dynamic_hdr_vivid_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_dynamic_hdr_vivid_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dynamic_hdr_vivid_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynamic_hdr_vivid_create_side_data = { 0, "av_dynamic_hdr_vivid_create_side_data" };
extern void __elf_lazy_av_dynamic_hdr_vivid_create_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dynamic_hdr_vivid_create_side_data\n___elf_lazy_av_dynamic_hdr_vivid_create_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_dynamic_hdr_vivid_create_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dynamic_hdr_vivid_create_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynamic_hdr_vivid_create_side_data = { 0, "av_dynamic_hdr_vivid_create_side_data" };
__asm__(".text\n.align 2\n.globl _av_dynamic_hdr_vivid_create_side_data\n_av_dynamic_hdr_vivid_create_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_dynamic_hdr_vivid_create_side_data$pb\nLav_dynamic_hdr_vivid_create_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dynamic_hdr_vivid_create_side_data-Lav_dynamic_hdr_vivid_create_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dynamic_hdr_vivid_create_side_data-Lav_dynamic_hdr_vivid_create_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dynamic_hdr_vivid_create_side_data() {
	__asm__(".symbol_resolver _av_dynamic_hdr_vivid_create_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_dynamic_hdr_vivid_create_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dynamic_hdr_vivid_create_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynarray2_add = { 0, "av_dynarray2_add" };
extern void __elf_lazy_av_dynarray2_add(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dynarray2_add\n___elf_lazy_av_dynarray2_add:\n\tadrp x16, ___elf_lazy_symbol_av_dynarray2_add@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dynarray2_add@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynarray2_add = { 0, "av_dynarray2_add" };
__asm__(".text\n.align 2\n.globl _av_dynarray2_add\n_av_dynarray2_add:\n\tmflr r0\n\tbcl 20, 31, Lav_dynarray2_add$pb\nLav_dynarray2_add$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dynarray2_add-Lav_dynarray2_add$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dynarray2_add-Lav_dynarray2_add$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dynarray2_add() {
	__asm__(".symbol_resolver _av_dynarray2_add");
#if defined(__arm64__)
	return __elf_lazy_av_dynarray2_add;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dynarray2_add");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynarray_add = { 0, "av_dynarray_add" };
extern void __elf_lazy_av_dynarray_add(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dynarray_add\n___elf_lazy_av_dynarray_add:\n\tadrp x16, ___elf_lazy_symbol_av_dynarray_add@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dynarray_add@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynarray_add = { 0, "av_dynarray_add" };
__asm__(".text\n.align 2\n.globl _av_dynarray_add\n_av_dynarray_add:\n\tmflr r0\n\tbcl 20, 31, Lav_dynarray_add$pb\nLav_dynarray_add$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dynarray_add-Lav_dynarray_add$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dynarray_add-Lav_dynarray_add$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dynarray_add() {
	__asm__(".symbol_resolver _av_dynarray_add");
#if defined(__arm64__)
	return __elf_lazy_av_dynarray_add;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dynarray_add");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynarray_add_nofree = { 0, "av_dynarray_add_nofree" };
extern void __elf_lazy_av_dynarray_add_nofree(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dynarray_add_nofree\n___elf_lazy_av_dynarray_add_nofree:\n\tadrp x16, ___elf_lazy_symbol_av_dynarray_add_nofree@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dynarray_add_nofree@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dynarray_add_nofree = { 0, "av_dynarray_add_nofree" };
__asm__(".text\n.align 2\n.globl _av_dynarray_add_nofree\n_av_dynarray_add_nofree:\n\tmflr r0\n\tbcl 20, 31, Lav_dynarray_add_nofree$pb\nLav_dynarray_add_nofree$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dynarray_add_nofree-Lav_dynarray_add_nofree$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dynarray_add_nofree-Lav_dynarray_add_nofree$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dynarray_add_nofree() {
	__asm__(".symbol_resolver _av_dynarray_add_nofree");
#if defined(__arm64__)
	return __elf_lazy_av_dynarray_add_nofree;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dynarray_add_nofree");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_info_add_side_data = { 0, "av_encryption_info_add_side_data" };
extern void __elf_lazy_av_encryption_info_add_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_encryption_info_add_side_data\n___elf_lazy_av_encryption_info_add_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_encryption_info_add_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_encryption_info_add_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_info_add_side_data = { 0, "av_encryption_info_add_side_data" };
__asm__(".text\n.align 2\n.globl _av_encryption_info_add_side_data\n_av_encryption_info_add_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_encryption_info_add_side_data$pb\nLav_encryption_info_add_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_encryption_info_add_side_data-Lav_encryption_info_add_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_encryption_info_add_side_data-Lav_encryption_info_add_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_encryption_info_add_side_data() {
	__asm__(".symbol_resolver _av_encryption_info_add_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_encryption_info_add_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_encryption_info_add_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_info_alloc = { 0, "av_encryption_info_alloc" };
extern void __elf_lazy_av_encryption_info_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_encryption_info_alloc\n___elf_lazy_av_encryption_info_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_encryption_info_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_encryption_info_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_info_alloc = { 0, "av_encryption_info_alloc" };
__asm__(".text\n.align 2\n.globl _av_encryption_info_alloc\n_av_encryption_info_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_encryption_info_alloc$pb\nLav_encryption_info_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_encryption_info_alloc-Lav_encryption_info_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_encryption_info_alloc-Lav_encryption_info_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_encryption_info_alloc() {
	__asm__(".symbol_resolver _av_encryption_info_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_encryption_info_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_encryption_info_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_info_clone = { 0, "av_encryption_info_clone" };
extern void __elf_lazy_av_encryption_info_clone(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_encryption_info_clone\n___elf_lazy_av_encryption_info_clone:\n\tadrp x16, ___elf_lazy_symbol_av_encryption_info_clone@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_encryption_info_clone@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_info_clone = { 0, "av_encryption_info_clone" };
__asm__(".text\n.align 2\n.globl _av_encryption_info_clone\n_av_encryption_info_clone:\n\tmflr r0\n\tbcl 20, 31, Lav_encryption_info_clone$pb\nLav_encryption_info_clone$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_encryption_info_clone-Lav_encryption_info_clone$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_encryption_info_clone-Lav_encryption_info_clone$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_encryption_info_clone() {
	__asm__(".symbol_resolver _av_encryption_info_clone");
#if defined(__arm64__)
	return __elf_lazy_av_encryption_info_clone;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_encryption_info_clone");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_info_free = { 0, "av_encryption_info_free" };
extern void __elf_lazy_av_encryption_info_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_encryption_info_free\n___elf_lazy_av_encryption_info_free:\n\tadrp x16, ___elf_lazy_symbol_av_encryption_info_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_encryption_info_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_info_free = { 0, "av_encryption_info_free" };
__asm__(".text\n.align 2\n.globl _av_encryption_info_free\n_av_encryption_info_free:\n\tmflr r0\n\tbcl 20, 31, Lav_encryption_info_free$pb\nLav_encryption_info_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_encryption_info_free-Lav_encryption_info_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_encryption_info_free-Lav_encryption_info_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_encryption_info_free() {
	__asm__(".symbol_resolver _av_encryption_info_free");
#if defined(__arm64__)
	return __elf_lazy_av_encryption_info_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_encryption_info_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_info_get_side_data = { 0, "av_encryption_info_get_side_data" };
extern void __elf_lazy_av_encryption_info_get_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_encryption_info_get_side_data\n___elf_lazy_av_encryption_info_get_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_encryption_info_get_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_encryption_info_get_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_info_get_side_data = { 0, "av_encryption_info_get_side_data" };
__asm__(".text\n.align 2\n.globl _av_encryption_info_get_side_data\n_av_encryption_info_get_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_encryption_info_get_side_data$pb\nLav_encryption_info_get_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_encryption_info_get_side_data-Lav_encryption_info_get_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_encryption_info_get_side_data-Lav_encryption_info_get_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_encryption_info_get_side_data() {
	__asm__(".symbol_resolver _av_encryption_info_get_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_encryption_info_get_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_encryption_info_get_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_init_info_add_side_data = { 0, "av_encryption_init_info_add_side_data" };
extern void __elf_lazy_av_encryption_init_info_add_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_encryption_init_info_add_side_data\n___elf_lazy_av_encryption_init_info_add_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_encryption_init_info_add_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_encryption_init_info_add_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_init_info_add_side_data = { 0, "av_encryption_init_info_add_side_data" };
__asm__(".text\n.align 2\n.globl _av_encryption_init_info_add_side_data\n_av_encryption_init_info_add_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_encryption_init_info_add_side_data$pb\nLav_encryption_init_info_add_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_encryption_init_info_add_side_data-Lav_encryption_init_info_add_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_encryption_init_info_add_side_data-Lav_encryption_init_info_add_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_encryption_init_info_add_side_data() {
	__asm__(".symbol_resolver _av_encryption_init_info_add_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_encryption_init_info_add_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_encryption_init_info_add_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_init_info_alloc = { 0, "av_encryption_init_info_alloc" };
extern void __elf_lazy_av_encryption_init_info_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_encryption_init_info_alloc\n___elf_lazy_av_encryption_init_info_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_encryption_init_info_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_encryption_init_info_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_init_info_alloc = { 0, "av_encryption_init_info_alloc" };
__asm__(".text\n.align 2\n.globl _av_encryption_init_info_alloc\n_av_encryption_init_info_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_encryption_init_info_alloc$pb\nLav_encryption_init_info_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_encryption_init_info_alloc-Lav_encryption_init_info_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_encryption_init_info_alloc-Lav_encryption_init_info_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_encryption_init_info_alloc() {
	__asm__(".symbol_resolver _av_encryption_init_info_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_encryption_init_info_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_encryption_init_info_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_init_info_free = { 0, "av_encryption_init_info_free" };
extern void __elf_lazy_av_encryption_init_info_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_encryption_init_info_free\n___elf_lazy_av_encryption_init_info_free:\n\tadrp x16, ___elf_lazy_symbol_av_encryption_init_info_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_encryption_init_info_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_init_info_free = { 0, "av_encryption_init_info_free" };
__asm__(".text\n.align 2\n.globl _av_encryption_init_info_free\n_av_encryption_init_info_free:\n\tmflr r0\n\tbcl 20, 31, Lav_encryption_init_info_free$pb\nLav_encryption_init_info_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_encryption_init_info_free-Lav_encryption_init_info_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_encryption_init_info_free-Lav_encryption_init_info_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_encryption_init_info_free() {
	__asm__(".symbol_resolver _av_encryption_init_info_free");
#if defined(__arm64__)
	return __elf_lazy_av_encryption_init_info_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_encryption_init_info_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_init_info_get_side_data = { 0, "av_encryption_init_info_get_side_data" };
extern void __elf_lazy_av_encryption_init_info_get_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_encryption_init_info_get_side_data\n___elf_lazy_av_encryption_init_info_get_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_encryption_init_info_get_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_encryption_init_info_get_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_encryption_init_info_get_side_data = { 0, "av_encryption_init_info_get_side_data" };
__asm__(".text\n.align 2\n.globl _av_encryption_init_info_get_side_data\n_av_encryption_init_info_get_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_encryption_init_info_get_side_data$pb\nLav_encryption_init_info_get_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_encryption_init_info_get_side_data-Lav_encryption_init_info_get_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_encryption_init_info_get_side_data-Lav_encryption_init_info_get_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_encryption_init_info_get_side_data() {
	__asm__(".symbol_resolver _av_encryption_init_info_get_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_encryption_init_info_get_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_encryption_init_info_get_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_escape = { 0, "av_escape" };
extern void __elf_lazy_av_escape(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_escape\n___elf_lazy_av_escape:\n\tadrp x16, ___elf_lazy_symbol_av_escape@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_escape@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_escape = { 0, "av_escape" };
__asm__(".text\n.align 2\n.globl _av_escape\n_av_escape:\n\tmflr r0\n\tbcl 20, 31, Lav_escape$pb\nLav_escape$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_escape-Lav_escape$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_escape-Lav_escape$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_escape() {
	__asm__(".symbol_resolver _av_escape");
#if defined(__arm64__)
	return __elf_lazy_av_escape;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_escape");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_executor_alloc = { 0, "av_executor_alloc" };
extern void __elf_lazy_av_executor_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_executor_alloc\n___elf_lazy_av_executor_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_executor_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_executor_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_executor_alloc = { 0, "av_executor_alloc" };
__asm__(".text\n.align 2\n.globl _av_executor_alloc\n_av_executor_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_executor_alloc$pb\nLav_executor_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_executor_alloc-Lav_executor_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_executor_alloc-Lav_executor_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_executor_alloc() {
	__asm__(".symbol_resolver _av_executor_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_executor_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_executor_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_executor_execute = { 0, "av_executor_execute" };
extern void __elf_lazy_av_executor_execute(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_executor_execute\n___elf_lazy_av_executor_execute:\n\tadrp x16, ___elf_lazy_symbol_av_executor_execute@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_executor_execute@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_executor_execute = { 0, "av_executor_execute" };
__asm__(".text\n.align 2\n.globl _av_executor_execute\n_av_executor_execute:\n\tmflr r0\n\tbcl 20, 31, Lav_executor_execute$pb\nLav_executor_execute$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_executor_execute-Lav_executor_execute$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_executor_execute-Lav_executor_execute$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_executor_execute() {
	__asm__(".symbol_resolver _av_executor_execute");
#if defined(__arm64__)
	return __elf_lazy_av_executor_execute;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_executor_execute");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_executor_free = { 0, "av_executor_free" };
extern void __elf_lazy_av_executor_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_executor_free\n___elf_lazy_av_executor_free:\n\tadrp x16, ___elf_lazy_symbol_av_executor_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_executor_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_executor_free = { 0, "av_executor_free" };
__asm__(".text\n.align 2\n.globl _av_executor_free\n_av_executor_free:\n\tmflr r0\n\tbcl 20, 31, Lav_executor_free$pb\nLav_executor_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_executor_free-Lav_executor_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_executor_free-Lav_executor_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_executor_free() {
	__asm__(".symbol_resolver _av_executor_free");
#if defined(__arm64__)
	return __elf_lazy_av_executor_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_executor_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_expr_count_func = { 0, "av_expr_count_func" };
extern void __elf_lazy_av_expr_count_func(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_expr_count_func\n___elf_lazy_av_expr_count_func:\n\tadrp x16, ___elf_lazy_symbol_av_expr_count_func@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_expr_count_func@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_expr_count_func = { 0, "av_expr_count_func" };
__asm__(".text\n.align 2\n.globl _av_expr_count_func\n_av_expr_count_func:\n\tmflr r0\n\tbcl 20, 31, Lav_expr_count_func$pb\nLav_expr_count_func$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_expr_count_func-Lav_expr_count_func$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_expr_count_func-Lav_expr_count_func$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_expr_count_func() {
	__asm__(".symbol_resolver _av_expr_count_func");
#if defined(__arm64__)
	return __elf_lazy_av_expr_count_func;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_expr_count_func");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_expr_count_vars = { 0, "av_expr_count_vars" };
extern void __elf_lazy_av_expr_count_vars(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_expr_count_vars\n___elf_lazy_av_expr_count_vars:\n\tadrp x16, ___elf_lazy_symbol_av_expr_count_vars@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_expr_count_vars@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_expr_count_vars = { 0, "av_expr_count_vars" };
__asm__(".text\n.align 2\n.globl _av_expr_count_vars\n_av_expr_count_vars:\n\tmflr r0\n\tbcl 20, 31, Lav_expr_count_vars$pb\nLav_expr_count_vars$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_expr_count_vars-Lav_expr_count_vars$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_expr_count_vars-Lav_expr_count_vars$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_expr_count_vars() {
	__asm__(".symbol_resolver _av_expr_count_vars");
#if defined(__arm64__)
	return __elf_lazy_av_expr_count_vars;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_expr_count_vars");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_expr_eval = { 0, "av_expr_eval" };
extern void __elf_lazy_av_expr_eval(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_expr_eval\n___elf_lazy_av_expr_eval:\n\tadrp x16, ___elf_lazy_symbol_av_expr_eval@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_expr_eval@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_expr_eval = { 0, "av_expr_eval" };
__asm__(".text\n.align 2\n.globl _av_expr_eval\n_av_expr_eval:\n\tmflr r0\n\tbcl 20, 31, Lav_expr_eval$pb\nLav_expr_eval$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_expr_eval-Lav_expr_eval$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_expr_eval-Lav_expr_eval$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_expr_eval() {
	__asm__(".symbol_resolver _av_expr_eval");
#if defined(__arm64__)
	return __elf_lazy_av_expr_eval;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_expr_eval");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_expr_free = { 0, "av_expr_free" };
extern void __elf_lazy_av_expr_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_expr_free\n___elf_lazy_av_expr_free:\n\tadrp x16, ___elf_lazy_symbol_av_expr_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_expr_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_expr_free = { 0, "av_expr_free" };
__asm__(".text\n.align 2\n.globl _av_expr_free\n_av_expr_free:\n\tmflr r0\n\tbcl 20, 31, Lav_expr_free$pb\nLav_expr_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_expr_free-Lav_expr_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_expr_free-Lav_expr_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_expr_free() {
	__asm__(".symbol_resolver _av_expr_free");
#if defined(__arm64__)
	return __elf_lazy_av_expr_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_expr_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_expr_parse = { 0, "av_expr_parse" };
extern void __elf_lazy_av_expr_parse(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_expr_parse\n___elf_lazy_av_expr_parse:\n\tadrp x16, ___elf_lazy_symbol_av_expr_parse@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_expr_parse@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_expr_parse = { 0, "av_expr_parse" };
__asm__(".text\n.align 2\n.globl _av_expr_parse\n_av_expr_parse:\n\tmflr r0\n\tbcl 20, 31, Lav_expr_parse$pb\nLav_expr_parse$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_expr_parse-Lav_expr_parse$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_expr_parse-Lav_expr_parse$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_expr_parse() {
	__asm__(".symbol_resolver _av_expr_parse");
#if defined(__arm64__)
	return __elf_lazy_av_expr_parse;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_expr_parse");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_expr_parse_and_eval = { 0, "av_expr_parse_and_eval" };
extern void __elf_lazy_av_expr_parse_and_eval(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_expr_parse_and_eval\n___elf_lazy_av_expr_parse_and_eval:\n\tadrp x16, ___elf_lazy_symbol_av_expr_parse_and_eval@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_expr_parse_and_eval@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_expr_parse_and_eval = { 0, "av_expr_parse_and_eval" };
__asm__(".text\n.align 2\n.globl _av_expr_parse_and_eval\n_av_expr_parse_and_eval:\n\tmflr r0\n\tbcl 20, 31, Lav_expr_parse_and_eval$pb\nLav_expr_parse_and_eval$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_expr_parse_and_eval-Lav_expr_parse_and_eval$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_expr_parse_and_eval-Lav_expr_parse_and_eval$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_expr_parse_and_eval() {
	__asm__(".symbol_resolver _av_expr_parse_and_eval");
#if defined(__arm64__)
	return __elf_lazy_av_expr_parse_and_eval;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_expr_parse_and_eval");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fast_malloc = { 0, "av_fast_malloc" };
extern void __elf_lazy_av_fast_malloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fast_malloc\n___elf_lazy_av_fast_malloc:\n\tadrp x16, ___elf_lazy_symbol_av_fast_malloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fast_malloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fast_malloc = { 0, "av_fast_malloc" };
__asm__(".text\n.align 2\n.globl _av_fast_malloc\n_av_fast_malloc:\n\tmflr r0\n\tbcl 20, 31, Lav_fast_malloc$pb\nLav_fast_malloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fast_malloc-Lav_fast_malloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fast_malloc-Lav_fast_malloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fast_malloc() {
	__asm__(".symbol_resolver _av_fast_malloc");
#if defined(__arm64__)
	return __elf_lazy_av_fast_malloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fast_malloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fast_mallocz = { 0, "av_fast_mallocz" };
extern void __elf_lazy_av_fast_mallocz(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fast_mallocz\n___elf_lazy_av_fast_mallocz:\n\tadrp x16, ___elf_lazy_symbol_av_fast_mallocz@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fast_mallocz@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fast_mallocz = { 0, "av_fast_mallocz" };
__asm__(".text\n.align 2\n.globl _av_fast_mallocz\n_av_fast_mallocz:\n\tmflr r0\n\tbcl 20, 31, Lav_fast_mallocz$pb\nLav_fast_mallocz$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fast_mallocz-Lav_fast_mallocz$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fast_mallocz-Lav_fast_mallocz$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fast_mallocz() {
	__asm__(".symbol_resolver _av_fast_mallocz");
#if defined(__arm64__)
	return __elf_lazy_av_fast_mallocz;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fast_mallocz");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fast_realloc = { 0, "av_fast_realloc" };
extern void __elf_lazy_av_fast_realloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fast_realloc\n___elf_lazy_av_fast_realloc:\n\tadrp x16, ___elf_lazy_symbol_av_fast_realloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fast_realloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fast_realloc = { 0, "av_fast_realloc" };
__asm__(".text\n.align 2\n.globl _av_fast_realloc\n_av_fast_realloc:\n\tmflr r0\n\tbcl 20, 31, Lav_fast_realloc$pb\nLav_fast_realloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fast_realloc-Lav_fast_realloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fast_realloc-Lav_fast_realloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fast_realloc() {
	__asm__(".symbol_resolver _av_fast_realloc");
#if defined(__arm64__)
	return __elf_lazy_av_fast_realloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fast_realloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_alloc2 = { 0, "av_fifo_alloc2" };
extern void __elf_lazy_av_fifo_alloc2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fifo_alloc2\n___elf_lazy_av_fifo_alloc2:\n\tadrp x16, ___elf_lazy_symbol_av_fifo_alloc2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fifo_alloc2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_alloc2 = { 0, "av_fifo_alloc2" };
__asm__(".text\n.align 2\n.globl _av_fifo_alloc2\n_av_fifo_alloc2:\n\tmflr r0\n\tbcl 20, 31, Lav_fifo_alloc2$pb\nLav_fifo_alloc2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fifo_alloc2-Lav_fifo_alloc2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fifo_alloc2-Lav_fifo_alloc2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fifo_alloc2() {
	__asm__(".symbol_resolver _av_fifo_alloc2");
#if defined(__arm64__)
	return __elf_lazy_av_fifo_alloc2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fifo_alloc2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_auto_grow_limit = { 0, "av_fifo_auto_grow_limit" };
extern void __elf_lazy_av_fifo_auto_grow_limit(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fifo_auto_grow_limit\n___elf_lazy_av_fifo_auto_grow_limit:\n\tadrp x16, ___elf_lazy_symbol_av_fifo_auto_grow_limit@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fifo_auto_grow_limit@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_auto_grow_limit = { 0, "av_fifo_auto_grow_limit" };
__asm__(".text\n.align 2\n.globl _av_fifo_auto_grow_limit\n_av_fifo_auto_grow_limit:\n\tmflr r0\n\tbcl 20, 31, Lav_fifo_auto_grow_limit$pb\nLav_fifo_auto_grow_limit$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fifo_auto_grow_limit-Lav_fifo_auto_grow_limit$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fifo_auto_grow_limit-Lav_fifo_auto_grow_limit$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fifo_auto_grow_limit() {
	__asm__(".symbol_resolver _av_fifo_auto_grow_limit");
#if defined(__arm64__)
	return __elf_lazy_av_fifo_auto_grow_limit;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fifo_auto_grow_limit");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_can_read = { 0, "av_fifo_can_read" };
extern void __elf_lazy_av_fifo_can_read(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fifo_can_read\n___elf_lazy_av_fifo_can_read:\n\tadrp x16, ___elf_lazy_symbol_av_fifo_can_read@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fifo_can_read@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_can_read = { 0, "av_fifo_can_read" };
__asm__(".text\n.align 2\n.globl _av_fifo_can_read\n_av_fifo_can_read:\n\tmflr r0\n\tbcl 20, 31, Lav_fifo_can_read$pb\nLav_fifo_can_read$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fifo_can_read-Lav_fifo_can_read$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fifo_can_read-Lav_fifo_can_read$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fifo_can_read() {
	__asm__(".symbol_resolver _av_fifo_can_read");
#if defined(__arm64__)
	return __elf_lazy_av_fifo_can_read;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fifo_can_read");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_can_write = { 0, "av_fifo_can_write" };
extern void __elf_lazy_av_fifo_can_write(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fifo_can_write\n___elf_lazy_av_fifo_can_write:\n\tadrp x16, ___elf_lazy_symbol_av_fifo_can_write@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fifo_can_write@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_can_write = { 0, "av_fifo_can_write" };
__asm__(".text\n.align 2\n.globl _av_fifo_can_write\n_av_fifo_can_write:\n\tmflr r0\n\tbcl 20, 31, Lav_fifo_can_write$pb\nLav_fifo_can_write$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fifo_can_write-Lav_fifo_can_write$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fifo_can_write-Lav_fifo_can_write$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fifo_can_write() {
	__asm__(".symbol_resolver _av_fifo_can_write");
#if defined(__arm64__)
	return __elf_lazy_av_fifo_can_write;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fifo_can_write");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_drain2 = { 0, "av_fifo_drain2" };
extern void __elf_lazy_av_fifo_drain2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fifo_drain2\n___elf_lazy_av_fifo_drain2:\n\tadrp x16, ___elf_lazy_symbol_av_fifo_drain2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fifo_drain2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_drain2 = { 0, "av_fifo_drain2" };
__asm__(".text\n.align 2\n.globl _av_fifo_drain2\n_av_fifo_drain2:\n\tmflr r0\n\tbcl 20, 31, Lav_fifo_drain2$pb\nLav_fifo_drain2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fifo_drain2-Lav_fifo_drain2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fifo_drain2-Lav_fifo_drain2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fifo_drain2() {
	__asm__(".symbol_resolver _av_fifo_drain2");
#if defined(__arm64__)
	return __elf_lazy_av_fifo_drain2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fifo_drain2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_elem_size = { 0, "av_fifo_elem_size" };
extern void __elf_lazy_av_fifo_elem_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fifo_elem_size\n___elf_lazy_av_fifo_elem_size:\n\tadrp x16, ___elf_lazy_symbol_av_fifo_elem_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fifo_elem_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_elem_size = { 0, "av_fifo_elem_size" };
__asm__(".text\n.align 2\n.globl _av_fifo_elem_size\n_av_fifo_elem_size:\n\tmflr r0\n\tbcl 20, 31, Lav_fifo_elem_size$pb\nLav_fifo_elem_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fifo_elem_size-Lav_fifo_elem_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fifo_elem_size-Lav_fifo_elem_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fifo_elem_size() {
	__asm__(".symbol_resolver _av_fifo_elem_size");
#if defined(__arm64__)
	return __elf_lazy_av_fifo_elem_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fifo_elem_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_freep2 = { 0, "av_fifo_freep2" };
extern void __elf_lazy_av_fifo_freep2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fifo_freep2\n___elf_lazy_av_fifo_freep2:\n\tadrp x16, ___elf_lazy_symbol_av_fifo_freep2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fifo_freep2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_freep2 = { 0, "av_fifo_freep2" };
__asm__(".text\n.align 2\n.globl _av_fifo_freep2\n_av_fifo_freep2:\n\tmflr r0\n\tbcl 20, 31, Lav_fifo_freep2$pb\nLav_fifo_freep2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fifo_freep2-Lav_fifo_freep2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fifo_freep2-Lav_fifo_freep2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fifo_freep2() {
	__asm__(".symbol_resolver _av_fifo_freep2");
#if defined(__arm64__)
	return __elf_lazy_av_fifo_freep2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fifo_freep2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_grow2 = { 0, "av_fifo_grow2" };
extern void __elf_lazy_av_fifo_grow2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fifo_grow2\n___elf_lazy_av_fifo_grow2:\n\tadrp x16, ___elf_lazy_symbol_av_fifo_grow2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fifo_grow2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_grow2 = { 0, "av_fifo_grow2" };
__asm__(".text\n.align 2\n.globl _av_fifo_grow2\n_av_fifo_grow2:\n\tmflr r0\n\tbcl 20, 31, Lav_fifo_grow2$pb\nLav_fifo_grow2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fifo_grow2-Lav_fifo_grow2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fifo_grow2-Lav_fifo_grow2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fifo_grow2() {
	__asm__(".symbol_resolver _av_fifo_grow2");
#if defined(__arm64__)
	return __elf_lazy_av_fifo_grow2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fifo_grow2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_peek = { 0, "av_fifo_peek" };
extern void __elf_lazy_av_fifo_peek(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fifo_peek\n___elf_lazy_av_fifo_peek:\n\tadrp x16, ___elf_lazy_symbol_av_fifo_peek@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fifo_peek@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_peek = { 0, "av_fifo_peek" };
__asm__(".text\n.align 2\n.globl _av_fifo_peek\n_av_fifo_peek:\n\tmflr r0\n\tbcl 20, 31, Lav_fifo_peek$pb\nLav_fifo_peek$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fifo_peek-Lav_fifo_peek$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fifo_peek-Lav_fifo_peek$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fifo_peek() {
	__asm__(".symbol_resolver _av_fifo_peek");
#if defined(__arm64__)
	return __elf_lazy_av_fifo_peek;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fifo_peek");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_peek_to_cb = { 0, "av_fifo_peek_to_cb" };
extern void __elf_lazy_av_fifo_peek_to_cb(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fifo_peek_to_cb\n___elf_lazy_av_fifo_peek_to_cb:\n\tadrp x16, ___elf_lazy_symbol_av_fifo_peek_to_cb@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fifo_peek_to_cb@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_peek_to_cb = { 0, "av_fifo_peek_to_cb" };
__asm__(".text\n.align 2\n.globl _av_fifo_peek_to_cb\n_av_fifo_peek_to_cb:\n\tmflr r0\n\tbcl 20, 31, Lav_fifo_peek_to_cb$pb\nLav_fifo_peek_to_cb$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fifo_peek_to_cb-Lav_fifo_peek_to_cb$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fifo_peek_to_cb-Lav_fifo_peek_to_cb$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fifo_peek_to_cb() {
	__asm__(".symbol_resolver _av_fifo_peek_to_cb");
#if defined(__arm64__)
	return __elf_lazy_av_fifo_peek_to_cb;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fifo_peek_to_cb");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_read = { 0, "av_fifo_read" };
extern void __elf_lazy_av_fifo_read(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fifo_read\n___elf_lazy_av_fifo_read:\n\tadrp x16, ___elf_lazy_symbol_av_fifo_read@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fifo_read@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_read = { 0, "av_fifo_read" };
__asm__(".text\n.align 2\n.globl _av_fifo_read\n_av_fifo_read:\n\tmflr r0\n\tbcl 20, 31, Lav_fifo_read$pb\nLav_fifo_read$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fifo_read-Lav_fifo_read$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fifo_read-Lav_fifo_read$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fifo_read() {
	__asm__(".symbol_resolver _av_fifo_read");
#if defined(__arm64__)
	return __elf_lazy_av_fifo_read;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fifo_read");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_read_to_cb = { 0, "av_fifo_read_to_cb" };
extern void __elf_lazy_av_fifo_read_to_cb(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fifo_read_to_cb\n___elf_lazy_av_fifo_read_to_cb:\n\tadrp x16, ___elf_lazy_symbol_av_fifo_read_to_cb@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fifo_read_to_cb@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_read_to_cb = { 0, "av_fifo_read_to_cb" };
__asm__(".text\n.align 2\n.globl _av_fifo_read_to_cb\n_av_fifo_read_to_cb:\n\tmflr r0\n\tbcl 20, 31, Lav_fifo_read_to_cb$pb\nLav_fifo_read_to_cb$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fifo_read_to_cb-Lav_fifo_read_to_cb$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fifo_read_to_cb-Lav_fifo_read_to_cb$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fifo_read_to_cb() {
	__asm__(".symbol_resolver _av_fifo_read_to_cb");
#if defined(__arm64__)
	return __elf_lazy_av_fifo_read_to_cb;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fifo_read_to_cb");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_reset2 = { 0, "av_fifo_reset2" };
extern void __elf_lazy_av_fifo_reset2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fifo_reset2\n___elf_lazy_av_fifo_reset2:\n\tadrp x16, ___elf_lazy_symbol_av_fifo_reset2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fifo_reset2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_reset2 = { 0, "av_fifo_reset2" };
__asm__(".text\n.align 2\n.globl _av_fifo_reset2\n_av_fifo_reset2:\n\tmflr r0\n\tbcl 20, 31, Lav_fifo_reset2$pb\nLav_fifo_reset2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fifo_reset2-Lav_fifo_reset2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fifo_reset2-Lav_fifo_reset2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fifo_reset2() {
	__asm__(".symbol_resolver _av_fifo_reset2");
#if defined(__arm64__)
	return __elf_lazy_av_fifo_reset2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fifo_reset2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_write = { 0, "av_fifo_write" };
extern void __elf_lazy_av_fifo_write(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fifo_write\n___elf_lazy_av_fifo_write:\n\tadrp x16, ___elf_lazy_symbol_av_fifo_write@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fifo_write@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_write = { 0, "av_fifo_write" };
__asm__(".text\n.align 2\n.globl _av_fifo_write\n_av_fifo_write:\n\tmflr r0\n\tbcl 20, 31, Lav_fifo_write$pb\nLav_fifo_write$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fifo_write-Lav_fifo_write$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fifo_write-Lav_fifo_write$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fifo_write() {
	__asm__(".symbol_resolver _av_fifo_write");
#if defined(__arm64__)
	return __elf_lazy_av_fifo_write;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fifo_write");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_write_from_cb = { 0, "av_fifo_write_from_cb" };
extern void __elf_lazy_av_fifo_write_from_cb(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fifo_write_from_cb\n___elf_lazy_av_fifo_write_from_cb:\n\tadrp x16, ___elf_lazy_symbol_av_fifo_write_from_cb@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fifo_write_from_cb@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fifo_write_from_cb = { 0, "av_fifo_write_from_cb" };
__asm__(".text\n.align 2\n.globl _av_fifo_write_from_cb\n_av_fifo_write_from_cb:\n\tmflr r0\n\tbcl 20, 31, Lav_fifo_write_from_cb$pb\nLav_fifo_write_from_cb$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fifo_write_from_cb-Lav_fifo_write_from_cb$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fifo_write_from_cb-Lav_fifo_write_from_cb$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fifo_write_from_cb() {
	__asm__(".symbol_resolver _av_fifo_write_from_cb");
#if defined(__arm64__)
	return __elf_lazy_av_fifo_write_from_cb;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fifo_write_from_cb");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_file_map = { 0, "av_file_map" };
extern void __elf_lazy_av_file_map(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_file_map\n___elf_lazy_av_file_map:\n\tadrp x16, ___elf_lazy_symbol_av_file_map@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_file_map@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_file_map = { 0, "av_file_map" };
__asm__(".text\n.align 2\n.globl _av_file_map\n_av_file_map:\n\tmflr r0\n\tbcl 20, 31, Lav_file_map$pb\nLav_file_map$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_file_map-Lav_file_map$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_file_map-Lav_file_map$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_file_map() {
	__asm__(".symbol_resolver _av_file_map");
#if defined(__arm64__)
	return __elf_lazy_av_file_map;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_file_map");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_file_unmap = { 0, "av_file_unmap" };
extern void __elf_lazy_av_file_unmap(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_file_unmap\n___elf_lazy_av_file_unmap:\n\tadrp x16, ___elf_lazy_symbol_av_file_unmap@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_file_unmap@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_file_unmap = { 0, "av_file_unmap" };
__asm__(".text\n.align 2\n.globl _av_file_unmap\n_av_file_unmap:\n\tmflr r0\n\tbcl 20, 31, Lav_file_unmap$pb\nLav_file_unmap$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_file_unmap-Lav_file_unmap$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_file_unmap-Lav_file_unmap$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_file_unmap() {
	__asm__(".symbol_resolver _av_file_unmap");
#if defined(__arm64__)
	return __elf_lazy_av_file_unmap;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_file_unmap");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_film_grain_params_alloc = { 0, "av_film_grain_params_alloc" };
extern void __elf_lazy_av_film_grain_params_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_film_grain_params_alloc\n___elf_lazy_av_film_grain_params_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_film_grain_params_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_film_grain_params_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_film_grain_params_alloc = { 0, "av_film_grain_params_alloc" };
__asm__(".text\n.align 2\n.globl _av_film_grain_params_alloc\n_av_film_grain_params_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_film_grain_params_alloc$pb\nLav_film_grain_params_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_film_grain_params_alloc-Lav_film_grain_params_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_film_grain_params_alloc-Lav_film_grain_params_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_film_grain_params_alloc() {
	__asm__(".symbol_resolver _av_film_grain_params_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_film_grain_params_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_film_grain_params_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_film_grain_params_create_side_data = { 0, "av_film_grain_params_create_side_data" };
extern void __elf_lazy_av_film_grain_params_create_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_film_grain_params_create_side_data\n___elf_lazy_av_film_grain_params_create_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_film_grain_params_create_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_film_grain_params_create_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_film_grain_params_create_side_data = { 0, "av_film_grain_params_create_side_data" };
__asm__(".text\n.align 2\n.globl _av_film_grain_params_create_side_data\n_av_film_grain_params_create_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_film_grain_params_create_side_data$pb\nLav_film_grain_params_create_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_film_grain_params_create_side_data-Lav_film_grain_params_create_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_film_grain_params_create_side_data-Lav_film_grain_params_create_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_film_grain_params_create_side_data() {
	__asm__(".symbol_resolver _av_film_grain_params_create_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_film_grain_params_create_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_film_grain_params_create_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_film_grain_params_select = { 0, "av_film_grain_params_select" };
extern void __elf_lazy_av_film_grain_params_select(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_film_grain_params_select\n___elf_lazy_av_film_grain_params_select:\n\tadrp x16, ___elf_lazy_symbol_av_film_grain_params_select@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_film_grain_params_select@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_film_grain_params_select = { 0, "av_film_grain_params_select" };
__asm__(".text\n.align 2\n.globl _av_film_grain_params_select\n_av_film_grain_params_select:\n\tmflr r0\n\tbcl 20, 31, Lav_film_grain_params_select$pb\nLav_film_grain_params_select$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_film_grain_params_select-Lav_film_grain_params_select$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_film_grain_params_select-Lav_film_grain_params_select$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_film_grain_params_select() {
	__asm__(".symbol_resolver _av_film_grain_params_select");
#if defined(__arm64__)
	return __elf_lazy_av_film_grain_params_select;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_film_grain_params_select");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_find_best_pix_fmt_of_2 = { 0, "av_find_best_pix_fmt_of_2" };
extern void __elf_lazy_av_find_best_pix_fmt_of_2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_find_best_pix_fmt_of_2\n___elf_lazy_av_find_best_pix_fmt_of_2:\n\tadrp x16, ___elf_lazy_symbol_av_find_best_pix_fmt_of_2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_find_best_pix_fmt_of_2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_find_best_pix_fmt_of_2 = { 0, "av_find_best_pix_fmt_of_2" };
__asm__(".text\n.align 2\n.globl _av_find_best_pix_fmt_of_2\n_av_find_best_pix_fmt_of_2:\n\tmflr r0\n\tbcl 20, 31, Lav_find_best_pix_fmt_of_2$pb\nLav_find_best_pix_fmt_of_2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_find_best_pix_fmt_of_2-Lav_find_best_pix_fmt_of_2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_find_best_pix_fmt_of_2-Lav_find_best_pix_fmt_of_2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_find_best_pix_fmt_of_2() {
	__asm__(".symbol_resolver _av_find_best_pix_fmt_of_2");
#if defined(__arm64__)
	return __elf_lazy_av_find_best_pix_fmt_of_2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_find_best_pix_fmt_of_2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_find_info_tag = { 0, "av_find_info_tag" };
extern void __elf_lazy_av_find_info_tag(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_find_info_tag\n___elf_lazy_av_find_info_tag:\n\tadrp x16, ___elf_lazy_symbol_av_find_info_tag@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_find_info_tag@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_find_info_tag = { 0, "av_find_info_tag" };
__asm__(".text\n.align 2\n.globl _av_find_info_tag\n_av_find_info_tag:\n\tmflr r0\n\tbcl 20, 31, Lav_find_info_tag$pb\nLav_find_info_tag$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_find_info_tag-Lav_find_info_tag$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_find_info_tag-Lav_find_info_tag$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_find_info_tag() {
	__asm__(".symbol_resolver _av_find_info_tag");
#if defined(__arm64__)
	return __elf_lazy_av_find_info_tag;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_find_info_tag");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_find_nearest_q_idx = { 0, "av_find_nearest_q_idx" };
extern void __elf_lazy_av_find_nearest_q_idx(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_find_nearest_q_idx\n___elf_lazy_av_find_nearest_q_idx:\n\tadrp x16, ___elf_lazy_symbol_av_find_nearest_q_idx@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_find_nearest_q_idx@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_find_nearest_q_idx = { 0, "av_find_nearest_q_idx" };
__asm__(".text\n.align 2\n.globl _av_find_nearest_q_idx\n_av_find_nearest_q_idx:\n\tmflr r0\n\tbcl 20, 31, Lav_find_nearest_q_idx$pb\nLav_find_nearest_q_idx$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_find_nearest_q_idx-Lav_find_nearest_q_idx$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_find_nearest_q_idx-Lav_find_nearest_q_idx$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_find_nearest_q_idx() {
	__asm__(".symbol_resolver _av_find_nearest_q_idx");
#if defined(__arm64__)
	return __elf_lazy_av_find_nearest_q_idx;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_find_nearest_q_idx");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_force_cpu_flags = { 0, "av_force_cpu_flags" };
extern void __elf_lazy_av_force_cpu_flags(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_force_cpu_flags\n___elf_lazy_av_force_cpu_flags:\n\tadrp x16, ___elf_lazy_symbol_av_force_cpu_flags@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_force_cpu_flags@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_force_cpu_flags = { 0, "av_force_cpu_flags" };
__asm__(".text\n.align 2\n.globl _av_force_cpu_flags\n_av_force_cpu_flags:\n\tmflr r0\n\tbcl 20, 31, Lav_force_cpu_flags$pb\nLav_force_cpu_flags$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_force_cpu_flags-Lav_force_cpu_flags$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_force_cpu_flags-Lav_force_cpu_flags$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_force_cpu_flags() {
	__asm__(".symbol_resolver _av_force_cpu_flags");
#if defined(__arm64__)
	return __elf_lazy_av_force_cpu_flags;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_force_cpu_flags");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fourcc_make_string = { 0, "av_fourcc_make_string" };
extern void __elf_lazy_av_fourcc_make_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fourcc_make_string\n___elf_lazy_av_fourcc_make_string:\n\tadrp x16, ___elf_lazy_symbol_av_fourcc_make_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fourcc_make_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fourcc_make_string = { 0, "av_fourcc_make_string" };
__asm__(".text\n.align 2\n.globl _av_fourcc_make_string\n_av_fourcc_make_string:\n\tmflr r0\n\tbcl 20, 31, Lav_fourcc_make_string$pb\nLav_fourcc_make_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fourcc_make_string-Lav_fourcc_make_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fourcc_make_string-Lav_fourcc_make_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fourcc_make_string() {
	__asm__(".symbol_resolver _av_fourcc_make_string");
#if defined(__arm64__)
	return __elf_lazy_av_fourcc_make_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fourcc_make_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_alloc = { 0, "av_frame_alloc" };
extern void __elf_lazy_av_frame_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_alloc\n___elf_lazy_av_frame_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_frame_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_alloc = { 0, "av_frame_alloc" };
__asm__(".text\n.align 2\n.globl _av_frame_alloc\n_av_frame_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_alloc$pb\nLav_frame_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_alloc-Lav_frame_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_alloc-Lav_frame_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_alloc() {
	__asm__(".symbol_resolver _av_frame_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_frame_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_apply_cropping = { 0, "av_frame_apply_cropping" };
extern void __elf_lazy_av_frame_apply_cropping(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_apply_cropping\n___elf_lazy_av_frame_apply_cropping:\n\tadrp x16, ___elf_lazy_symbol_av_frame_apply_cropping@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_apply_cropping@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_apply_cropping = { 0, "av_frame_apply_cropping" };
__asm__(".text\n.align 2\n.globl _av_frame_apply_cropping\n_av_frame_apply_cropping:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_apply_cropping$pb\nLav_frame_apply_cropping$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_apply_cropping-Lav_frame_apply_cropping$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_apply_cropping-Lav_frame_apply_cropping$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_apply_cropping() {
	__asm__(".symbol_resolver _av_frame_apply_cropping");
#if defined(__arm64__)
	return __elf_lazy_av_frame_apply_cropping;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_apply_cropping");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_clone = { 0, "av_frame_clone" };
extern void __elf_lazy_av_frame_clone(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_clone\n___elf_lazy_av_frame_clone:\n\tadrp x16, ___elf_lazy_symbol_av_frame_clone@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_clone@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_clone = { 0, "av_frame_clone" };
__asm__(".text\n.align 2\n.globl _av_frame_clone\n_av_frame_clone:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_clone$pb\nLav_frame_clone$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_clone-Lav_frame_clone$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_clone-Lav_frame_clone$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_clone() {
	__asm__(".symbol_resolver _av_frame_clone");
#if defined(__arm64__)
	return __elf_lazy_av_frame_clone;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_clone");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_copy = { 0, "av_frame_copy" };
extern void __elf_lazy_av_frame_copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_copy\n___elf_lazy_av_frame_copy:\n\tadrp x16, ___elf_lazy_symbol_av_frame_copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_copy = { 0, "av_frame_copy" };
__asm__(".text\n.align 2\n.globl _av_frame_copy\n_av_frame_copy:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_copy$pb\nLav_frame_copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_copy-Lav_frame_copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_copy-Lav_frame_copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_copy() {
	__asm__(".symbol_resolver _av_frame_copy");
#if defined(__arm64__)
	return __elf_lazy_av_frame_copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_copy_props = { 0, "av_frame_copy_props" };
extern void __elf_lazy_av_frame_copy_props(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_copy_props\n___elf_lazy_av_frame_copy_props:\n\tadrp x16, ___elf_lazy_symbol_av_frame_copy_props@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_copy_props@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_copy_props = { 0, "av_frame_copy_props" };
__asm__(".text\n.align 2\n.globl _av_frame_copy_props\n_av_frame_copy_props:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_copy_props$pb\nLav_frame_copy_props$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_copy_props-Lav_frame_copy_props$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_copy_props-Lav_frame_copy_props$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_copy_props() {
	__asm__(".symbol_resolver _av_frame_copy_props");
#if defined(__arm64__)
	return __elf_lazy_av_frame_copy_props;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_copy_props");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_free = { 0, "av_frame_free" };
extern void __elf_lazy_av_frame_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_free\n___elf_lazy_av_frame_free:\n\tadrp x16, ___elf_lazy_symbol_av_frame_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_free = { 0, "av_frame_free" };
__asm__(".text\n.align 2\n.globl _av_frame_free\n_av_frame_free:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_free$pb\nLav_frame_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_free-Lav_frame_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_free-Lav_frame_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_free() {
	__asm__(".symbol_resolver _av_frame_free");
#if defined(__arm64__)
	return __elf_lazy_av_frame_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_get_buffer = { 0, "av_frame_get_buffer" };
extern void __elf_lazy_av_frame_get_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_get_buffer\n___elf_lazy_av_frame_get_buffer:\n\tadrp x16, ___elf_lazy_symbol_av_frame_get_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_get_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_get_buffer = { 0, "av_frame_get_buffer" };
__asm__(".text\n.align 2\n.globl _av_frame_get_buffer\n_av_frame_get_buffer:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_get_buffer$pb\nLav_frame_get_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_get_buffer-Lav_frame_get_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_get_buffer-Lav_frame_get_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_get_buffer() {
	__asm__(".symbol_resolver _av_frame_get_buffer");
#if defined(__arm64__)
	return __elf_lazy_av_frame_get_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_get_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_get_plane_buffer = { 0, "av_frame_get_plane_buffer" };
extern void __elf_lazy_av_frame_get_plane_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_get_plane_buffer\n___elf_lazy_av_frame_get_plane_buffer:\n\tadrp x16, ___elf_lazy_symbol_av_frame_get_plane_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_get_plane_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_get_plane_buffer = { 0, "av_frame_get_plane_buffer" };
__asm__(".text\n.align 2\n.globl _av_frame_get_plane_buffer\n_av_frame_get_plane_buffer:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_get_plane_buffer$pb\nLav_frame_get_plane_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_get_plane_buffer-Lav_frame_get_plane_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_get_plane_buffer-Lav_frame_get_plane_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_get_plane_buffer() {
	__asm__(".symbol_resolver _av_frame_get_plane_buffer");
#if defined(__arm64__)
	return __elf_lazy_av_frame_get_plane_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_get_plane_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_get_side_data = { 0, "av_frame_get_side_data" };
extern void __elf_lazy_av_frame_get_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_get_side_data\n___elf_lazy_av_frame_get_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_frame_get_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_get_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_get_side_data = { 0, "av_frame_get_side_data" };
__asm__(".text\n.align 2\n.globl _av_frame_get_side_data\n_av_frame_get_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_get_side_data$pb\nLav_frame_get_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_get_side_data-Lav_frame_get_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_get_side_data-Lav_frame_get_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_get_side_data() {
	__asm__(".symbol_resolver _av_frame_get_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_frame_get_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_get_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_is_writable = { 0, "av_frame_is_writable" };
extern void __elf_lazy_av_frame_is_writable(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_is_writable\n___elf_lazy_av_frame_is_writable:\n\tadrp x16, ___elf_lazy_symbol_av_frame_is_writable@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_is_writable@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_is_writable = { 0, "av_frame_is_writable" };
__asm__(".text\n.align 2\n.globl _av_frame_is_writable\n_av_frame_is_writable:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_is_writable$pb\nLav_frame_is_writable$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_is_writable-Lav_frame_is_writable$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_is_writable-Lav_frame_is_writable$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_is_writable() {
	__asm__(".symbol_resolver _av_frame_is_writable");
#if defined(__arm64__)
	return __elf_lazy_av_frame_is_writable;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_is_writable");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_make_writable = { 0, "av_frame_make_writable" };
extern void __elf_lazy_av_frame_make_writable(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_make_writable\n___elf_lazy_av_frame_make_writable:\n\tadrp x16, ___elf_lazy_symbol_av_frame_make_writable@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_make_writable@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_make_writable = { 0, "av_frame_make_writable" };
__asm__(".text\n.align 2\n.globl _av_frame_make_writable\n_av_frame_make_writable:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_make_writable$pb\nLav_frame_make_writable$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_make_writable-Lav_frame_make_writable$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_make_writable-Lav_frame_make_writable$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_make_writable() {
	__asm__(".symbol_resolver _av_frame_make_writable");
#if defined(__arm64__)
	return __elf_lazy_av_frame_make_writable;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_make_writable");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_move_ref = { 0, "av_frame_move_ref" };
extern void __elf_lazy_av_frame_move_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_move_ref\n___elf_lazy_av_frame_move_ref:\n\tadrp x16, ___elf_lazy_symbol_av_frame_move_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_move_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_move_ref = { 0, "av_frame_move_ref" };
__asm__(".text\n.align 2\n.globl _av_frame_move_ref\n_av_frame_move_ref:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_move_ref$pb\nLav_frame_move_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_move_ref-Lav_frame_move_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_move_ref-Lav_frame_move_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_move_ref() {
	__asm__(".symbol_resolver _av_frame_move_ref");
#if defined(__arm64__)
	return __elf_lazy_av_frame_move_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_move_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_new_side_data = { 0, "av_frame_new_side_data" };
extern void __elf_lazy_av_frame_new_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_new_side_data\n___elf_lazy_av_frame_new_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_frame_new_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_new_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_new_side_data = { 0, "av_frame_new_side_data" };
__asm__(".text\n.align 2\n.globl _av_frame_new_side_data\n_av_frame_new_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_new_side_data$pb\nLav_frame_new_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_new_side_data-Lav_frame_new_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_new_side_data-Lav_frame_new_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_new_side_data() {
	__asm__(".symbol_resolver _av_frame_new_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_frame_new_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_new_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_new_side_data_from_buf = { 0, "av_frame_new_side_data_from_buf" };
extern void __elf_lazy_av_frame_new_side_data_from_buf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_new_side_data_from_buf\n___elf_lazy_av_frame_new_side_data_from_buf:\n\tadrp x16, ___elf_lazy_symbol_av_frame_new_side_data_from_buf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_new_side_data_from_buf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_new_side_data_from_buf = { 0, "av_frame_new_side_data_from_buf" };
__asm__(".text\n.align 2\n.globl _av_frame_new_side_data_from_buf\n_av_frame_new_side_data_from_buf:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_new_side_data_from_buf$pb\nLav_frame_new_side_data_from_buf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_new_side_data_from_buf-Lav_frame_new_side_data_from_buf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_new_side_data_from_buf-Lav_frame_new_side_data_from_buf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_new_side_data_from_buf() {
	__asm__(".symbol_resolver _av_frame_new_side_data_from_buf");
#if defined(__arm64__)
	return __elf_lazy_av_frame_new_side_data_from_buf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_new_side_data_from_buf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_ref = { 0, "av_frame_ref" };
extern void __elf_lazy_av_frame_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_ref\n___elf_lazy_av_frame_ref:\n\tadrp x16, ___elf_lazy_symbol_av_frame_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_ref = { 0, "av_frame_ref" };
__asm__(".text\n.align 2\n.globl _av_frame_ref\n_av_frame_ref:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_ref$pb\nLav_frame_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_ref-Lav_frame_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_ref-Lav_frame_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_ref() {
	__asm__(".symbol_resolver _av_frame_ref");
#if defined(__arm64__)
	return __elf_lazy_av_frame_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_remove_side_data = { 0, "av_frame_remove_side_data" };
extern void __elf_lazy_av_frame_remove_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_remove_side_data\n___elf_lazy_av_frame_remove_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_frame_remove_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_remove_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_remove_side_data = { 0, "av_frame_remove_side_data" };
__asm__(".text\n.align 2\n.globl _av_frame_remove_side_data\n_av_frame_remove_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_remove_side_data$pb\nLav_frame_remove_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_remove_side_data-Lav_frame_remove_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_remove_side_data-Lav_frame_remove_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_remove_side_data() {
	__asm__(".symbol_resolver _av_frame_remove_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_frame_remove_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_remove_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_replace = { 0, "av_frame_replace" };
extern void __elf_lazy_av_frame_replace(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_replace\n___elf_lazy_av_frame_replace:\n\tadrp x16, ___elf_lazy_symbol_av_frame_replace@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_replace@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_replace = { 0, "av_frame_replace" };
__asm__(".text\n.align 2\n.globl _av_frame_replace\n_av_frame_replace:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_replace$pb\nLav_frame_replace$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_replace-Lav_frame_replace$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_replace-Lav_frame_replace$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_replace() {
	__asm__(".symbol_resolver _av_frame_replace");
#if defined(__arm64__)
	return __elf_lazy_av_frame_replace;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_replace");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_add = { 0, "av_frame_side_data_add" };
extern void __elf_lazy_av_frame_side_data_add(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_side_data_add\n___elf_lazy_av_frame_side_data_add:\n\tadrp x16, ___elf_lazy_symbol_av_frame_side_data_add@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_side_data_add@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_add = { 0, "av_frame_side_data_add" };
__asm__(".text\n.align 2\n.globl _av_frame_side_data_add\n_av_frame_side_data_add:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_side_data_add$pb\nLav_frame_side_data_add$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_side_data_add-Lav_frame_side_data_add$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_side_data_add-Lav_frame_side_data_add$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_side_data_add() {
	__asm__(".symbol_resolver _av_frame_side_data_add");
#if defined(__arm64__)
	return __elf_lazy_av_frame_side_data_add;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_side_data_add");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_clone = { 0, "av_frame_side_data_clone" };
extern void __elf_lazy_av_frame_side_data_clone(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_side_data_clone\n___elf_lazy_av_frame_side_data_clone:\n\tadrp x16, ___elf_lazy_symbol_av_frame_side_data_clone@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_side_data_clone@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_clone = { 0, "av_frame_side_data_clone" };
__asm__(".text\n.align 2\n.globl _av_frame_side_data_clone\n_av_frame_side_data_clone:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_side_data_clone$pb\nLav_frame_side_data_clone$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_side_data_clone-Lav_frame_side_data_clone$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_side_data_clone-Lav_frame_side_data_clone$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_side_data_clone() {
	__asm__(".symbol_resolver _av_frame_side_data_clone");
#if defined(__arm64__)
	return __elf_lazy_av_frame_side_data_clone;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_side_data_clone");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_desc = { 0, "av_frame_side_data_desc" };
extern void __elf_lazy_av_frame_side_data_desc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_side_data_desc\n___elf_lazy_av_frame_side_data_desc:\n\tadrp x16, ___elf_lazy_symbol_av_frame_side_data_desc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_side_data_desc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_desc = { 0, "av_frame_side_data_desc" };
__asm__(".text\n.align 2\n.globl _av_frame_side_data_desc\n_av_frame_side_data_desc:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_side_data_desc$pb\nLav_frame_side_data_desc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_side_data_desc-Lav_frame_side_data_desc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_side_data_desc-Lav_frame_side_data_desc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_side_data_desc() {
	__asm__(".symbol_resolver _av_frame_side_data_desc");
#if defined(__arm64__)
	return __elf_lazy_av_frame_side_data_desc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_side_data_desc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_free = { 0, "av_frame_side_data_free" };
extern void __elf_lazy_av_frame_side_data_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_side_data_free\n___elf_lazy_av_frame_side_data_free:\n\tadrp x16, ___elf_lazy_symbol_av_frame_side_data_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_side_data_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_free = { 0, "av_frame_side_data_free" };
__asm__(".text\n.align 2\n.globl _av_frame_side_data_free\n_av_frame_side_data_free:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_side_data_free$pb\nLav_frame_side_data_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_side_data_free-Lav_frame_side_data_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_side_data_free-Lav_frame_side_data_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_side_data_free() {
	__asm__(".symbol_resolver _av_frame_side_data_free");
#if defined(__arm64__)
	return __elf_lazy_av_frame_side_data_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_side_data_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_get_c = { 0, "av_frame_side_data_get_c" };
extern void __elf_lazy_av_frame_side_data_get_c(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_side_data_get_c\n___elf_lazy_av_frame_side_data_get_c:\n\tadrp x16, ___elf_lazy_symbol_av_frame_side_data_get_c@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_side_data_get_c@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_get_c = { 0, "av_frame_side_data_get_c" };
__asm__(".text\n.align 2\n.globl _av_frame_side_data_get_c\n_av_frame_side_data_get_c:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_side_data_get_c$pb\nLav_frame_side_data_get_c$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_side_data_get_c-Lav_frame_side_data_get_c$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_side_data_get_c-Lav_frame_side_data_get_c$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_side_data_get_c() {
	__asm__(".symbol_resolver _av_frame_side_data_get_c");
#if defined(__arm64__)
	return __elf_lazy_av_frame_side_data_get_c;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_side_data_get_c");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_name = { 0, "av_frame_side_data_name" };
extern void __elf_lazy_av_frame_side_data_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_side_data_name\n___elf_lazy_av_frame_side_data_name:\n\tadrp x16, ___elf_lazy_symbol_av_frame_side_data_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_side_data_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_name = { 0, "av_frame_side_data_name" };
__asm__(".text\n.align 2\n.globl _av_frame_side_data_name\n_av_frame_side_data_name:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_side_data_name$pb\nLav_frame_side_data_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_side_data_name-Lav_frame_side_data_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_side_data_name-Lav_frame_side_data_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_side_data_name() {
	__asm__(".symbol_resolver _av_frame_side_data_name");
#if defined(__arm64__)
	return __elf_lazy_av_frame_side_data_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_side_data_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_new = { 0, "av_frame_side_data_new" };
extern void __elf_lazy_av_frame_side_data_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_side_data_new\n___elf_lazy_av_frame_side_data_new:\n\tadrp x16, ___elf_lazy_symbol_av_frame_side_data_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_side_data_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_new = { 0, "av_frame_side_data_new" };
__asm__(".text\n.align 2\n.globl _av_frame_side_data_new\n_av_frame_side_data_new:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_side_data_new$pb\nLav_frame_side_data_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_side_data_new-Lav_frame_side_data_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_side_data_new-Lav_frame_side_data_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_side_data_new() {
	__asm__(".symbol_resolver _av_frame_side_data_new");
#if defined(__arm64__)
	return __elf_lazy_av_frame_side_data_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_side_data_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_remove = { 0, "av_frame_side_data_remove" };
extern void __elf_lazy_av_frame_side_data_remove(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_side_data_remove\n___elf_lazy_av_frame_side_data_remove:\n\tadrp x16, ___elf_lazy_symbol_av_frame_side_data_remove@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_side_data_remove@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_remove = { 0, "av_frame_side_data_remove" };
__asm__(".text\n.align 2\n.globl _av_frame_side_data_remove\n_av_frame_side_data_remove:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_side_data_remove$pb\nLav_frame_side_data_remove$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_side_data_remove-Lav_frame_side_data_remove$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_side_data_remove-Lav_frame_side_data_remove$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_side_data_remove() {
	__asm__(".symbol_resolver _av_frame_side_data_remove");
#if defined(__arm64__)
	return __elf_lazy_av_frame_side_data_remove;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_side_data_remove");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_remove_by_props = { 0, "av_frame_side_data_remove_by_props" };
extern void __elf_lazy_av_frame_side_data_remove_by_props(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_side_data_remove_by_props\n___elf_lazy_av_frame_side_data_remove_by_props:\n\tadrp x16, ___elf_lazy_symbol_av_frame_side_data_remove_by_props@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_side_data_remove_by_props@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_side_data_remove_by_props = { 0, "av_frame_side_data_remove_by_props" };
__asm__(".text\n.align 2\n.globl _av_frame_side_data_remove_by_props\n_av_frame_side_data_remove_by_props:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_side_data_remove_by_props$pb\nLav_frame_side_data_remove_by_props$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_side_data_remove_by_props-Lav_frame_side_data_remove_by_props$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_side_data_remove_by_props-Lav_frame_side_data_remove_by_props$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_side_data_remove_by_props() {
	__asm__(".symbol_resolver _av_frame_side_data_remove_by_props");
#if defined(__arm64__)
	return __elf_lazy_av_frame_side_data_remove_by_props;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_side_data_remove_by_props");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_unref = { 0, "av_frame_unref" };
extern void __elf_lazy_av_frame_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_frame_unref\n___elf_lazy_av_frame_unref:\n\tadrp x16, ___elf_lazy_symbol_av_frame_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_frame_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_frame_unref = { 0, "av_frame_unref" };
__asm__(".text\n.align 2\n.globl _av_frame_unref\n_av_frame_unref:\n\tmflr r0\n\tbcl 20, 31, Lav_frame_unref$pb\nLav_frame_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_frame_unref-Lav_frame_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_frame_unref-Lav_frame_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_frame_unref() {
	__asm__(".symbol_resolver _av_frame_unref");
#if defined(__arm64__)
	return __elf_lazy_av_frame_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_frame_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_free = { 0, "av_free" };
extern void __elf_lazy_av_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_free\n___elf_lazy_av_free:\n\tadrp x16, ___elf_lazy_symbol_av_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_free = { 0, "av_free" };
__asm__(".text\n.align 2\n.globl _av_free\n_av_free:\n\tmflr r0\n\tbcl 20, 31, Lav_free$pb\nLav_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_free-Lav_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_free-Lav_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_free() {
	__asm__(".symbol_resolver _av_free");
#if defined(__arm64__)
	return __elf_lazy_av_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_freep = { 0, "av_freep" };
extern void __elf_lazy_av_freep(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_freep\n___elf_lazy_av_freep:\n\tadrp x16, ___elf_lazy_symbol_av_freep@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_freep@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_freep = { 0, "av_freep" };
__asm__(".text\n.align 2\n.globl _av_freep\n_av_freep:\n\tmflr r0\n\tbcl 20, 31, Lav_freep$pb\nLav_freep$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_freep-Lav_freep$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_freep-Lav_freep$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_freep() {
	__asm__(".symbol_resolver _av_freep");
#if defined(__arm64__)
	return __elf_lazy_av_freep;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_freep");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_gcd = { 0, "av_gcd" };
extern void __elf_lazy_av_gcd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_gcd\n___elf_lazy_av_gcd:\n\tadrp x16, ___elf_lazy_symbol_av_gcd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_gcd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_gcd = { 0, "av_gcd" };
__asm__(".text\n.align 2\n.globl _av_gcd\n_av_gcd:\n\tmflr r0\n\tbcl 20, 31, Lav_gcd$pb\nLav_gcd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_gcd-Lav_gcd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_gcd-Lav_gcd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_gcd() {
	__asm__(".symbol_resolver _av_gcd");
#if defined(__arm64__)
	return __elf_lazy_av_gcd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_gcd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_gcd_q = { 0, "av_gcd_q" };
extern void __elf_lazy_av_gcd_q(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_gcd_q\n___elf_lazy_av_gcd_q:\n\tadrp x16, ___elf_lazy_symbol_av_gcd_q@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_gcd_q@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_gcd_q = { 0, "av_gcd_q" };
__asm__(".text\n.align 2\n.globl _av_gcd_q\n_av_gcd_q:\n\tmflr r0\n\tbcl 20, 31, Lav_gcd_q$pb\nLav_gcd_q$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_gcd_q-Lav_gcd_q$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_gcd_q-Lav_gcd_q$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_gcd_q() {
	__asm__(".symbol_resolver _av_gcd_q");
#if defined(__arm64__)
	return __elf_lazy_av_gcd_q;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_gcd_q");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_alt_sample_fmt = { 0, "av_get_alt_sample_fmt" };
extern void __elf_lazy_av_get_alt_sample_fmt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_alt_sample_fmt\n___elf_lazy_av_get_alt_sample_fmt:\n\tadrp x16, ___elf_lazy_symbol_av_get_alt_sample_fmt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_alt_sample_fmt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_alt_sample_fmt = { 0, "av_get_alt_sample_fmt" };
__asm__(".text\n.align 2\n.globl _av_get_alt_sample_fmt\n_av_get_alt_sample_fmt:\n\tmflr r0\n\tbcl 20, 31, Lav_get_alt_sample_fmt$pb\nLav_get_alt_sample_fmt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_alt_sample_fmt-Lav_get_alt_sample_fmt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_alt_sample_fmt-Lav_get_alt_sample_fmt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_alt_sample_fmt() {
	__asm__(".symbol_resolver _av_get_alt_sample_fmt");
#if defined(__arm64__)
	return __elf_lazy_av_get_alt_sample_fmt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_alt_sample_fmt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_bits_per_pixel = { 0, "av_get_bits_per_pixel" };
extern void __elf_lazy_av_get_bits_per_pixel(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_bits_per_pixel\n___elf_lazy_av_get_bits_per_pixel:\n\tadrp x16, ___elf_lazy_symbol_av_get_bits_per_pixel@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_bits_per_pixel@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_bits_per_pixel = { 0, "av_get_bits_per_pixel" };
__asm__(".text\n.align 2\n.globl _av_get_bits_per_pixel\n_av_get_bits_per_pixel:\n\tmflr r0\n\tbcl 20, 31, Lav_get_bits_per_pixel$pb\nLav_get_bits_per_pixel$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_bits_per_pixel-Lav_get_bits_per_pixel$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_bits_per_pixel-Lav_get_bits_per_pixel$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_bits_per_pixel() {
	__asm__(".symbol_resolver _av_get_bits_per_pixel");
#if defined(__arm64__)
	return __elf_lazy_av_get_bits_per_pixel;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_bits_per_pixel");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_bytes_per_sample = { 0, "av_get_bytes_per_sample" };
extern void __elf_lazy_av_get_bytes_per_sample(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_bytes_per_sample\n___elf_lazy_av_get_bytes_per_sample:\n\tadrp x16, ___elf_lazy_symbol_av_get_bytes_per_sample@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_bytes_per_sample@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_bytes_per_sample = { 0, "av_get_bytes_per_sample" };
__asm__(".text\n.align 2\n.globl _av_get_bytes_per_sample\n_av_get_bytes_per_sample:\n\tmflr r0\n\tbcl 20, 31, Lav_get_bytes_per_sample$pb\nLav_get_bytes_per_sample$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_bytes_per_sample-Lav_get_bytes_per_sample$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_bytes_per_sample-Lav_get_bytes_per_sample$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_bytes_per_sample() {
	__asm__(".symbol_resolver _av_get_bytes_per_sample");
#if defined(__arm64__)
	return __elf_lazy_av_get_bytes_per_sample;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_bytes_per_sample");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_cpu_flags = { 0, "av_get_cpu_flags" };
extern void __elf_lazy_av_get_cpu_flags(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_cpu_flags\n___elf_lazy_av_get_cpu_flags:\n\tadrp x16, ___elf_lazy_symbol_av_get_cpu_flags@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_cpu_flags@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_cpu_flags = { 0, "av_get_cpu_flags" };
__asm__(".text\n.align 2\n.globl _av_get_cpu_flags\n_av_get_cpu_flags:\n\tmflr r0\n\tbcl 20, 31, Lav_get_cpu_flags$pb\nLav_get_cpu_flags$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_cpu_flags-Lav_get_cpu_flags$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_cpu_flags-Lav_get_cpu_flags$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_cpu_flags() {
	__asm__(".symbol_resolver _av_get_cpu_flags");
#if defined(__arm64__)
	return __elf_lazy_av_get_cpu_flags;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_cpu_flags");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_known_color_name = { 0, "av_get_known_color_name" };
extern void __elf_lazy_av_get_known_color_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_known_color_name\n___elf_lazy_av_get_known_color_name:\n\tadrp x16, ___elf_lazy_symbol_av_get_known_color_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_known_color_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_known_color_name = { 0, "av_get_known_color_name" };
__asm__(".text\n.align 2\n.globl _av_get_known_color_name\n_av_get_known_color_name:\n\tmflr r0\n\tbcl 20, 31, Lav_get_known_color_name$pb\nLav_get_known_color_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_known_color_name-Lav_get_known_color_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_known_color_name-Lav_get_known_color_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_known_color_name() {
	__asm__(".symbol_resolver _av_get_known_color_name");
#if defined(__arm64__)
	return __elf_lazy_av_get_known_color_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_known_color_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_media_type_string = { 0, "av_get_media_type_string" };
extern void __elf_lazy_av_get_media_type_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_media_type_string\n___elf_lazy_av_get_media_type_string:\n\tadrp x16, ___elf_lazy_symbol_av_get_media_type_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_media_type_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_media_type_string = { 0, "av_get_media_type_string" };
__asm__(".text\n.align 2\n.globl _av_get_media_type_string\n_av_get_media_type_string:\n\tmflr r0\n\tbcl 20, 31, Lav_get_media_type_string$pb\nLav_get_media_type_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_media_type_string-Lav_get_media_type_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_media_type_string-Lav_get_media_type_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_media_type_string() {
	__asm__(".symbol_resolver _av_get_media_type_string");
#if defined(__arm64__)
	return __elf_lazy_av_get_media_type_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_media_type_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_packed_sample_fmt = { 0, "av_get_packed_sample_fmt" };
extern void __elf_lazy_av_get_packed_sample_fmt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_packed_sample_fmt\n___elf_lazy_av_get_packed_sample_fmt:\n\tadrp x16, ___elf_lazy_symbol_av_get_packed_sample_fmt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_packed_sample_fmt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_packed_sample_fmt = { 0, "av_get_packed_sample_fmt" };
__asm__(".text\n.align 2\n.globl _av_get_packed_sample_fmt\n_av_get_packed_sample_fmt:\n\tmflr r0\n\tbcl 20, 31, Lav_get_packed_sample_fmt$pb\nLav_get_packed_sample_fmt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_packed_sample_fmt-Lav_get_packed_sample_fmt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_packed_sample_fmt-Lav_get_packed_sample_fmt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_packed_sample_fmt() {
	__asm__(".symbol_resolver _av_get_packed_sample_fmt");
#if defined(__arm64__)
	return __elf_lazy_av_get_packed_sample_fmt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_packed_sample_fmt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_padded_bits_per_pixel = { 0, "av_get_padded_bits_per_pixel" };
extern void __elf_lazy_av_get_padded_bits_per_pixel(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_padded_bits_per_pixel\n___elf_lazy_av_get_padded_bits_per_pixel:\n\tadrp x16, ___elf_lazy_symbol_av_get_padded_bits_per_pixel@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_padded_bits_per_pixel@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_padded_bits_per_pixel = { 0, "av_get_padded_bits_per_pixel" };
__asm__(".text\n.align 2\n.globl _av_get_padded_bits_per_pixel\n_av_get_padded_bits_per_pixel:\n\tmflr r0\n\tbcl 20, 31, Lav_get_padded_bits_per_pixel$pb\nLav_get_padded_bits_per_pixel$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_padded_bits_per_pixel-Lav_get_padded_bits_per_pixel$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_padded_bits_per_pixel-Lav_get_padded_bits_per_pixel$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_padded_bits_per_pixel() {
	__asm__(".symbol_resolver _av_get_padded_bits_per_pixel");
#if defined(__arm64__)
	return __elf_lazy_av_get_padded_bits_per_pixel;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_padded_bits_per_pixel");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_picture_type_char = { 0, "av_get_picture_type_char" };
extern void __elf_lazy_av_get_picture_type_char(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_picture_type_char\n___elf_lazy_av_get_picture_type_char:\n\tadrp x16, ___elf_lazy_symbol_av_get_picture_type_char@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_picture_type_char@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_picture_type_char = { 0, "av_get_picture_type_char" };
__asm__(".text\n.align 2\n.globl _av_get_picture_type_char\n_av_get_picture_type_char:\n\tmflr r0\n\tbcl 20, 31, Lav_get_picture_type_char$pb\nLav_get_picture_type_char$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_picture_type_char-Lav_get_picture_type_char$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_picture_type_char-Lav_get_picture_type_char$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_picture_type_char() {
	__asm__(".symbol_resolver _av_get_picture_type_char");
#if defined(__arm64__)
	return __elf_lazy_av_get_picture_type_char;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_picture_type_char");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_pix_fmt = { 0, "av_get_pix_fmt" };
extern void __elf_lazy_av_get_pix_fmt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_pix_fmt\n___elf_lazy_av_get_pix_fmt:\n\tadrp x16, ___elf_lazy_symbol_av_get_pix_fmt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_pix_fmt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_pix_fmt = { 0, "av_get_pix_fmt" };
__asm__(".text\n.align 2\n.globl _av_get_pix_fmt\n_av_get_pix_fmt:\n\tmflr r0\n\tbcl 20, 31, Lav_get_pix_fmt$pb\nLav_get_pix_fmt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_pix_fmt-Lav_get_pix_fmt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_pix_fmt-Lav_get_pix_fmt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_pix_fmt() {
	__asm__(".symbol_resolver _av_get_pix_fmt");
#if defined(__arm64__)
	return __elf_lazy_av_get_pix_fmt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_pix_fmt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_pix_fmt_loss = { 0, "av_get_pix_fmt_loss" };
extern void __elf_lazy_av_get_pix_fmt_loss(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_pix_fmt_loss\n___elf_lazy_av_get_pix_fmt_loss:\n\tadrp x16, ___elf_lazy_symbol_av_get_pix_fmt_loss@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_pix_fmt_loss@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_pix_fmt_loss = { 0, "av_get_pix_fmt_loss" };
__asm__(".text\n.align 2\n.globl _av_get_pix_fmt_loss\n_av_get_pix_fmt_loss:\n\tmflr r0\n\tbcl 20, 31, Lav_get_pix_fmt_loss$pb\nLav_get_pix_fmt_loss$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_pix_fmt_loss-Lav_get_pix_fmt_loss$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_pix_fmt_loss-Lav_get_pix_fmt_loss$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_pix_fmt_loss() {
	__asm__(".symbol_resolver _av_get_pix_fmt_loss");
#if defined(__arm64__)
	return __elf_lazy_av_get_pix_fmt_loss;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_pix_fmt_loss");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_pix_fmt_name = { 0, "av_get_pix_fmt_name" };
extern void __elf_lazy_av_get_pix_fmt_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_pix_fmt_name\n___elf_lazy_av_get_pix_fmt_name:\n\tadrp x16, ___elf_lazy_symbol_av_get_pix_fmt_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_pix_fmt_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_pix_fmt_name = { 0, "av_get_pix_fmt_name" };
__asm__(".text\n.align 2\n.globl _av_get_pix_fmt_name\n_av_get_pix_fmt_name:\n\tmflr r0\n\tbcl 20, 31, Lav_get_pix_fmt_name$pb\nLav_get_pix_fmt_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_pix_fmt_name-Lav_get_pix_fmt_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_pix_fmt_name-Lav_get_pix_fmt_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_pix_fmt_name() {
	__asm__(".symbol_resolver _av_get_pix_fmt_name");
#if defined(__arm64__)
	return __elf_lazy_av_get_pix_fmt_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_pix_fmt_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_pix_fmt_string = { 0, "av_get_pix_fmt_string" };
extern void __elf_lazy_av_get_pix_fmt_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_pix_fmt_string\n___elf_lazy_av_get_pix_fmt_string:\n\tadrp x16, ___elf_lazy_symbol_av_get_pix_fmt_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_pix_fmt_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_pix_fmt_string = { 0, "av_get_pix_fmt_string" };
__asm__(".text\n.align 2\n.globl _av_get_pix_fmt_string\n_av_get_pix_fmt_string:\n\tmflr r0\n\tbcl 20, 31, Lav_get_pix_fmt_string$pb\nLav_get_pix_fmt_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_pix_fmt_string-Lav_get_pix_fmt_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_pix_fmt_string-Lav_get_pix_fmt_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_pix_fmt_string() {
	__asm__(".symbol_resolver _av_get_pix_fmt_string");
#if defined(__arm64__)
	return __elf_lazy_av_get_pix_fmt_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_pix_fmt_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_planar_sample_fmt = { 0, "av_get_planar_sample_fmt" };
extern void __elf_lazy_av_get_planar_sample_fmt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_planar_sample_fmt\n___elf_lazy_av_get_planar_sample_fmt:\n\tadrp x16, ___elf_lazy_symbol_av_get_planar_sample_fmt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_planar_sample_fmt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_planar_sample_fmt = { 0, "av_get_planar_sample_fmt" };
__asm__(".text\n.align 2\n.globl _av_get_planar_sample_fmt\n_av_get_planar_sample_fmt:\n\tmflr r0\n\tbcl 20, 31, Lav_get_planar_sample_fmt$pb\nLav_get_planar_sample_fmt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_planar_sample_fmt-Lav_get_planar_sample_fmt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_planar_sample_fmt-Lav_get_planar_sample_fmt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_planar_sample_fmt() {
	__asm__(".symbol_resolver _av_get_planar_sample_fmt");
#if defined(__arm64__)
	return __elf_lazy_av_get_planar_sample_fmt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_planar_sample_fmt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_random_seed = { 0, "av_get_random_seed" };
extern void __elf_lazy_av_get_random_seed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_random_seed\n___elf_lazy_av_get_random_seed:\n\tadrp x16, ___elf_lazy_symbol_av_get_random_seed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_random_seed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_random_seed = { 0, "av_get_random_seed" };
__asm__(".text\n.align 2\n.globl _av_get_random_seed\n_av_get_random_seed:\n\tmflr r0\n\tbcl 20, 31, Lav_get_random_seed$pb\nLav_get_random_seed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_random_seed-Lav_get_random_seed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_random_seed-Lav_get_random_seed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_random_seed() {
	__asm__(".symbol_resolver _av_get_random_seed");
#if defined(__arm64__)
	return __elf_lazy_av_get_random_seed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_random_seed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_sample_fmt = { 0, "av_get_sample_fmt" };
extern void __elf_lazy_av_get_sample_fmt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_sample_fmt\n___elf_lazy_av_get_sample_fmt:\n\tadrp x16, ___elf_lazy_symbol_av_get_sample_fmt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_sample_fmt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_sample_fmt = { 0, "av_get_sample_fmt" };
__asm__(".text\n.align 2\n.globl _av_get_sample_fmt\n_av_get_sample_fmt:\n\tmflr r0\n\tbcl 20, 31, Lav_get_sample_fmt$pb\nLav_get_sample_fmt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_sample_fmt-Lav_get_sample_fmt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_sample_fmt-Lav_get_sample_fmt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_sample_fmt() {
	__asm__(".symbol_resolver _av_get_sample_fmt");
#if defined(__arm64__)
	return __elf_lazy_av_get_sample_fmt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_sample_fmt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_sample_fmt_name = { 0, "av_get_sample_fmt_name" };
extern void __elf_lazy_av_get_sample_fmt_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_sample_fmt_name\n___elf_lazy_av_get_sample_fmt_name:\n\tadrp x16, ___elf_lazy_symbol_av_get_sample_fmt_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_sample_fmt_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_sample_fmt_name = { 0, "av_get_sample_fmt_name" };
__asm__(".text\n.align 2\n.globl _av_get_sample_fmt_name\n_av_get_sample_fmt_name:\n\tmflr r0\n\tbcl 20, 31, Lav_get_sample_fmt_name$pb\nLav_get_sample_fmt_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_sample_fmt_name-Lav_get_sample_fmt_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_sample_fmt_name-Lav_get_sample_fmt_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_sample_fmt_name() {
	__asm__(".symbol_resolver _av_get_sample_fmt_name");
#if defined(__arm64__)
	return __elf_lazy_av_get_sample_fmt_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_sample_fmt_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_sample_fmt_string = { 0, "av_get_sample_fmt_string" };
extern void __elf_lazy_av_get_sample_fmt_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_sample_fmt_string\n___elf_lazy_av_get_sample_fmt_string:\n\tadrp x16, ___elf_lazy_symbol_av_get_sample_fmt_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_sample_fmt_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_sample_fmt_string = { 0, "av_get_sample_fmt_string" };
__asm__(".text\n.align 2\n.globl _av_get_sample_fmt_string\n_av_get_sample_fmt_string:\n\tmflr r0\n\tbcl 20, 31, Lav_get_sample_fmt_string$pb\nLav_get_sample_fmt_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_sample_fmt_string-Lav_get_sample_fmt_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_sample_fmt_string-Lav_get_sample_fmt_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_sample_fmt_string() {
	__asm__(".symbol_resolver _av_get_sample_fmt_string");
#if defined(__arm64__)
	return __elf_lazy_av_get_sample_fmt_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_sample_fmt_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_time_base_q = { 0, "av_get_time_base_q" };
extern void __elf_lazy_av_get_time_base_q(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_time_base_q\n___elf_lazy_av_get_time_base_q:\n\tadrp x16, ___elf_lazy_symbol_av_get_time_base_q@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_time_base_q@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_time_base_q = { 0, "av_get_time_base_q" };
__asm__(".text\n.align 2\n.globl _av_get_time_base_q\n_av_get_time_base_q:\n\tmflr r0\n\tbcl 20, 31, Lav_get_time_base_q$pb\nLav_get_time_base_q$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_time_base_q-Lav_get_time_base_q$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_time_base_q-Lav_get_time_base_q$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_time_base_q() {
	__asm__(".symbol_resolver _av_get_time_base_q");
#if defined(__arm64__)
	return __elf_lazy_av_get_time_base_q;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_time_base_q");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_token = { 0, "av_get_token" };
extern void __elf_lazy_av_get_token(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_token\n___elf_lazy_av_get_token:\n\tadrp x16, ___elf_lazy_symbol_av_get_token@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_token@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_token = { 0, "av_get_token" };
__asm__(".text\n.align 2\n.globl _av_get_token\n_av_get_token:\n\tmflr r0\n\tbcl 20, 31, Lav_get_token$pb\nLav_get_token$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_token-Lav_get_token$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_token-Lav_get_token$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_token() {
	__asm__(".symbol_resolver _av_get_token");
#if defined(__arm64__)
	return __elf_lazy_av_get_token;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_token");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_gettime = { 0, "av_gettime" };
extern void __elf_lazy_av_gettime(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_gettime\n___elf_lazy_av_gettime:\n\tadrp x16, ___elf_lazy_symbol_av_gettime@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_gettime@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_gettime = { 0, "av_gettime" };
__asm__(".text\n.align 2\n.globl _av_gettime\n_av_gettime:\n\tmflr r0\n\tbcl 20, 31, Lav_gettime$pb\nLav_gettime$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_gettime-Lav_gettime$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_gettime-Lav_gettime$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_gettime() {
	__asm__(".symbol_resolver _av_gettime");
#if defined(__arm64__)
	return __elf_lazy_av_gettime;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_gettime");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_gettime_relative = { 0, "av_gettime_relative" };
extern void __elf_lazy_av_gettime_relative(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_gettime_relative\n___elf_lazy_av_gettime_relative:\n\tadrp x16, ___elf_lazy_symbol_av_gettime_relative@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_gettime_relative@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_gettime_relative = { 0, "av_gettime_relative" };
__asm__(".text\n.align 2\n.globl _av_gettime_relative\n_av_gettime_relative:\n\tmflr r0\n\tbcl 20, 31, Lav_gettime_relative$pb\nLav_gettime_relative$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_gettime_relative-Lav_gettime_relative$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_gettime_relative-Lav_gettime_relative$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_gettime_relative() {
	__asm__(".symbol_resolver _av_gettime_relative");
#if defined(__arm64__)
	return __elf_lazy_av_gettime_relative;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_gettime_relative");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_gettime_relative_is_monotonic = { 0, "av_gettime_relative_is_monotonic" };
extern void __elf_lazy_av_gettime_relative_is_monotonic(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_gettime_relative_is_monotonic\n___elf_lazy_av_gettime_relative_is_monotonic:\n\tadrp x16, ___elf_lazy_symbol_av_gettime_relative_is_monotonic@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_gettime_relative_is_monotonic@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_gettime_relative_is_monotonic = { 0, "av_gettime_relative_is_monotonic" };
__asm__(".text\n.align 2\n.globl _av_gettime_relative_is_monotonic\n_av_gettime_relative_is_monotonic:\n\tmflr r0\n\tbcl 20, 31, Lav_gettime_relative_is_monotonic$pb\nLav_gettime_relative_is_monotonic$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_gettime_relative_is_monotonic-Lav_gettime_relative_is_monotonic$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_gettime_relative_is_monotonic-Lav_gettime_relative_is_monotonic$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_gettime_relative_is_monotonic() {
	__asm__(".symbol_resolver _av_gettime_relative_is_monotonic");
#if defined(__arm64__)
	return __elf_lazy_av_gettime_relative_is_monotonic;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_gettime_relative_is_monotonic");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_alloc = { 0, "av_hash_alloc" };
extern void __elf_lazy_av_hash_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hash_alloc\n___elf_lazy_av_hash_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_hash_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hash_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_alloc = { 0, "av_hash_alloc" };
__asm__(".text\n.align 2\n.globl _av_hash_alloc\n_av_hash_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_hash_alloc$pb\nLav_hash_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hash_alloc-Lav_hash_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hash_alloc-Lav_hash_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hash_alloc() {
	__asm__(".symbol_resolver _av_hash_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_hash_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hash_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_final = { 0, "av_hash_final" };
extern void __elf_lazy_av_hash_final(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hash_final\n___elf_lazy_av_hash_final:\n\tadrp x16, ___elf_lazy_symbol_av_hash_final@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hash_final@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_final = { 0, "av_hash_final" };
__asm__(".text\n.align 2\n.globl _av_hash_final\n_av_hash_final:\n\tmflr r0\n\tbcl 20, 31, Lav_hash_final$pb\nLav_hash_final$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hash_final-Lav_hash_final$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hash_final-Lav_hash_final$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hash_final() {
	__asm__(".symbol_resolver _av_hash_final");
#if defined(__arm64__)
	return __elf_lazy_av_hash_final;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hash_final");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_final_b64 = { 0, "av_hash_final_b64" };
extern void __elf_lazy_av_hash_final_b64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hash_final_b64\n___elf_lazy_av_hash_final_b64:\n\tadrp x16, ___elf_lazy_symbol_av_hash_final_b64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hash_final_b64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_final_b64 = { 0, "av_hash_final_b64" };
__asm__(".text\n.align 2\n.globl _av_hash_final_b64\n_av_hash_final_b64:\n\tmflr r0\n\tbcl 20, 31, Lav_hash_final_b64$pb\nLav_hash_final_b64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hash_final_b64-Lav_hash_final_b64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hash_final_b64-Lav_hash_final_b64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hash_final_b64() {
	__asm__(".symbol_resolver _av_hash_final_b64");
#if defined(__arm64__)
	return __elf_lazy_av_hash_final_b64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hash_final_b64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_final_bin = { 0, "av_hash_final_bin" };
extern void __elf_lazy_av_hash_final_bin(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hash_final_bin\n___elf_lazy_av_hash_final_bin:\n\tadrp x16, ___elf_lazy_symbol_av_hash_final_bin@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hash_final_bin@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_final_bin = { 0, "av_hash_final_bin" };
__asm__(".text\n.align 2\n.globl _av_hash_final_bin\n_av_hash_final_bin:\n\tmflr r0\n\tbcl 20, 31, Lav_hash_final_bin$pb\nLav_hash_final_bin$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hash_final_bin-Lav_hash_final_bin$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hash_final_bin-Lav_hash_final_bin$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hash_final_bin() {
	__asm__(".symbol_resolver _av_hash_final_bin");
#if defined(__arm64__)
	return __elf_lazy_av_hash_final_bin;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hash_final_bin");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_final_hex = { 0, "av_hash_final_hex" };
extern void __elf_lazy_av_hash_final_hex(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hash_final_hex\n___elf_lazy_av_hash_final_hex:\n\tadrp x16, ___elf_lazy_symbol_av_hash_final_hex@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hash_final_hex@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_final_hex = { 0, "av_hash_final_hex" };
__asm__(".text\n.align 2\n.globl _av_hash_final_hex\n_av_hash_final_hex:\n\tmflr r0\n\tbcl 20, 31, Lav_hash_final_hex$pb\nLav_hash_final_hex$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hash_final_hex-Lav_hash_final_hex$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hash_final_hex-Lav_hash_final_hex$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hash_final_hex() {
	__asm__(".symbol_resolver _av_hash_final_hex");
#if defined(__arm64__)
	return __elf_lazy_av_hash_final_hex;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hash_final_hex");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_freep = { 0, "av_hash_freep" };
extern void __elf_lazy_av_hash_freep(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hash_freep\n___elf_lazy_av_hash_freep:\n\tadrp x16, ___elf_lazy_symbol_av_hash_freep@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hash_freep@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_freep = { 0, "av_hash_freep" };
__asm__(".text\n.align 2\n.globl _av_hash_freep\n_av_hash_freep:\n\tmflr r0\n\tbcl 20, 31, Lav_hash_freep$pb\nLav_hash_freep$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hash_freep-Lav_hash_freep$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hash_freep-Lav_hash_freep$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hash_freep() {
	__asm__(".symbol_resolver _av_hash_freep");
#if defined(__arm64__)
	return __elf_lazy_av_hash_freep;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hash_freep");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_get_name = { 0, "av_hash_get_name" };
extern void __elf_lazy_av_hash_get_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hash_get_name\n___elf_lazy_av_hash_get_name:\n\tadrp x16, ___elf_lazy_symbol_av_hash_get_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hash_get_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_get_name = { 0, "av_hash_get_name" };
__asm__(".text\n.align 2\n.globl _av_hash_get_name\n_av_hash_get_name:\n\tmflr r0\n\tbcl 20, 31, Lav_hash_get_name$pb\nLav_hash_get_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hash_get_name-Lav_hash_get_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hash_get_name-Lav_hash_get_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hash_get_name() {
	__asm__(".symbol_resolver _av_hash_get_name");
#if defined(__arm64__)
	return __elf_lazy_av_hash_get_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hash_get_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_get_size = { 0, "av_hash_get_size" };
extern void __elf_lazy_av_hash_get_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hash_get_size\n___elf_lazy_av_hash_get_size:\n\tadrp x16, ___elf_lazy_symbol_av_hash_get_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hash_get_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_get_size = { 0, "av_hash_get_size" };
__asm__(".text\n.align 2\n.globl _av_hash_get_size\n_av_hash_get_size:\n\tmflr r0\n\tbcl 20, 31, Lav_hash_get_size$pb\nLav_hash_get_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hash_get_size-Lav_hash_get_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hash_get_size-Lav_hash_get_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hash_get_size() {
	__asm__(".symbol_resolver _av_hash_get_size");
#if defined(__arm64__)
	return __elf_lazy_av_hash_get_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hash_get_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_init = { 0, "av_hash_init" };
extern void __elf_lazy_av_hash_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hash_init\n___elf_lazy_av_hash_init:\n\tadrp x16, ___elf_lazy_symbol_av_hash_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hash_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_init = { 0, "av_hash_init" };
__asm__(".text\n.align 2\n.globl _av_hash_init\n_av_hash_init:\n\tmflr r0\n\tbcl 20, 31, Lav_hash_init$pb\nLav_hash_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hash_init-Lav_hash_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hash_init-Lav_hash_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hash_init() {
	__asm__(".symbol_resolver _av_hash_init");
#if defined(__arm64__)
	return __elf_lazy_av_hash_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hash_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_names = { 0, "av_hash_names" };
extern void __elf_lazy_av_hash_names(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hash_names\n___elf_lazy_av_hash_names:\n\tadrp x16, ___elf_lazy_symbol_av_hash_names@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hash_names@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_names = { 0, "av_hash_names" };
__asm__(".text\n.align 2\n.globl _av_hash_names\n_av_hash_names:\n\tmflr r0\n\tbcl 20, 31, Lav_hash_names$pb\nLav_hash_names$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hash_names-Lav_hash_names$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hash_names-Lav_hash_names$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hash_names() {
	__asm__(".symbol_resolver _av_hash_names");
#if defined(__arm64__)
	return __elf_lazy_av_hash_names;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hash_names");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_update = { 0, "av_hash_update" };
extern void __elf_lazy_av_hash_update(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hash_update\n___elf_lazy_av_hash_update:\n\tadrp x16, ___elf_lazy_symbol_av_hash_update@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hash_update@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hash_update = { 0, "av_hash_update" };
__asm__(".text\n.align 2\n.globl _av_hash_update\n_av_hash_update:\n\tmflr r0\n\tbcl 20, 31, Lav_hash_update$pb\nLav_hash_update$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hash_update-Lav_hash_update$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hash_update-Lav_hash_update$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hash_update() {
	__asm__(".symbol_resolver _av_hash_update");
#if defined(__arm64__)
	return __elf_lazy_av_hash_update;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hash_update");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hmac_alloc = { 0, "av_hmac_alloc" };
extern void __elf_lazy_av_hmac_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hmac_alloc\n___elf_lazy_av_hmac_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_hmac_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hmac_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hmac_alloc = { 0, "av_hmac_alloc" };
__asm__(".text\n.align 2\n.globl _av_hmac_alloc\n_av_hmac_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_hmac_alloc$pb\nLav_hmac_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hmac_alloc-Lav_hmac_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hmac_alloc-Lav_hmac_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hmac_alloc() {
	__asm__(".symbol_resolver _av_hmac_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_hmac_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hmac_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hmac_calc = { 0, "av_hmac_calc" };
extern void __elf_lazy_av_hmac_calc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hmac_calc\n___elf_lazy_av_hmac_calc:\n\tadrp x16, ___elf_lazy_symbol_av_hmac_calc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hmac_calc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hmac_calc = { 0, "av_hmac_calc" };
__asm__(".text\n.align 2\n.globl _av_hmac_calc\n_av_hmac_calc:\n\tmflr r0\n\tbcl 20, 31, Lav_hmac_calc$pb\nLav_hmac_calc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hmac_calc-Lav_hmac_calc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hmac_calc-Lav_hmac_calc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hmac_calc() {
	__asm__(".symbol_resolver _av_hmac_calc");
#if defined(__arm64__)
	return __elf_lazy_av_hmac_calc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hmac_calc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hmac_final = { 0, "av_hmac_final" };
extern void __elf_lazy_av_hmac_final(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hmac_final\n___elf_lazy_av_hmac_final:\n\tadrp x16, ___elf_lazy_symbol_av_hmac_final@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hmac_final@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hmac_final = { 0, "av_hmac_final" };
__asm__(".text\n.align 2\n.globl _av_hmac_final\n_av_hmac_final:\n\tmflr r0\n\tbcl 20, 31, Lav_hmac_final$pb\nLav_hmac_final$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hmac_final-Lav_hmac_final$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hmac_final-Lav_hmac_final$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hmac_final() {
	__asm__(".symbol_resolver _av_hmac_final");
#if defined(__arm64__)
	return __elf_lazy_av_hmac_final;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hmac_final");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hmac_free = { 0, "av_hmac_free" };
extern void __elf_lazy_av_hmac_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hmac_free\n___elf_lazy_av_hmac_free:\n\tadrp x16, ___elf_lazy_symbol_av_hmac_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hmac_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hmac_free = { 0, "av_hmac_free" };
__asm__(".text\n.align 2\n.globl _av_hmac_free\n_av_hmac_free:\n\tmflr r0\n\tbcl 20, 31, Lav_hmac_free$pb\nLav_hmac_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hmac_free-Lav_hmac_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hmac_free-Lav_hmac_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hmac_free() {
	__asm__(".symbol_resolver _av_hmac_free");
#if defined(__arm64__)
	return __elf_lazy_av_hmac_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hmac_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hmac_init = { 0, "av_hmac_init" };
extern void __elf_lazy_av_hmac_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hmac_init\n___elf_lazy_av_hmac_init:\n\tadrp x16, ___elf_lazy_symbol_av_hmac_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hmac_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hmac_init = { 0, "av_hmac_init" };
__asm__(".text\n.align 2\n.globl _av_hmac_init\n_av_hmac_init:\n\tmflr r0\n\tbcl 20, 31, Lav_hmac_init$pb\nLav_hmac_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hmac_init-Lav_hmac_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hmac_init-Lav_hmac_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hmac_init() {
	__asm__(".symbol_resolver _av_hmac_init");
#if defined(__arm64__)
	return __elf_lazy_av_hmac_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hmac_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hmac_update = { 0, "av_hmac_update" };
extern void __elf_lazy_av_hmac_update(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hmac_update\n___elf_lazy_av_hmac_update:\n\tadrp x16, ___elf_lazy_symbol_av_hmac_update@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hmac_update@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hmac_update = { 0, "av_hmac_update" };
__asm__(".text\n.align 2\n.globl _av_hmac_update\n_av_hmac_update:\n\tmflr r0\n\tbcl 20, 31, Lav_hmac_update$pb\nLav_hmac_update$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hmac_update-Lav_hmac_update$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hmac_update-Lav_hmac_update$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hmac_update() {
	__asm__(".symbol_resolver _av_hmac_update");
#if defined(__arm64__)
	return __elf_lazy_av_hmac_update;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hmac_update");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_ctx_alloc = { 0, "av_hwdevice_ctx_alloc" };
extern void __elf_lazy_av_hwdevice_ctx_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwdevice_ctx_alloc\n___elf_lazy_av_hwdevice_ctx_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_hwdevice_ctx_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwdevice_ctx_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_ctx_alloc = { 0, "av_hwdevice_ctx_alloc" };
__asm__(".text\n.align 2\n.globl _av_hwdevice_ctx_alloc\n_av_hwdevice_ctx_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_hwdevice_ctx_alloc$pb\nLav_hwdevice_ctx_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwdevice_ctx_alloc-Lav_hwdevice_ctx_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwdevice_ctx_alloc-Lav_hwdevice_ctx_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwdevice_ctx_alloc() {
	__asm__(".symbol_resolver _av_hwdevice_ctx_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_hwdevice_ctx_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwdevice_ctx_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_ctx_create = { 0, "av_hwdevice_ctx_create" };
extern void __elf_lazy_av_hwdevice_ctx_create(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwdevice_ctx_create\n___elf_lazy_av_hwdevice_ctx_create:\n\tadrp x16, ___elf_lazy_symbol_av_hwdevice_ctx_create@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwdevice_ctx_create@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_ctx_create = { 0, "av_hwdevice_ctx_create" };
__asm__(".text\n.align 2\n.globl _av_hwdevice_ctx_create\n_av_hwdevice_ctx_create:\n\tmflr r0\n\tbcl 20, 31, Lav_hwdevice_ctx_create$pb\nLav_hwdevice_ctx_create$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwdevice_ctx_create-Lav_hwdevice_ctx_create$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwdevice_ctx_create-Lav_hwdevice_ctx_create$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwdevice_ctx_create() {
	__asm__(".symbol_resolver _av_hwdevice_ctx_create");
#if defined(__arm64__)
	return __elf_lazy_av_hwdevice_ctx_create;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwdevice_ctx_create");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_ctx_create_derived = { 0, "av_hwdevice_ctx_create_derived" };
extern void __elf_lazy_av_hwdevice_ctx_create_derived(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwdevice_ctx_create_derived\n___elf_lazy_av_hwdevice_ctx_create_derived:\n\tadrp x16, ___elf_lazy_symbol_av_hwdevice_ctx_create_derived@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwdevice_ctx_create_derived@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_ctx_create_derived = { 0, "av_hwdevice_ctx_create_derived" };
__asm__(".text\n.align 2\n.globl _av_hwdevice_ctx_create_derived\n_av_hwdevice_ctx_create_derived:\n\tmflr r0\n\tbcl 20, 31, Lav_hwdevice_ctx_create_derived$pb\nLav_hwdevice_ctx_create_derived$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwdevice_ctx_create_derived-Lav_hwdevice_ctx_create_derived$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwdevice_ctx_create_derived-Lav_hwdevice_ctx_create_derived$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwdevice_ctx_create_derived() {
	__asm__(".symbol_resolver _av_hwdevice_ctx_create_derived");
#if defined(__arm64__)
	return __elf_lazy_av_hwdevice_ctx_create_derived;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwdevice_ctx_create_derived");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_ctx_create_derived_opts = { 0, "av_hwdevice_ctx_create_derived_opts" };
extern void __elf_lazy_av_hwdevice_ctx_create_derived_opts(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwdevice_ctx_create_derived_opts\n___elf_lazy_av_hwdevice_ctx_create_derived_opts:\n\tadrp x16, ___elf_lazy_symbol_av_hwdevice_ctx_create_derived_opts@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwdevice_ctx_create_derived_opts@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_ctx_create_derived_opts = { 0, "av_hwdevice_ctx_create_derived_opts" };
__asm__(".text\n.align 2\n.globl _av_hwdevice_ctx_create_derived_opts\n_av_hwdevice_ctx_create_derived_opts:\n\tmflr r0\n\tbcl 20, 31, Lav_hwdevice_ctx_create_derived_opts$pb\nLav_hwdevice_ctx_create_derived_opts$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwdevice_ctx_create_derived_opts-Lav_hwdevice_ctx_create_derived_opts$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwdevice_ctx_create_derived_opts-Lav_hwdevice_ctx_create_derived_opts$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwdevice_ctx_create_derived_opts() {
	__asm__(".symbol_resolver _av_hwdevice_ctx_create_derived_opts");
#if defined(__arm64__)
	return __elf_lazy_av_hwdevice_ctx_create_derived_opts;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwdevice_ctx_create_derived_opts");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_ctx_init = { 0, "av_hwdevice_ctx_init" };
extern void __elf_lazy_av_hwdevice_ctx_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwdevice_ctx_init\n___elf_lazy_av_hwdevice_ctx_init:\n\tadrp x16, ___elf_lazy_symbol_av_hwdevice_ctx_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwdevice_ctx_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_ctx_init = { 0, "av_hwdevice_ctx_init" };
__asm__(".text\n.align 2\n.globl _av_hwdevice_ctx_init\n_av_hwdevice_ctx_init:\n\tmflr r0\n\tbcl 20, 31, Lav_hwdevice_ctx_init$pb\nLav_hwdevice_ctx_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwdevice_ctx_init-Lav_hwdevice_ctx_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwdevice_ctx_init-Lav_hwdevice_ctx_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwdevice_ctx_init() {
	__asm__(".symbol_resolver _av_hwdevice_ctx_init");
#if defined(__arm64__)
	return __elf_lazy_av_hwdevice_ctx_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwdevice_ctx_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_find_type_by_name = { 0, "av_hwdevice_find_type_by_name" };
extern void __elf_lazy_av_hwdevice_find_type_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwdevice_find_type_by_name\n___elf_lazy_av_hwdevice_find_type_by_name:\n\tadrp x16, ___elf_lazy_symbol_av_hwdevice_find_type_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwdevice_find_type_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_find_type_by_name = { 0, "av_hwdevice_find_type_by_name" };
__asm__(".text\n.align 2\n.globl _av_hwdevice_find_type_by_name\n_av_hwdevice_find_type_by_name:\n\tmflr r0\n\tbcl 20, 31, Lav_hwdevice_find_type_by_name$pb\nLav_hwdevice_find_type_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwdevice_find_type_by_name-Lav_hwdevice_find_type_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwdevice_find_type_by_name-Lav_hwdevice_find_type_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwdevice_find_type_by_name() {
	__asm__(".symbol_resolver _av_hwdevice_find_type_by_name");
#if defined(__arm64__)
	return __elf_lazy_av_hwdevice_find_type_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwdevice_find_type_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_get_hwframe_constraints = { 0, "av_hwdevice_get_hwframe_constraints" };
extern void __elf_lazy_av_hwdevice_get_hwframe_constraints(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwdevice_get_hwframe_constraints\n___elf_lazy_av_hwdevice_get_hwframe_constraints:\n\tadrp x16, ___elf_lazy_symbol_av_hwdevice_get_hwframe_constraints@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwdevice_get_hwframe_constraints@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_get_hwframe_constraints = { 0, "av_hwdevice_get_hwframe_constraints" };
__asm__(".text\n.align 2\n.globl _av_hwdevice_get_hwframe_constraints\n_av_hwdevice_get_hwframe_constraints:\n\tmflr r0\n\tbcl 20, 31, Lav_hwdevice_get_hwframe_constraints$pb\nLav_hwdevice_get_hwframe_constraints$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwdevice_get_hwframe_constraints-Lav_hwdevice_get_hwframe_constraints$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwdevice_get_hwframe_constraints-Lav_hwdevice_get_hwframe_constraints$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwdevice_get_hwframe_constraints() {
	__asm__(".symbol_resolver _av_hwdevice_get_hwframe_constraints");
#if defined(__arm64__)
	return __elf_lazy_av_hwdevice_get_hwframe_constraints;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwdevice_get_hwframe_constraints");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_get_type_name = { 0, "av_hwdevice_get_type_name" };
extern void __elf_lazy_av_hwdevice_get_type_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwdevice_get_type_name\n___elf_lazy_av_hwdevice_get_type_name:\n\tadrp x16, ___elf_lazy_symbol_av_hwdevice_get_type_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwdevice_get_type_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_get_type_name = { 0, "av_hwdevice_get_type_name" };
__asm__(".text\n.align 2\n.globl _av_hwdevice_get_type_name\n_av_hwdevice_get_type_name:\n\tmflr r0\n\tbcl 20, 31, Lav_hwdevice_get_type_name$pb\nLav_hwdevice_get_type_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwdevice_get_type_name-Lav_hwdevice_get_type_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwdevice_get_type_name-Lav_hwdevice_get_type_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwdevice_get_type_name() {
	__asm__(".symbol_resolver _av_hwdevice_get_type_name");
#if defined(__arm64__)
	return __elf_lazy_av_hwdevice_get_type_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwdevice_get_type_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_hwconfig_alloc = { 0, "av_hwdevice_hwconfig_alloc" };
extern void __elf_lazy_av_hwdevice_hwconfig_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwdevice_hwconfig_alloc\n___elf_lazy_av_hwdevice_hwconfig_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_hwdevice_hwconfig_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwdevice_hwconfig_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_hwconfig_alloc = { 0, "av_hwdevice_hwconfig_alloc" };
__asm__(".text\n.align 2\n.globl _av_hwdevice_hwconfig_alloc\n_av_hwdevice_hwconfig_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_hwdevice_hwconfig_alloc$pb\nLav_hwdevice_hwconfig_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwdevice_hwconfig_alloc-Lav_hwdevice_hwconfig_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwdevice_hwconfig_alloc-Lav_hwdevice_hwconfig_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwdevice_hwconfig_alloc() {
	__asm__(".symbol_resolver _av_hwdevice_hwconfig_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_hwdevice_hwconfig_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwdevice_hwconfig_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_iterate_types = { 0, "av_hwdevice_iterate_types" };
extern void __elf_lazy_av_hwdevice_iterate_types(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwdevice_iterate_types\n___elf_lazy_av_hwdevice_iterate_types:\n\tadrp x16, ___elf_lazy_symbol_av_hwdevice_iterate_types@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwdevice_iterate_types@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwdevice_iterate_types = { 0, "av_hwdevice_iterate_types" };
__asm__(".text\n.align 2\n.globl _av_hwdevice_iterate_types\n_av_hwdevice_iterate_types:\n\tmflr r0\n\tbcl 20, 31, Lav_hwdevice_iterate_types$pb\nLav_hwdevice_iterate_types$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwdevice_iterate_types-Lav_hwdevice_iterate_types$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwdevice_iterate_types-Lav_hwdevice_iterate_types$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwdevice_iterate_types() {
	__asm__(".symbol_resolver _av_hwdevice_iterate_types");
#if defined(__arm64__)
	return __elf_lazy_av_hwdevice_iterate_types;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwdevice_iterate_types");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_constraints_free = { 0, "av_hwframe_constraints_free" };
extern void __elf_lazy_av_hwframe_constraints_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwframe_constraints_free\n___elf_lazy_av_hwframe_constraints_free:\n\tadrp x16, ___elf_lazy_symbol_av_hwframe_constraints_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwframe_constraints_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_constraints_free = { 0, "av_hwframe_constraints_free" };
__asm__(".text\n.align 2\n.globl _av_hwframe_constraints_free\n_av_hwframe_constraints_free:\n\tmflr r0\n\tbcl 20, 31, Lav_hwframe_constraints_free$pb\nLav_hwframe_constraints_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwframe_constraints_free-Lav_hwframe_constraints_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwframe_constraints_free-Lav_hwframe_constraints_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwframe_constraints_free() {
	__asm__(".symbol_resolver _av_hwframe_constraints_free");
#if defined(__arm64__)
	return __elf_lazy_av_hwframe_constraints_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwframe_constraints_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_ctx_alloc = { 0, "av_hwframe_ctx_alloc" };
extern void __elf_lazy_av_hwframe_ctx_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwframe_ctx_alloc\n___elf_lazy_av_hwframe_ctx_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_hwframe_ctx_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwframe_ctx_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_ctx_alloc = { 0, "av_hwframe_ctx_alloc" };
__asm__(".text\n.align 2\n.globl _av_hwframe_ctx_alloc\n_av_hwframe_ctx_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_hwframe_ctx_alloc$pb\nLav_hwframe_ctx_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwframe_ctx_alloc-Lav_hwframe_ctx_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwframe_ctx_alloc-Lav_hwframe_ctx_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwframe_ctx_alloc() {
	__asm__(".symbol_resolver _av_hwframe_ctx_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_hwframe_ctx_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwframe_ctx_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_ctx_create_derived = { 0, "av_hwframe_ctx_create_derived" };
extern void __elf_lazy_av_hwframe_ctx_create_derived(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwframe_ctx_create_derived\n___elf_lazy_av_hwframe_ctx_create_derived:\n\tadrp x16, ___elf_lazy_symbol_av_hwframe_ctx_create_derived@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwframe_ctx_create_derived@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_ctx_create_derived = { 0, "av_hwframe_ctx_create_derived" };
__asm__(".text\n.align 2\n.globl _av_hwframe_ctx_create_derived\n_av_hwframe_ctx_create_derived:\n\tmflr r0\n\tbcl 20, 31, Lav_hwframe_ctx_create_derived$pb\nLav_hwframe_ctx_create_derived$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwframe_ctx_create_derived-Lav_hwframe_ctx_create_derived$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwframe_ctx_create_derived-Lav_hwframe_ctx_create_derived$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwframe_ctx_create_derived() {
	__asm__(".symbol_resolver _av_hwframe_ctx_create_derived");
#if defined(__arm64__)
	return __elf_lazy_av_hwframe_ctx_create_derived;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwframe_ctx_create_derived");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_ctx_init = { 0, "av_hwframe_ctx_init" };
extern void __elf_lazy_av_hwframe_ctx_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwframe_ctx_init\n___elf_lazy_av_hwframe_ctx_init:\n\tadrp x16, ___elf_lazy_symbol_av_hwframe_ctx_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwframe_ctx_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_ctx_init = { 0, "av_hwframe_ctx_init" };
__asm__(".text\n.align 2\n.globl _av_hwframe_ctx_init\n_av_hwframe_ctx_init:\n\tmflr r0\n\tbcl 20, 31, Lav_hwframe_ctx_init$pb\nLav_hwframe_ctx_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwframe_ctx_init-Lav_hwframe_ctx_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwframe_ctx_init-Lav_hwframe_ctx_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwframe_ctx_init() {
	__asm__(".symbol_resolver _av_hwframe_ctx_init");
#if defined(__arm64__)
	return __elf_lazy_av_hwframe_ctx_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwframe_ctx_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_get_buffer = { 0, "av_hwframe_get_buffer" };
extern void __elf_lazy_av_hwframe_get_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwframe_get_buffer\n___elf_lazy_av_hwframe_get_buffer:\n\tadrp x16, ___elf_lazy_symbol_av_hwframe_get_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwframe_get_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_get_buffer = { 0, "av_hwframe_get_buffer" };
__asm__(".text\n.align 2\n.globl _av_hwframe_get_buffer\n_av_hwframe_get_buffer:\n\tmflr r0\n\tbcl 20, 31, Lav_hwframe_get_buffer$pb\nLav_hwframe_get_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwframe_get_buffer-Lav_hwframe_get_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwframe_get_buffer-Lav_hwframe_get_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwframe_get_buffer() {
	__asm__(".symbol_resolver _av_hwframe_get_buffer");
#if defined(__arm64__)
	return __elf_lazy_av_hwframe_get_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwframe_get_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_map = { 0, "av_hwframe_map" };
extern void __elf_lazy_av_hwframe_map(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwframe_map\n___elf_lazy_av_hwframe_map:\n\tadrp x16, ___elf_lazy_symbol_av_hwframe_map@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwframe_map@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_map = { 0, "av_hwframe_map" };
__asm__(".text\n.align 2\n.globl _av_hwframe_map\n_av_hwframe_map:\n\tmflr r0\n\tbcl 20, 31, Lav_hwframe_map$pb\nLav_hwframe_map$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwframe_map-Lav_hwframe_map$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwframe_map-Lav_hwframe_map$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwframe_map() {
	__asm__(".symbol_resolver _av_hwframe_map");
#if defined(__arm64__)
	return __elf_lazy_av_hwframe_map;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwframe_map");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_transfer_data = { 0, "av_hwframe_transfer_data" };
extern void __elf_lazy_av_hwframe_transfer_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwframe_transfer_data\n___elf_lazy_av_hwframe_transfer_data:\n\tadrp x16, ___elf_lazy_symbol_av_hwframe_transfer_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwframe_transfer_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_transfer_data = { 0, "av_hwframe_transfer_data" };
__asm__(".text\n.align 2\n.globl _av_hwframe_transfer_data\n_av_hwframe_transfer_data:\n\tmflr r0\n\tbcl 20, 31, Lav_hwframe_transfer_data$pb\nLav_hwframe_transfer_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwframe_transfer_data-Lav_hwframe_transfer_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwframe_transfer_data-Lav_hwframe_transfer_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwframe_transfer_data() {
	__asm__(".symbol_resolver _av_hwframe_transfer_data");
#if defined(__arm64__)
	return __elf_lazy_av_hwframe_transfer_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwframe_transfer_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_transfer_get_formats = { 0, "av_hwframe_transfer_get_formats" };
extern void __elf_lazy_av_hwframe_transfer_get_formats(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_hwframe_transfer_get_formats\n___elf_lazy_av_hwframe_transfer_get_formats:\n\tadrp x16, ___elf_lazy_symbol_av_hwframe_transfer_get_formats@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_hwframe_transfer_get_formats@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_hwframe_transfer_get_formats = { 0, "av_hwframe_transfer_get_formats" };
__asm__(".text\n.align 2\n.globl _av_hwframe_transfer_get_formats\n_av_hwframe_transfer_get_formats:\n\tmflr r0\n\tbcl 20, 31, Lav_hwframe_transfer_get_formats$pb\nLav_hwframe_transfer_get_formats$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_hwframe_transfer_get_formats-Lav_hwframe_transfer_get_formats$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_hwframe_transfer_get_formats-Lav_hwframe_transfer_get_formats$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_hwframe_transfer_get_formats() {
	__asm__(".symbol_resolver _av_hwframe_transfer_get_formats");
#if defined(__arm64__)
	return __elf_lazy_av_hwframe_transfer_get_formats;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_hwframe_transfer_get_formats");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_i2int = { 0, "av_i2int" };
extern void __elf_lazy_av_i2int(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_i2int\n___elf_lazy_av_i2int:\n\tadrp x16, ___elf_lazy_symbol_av_i2int@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_i2int@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_i2int = { 0, "av_i2int" };
__asm__(".text\n.align 2\n.globl _av_i2int\n_av_i2int:\n\tmflr r0\n\tbcl 20, 31, Lav_i2int$pb\nLav_i2int$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_i2int-Lav_i2int$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_i2int-Lav_i2int$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_i2int() {
	__asm__(".symbol_resolver _av_i2int");
#if defined(__arm64__)
	return __elf_lazy_av_i2int;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_i2int");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_audio_element_add_layer = { 0, "av_iamf_audio_element_add_layer" };
extern void __elf_lazy_av_iamf_audio_element_add_layer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_iamf_audio_element_add_layer\n___elf_lazy_av_iamf_audio_element_add_layer:\n\tadrp x16, ___elf_lazy_symbol_av_iamf_audio_element_add_layer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_iamf_audio_element_add_layer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_audio_element_add_layer = { 0, "av_iamf_audio_element_add_layer" };
__asm__(".text\n.align 2\n.globl _av_iamf_audio_element_add_layer\n_av_iamf_audio_element_add_layer:\n\tmflr r0\n\tbcl 20, 31, Lav_iamf_audio_element_add_layer$pb\nLav_iamf_audio_element_add_layer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_iamf_audio_element_add_layer-Lav_iamf_audio_element_add_layer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_iamf_audio_element_add_layer-Lav_iamf_audio_element_add_layer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_iamf_audio_element_add_layer() {
	__asm__(".symbol_resolver _av_iamf_audio_element_add_layer");
#if defined(__arm64__)
	return __elf_lazy_av_iamf_audio_element_add_layer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_iamf_audio_element_add_layer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_audio_element_alloc = { 0, "av_iamf_audio_element_alloc" };
extern void __elf_lazy_av_iamf_audio_element_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_iamf_audio_element_alloc\n___elf_lazy_av_iamf_audio_element_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_iamf_audio_element_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_iamf_audio_element_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_audio_element_alloc = { 0, "av_iamf_audio_element_alloc" };
__asm__(".text\n.align 2\n.globl _av_iamf_audio_element_alloc\n_av_iamf_audio_element_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_iamf_audio_element_alloc$pb\nLav_iamf_audio_element_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_iamf_audio_element_alloc-Lav_iamf_audio_element_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_iamf_audio_element_alloc-Lav_iamf_audio_element_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_iamf_audio_element_alloc() {
	__asm__(".symbol_resolver _av_iamf_audio_element_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_iamf_audio_element_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_iamf_audio_element_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_audio_element_free = { 0, "av_iamf_audio_element_free" };
extern void __elf_lazy_av_iamf_audio_element_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_iamf_audio_element_free\n___elf_lazy_av_iamf_audio_element_free:\n\tadrp x16, ___elf_lazy_symbol_av_iamf_audio_element_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_iamf_audio_element_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_audio_element_free = { 0, "av_iamf_audio_element_free" };
__asm__(".text\n.align 2\n.globl _av_iamf_audio_element_free\n_av_iamf_audio_element_free:\n\tmflr r0\n\tbcl 20, 31, Lav_iamf_audio_element_free$pb\nLav_iamf_audio_element_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_iamf_audio_element_free-Lav_iamf_audio_element_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_iamf_audio_element_free-Lav_iamf_audio_element_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_iamf_audio_element_free() {
	__asm__(".symbol_resolver _av_iamf_audio_element_free");
#if defined(__arm64__)
	return __elf_lazy_av_iamf_audio_element_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_iamf_audio_element_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_audio_element_get_class = { 0, "av_iamf_audio_element_get_class" };
extern void __elf_lazy_av_iamf_audio_element_get_class(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_iamf_audio_element_get_class\n___elf_lazy_av_iamf_audio_element_get_class:\n\tadrp x16, ___elf_lazy_symbol_av_iamf_audio_element_get_class@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_iamf_audio_element_get_class@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_audio_element_get_class = { 0, "av_iamf_audio_element_get_class" };
__asm__(".text\n.align 2\n.globl _av_iamf_audio_element_get_class\n_av_iamf_audio_element_get_class:\n\tmflr r0\n\tbcl 20, 31, Lav_iamf_audio_element_get_class$pb\nLav_iamf_audio_element_get_class$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_iamf_audio_element_get_class-Lav_iamf_audio_element_get_class$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_iamf_audio_element_get_class-Lav_iamf_audio_element_get_class$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_iamf_audio_element_get_class() {
	__asm__(".symbol_resolver _av_iamf_audio_element_get_class");
#if defined(__arm64__)
	return __elf_lazy_av_iamf_audio_element_get_class;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_iamf_audio_element_get_class");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_mix_presentation_add_submix = { 0, "av_iamf_mix_presentation_add_submix" };
extern void __elf_lazy_av_iamf_mix_presentation_add_submix(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_iamf_mix_presentation_add_submix\n___elf_lazy_av_iamf_mix_presentation_add_submix:\n\tadrp x16, ___elf_lazy_symbol_av_iamf_mix_presentation_add_submix@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_iamf_mix_presentation_add_submix@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_mix_presentation_add_submix = { 0, "av_iamf_mix_presentation_add_submix" };
__asm__(".text\n.align 2\n.globl _av_iamf_mix_presentation_add_submix\n_av_iamf_mix_presentation_add_submix:\n\tmflr r0\n\tbcl 20, 31, Lav_iamf_mix_presentation_add_submix$pb\nLav_iamf_mix_presentation_add_submix$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_iamf_mix_presentation_add_submix-Lav_iamf_mix_presentation_add_submix$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_iamf_mix_presentation_add_submix-Lav_iamf_mix_presentation_add_submix$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_iamf_mix_presentation_add_submix() {
	__asm__(".symbol_resolver _av_iamf_mix_presentation_add_submix");
#if defined(__arm64__)
	return __elf_lazy_av_iamf_mix_presentation_add_submix;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_iamf_mix_presentation_add_submix");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_mix_presentation_alloc = { 0, "av_iamf_mix_presentation_alloc" };
extern void __elf_lazy_av_iamf_mix_presentation_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_iamf_mix_presentation_alloc\n___elf_lazy_av_iamf_mix_presentation_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_iamf_mix_presentation_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_iamf_mix_presentation_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_mix_presentation_alloc = { 0, "av_iamf_mix_presentation_alloc" };
__asm__(".text\n.align 2\n.globl _av_iamf_mix_presentation_alloc\n_av_iamf_mix_presentation_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_iamf_mix_presentation_alloc$pb\nLav_iamf_mix_presentation_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_iamf_mix_presentation_alloc-Lav_iamf_mix_presentation_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_iamf_mix_presentation_alloc-Lav_iamf_mix_presentation_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_iamf_mix_presentation_alloc() {
	__asm__(".symbol_resolver _av_iamf_mix_presentation_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_iamf_mix_presentation_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_iamf_mix_presentation_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_mix_presentation_free = { 0, "av_iamf_mix_presentation_free" };
extern void __elf_lazy_av_iamf_mix_presentation_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_iamf_mix_presentation_free\n___elf_lazy_av_iamf_mix_presentation_free:\n\tadrp x16, ___elf_lazy_symbol_av_iamf_mix_presentation_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_iamf_mix_presentation_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_mix_presentation_free = { 0, "av_iamf_mix_presentation_free" };
__asm__(".text\n.align 2\n.globl _av_iamf_mix_presentation_free\n_av_iamf_mix_presentation_free:\n\tmflr r0\n\tbcl 20, 31, Lav_iamf_mix_presentation_free$pb\nLav_iamf_mix_presentation_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_iamf_mix_presentation_free-Lav_iamf_mix_presentation_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_iamf_mix_presentation_free-Lav_iamf_mix_presentation_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_iamf_mix_presentation_free() {
	__asm__(".symbol_resolver _av_iamf_mix_presentation_free");
#if defined(__arm64__)
	return __elf_lazy_av_iamf_mix_presentation_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_iamf_mix_presentation_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_mix_presentation_get_class = { 0, "av_iamf_mix_presentation_get_class" };
extern void __elf_lazy_av_iamf_mix_presentation_get_class(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_iamf_mix_presentation_get_class\n___elf_lazy_av_iamf_mix_presentation_get_class:\n\tadrp x16, ___elf_lazy_symbol_av_iamf_mix_presentation_get_class@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_iamf_mix_presentation_get_class@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_mix_presentation_get_class = { 0, "av_iamf_mix_presentation_get_class" };
__asm__(".text\n.align 2\n.globl _av_iamf_mix_presentation_get_class\n_av_iamf_mix_presentation_get_class:\n\tmflr r0\n\tbcl 20, 31, Lav_iamf_mix_presentation_get_class$pb\nLav_iamf_mix_presentation_get_class$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_iamf_mix_presentation_get_class-Lav_iamf_mix_presentation_get_class$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_iamf_mix_presentation_get_class-Lav_iamf_mix_presentation_get_class$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_iamf_mix_presentation_get_class() {
	__asm__(".symbol_resolver _av_iamf_mix_presentation_get_class");
#if defined(__arm64__)
	return __elf_lazy_av_iamf_mix_presentation_get_class;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_iamf_mix_presentation_get_class");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_param_definition_alloc = { 0, "av_iamf_param_definition_alloc" };
extern void __elf_lazy_av_iamf_param_definition_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_iamf_param_definition_alloc\n___elf_lazy_av_iamf_param_definition_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_iamf_param_definition_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_iamf_param_definition_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_param_definition_alloc = { 0, "av_iamf_param_definition_alloc" };
__asm__(".text\n.align 2\n.globl _av_iamf_param_definition_alloc\n_av_iamf_param_definition_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_iamf_param_definition_alloc$pb\nLav_iamf_param_definition_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_iamf_param_definition_alloc-Lav_iamf_param_definition_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_iamf_param_definition_alloc-Lav_iamf_param_definition_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_iamf_param_definition_alloc() {
	__asm__(".symbol_resolver _av_iamf_param_definition_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_iamf_param_definition_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_iamf_param_definition_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_param_definition_get_class = { 0, "av_iamf_param_definition_get_class" };
extern void __elf_lazy_av_iamf_param_definition_get_class(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_iamf_param_definition_get_class\n___elf_lazy_av_iamf_param_definition_get_class:\n\tadrp x16, ___elf_lazy_symbol_av_iamf_param_definition_get_class@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_iamf_param_definition_get_class@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_param_definition_get_class = { 0, "av_iamf_param_definition_get_class" };
__asm__(".text\n.align 2\n.globl _av_iamf_param_definition_get_class\n_av_iamf_param_definition_get_class:\n\tmflr r0\n\tbcl 20, 31, Lav_iamf_param_definition_get_class$pb\nLav_iamf_param_definition_get_class$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_iamf_param_definition_get_class-Lav_iamf_param_definition_get_class$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_iamf_param_definition_get_class-Lav_iamf_param_definition_get_class$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_iamf_param_definition_get_class() {
	__asm__(".symbol_resolver _av_iamf_param_definition_get_class");
#if defined(__arm64__)
	return __elf_lazy_av_iamf_param_definition_get_class;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_iamf_param_definition_get_class");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_submix_add_element = { 0, "av_iamf_submix_add_element" };
extern void __elf_lazy_av_iamf_submix_add_element(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_iamf_submix_add_element\n___elf_lazy_av_iamf_submix_add_element:\n\tadrp x16, ___elf_lazy_symbol_av_iamf_submix_add_element@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_iamf_submix_add_element@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_submix_add_element = { 0, "av_iamf_submix_add_element" };
__asm__(".text\n.align 2\n.globl _av_iamf_submix_add_element\n_av_iamf_submix_add_element:\n\tmflr r0\n\tbcl 20, 31, Lav_iamf_submix_add_element$pb\nLav_iamf_submix_add_element$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_iamf_submix_add_element-Lav_iamf_submix_add_element$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_iamf_submix_add_element-Lav_iamf_submix_add_element$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_iamf_submix_add_element() {
	__asm__(".symbol_resolver _av_iamf_submix_add_element");
#if defined(__arm64__)
	return __elf_lazy_av_iamf_submix_add_element;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_iamf_submix_add_element");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_submix_add_layout = { 0, "av_iamf_submix_add_layout" };
extern void __elf_lazy_av_iamf_submix_add_layout(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_iamf_submix_add_layout\n___elf_lazy_av_iamf_submix_add_layout:\n\tadrp x16, ___elf_lazy_symbol_av_iamf_submix_add_layout@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_iamf_submix_add_layout@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_iamf_submix_add_layout = { 0, "av_iamf_submix_add_layout" };
__asm__(".text\n.align 2\n.globl _av_iamf_submix_add_layout\n_av_iamf_submix_add_layout:\n\tmflr r0\n\tbcl 20, 31, Lav_iamf_submix_add_layout$pb\nLav_iamf_submix_add_layout$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_iamf_submix_add_layout-Lav_iamf_submix_add_layout$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_iamf_submix_add_layout-Lav_iamf_submix_add_layout$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_iamf_submix_add_layout() {
	__asm__(".symbol_resolver _av_iamf_submix_add_layout");
#if defined(__arm64__)
	return __elf_lazy_av_iamf_submix_add_layout;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_iamf_submix_add_layout");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_alloc = { 0, "av_image_alloc" };
extern void __elf_lazy_av_image_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_alloc\n___elf_lazy_av_image_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_image_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_alloc = { 0, "av_image_alloc" };
__asm__(".text\n.align 2\n.globl _av_image_alloc\n_av_image_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_image_alloc$pb\nLav_image_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_alloc-Lav_image_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_alloc-Lav_image_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_alloc() {
	__asm__(".symbol_resolver _av_image_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_image_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_check_sar = { 0, "av_image_check_sar" };
extern void __elf_lazy_av_image_check_sar(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_check_sar\n___elf_lazy_av_image_check_sar:\n\tadrp x16, ___elf_lazy_symbol_av_image_check_sar@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_check_sar@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_check_sar = { 0, "av_image_check_sar" };
__asm__(".text\n.align 2\n.globl _av_image_check_sar\n_av_image_check_sar:\n\tmflr r0\n\tbcl 20, 31, Lav_image_check_sar$pb\nLav_image_check_sar$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_check_sar-Lav_image_check_sar$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_check_sar-Lav_image_check_sar$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_check_sar() {
	__asm__(".symbol_resolver _av_image_check_sar");
#if defined(__arm64__)
	return __elf_lazy_av_image_check_sar;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_check_sar");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_check_size = { 0, "av_image_check_size" };
extern void __elf_lazy_av_image_check_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_check_size\n___elf_lazy_av_image_check_size:\n\tadrp x16, ___elf_lazy_symbol_av_image_check_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_check_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_check_size = { 0, "av_image_check_size" };
__asm__(".text\n.align 2\n.globl _av_image_check_size\n_av_image_check_size:\n\tmflr r0\n\tbcl 20, 31, Lav_image_check_size$pb\nLav_image_check_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_check_size-Lav_image_check_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_check_size-Lav_image_check_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_check_size() {
	__asm__(".symbol_resolver _av_image_check_size");
#if defined(__arm64__)
	return __elf_lazy_av_image_check_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_check_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_check_size2 = { 0, "av_image_check_size2" };
extern void __elf_lazy_av_image_check_size2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_check_size2\n___elf_lazy_av_image_check_size2:\n\tadrp x16, ___elf_lazy_symbol_av_image_check_size2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_check_size2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_check_size2 = { 0, "av_image_check_size2" };
__asm__(".text\n.align 2\n.globl _av_image_check_size2\n_av_image_check_size2:\n\tmflr r0\n\tbcl 20, 31, Lav_image_check_size2$pb\nLav_image_check_size2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_check_size2-Lav_image_check_size2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_check_size2-Lav_image_check_size2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_check_size2() {
	__asm__(".symbol_resolver _av_image_check_size2");
#if defined(__arm64__)
	return __elf_lazy_av_image_check_size2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_check_size2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_copy = { 0, "av_image_copy" };
extern void __elf_lazy_av_image_copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_copy\n___elf_lazy_av_image_copy:\n\tadrp x16, ___elf_lazy_symbol_av_image_copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_copy = { 0, "av_image_copy" };
__asm__(".text\n.align 2\n.globl _av_image_copy\n_av_image_copy:\n\tmflr r0\n\tbcl 20, 31, Lav_image_copy$pb\nLav_image_copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_copy-Lav_image_copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_copy-Lav_image_copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_copy() {
	__asm__(".symbol_resolver _av_image_copy");
#if defined(__arm64__)
	return __elf_lazy_av_image_copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_copy_plane = { 0, "av_image_copy_plane" };
extern void __elf_lazy_av_image_copy_plane(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_copy_plane\n___elf_lazy_av_image_copy_plane:\n\tadrp x16, ___elf_lazy_symbol_av_image_copy_plane@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_copy_plane@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_copy_plane = { 0, "av_image_copy_plane" };
__asm__(".text\n.align 2\n.globl _av_image_copy_plane\n_av_image_copy_plane:\n\tmflr r0\n\tbcl 20, 31, Lav_image_copy_plane$pb\nLav_image_copy_plane$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_copy_plane-Lav_image_copy_plane$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_copy_plane-Lav_image_copy_plane$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_copy_plane() {
	__asm__(".symbol_resolver _av_image_copy_plane");
#if defined(__arm64__)
	return __elf_lazy_av_image_copy_plane;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_copy_plane");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_copy_plane_uc_from = { 0, "av_image_copy_plane_uc_from" };
extern void __elf_lazy_av_image_copy_plane_uc_from(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_copy_plane_uc_from\n___elf_lazy_av_image_copy_plane_uc_from:\n\tadrp x16, ___elf_lazy_symbol_av_image_copy_plane_uc_from@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_copy_plane_uc_from@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_copy_plane_uc_from = { 0, "av_image_copy_plane_uc_from" };
__asm__(".text\n.align 2\n.globl _av_image_copy_plane_uc_from\n_av_image_copy_plane_uc_from:\n\tmflr r0\n\tbcl 20, 31, Lav_image_copy_plane_uc_from$pb\nLav_image_copy_plane_uc_from$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_copy_plane_uc_from-Lav_image_copy_plane_uc_from$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_copy_plane_uc_from-Lav_image_copy_plane_uc_from$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_copy_plane_uc_from() {
	__asm__(".symbol_resolver _av_image_copy_plane_uc_from");
#if defined(__arm64__)
	return __elf_lazy_av_image_copy_plane_uc_from;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_copy_plane_uc_from");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_copy_to_buffer = { 0, "av_image_copy_to_buffer" };
extern void __elf_lazy_av_image_copy_to_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_copy_to_buffer\n___elf_lazy_av_image_copy_to_buffer:\n\tadrp x16, ___elf_lazy_symbol_av_image_copy_to_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_copy_to_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_copy_to_buffer = { 0, "av_image_copy_to_buffer" };
__asm__(".text\n.align 2\n.globl _av_image_copy_to_buffer\n_av_image_copy_to_buffer:\n\tmflr r0\n\tbcl 20, 31, Lav_image_copy_to_buffer$pb\nLav_image_copy_to_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_copy_to_buffer-Lav_image_copy_to_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_copy_to_buffer-Lav_image_copy_to_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_copy_to_buffer() {
	__asm__(".symbol_resolver _av_image_copy_to_buffer");
#if defined(__arm64__)
	return __elf_lazy_av_image_copy_to_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_copy_to_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_copy_uc_from = { 0, "av_image_copy_uc_from" };
extern void __elf_lazy_av_image_copy_uc_from(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_copy_uc_from\n___elf_lazy_av_image_copy_uc_from:\n\tadrp x16, ___elf_lazy_symbol_av_image_copy_uc_from@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_copy_uc_from@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_copy_uc_from = { 0, "av_image_copy_uc_from" };
__asm__(".text\n.align 2\n.globl _av_image_copy_uc_from\n_av_image_copy_uc_from:\n\tmflr r0\n\tbcl 20, 31, Lav_image_copy_uc_from$pb\nLav_image_copy_uc_from$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_copy_uc_from-Lav_image_copy_uc_from$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_copy_uc_from-Lav_image_copy_uc_from$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_copy_uc_from() {
	__asm__(".symbol_resolver _av_image_copy_uc_from");
#if defined(__arm64__)
	return __elf_lazy_av_image_copy_uc_from;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_copy_uc_from");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_fill_arrays = { 0, "av_image_fill_arrays" };
extern void __elf_lazy_av_image_fill_arrays(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_fill_arrays\n___elf_lazy_av_image_fill_arrays:\n\tadrp x16, ___elf_lazy_symbol_av_image_fill_arrays@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_fill_arrays@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_fill_arrays = { 0, "av_image_fill_arrays" };
__asm__(".text\n.align 2\n.globl _av_image_fill_arrays\n_av_image_fill_arrays:\n\tmflr r0\n\tbcl 20, 31, Lav_image_fill_arrays$pb\nLav_image_fill_arrays$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_fill_arrays-Lav_image_fill_arrays$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_fill_arrays-Lav_image_fill_arrays$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_fill_arrays() {
	__asm__(".symbol_resolver _av_image_fill_arrays");
#if defined(__arm64__)
	return __elf_lazy_av_image_fill_arrays;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_fill_arrays");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_fill_black = { 0, "av_image_fill_black" };
extern void __elf_lazy_av_image_fill_black(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_fill_black\n___elf_lazy_av_image_fill_black:\n\tadrp x16, ___elf_lazy_symbol_av_image_fill_black@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_fill_black@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_fill_black = { 0, "av_image_fill_black" };
__asm__(".text\n.align 2\n.globl _av_image_fill_black\n_av_image_fill_black:\n\tmflr r0\n\tbcl 20, 31, Lav_image_fill_black$pb\nLav_image_fill_black$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_fill_black-Lav_image_fill_black$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_fill_black-Lav_image_fill_black$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_fill_black() {
	__asm__(".symbol_resolver _av_image_fill_black");
#if defined(__arm64__)
	return __elf_lazy_av_image_fill_black;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_fill_black");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_fill_color = { 0, "av_image_fill_color" };
extern void __elf_lazy_av_image_fill_color(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_fill_color\n___elf_lazy_av_image_fill_color:\n\tadrp x16, ___elf_lazy_symbol_av_image_fill_color@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_fill_color@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_fill_color = { 0, "av_image_fill_color" };
__asm__(".text\n.align 2\n.globl _av_image_fill_color\n_av_image_fill_color:\n\tmflr r0\n\tbcl 20, 31, Lav_image_fill_color$pb\nLav_image_fill_color$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_fill_color-Lav_image_fill_color$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_fill_color-Lav_image_fill_color$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_fill_color() {
	__asm__(".symbol_resolver _av_image_fill_color");
#if defined(__arm64__)
	return __elf_lazy_av_image_fill_color;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_fill_color");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_fill_linesizes = { 0, "av_image_fill_linesizes" };
extern void __elf_lazy_av_image_fill_linesizes(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_fill_linesizes\n___elf_lazy_av_image_fill_linesizes:\n\tadrp x16, ___elf_lazy_symbol_av_image_fill_linesizes@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_fill_linesizes@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_fill_linesizes = { 0, "av_image_fill_linesizes" };
__asm__(".text\n.align 2\n.globl _av_image_fill_linesizes\n_av_image_fill_linesizes:\n\tmflr r0\n\tbcl 20, 31, Lav_image_fill_linesizes$pb\nLav_image_fill_linesizes$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_fill_linesizes-Lav_image_fill_linesizes$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_fill_linesizes-Lav_image_fill_linesizes$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_fill_linesizes() {
	__asm__(".symbol_resolver _av_image_fill_linesizes");
#if defined(__arm64__)
	return __elf_lazy_av_image_fill_linesizes;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_fill_linesizes");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_fill_max_pixsteps = { 0, "av_image_fill_max_pixsteps" };
extern void __elf_lazy_av_image_fill_max_pixsteps(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_fill_max_pixsteps\n___elf_lazy_av_image_fill_max_pixsteps:\n\tadrp x16, ___elf_lazy_symbol_av_image_fill_max_pixsteps@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_fill_max_pixsteps@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_fill_max_pixsteps = { 0, "av_image_fill_max_pixsteps" };
__asm__(".text\n.align 2\n.globl _av_image_fill_max_pixsteps\n_av_image_fill_max_pixsteps:\n\tmflr r0\n\tbcl 20, 31, Lav_image_fill_max_pixsteps$pb\nLav_image_fill_max_pixsteps$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_fill_max_pixsteps-Lav_image_fill_max_pixsteps$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_fill_max_pixsteps-Lav_image_fill_max_pixsteps$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_fill_max_pixsteps() {
	__asm__(".symbol_resolver _av_image_fill_max_pixsteps");
#if defined(__arm64__)
	return __elf_lazy_av_image_fill_max_pixsteps;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_fill_max_pixsteps");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_fill_plane_sizes = { 0, "av_image_fill_plane_sizes" };
extern void __elf_lazy_av_image_fill_plane_sizes(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_fill_plane_sizes\n___elf_lazy_av_image_fill_plane_sizes:\n\tadrp x16, ___elf_lazy_symbol_av_image_fill_plane_sizes@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_fill_plane_sizes@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_fill_plane_sizes = { 0, "av_image_fill_plane_sizes" };
__asm__(".text\n.align 2\n.globl _av_image_fill_plane_sizes\n_av_image_fill_plane_sizes:\n\tmflr r0\n\tbcl 20, 31, Lav_image_fill_plane_sizes$pb\nLav_image_fill_plane_sizes$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_fill_plane_sizes-Lav_image_fill_plane_sizes$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_fill_plane_sizes-Lav_image_fill_plane_sizes$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_fill_plane_sizes() {
	__asm__(".symbol_resolver _av_image_fill_plane_sizes");
#if defined(__arm64__)
	return __elf_lazy_av_image_fill_plane_sizes;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_fill_plane_sizes");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_fill_pointers = { 0, "av_image_fill_pointers" };
extern void __elf_lazy_av_image_fill_pointers(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_fill_pointers\n___elf_lazy_av_image_fill_pointers:\n\tadrp x16, ___elf_lazy_symbol_av_image_fill_pointers@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_fill_pointers@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_fill_pointers = { 0, "av_image_fill_pointers" };
__asm__(".text\n.align 2\n.globl _av_image_fill_pointers\n_av_image_fill_pointers:\n\tmflr r0\n\tbcl 20, 31, Lav_image_fill_pointers$pb\nLav_image_fill_pointers$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_fill_pointers-Lav_image_fill_pointers$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_fill_pointers-Lav_image_fill_pointers$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_fill_pointers() {
	__asm__(".symbol_resolver _av_image_fill_pointers");
#if defined(__arm64__)
	return __elf_lazy_av_image_fill_pointers;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_fill_pointers");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_get_buffer_size = { 0, "av_image_get_buffer_size" };
extern void __elf_lazy_av_image_get_buffer_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_get_buffer_size\n___elf_lazy_av_image_get_buffer_size:\n\tadrp x16, ___elf_lazy_symbol_av_image_get_buffer_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_get_buffer_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_get_buffer_size = { 0, "av_image_get_buffer_size" };
__asm__(".text\n.align 2\n.globl _av_image_get_buffer_size\n_av_image_get_buffer_size:\n\tmflr r0\n\tbcl 20, 31, Lav_image_get_buffer_size$pb\nLav_image_get_buffer_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_get_buffer_size-Lav_image_get_buffer_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_get_buffer_size-Lav_image_get_buffer_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_get_buffer_size() {
	__asm__(".symbol_resolver _av_image_get_buffer_size");
#if defined(__arm64__)
	return __elf_lazy_av_image_get_buffer_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_get_buffer_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_get_linesize = { 0, "av_image_get_linesize" };
extern void __elf_lazy_av_image_get_linesize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_image_get_linesize\n___elf_lazy_av_image_get_linesize:\n\tadrp x16, ___elf_lazy_symbol_av_image_get_linesize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_image_get_linesize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_image_get_linesize = { 0, "av_image_get_linesize" };
__asm__(".text\n.align 2\n.globl _av_image_get_linesize\n_av_image_get_linesize:\n\tmflr r0\n\tbcl 20, 31, Lav_image_get_linesize$pb\nLav_image_get_linesize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_image_get_linesize-Lav_image_get_linesize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_image_get_linesize-Lav_image_get_linesize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_image_get_linesize() {
	__asm__(".symbol_resolver _av_image_get_linesize");
#if defined(__arm64__)
	return __elf_lazy_av_image_get_linesize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_image_get_linesize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_int2i = { 0, "av_int2i" };
extern void __elf_lazy_av_int2i(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_int2i\n___elf_lazy_av_int2i:\n\tadrp x16, ___elf_lazy_symbol_av_int2i@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_int2i@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_int2i = { 0, "av_int2i" };
__asm__(".text\n.align 2\n.globl _av_int2i\n_av_int2i:\n\tmflr r0\n\tbcl 20, 31, Lav_int2i$pb\nLav_int2i$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_int2i-Lav_int2i$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_int2i-Lav_int2i$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_int2i() {
	__asm__(".symbol_resolver _av_int2i");
#if defined(__arm64__)
	return __elf_lazy_av_int2i;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_int2i");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_int_list_length_for_size = { 0, "av_int_list_length_for_size" };
extern void __elf_lazy_av_int_list_length_for_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_int_list_length_for_size\n___elf_lazy_av_int_list_length_for_size:\n\tadrp x16, ___elf_lazy_symbol_av_int_list_length_for_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_int_list_length_for_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_int_list_length_for_size = { 0, "av_int_list_length_for_size" };
__asm__(".text\n.align 2\n.globl _av_int_list_length_for_size\n_av_int_list_length_for_size:\n\tmflr r0\n\tbcl 20, 31, Lav_int_list_length_for_size$pb\nLav_int_list_length_for_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_int_list_length_for_size-Lav_int_list_length_for_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_int_list_length_for_size-Lav_int_list_length_for_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_int_list_length_for_size() {
	__asm__(".symbol_resolver _av_int_list_length_for_size");
#if defined(__arm64__)
	return __elf_lazy_av_int_list_length_for_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_int_list_length_for_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_lfg_init = { 0, "av_lfg_init" };
extern void __elf_lazy_av_lfg_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_lfg_init\n___elf_lazy_av_lfg_init:\n\tadrp x16, ___elf_lazy_symbol_av_lfg_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_lfg_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_lfg_init = { 0, "av_lfg_init" };
__asm__(".text\n.align 2\n.globl _av_lfg_init\n_av_lfg_init:\n\tmflr r0\n\tbcl 20, 31, Lav_lfg_init$pb\nLav_lfg_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_lfg_init-Lav_lfg_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_lfg_init-Lav_lfg_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_lfg_init() {
	__asm__(".symbol_resolver _av_lfg_init");
#if defined(__arm64__)
	return __elf_lazy_av_lfg_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_lfg_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_lfg_init_from_data = { 0, "av_lfg_init_from_data" };
extern void __elf_lazy_av_lfg_init_from_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_lfg_init_from_data\n___elf_lazy_av_lfg_init_from_data:\n\tadrp x16, ___elf_lazy_symbol_av_lfg_init_from_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_lfg_init_from_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_lfg_init_from_data = { 0, "av_lfg_init_from_data" };
__asm__(".text\n.align 2\n.globl _av_lfg_init_from_data\n_av_lfg_init_from_data:\n\tmflr r0\n\tbcl 20, 31, Lav_lfg_init_from_data$pb\nLav_lfg_init_from_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_lfg_init_from_data-Lav_lfg_init_from_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_lfg_init_from_data-Lav_lfg_init_from_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_lfg_init_from_data() {
	__asm__(".symbol_resolver _av_lfg_init_from_data");
#if defined(__arm64__)
	return __elf_lazy_av_lfg_init_from_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_lfg_init_from_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log = { 0, "av_log" };
extern void __elf_lazy_av_log(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_log\n___elf_lazy_av_log:\n\tadrp x16, ___elf_lazy_symbol_av_log@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_log@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log = { 0, "av_log" };
__asm__(".text\n.align 2\n.globl _av_log\n_av_log:\n\tmflr r0\n\tbcl 20, 31, Lav_log$pb\nLav_log$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_log-Lav_log$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_log-Lav_log$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_log() {
	__asm__(".symbol_resolver _av_log");
#if defined(__arm64__)
	return __elf_lazy_av_log;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_log");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log2 = { 0, "av_log2" };
extern void __elf_lazy_av_log2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_log2\n___elf_lazy_av_log2:\n\tadrp x16, ___elf_lazy_symbol_av_log2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_log2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log2 = { 0, "av_log2" };
__asm__(".text\n.align 2\n.globl _av_log2\n_av_log2:\n\tmflr r0\n\tbcl 20, 31, Lav_log2$pb\nLav_log2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_log2-Lav_log2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_log2-Lav_log2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_log2() {
	__asm__(".symbol_resolver _av_log2");
#if defined(__arm64__)
	return __elf_lazy_av_log2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_log2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log2_16bit = { 0, "av_log2_16bit" };
extern void __elf_lazy_av_log2_16bit(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_log2_16bit\n___elf_lazy_av_log2_16bit:\n\tadrp x16, ___elf_lazy_symbol_av_log2_16bit@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_log2_16bit@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log2_16bit = { 0, "av_log2_16bit" };
__asm__(".text\n.align 2\n.globl _av_log2_16bit\n_av_log2_16bit:\n\tmflr r0\n\tbcl 20, 31, Lav_log2_16bit$pb\nLav_log2_16bit$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_log2_16bit-Lav_log2_16bit$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_log2_16bit-Lav_log2_16bit$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_log2_16bit() {
	__asm__(".symbol_resolver _av_log2_16bit");
#if defined(__arm64__)
	return __elf_lazy_av_log2_16bit;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_log2_16bit");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log2_i = { 0, "av_log2_i" };
extern void __elf_lazy_av_log2_i(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_log2_i\n___elf_lazy_av_log2_i:\n\tadrp x16, ___elf_lazy_symbol_av_log2_i@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_log2_i@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log2_i = { 0, "av_log2_i" };
__asm__(".text\n.align 2\n.globl _av_log2_i\n_av_log2_i:\n\tmflr r0\n\tbcl 20, 31, Lav_log2_i$pb\nLav_log2_i$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_log2_i-Lav_log2_i$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_log2_i-Lav_log2_i$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_log2_i() {
	__asm__(".symbol_resolver _av_log2_i");
#if defined(__arm64__)
	return __elf_lazy_av_log2_i;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_log2_i");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_default_callback = { 0, "av_log_default_callback" };
extern void __elf_lazy_av_log_default_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_log_default_callback\n___elf_lazy_av_log_default_callback:\n\tadrp x16, ___elf_lazy_symbol_av_log_default_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_log_default_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_default_callback = { 0, "av_log_default_callback" };
__asm__(".text\n.align 2\n.globl _av_log_default_callback\n_av_log_default_callback:\n\tmflr r0\n\tbcl 20, 31, Lav_log_default_callback$pb\nLav_log_default_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_log_default_callback-Lav_log_default_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_log_default_callback-Lav_log_default_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_log_default_callback() {
	__asm__(".symbol_resolver _av_log_default_callback");
#if defined(__arm64__)
	return __elf_lazy_av_log_default_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_log_default_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_format_line = { 0, "av_log_format_line" };
extern void __elf_lazy_av_log_format_line(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_log_format_line\n___elf_lazy_av_log_format_line:\n\tadrp x16, ___elf_lazy_symbol_av_log_format_line@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_log_format_line@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_format_line = { 0, "av_log_format_line" };
__asm__(".text\n.align 2\n.globl _av_log_format_line\n_av_log_format_line:\n\tmflr r0\n\tbcl 20, 31, Lav_log_format_line$pb\nLav_log_format_line$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_log_format_line-Lav_log_format_line$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_log_format_line-Lav_log_format_line$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_log_format_line() {
	__asm__(".symbol_resolver _av_log_format_line");
#if defined(__arm64__)
	return __elf_lazy_av_log_format_line;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_log_format_line");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_format_line2 = { 0, "av_log_format_line2" };
extern void __elf_lazy_av_log_format_line2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_log_format_line2\n___elf_lazy_av_log_format_line2:\n\tadrp x16, ___elf_lazy_symbol_av_log_format_line2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_log_format_line2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_format_line2 = { 0, "av_log_format_line2" };
__asm__(".text\n.align 2\n.globl _av_log_format_line2\n_av_log_format_line2:\n\tmflr r0\n\tbcl 20, 31, Lav_log_format_line2$pb\nLav_log_format_line2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_log_format_line2-Lav_log_format_line2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_log_format_line2-Lav_log_format_line2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_log_format_line2() {
	__asm__(".symbol_resolver _av_log_format_line2");
#if defined(__arm64__)
	return __elf_lazy_av_log_format_line2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_log_format_line2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_get_flags = { 0, "av_log_get_flags" };
extern void __elf_lazy_av_log_get_flags(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_log_get_flags\n___elf_lazy_av_log_get_flags:\n\tadrp x16, ___elf_lazy_symbol_av_log_get_flags@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_log_get_flags@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_get_flags = { 0, "av_log_get_flags" };
__asm__(".text\n.align 2\n.globl _av_log_get_flags\n_av_log_get_flags:\n\tmflr r0\n\tbcl 20, 31, Lav_log_get_flags$pb\nLav_log_get_flags$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_log_get_flags-Lav_log_get_flags$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_log_get_flags-Lav_log_get_flags$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_log_get_flags() {
	__asm__(".symbol_resolver _av_log_get_flags");
#if defined(__arm64__)
	return __elf_lazy_av_log_get_flags;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_log_get_flags");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_get_level = { 0, "av_log_get_level" };
extern void __elf_lazy_av_log_get_level(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_log_get_level\n___elf_lazy_av_log_get_level:\n\tadrp x16, ___elf_lazy_symbol_av_log_get_level@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_log_get_level@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_get_level = { 0, "av_log_get_level" };
__asm__(".text\n.align 2\n.globl _av_log_get_level\n_av_log_get_level:\n\tmflr r0\n\tbcl 20, 31, Lav_log_get_level$pb\nLav_log_get_level$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_log_get_level-Lav_log_get_level$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_log_get_level-Lav_log_get_level$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_log_get_level() {
	__asm__(".symbol_resolver _av_log_get_level");
#if defined(__arm64__)
	return __elf_lazy_av_log_get_level;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_log_get_level");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_once = { 0, "av_log_once" };
extern void __elf_lazy_av_log_once(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_log_once\n___elf_lazy_av_log_once:\n\tadrp x16, ___elf_lazy_symbol_av_log_once@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_log_once@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_once = { 0, "av_log_once" };
__asm__(".text\n.align 2\n.globl _av_log_once\n_av_log_once:\n\tmflr r0\n\tbcl 20, 31, Lav_log_once$pb\nLav_log_once$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_log_once-Lav_log_once$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_log_once-Lav_log_once$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_log_once() {
	__asm__(".symbol_resolver _av_log_once");
#if defined(__arm64__)
	return __elf_lazy_av_log_once;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_log_once");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_set_callback = { 0, "av_log_set_callback" };
extern void __elf_lazy_av_log_set_callback(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_log_set_callback\n___elf_lazy_av_log_set_callback:\n\tadrp x16, ___elf_lazy_symbol_av_log_set_callback@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_log_set_callback@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_set_callback = { 0, "av_log_set_callback" };
__asm__(".text\n.align 2\n.globl _av_log_set_callback\n_av_log_set_callback:\n\tmflr r0\n\tbcl 20, 31, Lav_log_set_callback$pb\nLav_log_set_callback$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_log_set_callback-Lav_log_set_callback$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_log_set_callback-Lav_log_set_callback$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_log_set_callback() {
	__asm__(".symbol_resolver _av_log_set_callback");
#if defined(__arm64__)
	return __elf_lazy_av_log_set_callback;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_log_set_callback");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_set_flags = { 0, "av_log_set_flags" };
extern void __elf_lazy_av_log_set_flags(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_log_set_flags\n___elf_lazy_av_log_set_flags:\n\tadrp x16, ___elf_lazy_symbol_av_log_set_flags@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_log_set_flags@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_set_flags = { 0, "av_log_set_flags" };
__asm__(".text\n.align 2\n.globl _av_log_set_flags\n_av_log_set_flags:\n\tmflr r0\n\tbcl 20, 31, Lav_log_set_flags$pb\nLav_log_set_flags$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_log_set_flags-Lav_log_set_flags$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_log_set_flags-Lav_log_set_flags$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_log_set_flags() {
	__asm__(".symbol_resolver _av_log_set_flags");
#if defined(__arm64__)
	return __elf_lazy_av_log_set_flags;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_log_set_flags");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_set_level = { 0, "av_log_set_level" };
extern void __elf_lazy_av_log_set_level(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_log_set_level\n___elf_lazy_av_log_set_level:\n\tadrp x16, ___elf_lazy_symbol_av_log_set_level@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_log_set_level@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_log_set_level = { 0, "av_log_set_level" };
__asm__(".text\n.align 2\n.globl _av_log_set_level\n_av_log_set_level:\n\tmflr r0\n\tbcl 20, 31, Lav_log_set_level$pb\nLav_log_set_level$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_log_set_level-Lav_log_set_level$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_log_set_level-Lav_log_set_level$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_log_set_level() {
	__asm__(".symbol_resolver _av_log_set_level");
#if defined(__arm64__)
	return __elf_lazy_av_log_set_level;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_log_set_level");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_lzo1x_decode = { 0, "av_lzo1x_decode" };
extern void __elf_lazy_av_lzo1x_decode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_lzo1x_decode\n___elf_lazy_av_lzo1x_decode:\n\tadrp x16, ___elf_lazy_symbol_av_lzo1x_decode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_lzo1x_decode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_lzo1x_decode = { 0, "av_lzo1x_decode" };
__asm__(".text\n.align 2\n.globl _av_lzo1x_decode\n_av_lzo1x_decode:\n\tmflr r0\n\tbcl 20, 31, Lav_lzo1x_decode$pb\nLav_lzo1x_decode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_lzo1x_decode-Lav_lzo1x_decode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_lzo1x_decode-Lav_lzo1x_decode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_lzo1x_decode() {
	__asm__(".symbol_resolver _av_lzo1x_decode");
#if defined(__arm64__)
	return __elf_lazy_av_lzo1x_decode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_lzo1x_decode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_malloc = { 0, "av_malloc" };
extern void __elf_lazy_av_malloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_malloc\n___elf_lazy_av_malloc:\n\tadrp x16, ___elf_lazy_symbol_av_malloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_malloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_malloc = { 0, "av_malloc" };
__asm__(".text\n.align 2\n.globl _av_malloc\n_av_malloc:\n\tmflr r0\n\tbcl 20, 31, Lav_malloc$pb\nLav_malloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_malloc-Lav_malloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_malloc-Lav_malloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_malloc() {
	__asm__(".symbol_resolver _av_malloc");
#if defined(__arm64__)
	return __elf_lazy_av_malloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_malloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_malloc_array = { 0, "av_malloc_array" };
extern void __elf_lazy_av_malloc_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_malloc_array\n___elf_lazy_av_malloc_array:\n\tadrp x16, ___elf_lazy_symbol_av_malloc_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_malloc_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_malloc_array = { 0, "av_malloc_array" };
__asm__(".text\n.align 2\n.globl _av_malloc_array\n_av_malloc_array:\n\tmflr r0\n\tbcl 20, 31, Lav_malloc_array$pb\nLav_malloc_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_malloc_array-Lav_malloc_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_malloc_array-Lav_malloc_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_malloc_array() {
	__asm__(".symbol_resolver _av_malloc_array");
#if defined(__arm64__)
	return __elf_lazy_av_malloc_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_malloc_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mallocz = { 0, "av_mallocz" };
extern void __elf_lazy_av_mallocz(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_mallocz\n___elf_lazy_av_mallocz:\n\tadrp x16, ___elf_lazy_symbol_av_mallocz@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_mallocz@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mallocz = { 0, "av_mallocz" };
__asm__(".text\n.align 2\n.globl _av_mallocz\n_av_mallocz:\n\tmflr r0\n\tbcl 20, 31, Lav_mallocz$pb\nLav_mallocz$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_mallocz-Lav_mallocz$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_mallocz-Lav_mallocz$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_mallocz() {
	__asm__(".symbol_resolver _av_mallocz");
#if defined(__arm64__)
	return __elf_lazy_av_mallocz;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_mallocz");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mastering_display_metadata_alloc = { 0, "av_mastering_display_metadata_alloc" };
extern void __elf_lazy_av_mastering_display_metadata_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_mastering_display_metadata_alloc\n___elf_lazy_av_mastering_display_metadata_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_mastering_display_metadata_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_mastering_display_metadata_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mastering_display_metadata_alloc = { 0, "av_mastering_display_metadata_alloc" };
__asm__(".text\n.align 2\n.globl _av_mastering_display_metadata_alloc\n_av_mastering_display_metadata_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_mastering_display_metadata_alloc$pb\nLav_mastering_display_metadata_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_mastering_display_metadata_alloc-Lav_mastering_display_metadata_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_mastering_display_metadata_alloc-Lav_mastering_display_metadata_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_mastering_display_metadata_alloc() {
	__asm__(".symbol_resolver _av_mastering_display_metadata_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_mastering_display_metadata_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_mastering_display_metadata_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mastering_display_metadata_alloc_size = { 0, "av_mastering_display_metadata_alloc_size" };
extern void __elf_lazy_av_mastering_display_metadata_alloc_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_mastering_display_metadata_alloc_size\n___elf_lazy_av_mastering_display_metadata_alloc_size:\n\tadrp x16, ___elf_lazy_symbol_av_mastering_display_metadata_alloc_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_mastering_display_metadata_alloc_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mastering_display_metadata_alloc_size = { 0, "av_mastering_display_metadata_alloc_size" };
__asm__(".text\n.align 2\n.globl _av_mastering_display_metadata_alloc_size\n_av_mastering_display_metadata_alloc_size:\n\tmflr r0\n\tbcl 20, 31, Lav_mastering_display_metadata_alloc_size$pb\nLav_mastering_display_metadata_alloc_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_mastering_display_metadata_alloc_size-Lav_mastering_display_metadata_alloc_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_mastering_display_metadata_alloc_size-Lav_mastering_display_metadata_alloc_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_mastering_display_metadata_alloc_size() {
	__asm__(".symbol_resolver _av_mastering_display_metadata_alloc_size");
#if defined(__arm64__)
	return __elf_lazy_av_mastering_display_metadata_alloc_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_mastering_display_metadata_alloc_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mastering_display_metadata_create_side_data = { 0, "av_mastering_display_metadata_create_side_data" };
extern void __elf_lazy_av_mastering_display_metadata_create_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_mastering_display_metadata_create_side_data\n___elf_lazy_av_mastering_display_metadata_create_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_mastering_display_metadata_create_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_mastering_display_metadata_create_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mastering_display_metadata_create_side_data = { 0, "av_mastering_display_metadata_create_side_data" };
__asm__(".text\n.align 2\n.globl _av_mastering_display_metadata_create_side_data\n_av_mastering_display_metadata_create_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_mastering_display_metadata_create_side_data$pb\nLav_mastering_display_metadata_create_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_mastering_display_metadata_create_side_data-Lav_mastering_display_metadata_create_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_mastering_display_metadata_create_side_data-Lav_mastering_display_metadata_create_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_mastering_display_metadata_create_side_data() {
	__asm__(".symbol_resolver _av_mastering_display_metadata_create_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_mastering_display_metadata_create_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_mastering_display_metadata_create_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_match_list = { 0, "av_match_list" };
extern void __elf_lazy_av_match_list(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_match_list\n___elf_lazy_av_match_list:\n\tadrp x16, ___elf_lazy_symbol_av_match_list@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_match_list@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_match_list = { 0, "av_match_list" };
__asm__(".text\n.align 2\n.globl _av_match_list\n_av_match_list:\n\tmflr r0\n\tbcl 20, 31, Lav_match_list$pb\nLav_match_list$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_match_list-Lav_match_list$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_match_list-Lav_match_list$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_match_list() {
	__asm__(".symbol_resolver _av_match_list");
#if defined(__arm64__)
	return __elf_lazy_av_match_list;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_match_list");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_match_name = { 0, "av_match_name" };
extern void __elf_lazy_av_match_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_match_name\n___elf_lazy_av_match_name:\n\tadrp x16, ___elf_lazy_symbol_av_match_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_match_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_match_name = { 0, "av_match_name" };
__asm__(".text\n.align 2\n.globl _av_match_name\n_av_match_name:\n\tmflr r0\n\tbcl 20, 31, Lav_match_name$pb\nLav_match_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_match_name-Lav_match_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_match_name-Lav_match_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_match_name() {
	__asm__(".symbol_resolver _av_match_name");
#if defined(__arm64__)
	return __elf_lazy_av_match_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_match_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_max_alloc = { 0, "av_max_alloc" };
extern void __elf_lazy_av_max_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_max_alloc\n___elf_lazy_av_max_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_max_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_max_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_max_alloc = { 0, "av_max_alloc" };
__asm__(".text\n.align 2\n.globl _av_max_alloc\n_av_max_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_max_alloc$pb\nLav_max_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_max_alloc-Lav_max_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_max_alloc-Lav_max_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_max_alloc() {
	__asm__(".symbol_resolver _av_max_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_max_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_max_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_md5_alloc = { 0, "av_md5_alloc" };
extern void __elf_lazy_av_md5_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_md5_alloc\n___elf_lazy_av_md5_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_md5_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_md5_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_md5_alloc = { 0, "av_md5_alloc" };
__asm__(".text\n.align 2\n.globl _av_md5_alloc\n_av_md5_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_md5_alloc$pb\nLav_md5_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_md5_alloc-Lav_md5_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_md5_alloc-Lav_md5_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_md5_alloc() {
	__asm__(".symbol_resolver _av_md5_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_md5_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_md5_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_md5_final = { 0, "av_md5_final" };
extern void __elf_lazy_av_md5_final(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_md5_final\n___elf_lazy_av_md5_final:\n\tadrp x16, ___elf_lazy_symbol_av_md5_final@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_md5_final@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_md5_final = { 0, "av_md5_final" };
__asm__(".text\n.align 2\n.globl _av_md5_final\n_av_md5_final:\n\tmflr r0\n\tbcl 20, 31, Lav_md5_final$pb\nLav_md5_final$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_md5_final-Lav_md5_final$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_md5_final-Lav_md5_final$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_md5_final() {
	__asm__(".symbol_resolver _av_md5_final");
#if defined(__arm64__)
	return __elf_lazy_av_md5_final;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_md5_final");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_md5_init = { 0, "av_md5_init" };
extern void __elf_lazy_av_md5_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_md5_init\n___elf_lazy_av_md5_init:\n\tadrp x16, ___elf_lazy_symbol_av_md5_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_md5_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_md5_init = { 0, "av_md5_init" };
__asm__(".text\n.align 2\n.globl _av_md5_init\n_av_md5_init:\n\tmflr r0\n\tbcl 20, 31, Lav_md5_init$pb\nLav_md5_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_md5_init-Lav_md5_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_md5_init-Lav_md5_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_md5_init() {
	__asm__(".symbol_resolver _av_md5_init");
#if defined(__arm64__)
	return __elf_lazy_av_md5_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_md5_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_md5_sum = { 0, "av_md5_sum" };
extern void __elf_lazy_av_md5_sum(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_md5_sum\n___elf_lazy_av_md5_sum:\n\tadrp x16, ___elf_lazy_symbol_av_md5_sum@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_md5_sum@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_md5_sum = { 0, "av_md5_sum" };
__asm__(".text\n.align 2\n.globl _av_md5_sum\n_av_md5_sum:\n\tmflr r0\n\tbcl 20, 31, Lav_md5_sum$pb\nLav_md5_sum$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_md5_sum-Lav_md5_sum$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_md5_sum-Lav_md5_sum$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_md5_sum() {
	__asm__(".symbol_resolver _av_md5_sum");
#if defined(__arm64__)
	return __elf_lazy_av_md5_sum;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_md5_sum");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_md5_update = { 0, "av_md5_update" };
extern void __elf_lazy_av_md5_update(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_md5_update\n___elf_lazy_av_md5_update:\n\tadrp x16, ___elf_lazy_symbol_av_md5_update@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_md5_update@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_md5_update = { 0, "av_md5_update" };
__asm__(".text\n.align 2\n.globl _av_md5_update\n_av_md5_update:\n\tmflr r0\n\tbcl 20, 31, Lav_md5_update$pb\nLav_md5_update$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_md5_update-Lav_md5_update$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_md5_update-Lav_md5_update$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_md5_update() {
	__asm__(".symbol_resolver _av_md5_update");
#if defined(__arm64__)
	return __elf_lazy_av_md5_update;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_md5_update");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_memcpy_backptr = { 0, "av_memcpy_backptr" };
extern void __elf_lazy_av_memcpy_backptr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_memcpy_backptr\n___elf_lazy_av_memcpy_backptr:\n\tadrp x16, ___elf_lazy_symbol_av_memcpy_backptr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_memcpy_backptr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_memcpy_backptr = { 0, "av_memcpy_backptr" };
__asm__(".text\n.align 2\n.globl _av_memcpy_backptr\n_av_memcpy_backptr:\n\tmflr r0\n\tbcl 20, 31, Lav_memcpy_backptr$pb\nLav_memcpy_backptr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_memcpy_backptr-Lav_memcpy_backptr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_memcpy_backptr-Lav_memcpy_backptr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_memcpy_backptr() {
	__asm__(".symbol_resolver _av_memcpy_backptr");
#if defined(__arm64__)
	return __elf_lazy_av_memcpy_backptr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_memcpy_backptr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_memdup = { 0, "av_memdup" };
extern void __elf_lazy_av_memdup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_memdup\n___elf_lazy_av_memdup:\n\tadrp x16, ___elf_lazy_symbol_av_memdup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_memdup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_memdup = { 0, "av_memdup" };
__asm__(".text\n.align 2\n.globl _av_memdup\n_av_memdup:\n\tmflr r0\n\tbcl 20, 31, Lav_memdup$pb\nLav_memdup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_memdup-Lav_memdup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_memdup-Lav_memdup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_memdup() {
	__asm__(".symbol_resolver _av_memdup");
#if defined(__arm64__)
	return __elf_lazy_av_memdup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_memdup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mod_i = { 0, "av_mod_i" };
extern void __elf_lazy_av_mod_i(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_mod_i\n___elf_lazy_av_mod_i:\n\tadrp x16, ___elf_lazy_symbol_av_mod_i@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_mod_i@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mod_i = { 0, "av_mod_i" };
__asm__(".text\n.align 2\n.globl _av_mod_i\n_av_mod_i:\n\tmflr r0\n\tbcl 20, 31, Lav_mod_i$pb\nLav_mod_i$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_mod_i-Lav_mod_i$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_mod_i-Lav_mod_i$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_mod_i() {
	__asm__(".symbol_resolver _av_mod_i");
#if defined(__arm64__)
	return __elf_lazy_av_mod_i;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_mod_i");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mul_i = { 0, "av_mul_i" };
extern void __elf_lazy_av_mul_i(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_mul_i\n___elf_lazy_av_mul_i:\n\tadrp x16, ___elf_lazy_symbol_av_mul_i@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_mul_i@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mul_i = { 0, "av_mul_i" };
__asm__(".text\n.align 2\n.globl _av_mul_i\n_av_mul_i:\n\tmflr r0\n\tbcl 20, 31, Lav_mul_i$pb\nLav_mul_i$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_mul_i-Lav_mul_i$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_mul_i-Lav_mul_i$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_mul_i() {
	__asm__(".symbol_resolver _av_mul_i");
#if defined(__arm64__)
	return __elf_lazy_av_mul_i;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_mul_i");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mul_q = { 0, "av_mul_q" };
extern void __elf_lazy_av_mul_q(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_mul_q\n___elf_lazy_av_mul_q:\n\tadrp x16, ___elf_lazy_symbol_av_mul_q@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_mul_q@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mul_q = { 0, "av_mul_q" };
__asm__(".text\n.align 2\n.globl _av_mul_q\n_av_mul_q:\n\tmflr r0\n\tbcl 20, 31, Lav_mul_q$pb\nLav_mul_q$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_mul_q-Lav_mul_q$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_mul_q-Lav_mul_q$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_mul_q() {
	__asm__(".symbol_resolver _av_mul_q");
#if defined(__arm64__)
	return __elf_lazy_av_mul_q;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_mul_q");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_murmur3_alloc = { 0, "av_murmur3_alloc" };
extern void __elf_lazy_av_murmur3_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_murmur3_alloc\n___elf_lazy_av_murmur3_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_murmur3_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_murmur3_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_murmur3_alloc = { 0, "av_murmur3_alloc" };
__asm__(".text\n.align 2\n.globl _av_murmur3_alloc\n_av_murmur3_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_murmur3_alloc$pb\nLav_murmur3_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_murmur3_alloc-Lav_murmur3_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_murmur3_alloc-Lav_murmur3_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_murmur3_alloc() {
	__asm__(".symbol_resolver _av_murmur3_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_murmur3_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_murmur3_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_murmur3_final = { 0, "av_murmur3_final" };
extern void __elf_lazy_av_murmur3_final(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_murmur3_final\n___elf_lazy_av_murmur3_final:\n\tadrp x16, ___elf_lazy_symbol_av_murmur3_final@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_murmur3_final@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_murmur3_final = { 0, "av_murmur3_final" };
__asm__(".text\n.align 2\n.globl _av_murmur3_final\n_av_murmur3_final:\n\tmflr r0\n\tbcl 20, 31, Lav_murmur3_final$pb\nLav_murmur3_final$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_murmur3_final-Lav_murmur3_final$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_murmur3_final-Lav_murmur3_final$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_murmur3_final() {
	__asm__(".symbol_resolver _av_murmur3_final");
#if defined(__arm64__)
	return __elf_lazy_av_murmur3_final;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_murmur3_final");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_murmur3_init = { 0, "av_murmur3_init" };
extern void __elf_lazy_av_murmur3_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_murmur3_init\n___elf_lazy_av_murmur3_init:\n\tadrp x16, ___elf_lazy_symbol_av_murmur3_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_murmur3_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_murmur3_init = { 0, "av_murmur3_init" };
__asm__(".text\n.align 2\n.globl _av_murmur3_init\n_av_murmur3_init:\n\tmflr r0\n\tbcl 20, 31, Lav_murmur3_init$pb\nLav_murmur3_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_murmur3_init-Lav_murmur3_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_murmur3_init-Lav_murmur3_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_murmur3_init() {
	__asm__(".symbol_resolver _av_murmur3_init");
#if defined(__arm64__)
	return __elf_lazy_av_murmur3_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_murmur3_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_murmur3_init_seeded = { 0, "av_murmur3_init_seeded" };
extern void __elf_lazy_av_murmur3_init_seeded(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_murmur3_init_seeded\n___elf_lazy_av_murmur3_init_seeded:\n\tadrp x16, ___elf_lazy_symbol_av_murmur3_init_seeded@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_murmur3_init_seeded@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_murmur3_init_seeded = { 0, "av_murmur3_init_seeded" };
__asm__(".text\n.align 2\n.globl _av_murmur3_init_seeded\n_av_murmur3_init_seeded:\n\tmflr r0\n\tbcl 20, 31, Lav_murmur3_init_seeded$pb\nLav_murmur3_init_seeded$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_murmur3_init_seeded-Lav_murmur3_init_seeded$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_murmur3_init_seeded-Lav_murmur3_init_seeded$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_murmur3_init_seeded() {
	__asm__(".symbol_resolver _av_murmur3_init_seeded");
#if defined(__arm64__)
	return __elf_lazy_av_murmur3_init_seeded;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_murmur3_init_seeded");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_murmur3_update = { 0, "av_murmur3_update" };
extern void __elf_lazy_av_murmur3_update(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_murmur3_update\n___elf_lazy_av_murmur3_update:\n\tadrp x16, ___elf_lazy_symbol_av_murmur3_update@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_murmur3_update@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_murmur3_update = { 0, "av_murmur3_update" };
__asm__(".text\n.align 2\n.globl _av_murmur3_update\n_av_murmur3_update:\n\tmflr r0\n\tbcl 20, 31, Lav_murmur3_update$pb\nLav_murmur3_update$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_murmur3_update-Lav_murmur3_update$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_murmur3_update-Lav_murmur3_update$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_murmur3_update() {
	__asm__(".symbol_resolver _av_murmur3_update");
#if defined(__arm64__)
	return __elf_lazy_av_murmur3_update;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_murmur3_update");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_nearer_q = { 0, "av_nearer_q" };
extern void __elf_lazy_av_nearer_q(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_nearer_q\n___elf_lazy_av_nearer_q:\n\tadrp x16, ___elf_lazy_symbol_av_nearer_q@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_nearer_q@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_nearer_q = { 0, "av_nearer_q" };
__asm__(".text\n.align 2\n.globl _av_nearer_q\n_av_nearer_q:\n\tmflr r0\n\tbcl 20, 31, Lav_nearer_q$pb\nLav_nearer_q$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_nearer_q-Lav_nearer_q$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_nearer_q-Lav_nearer_q$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_nearer_q() {
	__asm__(".symbol_resolver _av_nearer_q");
#if defined(__arm64__)
	return __elf_lazy_av_nearer_q;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_nearer_q");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_child_class_iterate = { 0, "av_opt_child_class_iterate" };
extern void __elf_lazy_av_opt_child_class_iterate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_child_class_iterate\n___elf_lazy_av_opt_child_class_iterate:\n\tadrp x16, ___elf_lazy_symbol_av_opt_child_class_iterate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_child_class_iterate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_child_class_iterate = { 0, "av_opt_child_class_iterate" };
__asm__(".text\n.align 2\n.globl _av_opt_child_class_iterate\n_av_opt_child_class_iterate:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_child_class_iterate$pb\nLav_opt_child_class_iterate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_child_class_iterate-Lav_opt_child_class_iterate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_child_class_iterate-Lav_opt_child_class_iterate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_child_class_iterate() {
	__asm__(".symbol_resolver _av_opt_child_class_iterate");
#if defined(__arm64__)
	return __elf_lazy_av_opt_child_class_iterate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_child_class_iterate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_child_next = { 0, "av_opt_child_next" };
extern void __elf_lazy_av_opt_child_next(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_child_next\n___elf_lazy_av_opt_child_next:\n\tadrp x16, ___elf_lazy_symbol_av_opt_child_next@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_child_next@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_child_next = { 0, "av_opt_child_next" };
__asm__(".text\n.align 2\n.globl _av_opt_child_next\n_av_opt_child_next:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_child_next$pb\nLav_opt_child_next$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_child_next-Lav_opt_child_next$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_child_next-Lav_opt_child_next$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_child_next() {
	__asm__(".symbol_resolver _av_opt_child_next");
#if defined(__arm64__)
	return __elf_lazy_av_opt_child_next;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_child_next");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_copy = { 0, "av_opt_copy" };
extern void __elf_lazy_av_opt_copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_copy\n___elf_lazy_av_opt_copy:\n\tadrp x16, ___elf_lazy_symbol_av_opt_copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_copy = { 0, "av_opt_copy" };
__asm__(".text\n.align 2\n.globl _av_opt_copy\n_av_opt_copy:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_copy$pb\nLav_opt_copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_copy-Lav_opt_copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_copy-Lav_opt_copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_copy() {
	__asm__(".symbol_resolver _av_opt_copy");
#if defined(__arm64__)
	return __elf_lazy_av_opt_copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_eval_double = { 0, "av_opt_eval_double" };
extern void __elf_lazy_av_opt_eval_double(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_eval_double\n___elf_lazy_av_opt_eval_double:\n\tadrp x16, ___elf_lazy_symbol_av_opt_eval_double@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_eval_double@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_eval_double = { 0, "av_opt_eval_double" };
__asm__(".text\n.align 2\n.globl _av_opt_eval_double\n_av_opt_eval_double:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_eval_double$pb\nLav_opt_eval_double$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_eval_double-Lav_opt_eval_double$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_eval_double-Lav_opt_eval_double$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_eval_double() {
	__asm__(".symbol_resolver _av_opt_eval_double");
#if defined(__arm64__)
	return __elf_lazy_av_opt_eval_double;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_eval_double");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_eval_flags = { 0, "av_opt_eval_flags" };
extern void __elf_lazy_av_opt_eval_flags(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_eval_flags\n___elf_lazy_av_opt_eval_flags:\n\tadrp x16, ___elf_lazy_symbol_av_opt_eval_flags@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_eval_flags@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_eval_flags = { 0, "av_opt_eval_flags" };
__asm__(".text\n.align 2\n.globl _av_opt_eval_flags\n_av_opt_eval_flags:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_eval_flags$pb\nLav_opt_eval_flags$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_eval_flags-Lav_opt_eval_flags$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_eval_flags-Lav_opt_eval_flags$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_eval_flags() {
	__asm__(".symbol_resolver _av_opt_eval_flags");
#if defined(__arm64__)
	return __elf_lazy_av_opt_eval_flags;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_eval_flags");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_eval_float = { 0, "av_opt_eval_float" };
extern void __elf_lazy_av_opt_eval_float(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_eval_float\n___elf_lazy_av_opt_eval_float:\n\tadrp x16, ___elf_lazy_symbol_av_opt_eval_float@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_eval_float@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_eval_float = { 0, "av_opt_eval_float" };
__asm__(".text\n.align 2\n.globl _av_opt_eval_float\n_av_opt_eval_float:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_eval_float$pb\nLav_opt_eval_float$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_eval_float-Lav_opt_eval_float$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_eval_float-Lav_opt_eval_float$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_eval_float() {
	__asm__(".symbol_resolver _av_opt_eval_float");
#if defined(__arm64__)
	return __elf_lazy_av_opt_eval_float;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_eval_float");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_eval_int = { 0, "av_opt_eval_int" };
extern void __elf_lazy_av_opt_eval_int(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_eval_int\n___elf_lazy_av_opt_eval_int:\n\tadrp x16, ___elf_lazy_symbol_av_opt_eval_int@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_eval_int@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_eval_int = { 0, "av_opt_eval_int" };
__asm__(".text\n.align 2\n.globl _av_opt_eval_int\n_av_opt_eval_int:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_eval_int$pb\nLav_opt_eval_int$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_eval_int-Lav_opt_eval_int$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_eval_int-Lav_opt_eval_int$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_eval_int() {
	__asm__(".symbol_resolver _av_opt_eval_int");
#if defined(__arm64__)
	return __elf_lazy_av_opt_eval_int;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_eval_int");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_eval_int64 = { 0, "av_opt_eval_int64" };
extern void __elf_lazy_av_opt_eval_int64(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_eval_int64\n___elf_lazy_av_opt_eval_int64:\n\tadrp x16, ___elf_lazy_symbol_av_opt_eval_int64@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_eval_int64@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_eval_int64 = { 0, "av_opt_eval_int64" };
__asm__(".text\n.align 2\n.globl _av_opt_eval_int64\n_av_opt_eval_int64:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_eval_int64$pb\nLav_opt_eval_int64$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_eval_int64-Lav_opt_eval_int64$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_eval_int64-Lav_opt_eval_int64$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_eval_int64() {
	__asm__(".symbol_resolver _av_opt_eval_int64");
#if defined(__arm64__)
	return __elf_lazy_av_opt_eval_int64;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_eval_int64");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_eval_q = { 0, "av_opt_eval_q" };
extern void __elf_lazy_av_opt_eval_q(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_eval_q\n___elf_lazy_av_opt_eval_q:\n\tadrp x16, ___elf_lazy_symbol_av_opt_eval_q@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_eval_q@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_eval_q = { 0, "av_opt_eval_q" };
__asm__(".text\n.align 2\n.globl _av_opt_eval_q\n_av_opt_eval_q:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_eval_q$pb\nLav_opt_eval_q$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_eval_q-Lav_opt_eval_q$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_eval_q-Lav_opt_eval_q$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_eval_q() {
	__asm__(".symbol_resolver _av_opt_eval_q");
#if defined(__arm64__)
	return __elf_lazy_av_opt_eval_q;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_eval_q");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_eval_uint = { 0, "av_opt_eval_uint" };
extern void __elf_lazy_av_opt_eval_uint(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_eval_uint\n___elf_lazy_av_opt_eval_uint:\n\tadrp x16, ___elf_lazy_symbol_av_opt_eval_uint@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_eval_uint@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_eval_uint = { 0, "av_opt_eval_uint" };
__asm__(".text\n.align 2\n.globl _av_opt_eval_uint\n_av_opt_eval_uint:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_eval_uint$pb\nLav_opt_eval_uint$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_eval_uint-Lav_opt_eval_uint$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_eval_uint-Lav_opt_eval_uint$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_eval_uint() {
	__asm__(".symbol_resolver _av_opt_eval_uint");
#if defined(__arm64__)
	return __elf_lazy_av_opt_eval_uint;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_eval_uint");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_find = { 0, "av_opt_find" };
extern void __elf_lazy_av_opt_find(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_find\n___elf_lazy_av_opt_find:\n\tadrp x16, ___elf_lazy_symbol_av_opt_find@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_find@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_find = { 0, "av_opt_find" };
__asm__(".text\n.align 2\n.globl _av_opt_find\n_av_opt_find:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_find$pb\nLav_opt_find$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_find-Lav_opt_find$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_find-Lav_opt_find$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_find() {
	__asm__(".symbol_resolver _av_opt_find");
#if defined(__arm64__)
	return __elf_lazy_av_opt_find;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_find");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_find2 = { 0, "av_opt_find2" };
extern void __elf_lazy_av_opt_find2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_find2\n___elf_lazy_av_opt_find2:\n\tadrp x16, ___elf_lazy_symbol_av_opt_find2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_find2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_find2 = { 0, "av_opt_find2" };
__asm__(".text\n.align 2\n.globl _av_opt_find2\n_av_opt_find2:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_find2$pb\nLav_opt_find2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_find2-Lav_opt_find2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_find2-Lav_opt_find2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_find2() {
	__asm__(".symbol_resolver _av_opt_find2");
#if defined(__arm64__)
	return __elf_lazy_av_opt_find2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_find2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_flag_is_set = { 0, "av_opt_flag_is_set" };
extern void __elf_lazy_av_opt_flag_is_set(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_flag_is_set\n___elf_lazy_av_opt_flag_is_set:\n\tadrp x16, ___elf_lazy_symbol_av_opt_flag_is_set@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_flag_is_set@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_flag_is_set = { 0, "av_opt_flag_is_set" };
__asm__(".text\n.align 2\n.globl _av_opt_flag_is_set\n_av_opt_flag_is_set:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_flag_is_set$pb\nLav_opt_flag_is_set$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_flag_is_set-Lav_opt_flag_is_set$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_flag_is_set-Lav_opt_flag_is_set$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_flag_is_set() {
	__asm__(".symbol_resolver _av_opt_flag_is_set");
#if defined(__arm64__)
	return __elf_lazy_av_opt_flag_is_set;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_flag_is_set");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_free = { 0, "av_opt_free" };
extern void __elf_lazy_av_opt_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_free\n___elf_lazy_av_opt_free:\n\tadrp x16, ___elf_lazy_symbol_av_opt_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_free = { 0, "av_opt_free" };
__asm__(".text\n.align 2\n.globl _av_opt_free\n_av_opt_free:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_free$pb\nLav_opt_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_free-Lav_opt_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_free-Lav_opt_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_free() {
	__asm__(".symbol_resolver _av_opt_free");
#if defined(__arm64__)
	return __elf_lazy_av_opt_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_freep_ranges = { 0, "av_opt_freep_ranges" };
extern void __elf_lazy_av_opt_freep_ranges(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_freep_ranges\n___elf_lazy_av_opt_freep_ranges:\n\tadrp x16, ___elf_lazy_symbol_av_opt_freep_ranges@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_freep_ranges@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_freep_ranges = { 0, "av_opt_freep_ranges" };
__asm__(".text\n.align 2\n.globl _av_opt_freep_ranges\n_av_opt_freep_ranges:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_freep_ranges$pb\nLav_opt_freep_ranges$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_freep_ranges-Lav_opt_freep_ranges$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_freep_ranges-Lav_opt_freep_ranges$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_freep_ranges() {
	__asm__(".symbol_resolver _av_opt_freep_ranges");
#if defined(__arm64__)
	return __elf_lazy_av_opt_freep_ranges;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_freep_ranges");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get = { 0, "av_opt_get" };
extern void __elf_lazy_av_opt_get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_get\n___elf_lazy_av_opt_get:\n\tadrp x16, ___elf_lazy_symbol_av_opt_get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get = { 0, "av_opt_get" };
__asm__(".text\n.align 2\n.globl _av_opt_get\n_av_opt_get:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_get$pb\nLav_opt_get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_get-Lav_opt_get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_get-Lav_opt_get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_get() {
	__asm__(".symbol_resolver _av_opt_get");
#if defined(__arm64__)
	return __elf_lazy_av_opt_get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_array = { 0, "av_opt_get_array" };
extern void __elf_lazy_av_opt_get_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_get_array\n___elf_lazy_av_opt_get_array:\n\tadrp x16, ___elf_lazy_symbol_av_opt_get_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_get_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_array = { 0, "av_opt_get_array" };
__asm__(".text\n.align 2\n.globl _av_opt_get_array\n_av_opt_get_array:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_get_array$pb\nLav_opt_get_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_get_array-Lav_opt_get_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_get_array-Lav_opt_get_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_get_array() {
	__asm__(".symbol_resolver _av_opt_get_array");
#if defined(__arm64__)
	return __elf_lazy_av_opt_get_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_get_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_array_size = { 0, "av_opt_get_array_size" };
extern void __elf_lazy_av_opt_get_array_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_get_array_size\n___elf_lazy_av_opt_get_array_size:\n\tadrp x16, ___elf_lazy_symbol_av_opt_get_array_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_get_array_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_array_size = { 0, "av_opt_get_array_size" };
__asm__(".text\n.align 2\n.globl _av_opt_get_array_size\n_av_opt_get_array_size:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_get_array_size$pb\nLav_opt_get_array_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_get_array_size-Lav_opt_get_array_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_get_array_size-Lav_opt_get_array_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_get_array_size() {
	__asm__(".symbol_resolver _av_opt_get_array_size");
#if defined(__arm64__)
	return __elf_lazy_av_opt_get_array_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_get_array_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_chlayout = { 0, "av_opt_get_chlayout" };
extern void __elf_lazy_av_opt_get_chlayout(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_get_chlayout\n___elf_lazy_av_opt_get_chlayout:\n\tadrp x16, ___elf_lazy_symbol_av_opt_get_chlayout@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_get_chlayout@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_chlayout = { 0, "av_opt_get_chlayout" };
__asm__(".text\n.align 2\n.globl _av_opt_get_chlayout\n_av_opt_get_chlayout:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_get_chlayout$pb\nLav_opt_get_chlayout$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_get_chlayout-Lav_opt_get_chlayout$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_get_chlayout-Lav_opt_get_chlayout$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_get_chlayout() {
	__asm__(".symbol_resolver _av_opt_get_chlayout");
#if defined(__arm64__)
	return __elf_lazy_av_opt_get_chlayout;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_get_chlayout");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_dict_val = { 0, "av_opt_get_dict_val" };
extern void __elf_lazy_av_opt_get_dict_val(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_get_dict_val\n___elf_lazy_av_opt_get_dict_val:\n\tadrp x16, ___elf_lazy_symbol_av_opt_get_dict_val@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_get_dict_val@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_dict_val = { 0, "av_opt_get_dict_val" };
__asm__(".text\n.align 2\n.globl _av_opt_get_dict_val\n_av_opt_get_dict_val:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_get_dict_val$pb\nLav_opt_get_dict_val$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_get_dict_val-Lav_opt_get_dict_val$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_get_dict_val-Lav_opt_get_dict_val$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_get_dict_val() {
	__asm__(".symbol_resolver _av_opt_get_dict_val");
#if defined(__arm64__)
	return __elf_lazy_av_opt_get_dict_val;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_get_dict_val");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_double = { 0, "av_opt_get_double" };
extern void __elf_lazy_av_opt_get_double(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_get_double\n___elf_lazy_av_opt_get_double:\n\tadrp x16, ___elf_lazy_symbol_av_opt_get_double@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_get_double@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_double = { 0, "av_opt_get_double" };
__asm__(".text\n.align 2\n.globl _av_opt_get_double\n_av_opt_get_double:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_get_double$pb\nLav_opt_get_double$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_get_double-Lav_opt_get_double$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_get_double-Lav_opt_get_double$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_get_double() {
	__asm__(".symbol_resolver _av_opt_get_double");
#if defined(__arm64__)
	return __elf_lazy_av_opt_get_double;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_get_double");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_image_size = { 0, "av_opt_get_image_size" };
extern void __elf_lazy_av_opt_get_image_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_get_image_size\n___elf_lazy_av_opt_get_image_size:\n\tadrp x16, ___elf_lazy_symbol_av_opt_get_image_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_get_image_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_image_size = { 0, "av_opt_get_image_size" };
__asm__(".text\n.align 2\n.globl _av_opt_get_image_size\n_av_opt_get_image_size:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_get_image_size$pb\nLav_opt_get_image_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_get_image_size-Lav_opt_get_image_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_get_image_size-Lav_opt_get_image_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_get_image_size() {
	__asm__(".symbol_resolver _av_opt_get_image_size");
#if defined(__arm64__)
	return __elf_lazy_av_opt_get_image_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_get_image_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_int = { 0, "av_opt_get_int" };
extern void __elf_lazy_av_opt_get_int(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_get_int\n___elf_lazy_av_opt_get_int:\n\tadrp x16, ___elf_lazy_symbol_av_opt_get_int@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_get_int@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_int = { 0, "av_opt_get_int" };
__asm__(".text\n.align 2\n.globl _av_opt_get_int\n_av_opt_get_int:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_get_int$pb\nLav_opt_get_int$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_get_int-Lav_opt_get_int$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_get_int-Lav_opt_get_int$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_get_int() {
	__asm__(".symbol_resolver _av_opt_get_int");
#if defined(__arm64__)
	return __elf_lazy_av_opt_get_int;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_get_int");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_key_value = { 0, "av_opt_get_key_value" };
extern void __elf_lazy_av_opt_get_key_value(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_get_key_value\n___elf_lazy_av_opt_get_key_value:\n\tadrp x16, ___elf_lazy_symbol_av_opt_get_key_value@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_get_key_value@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_key_value = { 0, "av_opt_get_key_value" };
__asm__(".text\n.align 2\n.globl _av_opt_get_key_value\n_av_opt_get_key_value:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_get_key_value$pb\nLav_opt_get_key_value$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_get_key_value-Lav_opt_get_key_value$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_get_key_value-Lav_opt_get_key_value$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_get_key_value() {
	__asm__(".symbol_resolver _av_opt_get_key_value");
#if defined(__arm64__)
	return __elf_lazy_av_opt_get_key_value;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_get_key_value");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_pixel_fmt = { 0, "av_opt_get_pixel_fmt" };
extern void __elf_lazy_av_opt_get_pixel_fmt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_get_pixel_fmt\n___elf_lazy_av_opt_get_pixel_fmt:\n\tadrp x16, ___elf_lazy_symbol_av_opt_get_pixel_fmt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_get_pixel_fmt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_pixel_fmt = { 0, "av_opt_get_pixel_fmt" };
__asm__(".text\n.align 2\n.globl _av_opt_get_pixel_fmt\n_av_opt_get_pixel_fmt:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_get_pixel_fmt$pb\nLav_opt_get_pixel_fmt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_get_pixel_fmt-Lav_opt_get_pixel_fmt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_get_pixel_fmt-Lav_opt_get_pixel_fmt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_get_pixel_fmt() {
	__asm__(".symbol_resolver _av_opt_get_pixel_fmt");
#if defined(__arm64__)
	return __elf_lazy_av_opt_get_pixel_fmt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_get_pixel_fmt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_q = { 0, "av_opt_get_q" };
extern void __elf_lazy_av_opt_get_q(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_get_q\n___elf_lazy_av_opt_get_q:\n\tadrp x16, ___elf_lazy_symbol_av_opt_get_q@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_get_q@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_q = { 0, "av_opt_get_q" };
__asm__(".text\n.align 2\n.globl _av_opt_get_q\n_av_opt_get_q:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_get_q$pb\nLav_opt_get_q$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_get_q-Lav_opt_get_q$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_get_q-Lav_opt_get_q$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_get_q() {
	__asm__(".symbol_resolver _av_opt_get_q");
#if defined(__arm64__)
	return __elf_lazy_av_opt_get_q;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_get_q");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_sample_fmt = { 0, "av_opt_get_sample_fmt" };
extern void __elf_lazy_av_opt_get_sample_fmt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_get_sample_fmt\n___elf_lazy_av_opt_get_sample_fmt:\n\tadrp x16, ___elf_lazy_symbol_av_opt_get_sample_fmt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_get_sample_fmt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_sample_fmt = { 0, "av_opt_get_sample_fmt" };
__asm__(".text\n.align 2\n.globl _av_opt_get_sample_fmt\n_av_opt_get_sample_fmt:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_get_sample_fmt$pb\nLav_opt_get_sample_fmt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_get_sample_fmt-Lav_opt_get_sample_fmt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_get_sample_fmt-Lav_opt_get_sample_fmt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_get_sample_fmt() {
	__asm__(".symbol_resolver _av_opt_get_sample_fmt");
#if defined(__arm64__)
	return __elf_lazy_av_opt_get_sample_fmt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_get_sample_fmt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_video_rate = { 0, "av_opt_get_video_rate" };
extern void __elf_lazy_av_opt_get_video_rate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_get_video_rate\n___elf_lazy_av_opt_get_video_rate:\n\tadrp x16, ___elf_lazy_symbol_av_opt_get_video_rate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_get_video_rate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_get_video_rate = { 0, "av_opt_get_video_rate" };
__asm__(".text\n.align 2\n.globl _av_opt_get_video_rate\n_av_opt_get_video_rate:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_get_video_rate$pb\nLav_opt_get_video_rate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_get_video_rate-Lav_opt_get_video_rate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_get_video_rate-Lav_opt_get_video_rate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_get_video_rate() {
	__asm__(".symbol_resolver _av_opt_get_video_rate");
#if defined(__arm64__)
	return __elf_lazy_av_opt_get_video_rate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_get_video_rate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_is_set_to_default = { 0, "av_opt_is_set_to_default" };
extern void __elf_lazy_av_opt_is_set_to_default(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_is_set_to_default\n___elf_lazy_av_opt_is_set_to_default:\n\tadrp x16, ___elf_lazy_symbol_av_opt_is_set_to_default@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_is_set_to_default@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_is_set_to_default = { 0, "av_opt_is_set_to_default" };
__asm__(".text\n.align 2\n.globl _av_opt_is_set_to_default\n_av_opt_is_set_to_default:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_is_set_to_default$pb\nLav_opt_is_set_to_default$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_is_set_to_default-Lav_opt_is_set_to_default$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_is_set_to_default-Lav_opt_is_set_to_default$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_is_set_to_default() {
	__asm__(".symbol_resolver _av_opt_is_set_to_default");
#if defined(__arm64__)
	return __elf_lazy_av_opt_is_set_to_default;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_is_set_to_default");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_is_set_to_default_by_name = { 0, "av_opt_is_set_to_default_by_name" };
extern void __elf_lazy_av_opt_is_set_to_default_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_is_set_to_default_by_name\n___elf_lazy_av_opt_is_set_to_default_by_name:\n\tadrp x16, ___elf_lazy_symbol_av_opt_is_set_to_default_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_is_set_to_default_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_is_set_to_default_by_name = { 0, "av_opt_is_set_to_default_by_name" };
__asm__(".text\n.align 2\n.globl _av_opt_is_set_to_default_by_name\n_av_opt_is_set_to_default_by_name:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_is_set_to_default_by_name$pb\nLav_opt_is_set_to_default_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_is_set_to_default_by_name-Lav_opt_is_set_to_default_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_is_set_to_default_by_name-Lav_opt_is_set_to_default_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_is_set_to_default_by_name() {
	__asm__(".symbol_resolver _av_opt_is_set_to_default_by_name");
#if defined(__arm64__)
	return __elf_lazy_av_opt_is_set_to_default_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_is_set_to_default_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_next = { 0, "av_opt_next" };
extern void __elf_lazy_av_opt_next(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_next\n___elf_lazy_av_opt_next:\n\tadrp x16, ___elf_lazy_symbol_av_opt_next@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_next@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_next = { 0, "av_opt_next" };
__asm__(".text\n.align 2\n.globl _av_opt_next\n_av_opt_next:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_next$pb\nLav_opt_next$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_next-Lav_opt_next$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_next-Lav_opt_next$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_next() {
	__asm__(".symbol_resolver _av_opt_next");
#if defined(__arm64__)
	return __elf_lazy_av_opt_next;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_next");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_ptr = { 0, "av_opt_ptr" };
extern void __elf_lazy_av_opt_ptr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_ptr\n___elf_lazy_av_opt_ptr:\n\tadrp x16, ___elf_lazy_symbol_av_opt_ptr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_ptr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_ptr = { 0, "av_opt_ptr" };
__asm__(".text\n.align 2\n.globl _av_opt_ptr\n_av_opt_ptr:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_ptr$pb\nLav_opt_ptr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_ptr-Lav_opt_ptr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_ptr-Lav_opt_ptr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_ptr() {
	__asm__(".symbol_resolver _av_opt_ptr");
#if defined(__arm64__)
	return __elf_lazy_av_opt_ptr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_ptr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_query_ranges = { 0, "av_opt_query_ranges" };
extern void __elf_lazy_av_opt_query_ranges(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_query_ranges\n___elf_lazy_av_opt_query_ranges:\n\tadrp x16, ___elf_lazy_symbol_av_opt_query_ranges@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_query_ranges@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_query_ranges = { 0, "av_opt_query_ranges" };
__asm__(".text\n.align 2\n.globl _av_opt_query_ranges\n_av_opt_query_ranges:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_query_ranges$pb\nLav_opt_query_ranges$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_query_ranges-Lav_opt_query_ranges$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_query_ranges-Lav_opt_query_ranges$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_query_ranges() {
	__asm__(".symbol_resolver _av_opt_query_ranges");
#if defined(__arm64__)
	return __elf_lazy_av_opt_query_ranges;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_query_ranges");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_query_ranges_default = { 0, "av_opt_query_ranges_default" };
extern void __elf_lazy_av_opt_query_ranges_default(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_query_ranges_default\n___elf_lazy_av_opt_query_ranges_default:\n\tadrp x16, ___elf_lazy_symbol_av_opt_query_ranges_default@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_query_ranges_default@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_query_ranges_default = { 0, "av_opt_query_ranges_default" };
__asm__(".text\n.align 2\n.globl _av_opt_query_ranges_default\n_av_opt_query_ranges_default:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_query_ranges_default$pb\nLav_opt_query_ranges_default$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_query_ranges_default-Lav_opt_query_ranges_default$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_query_ranges_default-Lav_opt_query_ranges_default$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_query_ranges_default() {
	__asm__(".symbol_resolver _av_opt_query_ranges_default");
#if defined(__arm64__)
	return __elf_lazy_av_opt_query_ranges_default;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_query_ranges_default");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_serialize = { 0, "av_opt_serialize" };
extern void __elf_lazy_av_opt_serialize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_serialize\n___elf_lazy_av_opt_serialize:\n\tadrp x16, ___elf_lazy_symbol_av_opt_serialize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_serialize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_serialize = { 0, "av_opt_serialize" };
__asm__(".text\n.align 2\n.globl _av_opt_serialize\n_av_opt_serialize:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_serialize$pb\nLav_opt_serialize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_serialize-Lav_opt_serialize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_serialize-Lav_opt_serialize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_serialize() {
	__asm__(".symbol_resolver _av_opt_serialize");
#if defined(__arm64__)
	return __elf_lazy_av_opt_serialize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_serialize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set = { 0, "av_opt_set" };
extern void __elf_lazy_av_opt_set(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set\n___elf_lazy_av_opt_set:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set = { 0, "av_opt_set" };
__asm__(".text\n.align 2\n.globl _av_opt_set\n_av_opt_set:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set$pb\nLav_opt_set$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set-Lav_opt_set$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set-Lav_opt_set$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set() {
	__asm__(".symbol_resolver _av_opt_set");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_array = { 0, "av_opt_set_array" };
extern void __elf_lazy_av_opt_set_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_array\n___elf_lazy_av_opt_set_array:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_array = { 0, "av_opt_set_array" };
__asm__(".text\n.align 2\n.globl _av_opt_set_array\n_av_opt_set_array:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_array$pb\nLav_opt_set_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_array-Lav_opt_set_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_array-Lav_opt_set_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_array() {
	__asm__(".symbol_resolver _av_opt_set_array");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_bin = { 0, "av_opt_set_bin" };
extern void __elf_lazy_av_opt_set_bin(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_bin\n___elf_lazy_av_opt_set_bin:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_bin@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_bin@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_bin = { 0, "av_opt_set_bin" };
__asm__(".text\n.align 2\n.globl _av_opt_set_bin\n_av_opt_set_bin:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_bin$pb\nLav_opt_set_bin$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_bin-Lav_opt_set_bin$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_bin-Lav_opt_set_bin$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_bin() {
	__asm__(".symbol_resolver _av_opt_set_bin");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_bin;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_bin");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_chlayout = { 0, "av_opt_set_chlayout" };
extern void __elf_lazy_av_opt_set_chlayout(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_chlayout\n___elf_lazy_av_opt_set_chlayout:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_chlayout@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_chlayout@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_chlayout = { 0, "av_opt_set_chlayout" };
__asm__(".text\n.align 2\n.globl _av_opt_set_chlayout\n_av_opt_set_chlayout:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_chlayout$pb\nLav_opt_set_chlayout$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_chlayout-Lav_opt_set_chlayout$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_chlayout-Lav_opt_set_chlayout$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_chlayout() {
	__asm__(".symbol_resolver _av_opt_set_chlayout");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_chlayout;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_chlayout");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_defaults = { 0, "av_opt_set_defaults" };
extern void __elf_lazy_av_opt_set_defaults(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_defaults\n___elf_lazy_av_opt_set_defaults:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_defaults@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_defaults@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_defaults = { 0, "av_opt_set_defaults" };
__asm__(".text\n.align 2\n.globl _av_opt_set_defaults\n_av_opt_set_defaults:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_defaults$pb\nLav_opt_set_defaults$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_defaults-Lav_opt_set_defaults$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_defaults-Lav_opt_set_defaults$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_defaults() {
	__asm__(".symbol_resolver _av_opt_set_defaults");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_defaults;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_defaults");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_defaults2 = { 0, "av_opt_set_defaults2" };
extern void __elf_lazy_av_opt_set_defaults2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_defaults2\n___elf_lazy_av_opt_set_defaults2:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_defaults2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_defaults2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_defaults2 = { 0, "av_opt_set_defaults2" };
__asm__(".text\n.align 2\n.globl _av_opt_set_defaults2\n_av_opt_set_defaults2:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_defaults2$pb\nLav_opt_set_defaults2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_defaults2-Lav_opt_set_defaults2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_defaults2-Lav_opt_set_defaults2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_defaults2() {
	__asm__(".symbol_resolver _av_opt_set_defaults2");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_defaults2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_defaults2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_dict = { 0, "av_opt_set_dict" };
extern void __elf_lazy_av_opt_set_dict(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_dict\n___elf_lazy_av_opt_set_dict:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_dict@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_dict@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_dict = { 0, "av_opt_set_dict" };
__asm__(".text\n.align 2\n.globl _av_opt_set_dict\n_av_opt_set_dict:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_dict$pb\nLav_opt_set_dict$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_dict-Lav_opt_set_dict$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_dict-Lav_opt_set_dict$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_dict() {
	__asm__(".symbol_resolver _av_opt_set_dict");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_dict;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_dict");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_dict2 = { 0, "av_opt_set_dict2" };
extern void __elf_lazy_av_opt_set_dict2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_dict2\n___elf_lazy_av_opt_set_dict2:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_dict2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_dict2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_dict2 = { 0, "av_opt_set_dict2" };
__asm__(".text\n.align 2\n.globl _av_opt_set_dict2\n_av_opt_set_dict2:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_dict2$pb\nLav_opt_set_dict2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_dict2-Lav_opt_set_dict2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_dict2-Lav_opt_set_dict2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_dict2() {
	__asm__(".symbol_resolver _av_opt_set_dict2");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_dict2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_dict2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_dict_val = { 0, "av_opt_set_dict_val" };
extern void __elf_lazy_av_opt_set_dict_val(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_dict_val\n___elf_lazy_av_opt_set_dict_val:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_dict_val@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_dict_val@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_dict_val = { 0, "av_opt_set_dict_val" };
__asm__(".text\n.align 2\n.globl _av_opt_set_dict_val\n_av_opt_set_dict_val:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_dict_val$pb\nLav_opt_set_dict_val$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_dict_val-Lav_opt_set_dict_val$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_dict_val-Lav_opt_set_dict_val$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_dict_val() {
	__asm__(".symbol_resolver _av_opt_set_dict_val");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_dict_val;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_dict_val");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_double = { 0, "av_opt_set_double" };
extern void __elf_lazy_av_opt_set_double(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_double\n___elf_lazy_av_opt_set_double:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_double@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_double@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_double = { 0, "av_opt_set_double" };
__asm__(".text\n.align 2\n.globl _av_opt_set_double\n_av_opt_set_double:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_double$pb\nLav_opt_set_double$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_double-Lav_opt_set_double$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_double-Lav_opt_set_double$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_double() {
	__asm__(".symbol_resolver _av_opt_set_double");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_double;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_double");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_from_string = { 0, "av_opt_set_from_string" };
extern void __elf_lazy_av_opt_set_from_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_from_string\n___elf_lazy_av_opt_set_from_string:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_from_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_from_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_from_string = { 0, "av_opt_set_from_string" };
__asm__(".text\n.align 2\n.globl _av_opt_set_from_string\n_av_opt_set_from_string:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_from_string$pb\nLav_opt_set_from_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_from_string-Lav_opt_set_from_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_from_string-Lav_opt_set_from_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_from_string() {
	__asm__(".symbol_resolver _av_opt_set_from_string");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_from_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_from_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_image_size = { 0, "av_opt_set_image_size" };
extern void __elf_lazy_av_opt_set_image_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_image_size\n___elf_lazy_av_opt_set_image_size:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_image_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_image_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_image_size = { 0, "av_opt_set_image_size" };
__asm__(".text\n.align 2\n.globl _av_opt_set_image_size\n_av_opt_set_image_size:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_image_size$pb\nLav_opt_set_image_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_image_size-Lav_opt_set_image_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_image_size-Lav_opt_set_image_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_image_size() {
	__asm__(".symbol_resolver _av_opt_set_image_size");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_image_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_image_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_int = { 0, "av_opt_set_int" };
extern void __elf_lazy_av_opt_set_int(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_int\n___elf_lazy_av_opt_set_int:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_int@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_int@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_int = { 0, "av_opt_set_int" };
__asm__(".text\n.align 2\n.globl _av_opt_set_int\n_av_opt_set_int:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_int$pb\nLav_opt_set_int$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_int-Lav_opt_set_int$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_int-Lav_opt_set_int$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_int() {
	__asm__(".symbol_resolver _av_opt_set_int");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_int;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_int");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_pixel_fmt = { 0, "av_opt_set_pixel_fmt" };
extern void __elf_lazy_av_opt_set_pixel_fmt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_pixel_fmt\n___elf_lazy_av_opt_set_pixel_fmt:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_pixel_fmt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_pixel_fmt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_pixel_fmt = { 0, "av_opt_set_pixel_fmt" };
__asm__(".text\n.align 2\n.globl _av_opt_set_pixel_fmt\n_av_opt_set_pixel_fmt:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_pixel_fmt$pb\nLav_opt_set_pixel_fmt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_pixel_fmt-Lav_opt_set_pixel_fmt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_pixel_fmt-Lav_opt_set_pixel_fmt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_pixel_fmt() {
	__asm__(".symbol_resolver _av_opt_set_pixel_fmt");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_pixel_fmt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_pixel_fmt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_q = { 0, "av_opt_set_q" };
extern void __elf_lazy_av_opt_set_q(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_q\n___elf_lazy_av_opt_set_q:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_q@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_q@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_q = { 0, "av_opt_set_q" };
__asm__(".text\n.align 2\n.globl _av_opt_set_q\n_av_opt_set_q:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_q$pb\nLav_opt_set_q$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_q-Lav_opt_set_q$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_q-Lav_opt_set_q$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_q() {
	__asm__(".symbol_resolver _av_opt_set_q");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_q;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_q");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_sample_fmt = { 0, "av_opt_set_sample_fmt" };
extern void __elf_lazy_av_opt_set_sample_fmt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_sample_fmt\n___elf_lazy_av_opt_set_sample_fmt:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_sample_fmt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_sample_fmt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_sample_fmt = { 0, "av_opt_set_sample_fmt" };
__asm__(".text\n.align 2\n.globl _av_opt_set_sample_fmt\n_av_opt_set_sample_fmt:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_sample_fmt$pb\nLav_opt_set_sample_fmt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_sample_fmt-Lav_opt_set_sample_fmt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_sample_fmt-Lav_opt_set_sample_fmt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_sample_fmt() {
	__asm__(".symbol_resolver _av_opt_set_sample_fmt");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_sample_fmt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_sample_fmt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_video_rate = { 0, "av_opt_set_video_rate" };
extern void __elf_lazy_av_opt_set_video_rate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_set_video_rate\n___elf_lazy_av_opt_set_video_rate:\n\tadrp x16, ___elf_lazy_symbol_av_opt_set_video_rate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_set_video_rate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_set_video_rate = { 0, "av_opt_set_video_rate" };
__asm__(".text\n.align 2\n.globl _av_opt_set_video_rate\n_av_opt_set_video_rate:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_set_video_rate$pb\nLav_opt_set_video_rate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_set_video_rate-Lav_opt_set_video_rate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_set_video_rate-Lav_opt_set_video_rate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_set_video_rate() {
	__asm__(".symbol_resolver _av_opt_set_video_rate");
#if defined(__arm64__)
	return __elf_lazy_av_opt_set_video_rate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_set_video_rate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_show2 = { 0, "av_opt_show2" };
extern void __elf_lazy_av_opt_show2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_opt_show2\n___elf_lazy_av_opt_show2:\n\tadrp x16, ___elf_lazy_symbol_av_opt_show2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_opt_show2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_opt_show2 = { 0, "av_opt_show2" };
__asm__(".text\n.align 2\n.globl _av_opt_show2\n_av_opt_show2:\n\tmflr r0\n\tbcl 20, 31, Lav_opt_show2$pb\nLav_opt_show2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_opt_show2-Lav_opt_show2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_opt_show2-Lav_opt_show2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_opt_show2() {
	__asm__(".symbol_resolver _av_opt_show2");
#if defined(__arm64__)
	return __elf_lazy_av_opt_show2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_opt_show2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parse_color = { 0, "av_parse_color" };
extern void __elf_lazy_av_parse_color(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_parse_color\n___elf_lazy_av_parse_color:\n\tadrp x16, ___elf_lazy_symbol_av_parse_color@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_parse_color@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parse_color = { 0, "av_parse_color" };
__asm__(".text\n.align 2\n.globl _av_parse_color\n_av_parse_color:\n\tmflr r0\n\tbcl 20, 31, Lav_parse_color$pb\nLav_parse_color$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_parse_color-Lav_parse_color$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_parse_color-Lav_parse_color$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_parse_color() {
	__asm__(".symbol_resolver _av_parse_color");
#if defined(__arm64__)
	return __elf_lazy_av_parse_color;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_parse_color");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parse_cpu_caps = { 0, "av_parse_cpu_caps" };
extern void __elf_lazy_av_parse_cpu_caps(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_parse_cpu_caps\n___elf_lazy_av_parse_cpu_caps:\n\tadrp x16, ___elf_lazy_symbol_av_parse_cpu_caps@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_parse_cpu_caps@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parse_cpu_caps = { 0, "av_parse_cpu_caps" };
__asm__(".text\n.align 2\n.globl _av_parse_cpu_caps\n_av_parse_cpu_caps:\n\tmflr r0\n\tbcl 20, 31, Lav_parse_cpu_caps$pb\nLav_parse_cpu_caps$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_parse_cpu_caps-Lav_parse_cpu_caps$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_parse_cpu_caps-Lav_parse_cpu_caps$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_parse_cpu_caps() {
	__asm__(".symbol_resolver _av_parse_cpu_caps");
#if defined(__arm64__)
	return __elf_lazy_av_parse_cpu_caps;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_parse_cpu_caps");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parse_ratio = { 0, "av_parse_ratio" };
extern void __elf_lazy_av_parse_ratio(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_parse_ratio\n___elf_lazy_av_parse_ratio:\n\tadrp x16, ___elf_lazy_symbol_av_parse_ratio@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_parse_ratio@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parse_ratio = { 0, "av_parse_ratio" };
__asm__(".text\n.align 2\n.globl _av_parse_ratio\n_av_parse_ratio:\n\tmflr r0\n\tbcl 20, 31, Lav_parse_ratio$pb\nLav_parse_ratio$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_parse_ratio-Lav_parse_ratio$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_parse_ratio-Lav_parse_ratio$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_parse_ratio() {
	__asm__(".symbol_resolver _av_parse_ratio");
#if defined(__arm64__)
	return __elf_lazy_av_parse_ratio;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_parse_ratio");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parse_time = { 0, "av_parse_time" };
extern void __elf_lazy_av_parse_time(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_parse_time\n___elf_lazy_av_parse_time:\n\tadrp x16, ___elf_lazy_symbol_av_parse_time@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_parse_time@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parse_time = { 0, "av_parse_time" };
__asm__(".text\n.align 2\n.globl _av_parse_time\n_av_parse_time:\n\tmflr r0\n\tbcl 20, 31, Lav_parse_time$pb\nLav_parse_time$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_parse_time-Lav_parse_time$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_parse_time-Lav_parse_time$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_parse_time() {
	__asm__(".symbol_resolver _av_parse_time");
#if defined(__arm64__)
	return __elf_lazy_av_parse_time;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_parse_time");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parse_video_rate = { 0, "av_parse_video_rate" };
extern void __elf_lazy_av_parse_video_rate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_parse_video_rate\n___elf_lazy_av_parse_video_rate:\n\tadrp x16, ___elf_lazy_symbol_av_parse_video_rate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_parse_video_rate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parse_video_rate = { 0, "av_parse_video_rate" };
__asm__(".text\n.align 2\n.globl _av_parse_video_rate\n_av_parse_video_rate:\n\tmflr r0\n\tbcl 20, 31, Lav_parse_video_rate$pb\nLav_parse_video_rate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_parse_video_rate-Lav_parse_video_rate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_parse_video_rate-Lav_parse_video_rate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_parse_video_rate() {
	__asm__(".symbol_resolver _av_parse_video_rate");
#if defined(__arm64__)
	return __elf_lazy_av_parse_video_rate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_parse_video_rate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parse_video_size = { 0, "av_parse_video_size" };
extern void __elf_lazy_av_parse_video_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_parse_video_size\n___elf_lazy_av_parse_video_size:\n\tadrp x16, ___elf_lazy_symbol_av_parse_video_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_parse_video_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parse_video_size = { 0, "av_parse_video_size" };
__asm__(".text\n.align 2\n.globl _av_parse_video_size\n_av_parse_video_size:\n\tmflr r0\n\tbcl 20, 31, Lav_parse_video_size$pb\nLav_parse_video_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_parse_video_size-Lav_parse_video_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_parse_video_size-Lav_parse_video_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_parse_video_size() {
	__asm__(".symbol_resolver _av_parse_video_size");
#if defined(__arm64__)
	return __elf_lazy_av_parse_video_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_parse_video_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pix_fmt_count_planes = { 0, "av_pix_fmt_count_planes" };
extern void __elf_lazy_av_pix_fmt_count_planes(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_pix_fmt_count_planes\n___elf_lazy_av_pix_fmt_count_planes:\n\tadrp x16, ___elf_lazy_symbol_av_pix_fmt_count_planes@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_pix_fmt_count_planes@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pix_fmt_count_planes = { 0, "av_pix_fmt_count_planes" };
__asm__(".text\n.align 2\n.globl _av_pix_fmt_count_planes\n_av_pix_fmt_count_planes:\n\tmflr r0\n\tbcl 20, 31, Lav_pix_fmt_count_planes$pb\nLav_pix_fmt_count_planes$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_pix_fmt_count_planes-Lav_pix_fmt_count_planes$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_pix_fmt_count_planes-Lav_pix_fmt_count_planes$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_pix_fmt_count_planes() {
	__asm__(".symbol_resolver _av_pix_fmt_count_planes");
#if defined(__arm64__)
	return __elf_lazy_av_pix_fmt_count_planes;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_pix_fmt_count_planes");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pix_fmt_desc_get = { 0, "av_pix_fmt_desc_get" };
extern void __elf_lazy_av_pix_fmt_desc_get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_pix_fmt_desc_get\n___elf_lazy_av_pix_fmt_desc_get:\n\tadrp x16, ___elf_lazy_symbol_av_pix_fmt_desc_get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_pix_fmt_desc_get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pix_fmt_desc_get = { 0, "av_pix_fmt_desc_get" };
__asm__(".text\n.align 2\n.globl _av_pix_fmt_desc_get\n_av_pix_fmt_desc_get:\n\tmflr r0\n\tbcl 20, 31, Lav_pix_fmt_desc_get$pb\nLav_pix_fmt_desc_get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_pix_fmt_desc_get-Lav_pix_fmt_desc_get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_pix_fmt_desc_get-Lav_pix_fmt_desc_get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_pix_fmt_desc_get() {
	__asm__(".symbol_resolver _av_pix_fmt_desc_get");
#if defined(__arm64__)
	return __elf_lazy_av_pix_fmt_desc_get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_pix_fmt_desc_get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pix_fmt_desc_get_id = { 0, "av_pix_fmt_desc_get_id" };
extern void __elf_lazy_av_pix_fmt_desc_get_id(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_pix_fmt_desc_get_id\n___elf_lazy_av_pix_fmt_desc_get_id:\n\tadrp x16, ___elf_lazy_symbol_av_pix_fmt_desc_get_id@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_pix_fmt_desc_get_id@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pix_fmt_desc_get_id = { 0, "av_pix_fmt_desc_get_id" };
__asm__(".text\n.align 2\n.globl _av_pix_fmt_desc_get_id\n_av_pix_fmt_desc_get_id:\n\tmflr r0\n\tbcl 20, 31, Lav_pix_fmt_desc_get_id$pb\nLav_pix_fmt_desc_get_id$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_pix_fmt_desc_get_id-Lav_pix_fmt_desc_get_id$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_pix_fmt_desc_get_id-Lav_pix_fmt_desc_get_id$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_pix_fmt_desc_get_id() {
	__asm__(".symbol_resolver _av_pix_fmt_desc_get_id");
#if defined(__arm64__)
	return __elf_lazy_av_pix_fmt_desc_get_id;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_pix_fmt_desc_get_id");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pix_fmt_desc_next = { 0, "av_pix_fmt_desc_next" };
extern void __elf_lazy_av_pix_fmt_desc_next(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_pix_fmt_desc_next\n___elf_lazy_av_pix_fmt_desc_next:\n\tadrp x16, ___elf_lazy_symbol_av_pix_fmt_desc_next@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_pix_fmt_desc_next@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pix_fmt_desc_next = { 0, "av_pix_fmt_desc_next" };
__asm__(".text\n.align 2\n.globl _av_pix_fmt_desc_next\n_av_pix_fmt_desc_next:\n\tmflr r0\n\tbcl 20, 31, Lav_pix_fmt_desc_next$pb\nLav_pix_fmt_desc_next$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_pix_fmt_desc_next-Lav_pix_fmt_desc_next$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_pix_fmt_desc_next-Lav_pix_fmt_desc_next$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_pix_fmt_desc_next() {
	__asm__(".symbol_resolver _av_pix_fmt_desc_next");
#if defined(__arm64__)
	return __elf_lazy_av_pix_fmt_desc_next;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_pix_fmt_desc_next");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pix_fmt_get_chroma_sub_sample = { 0, "av_pix_fmt_get_chroma_sub_sample" };
extern void __elf_lazy_av_pix_fmt_get_chroma_sub_sample(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_pix_fmt_get_chroma_sub_sample\n___elf_lazy_av_pix_fmt_get_chroma_sub_sample:\n\tadrp x16, ___elf_lazy_symbol_av_pix_fmt_get_chroma_sub_sample@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_pix_fmt_get_chroma_sub_sample@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pix_fmt_get_chroma_sub_sample = { 0, "av_pix_fmt_get_chroma_sub_sample" };
__asm__(".text\n.align 2\n.globl _av_pix_fmt_get_chroma_sub_sample\n_av_pix_fmt_get_chroma_sub_sample:\n\tmflr r0\n\tbcl 20, 31, Lav_pix_fmt_get_chroma_sub_sample$pb\nLav_pix_fmt_get_chroma_sub_sample$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_pix_fmt_get_chroma_sub_sample-Lav_pix_fmt_get_chroma_sub_sample$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_pix_fmt_get_chroma_sub_sample-Lav_pix_fmt_get_chroma_sub_sample$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_pix_fmt_get_chroma_sub_sample() {
	__asm__(".symbol_resolver _av_pix_fmt_get_chroma_sub_sample");
#if defined(__arm64__)
	return __elf_lazy_av_pix_fmt_get_chroma_sub_sample;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_pix_fmt_get_chroma_sub_sample");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pix_fmt_swap_endianness = { 0, "av_pix_fmt_swap_endianness" };
extern void __elf_lazy_av_pix_fmt_swap_endianness(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_pix_fmt_swap_endianness\n___elf_lazy_av_pix_fmt_swap_endianness:\n\tadrp x16, ___elf_lazy_symbol_av_pix_fmt_swap_endianness@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_pix_fmt_swap_endianness@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pix_fmt_swap_endianness = { 0, "av_pix_fmt_swap_endianness" };
__asm__(".text\n.align 2\n.globl _av_pix_fmt_swap_endianness\n_av_pix_fmt_swap_endianness:\n\tmflr r0\n\tbcl 20, 31, Lav_pix_fmt_swap_endianness$pb\nLav_pix_fmt_swap_endianness$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_pix_fmt_swap_endianness-Lav_pix_fmt_swap_endianness$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_pix_fmt_swap_endianness-Lav_pix_fmt_swap_endianness$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_pix_fmt_swap_endianness() {
	__asm__(".symbol_resolver _av_pix_fmt_swap_endianness");
#if defined(__arm64__)
	return __elf_lazy_av_pix_fmt_swap_endianness;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_pix_fmt_swap_endianness");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pixelutils_get_sad_fn = { 0, "av_pixelutils_get_sad_fn" };
extern void __elf_lazy_av_pixelutils_get_sad_fn(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_pixelutils_get_sad_fn\n___elf_lazy_av_pixelutils_get_sad_fn:\n\tadrp x16, ___elf_lazy_symbol_av_pixelutils_get_sad_fn@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_pixelutils_get_sad_fn@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_pixelutils_get_sad_fn = { 0, "av_pixelutils_get_sad_fn" };
__asm__(".text\n.align 2\n.globl _av_pixelutils_get_sad_fn\n_av_pixelutils_get_sad_fn:\n\tmflr r0\n\tbcl 20, 31, Lav_pixelutils_get_sad_fn$pb\nLav_pixelutils_get_sad_fn$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_pixelutils_get_sad_fn-Lav_pixelutils_get_sad_fn$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_pixelutils_get_sad_fn-Lav_pixelutils_get_sad_fn$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_pixelutils_get_sad_fn() {
	__asm__(".symbol_resolver _av_pixelutils_get_sad_fn");
#if defined(__arm64__)
	return __elf_lazy_av_pixelutils_get_sad_fn;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_pixelutils_get_sad_fn");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_q2intfloat = { 0, "av_q2intfloat" };
extern void __elf_lazy_av_q2intfloat(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_q2intfloat\n___elf_lazy_av_q2intfloat:\n\tadrp x16, ___elf_lazy_symbol_av_q2intfloat@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_q2intfloat@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_q2intfloat = { 0, "av_q2intfloat" };
__asm__(".text\n.align 2\n.globl _av_q2intfloat\n_av_q2intfloat:\n\tmflr r0\n\tbcl 20, 31, Lav_q2intfloat$pb\nLav_q2intfloat$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_q2intfloat-Lav_q2intfloat$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_q2intfloat-Lav_q2intfloat$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_q2intfloat() {
	__asm__(".symbol_resolver _av_q2intfloat");
#if defined(__arm64__)
	return __elf_lazy_av_q2intfloat;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_q2intfloat");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_random_bytes = { 0, "av_random_bytes" };
extern void __elf_lazy_av_random_bytes(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_random_bytes\n___elf_lazy_av_random_bytes:\n\tadrp x16, ___elf_lazy_symbol_av_random_bytes@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_random_bytes@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_random_bytes = { 0, "av_random_bytes" };
__asm__(".text\n.align 2\n.globl _av_random_bytes\n_av_random_bytes:\n\tmflr r0\n\tbcl 20, 31, Lav_random_bytes$pb\nLav_random_bytes$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_random_bytes-Lav_random_bytes$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_random_bytes-Lav_random_bytes$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_random_bytes() {
	__asm__(".symbol_resolver _av_random_bytes");
#if defined(__arm64__)
	return __elf_lazy_av_random_bytes;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_random_bytes");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rc4_alloc = { 0, "av_rc4_alloc" };
extern void __elf_lazy_av_rc4_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_rc4_alloc\n___elf_lazy_av_rc4_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_rc4_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_rc4_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rc4_alloc = { 0, "av_rc4_alloc" };
__asm__(".text\n.align 2\n.globl _av_rc4_alloc\n_av_rc4_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_rc4_alloc$pb\nLav_rc4_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_rc4_alloc-Lav_rc4_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_rc4_alloc-Lav_rc4_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_rc4_alloc() {
	__asm__(".symbol_resolver _av_rc4_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_rc4_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_rc4_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rc4_crypt = { 0, "av_rc4_crypt" };
extern void __elf_lazy_av_rc4_crypt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_rc4_crypt\n___elf_lazy_av_rc4_crypt:\n\tadrp x16, ___elf_lazy_symbol_av_rc4_crypt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_rc4_crypt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rc4_crypt = { 0, "av_rc4_crypt" };
__asm__(".text\n.align 2\n.globl _av_rc4_crypt\n_av_rc4_crypt:\n\tmflr r0\n\tbcl 20, 31, Lav_rc4_crypt$pb\nLav_rc4_crypt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_rc4_crypt-Lav_rc4_crypt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_rc4_crypt-Lav_rc4_crypt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_rc4_crypt() {
	__asm__(".symbol_resolver _av_rc4_crypt");
#if defined(__arm64__)
	return __elf_lazy_av_rc4_crypt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_rc4_crypt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rc4_init = { 0, "av_rc4_init" };
extern void __elf_lazy_av_rc4_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_rc4_init\n___elf_lazy_av_rc4_init:\n\tadrp x16, ___elf_lazy_symbol_av_rc4_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_rc4_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rc4_init = { 0, "av_rc4_init" };
__asm__(".text\n.align 2\n.globl _av_rc4_init\n_av_rc4_init:\n\tmflr r0\n\tbcl 20, 31, Lav_rc4_init$pb\nLav_rc4_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_rc4_init-Lav_rc4_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_rc4_init-Lav_rc4_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_rc4_init() {
	__asm__(".symbol_resolver _av_rc4_init");
#if defined(__arm64__)
	return __elf_lazy_av_rc4_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_rc4_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_read_image_line = { 0, "av_read_image_line" };
extern void __elf_lazy_av_read_image_line(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_read_image_line\n___elf_lazy_av_read_image_line:\n\tadrp x16, ___elf_lazy_symbol_av_read_image_line@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_read_image_line@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_read_image_line = { 0, "av_read_image_line" };
__asm__(".text\n.align 2\n.globl _av_read_image_line\n_av_read_image_line:\n\tmflr r0\n\tbcl 20, 31, Lav_read_image_line$pb\nLav_read_image_line$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_read_image_line-Lav_read_image_line$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_read_image_line-Lav_read_image_line$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_read_image_line() {
	__asm__(".symbol_resolver _av_read_image_line");
#if defined(__arm64__)
	return __elf_lazy_av_read_image_line;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_read_image_line");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_read_image_line2 = { 0, "av_read_image_line2" };
extern void __elf_lazy_av_read_image_line2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_read_image_line2\n___elf_lazy_av_read_image_line2:\n\tadrp x16, ___elf_lazy_symbol_av_read_image_line2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_read_image_line2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_read_image_line2 = { 0, "av_read_image_line2" };
__asm__(".text\n.align 2\n.globl _av_read_image_line2\n_av_read_image_line2:\n\tmflr r0\n\tbcl 20, 31, Lav_read_image_line2$pb\nLav_read_image_line2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_read_image_line2-Lav_read_image_line2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_read_image_line2-Lav_read_image_line2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_read_image_line2() {
	__asm__(".symbol_resolver _av_read_image_line2");
#if defined(__arm64__)
	return __elf_lazy_av_read_image_line2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_read_image_line2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_realloc = { 0, "av_realloc" };
extern void __elf_lazy_av_realloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_realloc\n___elf_lazy_av_realloc:\n\tadrp x16, ___elf_lazy_symbol_av_realloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_realloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_realloc = { 0, "av_realloc" };
__asm__(".text\n.align 2\n.globl _av_realloc\n_av_realloc:\n\tmflr r0\n\tbcl 20, 31, Lav_realloc$pb\nLav_realloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_realloc-Lav_realloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_realloc-Lav_realloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_realloc() {
	__asm__(".symbol_resolver _av_realloc");
#if defined(__arm64__)
	return __elf_lazy_av_realloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_realloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_realloc_array = { 0, "av_realloc_array" };
extern void __elf_lazy_av_realloc_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_realloc_array\n___elf_lazy_av_realloc_array:\n\tadrp x16, ___elf_lazy_symbol_av_realloc_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_realloc_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_realloc_array = { 0, "av_realloc_array" };
__asm__(".text\n.align 2\n.globl _av_realloc_array\n_av_realloc_array:\n\tmflr r0\n\tbcl 20, 31, Lav_realloc_array$pb\nLav_realloc_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_realloc_array-Lav_realloc_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_realloc_array-Lav_realloc_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_realloc_array() {
	__asm__(".symbol_resolver _av_realloc_array");
#if defined(__arm64__)
	return __elf_lazy_av_realloc_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_realloc_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_realloc_f = { 0, "av_realloc_f" };
extern void __elf_lazy_av_realloc_f(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_realloc_f\n___elf_lazy_av_realloc_f:\n\tadrp x16, ___elf_lazy_symbol_av_realloc_f@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_realloc_f@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_realloc_f = { 0, "av_realloc_f" };
__asm__(".text\n.align 2\n.globl _av_realloc_f\n_av_realloc_f:\n\tmflr r0\n\tbcl 20, 31, Lav_realloc_f$pb\nLav_realloc_f$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_realloc_f-Lav_realloc_f$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_realloc_f-Lav_realloc_f$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_realloc_f() {
	__asm__(".symbol_resolver _av_realloc_f");
#if defined(__arm64__)
	return __elf_lazy_av_realloc_f;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_realloc_f");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_reallocp = { 0, "av_reallocp" };
extern void __elf_lazy_av_reallocp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_reallocp\n___elf_lazy_av_reallocp:\n\tadrp x16, ___elf_lazy_symbol_av_reallocp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_reallocp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_reallocp = { 0, "av_reallocp" };
__asm__(".text\n.align 2\n.globl _av_reallocp\n_av_reallocp:\n\tmflr r0\n\tbcl 20, 31, Lav_reallocp$pb\nLav_reallocp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_reallocp-Lav_reallocp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_reallocp-Lav_reallocp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_reallocp() {
	__asm__(".symbol_resolver _av_reallocp");
#if defined(__arm64__)
	return __elf_lazy_av_reallocp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_reallocp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_reallocp_array = { 0, "av_reallocp_array" };
extern void __elf_lazy_av_reallocp_array(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_reallocp_array\n___elf_lazy_av_reallocp_array:\n\tadrp x16, ___elf_lazy_symbol_av_reallocp_array@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_reallocp_array@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_reallocp_array = { 0, "av_reallocp_array" };
__asm__(".text\n.align 2\n.globl _av_reallocp_array\n_av_reallocp_array:\n\tmflr r0\n\tbcl 20, 31, Lav_reallocp_array$pb\nLav_reallocp_array$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_reallocp_array-Lav_reallocp_array$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_reallocp_array-Lav_reallocp_array$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_reallocp_array() {
	__asm__(".symbol_resolver _av_reallocp_array");
#if defined(__arm64__)
	return __elf_lazy_av_reallocp_array;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_reallocp_array");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_reduce = { 0, "av_reduce" };
extern void __elf_lazy_av_reduce(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_reduce\n___elf_lazy_av_reduce:\n\tadrp x16, ___elf_lazy_symbol_av_reduce@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_reduce@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_reduce = { 0, "av_reduce" };
__asm__(".text\n.align 2\n.globl _av_reduce\n_av_reduce:\n\tmflr r0\n\tbcl 20, 31, Lav_reduce$pb\nLav_reduce$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_reduce-Lav_reduce$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_reduce-Lav_reduce$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_reduce() {
	__asm__(".symbol_resolver _av_reduce");
#if defined(__arm64__)
	return __elf_lazy_av_reduce;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_reduce");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_alloc_ext_c = { 0, "av_refstruct_alloc_ext_c" };
extern void __elf_lazy_av_refstruct_alloc_ext_c(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_refstruct_alloc_ext_c\n___elf_lazy_av_refstruct_alloc_ext_c:\n\tadrp x16, ___elf_lazy_symbol_av_refstruct_alloc_ext_c@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_refstruct_alloc_ext_c@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_alloc_ext_c = { 0, "av_refstruct_alloc_ext_c" };
__asm__(".text\n.align 2\n.globl _av_refstruct_alloc_ext_c\n_av_refstruct_alloc_ext_c:\n\tmflr r0\n\tbcl 20, 31, Lav_refstruct_alloc_ext_c$pb\nLav_refstruct_alloc_ext_c$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_refstruct_alloc_ext_c-Lav_refstruct_alloc_ext_c$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_refstruct_alloc_ext_c-Lav_refstruct_alloc_ext_c$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_refstruct_alloc_ext_c() {
	__asm__(".symbol_resolver _av_refstruct_alloc_ext_c");
#if defined(__arm64__)
	return __elf_lazy_av_refstruct_alloc_ext_c;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_refstruct_alloc_ext_c");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_exclusive = { 0, "av_refstruct_exclusive" };
extern void __elf_lazy_av_refstruct_exclusive(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_refstruct_exclusive\n___elf_lazy_av_refstruct_exclusive:\n\tadrp x16, ___elf_lazy_symbol_av_refstruct_exclusive@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_refstruct_exclusive@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_exclusive = { 0, "av_refstruct_exclusive" };
__asm__(".text\n.align 2\n.globl _av_refstruct_exclusive\n_av_refstruct_exclusive:\n\tmflr r0\n\tbcl 20, 31, Lav_refstruct_exclusive$pb\nLav_refstruct_exclusive$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_refstruct_exclusive-Lav_refstruct_exclusive$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_refstruct_exclusive-Lav_refstruct_exclusive$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_refstruct_exclusive() {
	__asm__(".symbol_resolver _av_refstruct_exclusive");
#if defined(__arm64__)
	return __elf_lazy_av_refstruct_exclusive;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_refstruct_exclusive");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_pool_alloc = { 0, "av_refstruct_pool_alloc" };
extern void __elf_lazy_av_refstruct_pool_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_refstruct_pool_alloc\n___elf_lazy_av_refstruct_pool_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_refstruct_pool_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_refstruct_pool_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_pool_alloc = { 0, "av_refstruct_pool_alloc" };
__asm__(".text\n.align 2\n.globl _av_refstruct_pool_alloc\n_av_refstruct_pool_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_refstruct_pool_alloc$pb\nLav_refstruct_pool_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_refstruct_pool_alloc-Lav_refstruct_pool_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_refstruct_pool_alloc-Lav_refstruct_pool_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_refstruct_pool_alloc() {
	__asm__(".symbol_resolver _av_refstruct_pool_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_refstruct_pool_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_refstruct_pool_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_pool_alloc_ext_c = { 0, "av_refstruct_pool_alloc_ext_c" };
extern void __elf_lazy_av_refstruct_pool_alloc_ext_c(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_refstruct_pool_alloc_ext_c\n___elf_lazy_av_refstruct_pool_alloc_ext_c:\n\tadrp x16, ___elf_lazy_symbol_av_refstruct_pool_alloc_ext_c@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_refstruct_pool_alloc_ext_c@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_pool_alloc_ext_c = { 0, "av_refstruct_pool_alloc_ext_c" };
__asm__(".text\n.align 2\n.globl _av_refstruct_pool_alloc_ext_c\n_av_refstruct_pool_alloc_ext_c:\n\tmflr r0\n\tbcl 20, 31, Lav_refstruct_pool_alloc_ext_c$pb\nLav_refstruct_pool_alloc_ext_c$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_refstruct_pool_alloc_ext_c-Lav_refstruct_pool_alloc_ext_c$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_refstruct_pool_alloc_ext_c-Lav_refstruct_pool_alloc_ext_c$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_refstruct_pool_alloc_ext_c() {
	__asm__(".symbol_resolver _av_refstruct_pool_alloc_ext_c");
#if defined(__arm64__)
	return __elf_lazy_av_refstruct_pool_alloc_ext_c;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_refstruct_pool_alloc_ext_c");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_pool_get = { 0, "av_refstruct_pool_get" };
extern void __elf_lazy_av_refstruct_pool_get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_refstruct_pool_get\n___elf_lazy_av_refstruct_pool_get:\n\tadrp x16, ___elf_lazy_symbol_av_refstruct_pool_get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_refstruct_pool_get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_pool_get = { 0, "av_refstruct_pool_get" };
__asm__(".text\n.align 2\n.globl _av_refstruct_pool_get\n_av_refstruct_pool_get:\n\tmflr r0\n\tbcl 20, 31, Lav_refstruct_pool_get$pb\nLav_refstruct_pool_get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_refstruct_pool_get-Lav_refstruct_pool_get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_refstruct_pool_get-Lav_refstruct_pool_get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_refstruct_pool_get() {
	__asm__(".symbol_resolver _av_refstruct_pool_get");
#if defined(__arm64__)
	return __elf_lazy_av_refstruct_pool_get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_refstruct_pool_get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_ref = { 0, "av_refstruct_ref" };
extern void __elf_lazy_av_refstruct_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_refstruct_ref\n___elf_lazy_av_refstruct_ref:\n\tadrp x16, ___elf_lazy_symbol_av_refstruct_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_refstruct_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_ref = { 0, "av_refstruct_ref" };
__asm__(".text\n.align 2\n.globl _av_refstruct_ref\n_av_refstruct_ref:\n\tmflr r0\n\tbcl 20, 31, Lav_refstruct_ref$pb\nLav_refstruct_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_refstruct_ref-Lav_refstruct_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_refstruct_ref-Lav_refstruct_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_refstruct_ref() {
	__asm__(".symbol_resolver _av_refstruct_ref");
#if defined(__arm64__)
	return __elf_lazy_av_refstruct_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_refstruct_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_ref_c = { 0, "av_refstruct_ref_c" };
extern void __elf_lazy_av_refstruct_ref_c(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_refstruct_ref_c\n___elf_lazy_av_refstruct_ref_c:\n\tadrp x16, ___elf_lazy_symbol_av_refstruct_ref_c@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_refstruct_ref_c@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_ref_c = { 0, "av_refstruct_ref_c" };
__asm__(".text\n.align 2\n.globl _av_refstruct_ref_c\n_av_refstruct_ref_c:\n\tmflr r0\n\tbcl 20, 31, Lav_refstruct_ref_c$pb\nLav_refstruct_ref_c$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_refstruct_ref_c-Lav_refstruct_ref_c$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_refstruct_ref_c-Lav_refstruct_ref_c$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_refstruct_ref_c() {
	__asm__(".symbol_resolver _av_refstruct_ref_c");
#if defined(__arm64__)
	return __elf_lazy_av_refstruct_ref_c;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_refstruct_ref_c");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_replace = { 0, "av_refstruct_replace" };
extern void __elf_lazy_av_refstruct_replace(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_refstruct_replace\n___elf_lazy_av_refstruct_replace:\n\tadrp x16, ___elf_lazy_symbol_av_refstruct_replace@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_refstruct_replace@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_replace = { 0, "av_refstruct_replace" };
__asm__(".text\n.align 2\n.globl _av_refstruct_replace\n_av_refstruct_replace:\n\tmflr r0\n\tbcl 20, 31, Lav_refstruct_replace$pb\nLav_refstruct_replace$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_refstruct_replace-Lav_refstruct_replace$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_refstruct_replace-Lav_refstruct_replace$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_refstruct_replace() {
	__asm__(".symbol_resolver _av_refstruct_replace");
#if defined(__arm64__)
	return __elf_lazy_av_refstruct_replace;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_refstruct_replace");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_unref = { 0, "av_refstruct_unref" };
extern void __elf_lazy_av_refstruct_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_refstruct_unref\n___elf_lazy_av_refstruct_unref:\n\tadrp x16, ___elf_lazy_symbol_av_refstruct_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_refstruct_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_refstruct_unref = { 0, "av_refstruct_unref" };
__asm__(".text\n.align 2\n.globl _av_refstruct_unref\n_av_refstruct_unref:\n\tmflr r0\n\tbcl 20, 31, Lav_refstruct_unref$pb\nLav_refstruct_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_refstruct_unref-Lav_refstruct_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_refstruct_unref-Lav_refstruct_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_refstruct_unref() {
	__asm__(".symbol_resolver _av_refstruct_unref");
#if defined(__arm64__)
	return __elf_lazy_av_refstruct_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_refstruct_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rescale = { 0, "av_rescale" };
extern void __elf_lazy_av_rescale(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_rescale\n___elf_lazy_av_rescale:\n\tadrp x16, ___elf_lazy_symbol_av_rescale@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_rescale@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rescale = { 0, "av_rescale" };
__asm__(".text\n.align 2\n.globl _av_rescale\n_av_rescale:\n\tmflr r0\n\tbcl 20, 31, Lav_rescale$pb\nLav_rescale$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_rescale-Lav_rescale$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_rescale-Lav_rescale$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_rescale() {
	__asm__(".symbol_resolver _av_rescale");
#if defined(__arm64__)
	return __elf_lazy_av_rescale;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_rescale");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rescale_delta = { 0, "av_rescale_delta" };
extern void __elf_lazy_av_rescale_delta(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_rescale_delta\n___elf_lazy_av_rescale_delta:\n\tadrp x16, ___elf_lazy_symbol_av_rescale_delta@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_rescale_delta@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rescale_delta = { 0, "av_rescale_delta" };
__asm__(".text\n.align 2\n.globl _av_rescale_delta\n_av_rescale_delta:\n\tmflr r0\n\tbcl 20, 31, Lav_rescale_delta$pb\nLav_rescale_delta$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_rescale_delta-Lav_rescale_delta$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_rescale_delta-Lav_rescale_delta$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_rescale_delta() {
	__asm__(".symbol_resolver _av_rescale_delta");
#if defined(__arm64__)
	return __elf_lazy_av_rescale_delta;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_rescale_delta");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rescale_q = { 0, "av_rescale_q" };
extern void __elf_lazy_av_rescale_q(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_rescale_q\n___elf_lazy_av_rescale_q:\n\tadrp x16, ___elf_lazy_symbol_av_rescale_q@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_rescale_q@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rescale_q = { 0, "av_rescale_q" };
__asm__(".text\n.align 2\n.globl _av_rescale_q\n_av_rescale_q:\n\tmflr r0\n\tbcl 20, 31, Lav_rescale_q$pb\nLav_rescale_q$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_rescale_q-Lav_rescale_q$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_rescale_q-Lav_rescale_q$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_rescale_q() {
	__asm__(".symbol_resolver _av_rescale_q");
#if defined(__arm64__)
	return __elf_lazy_av_rescale_q;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_rescale_q");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rescale_q_rnd = { 0, "av_rescale_q_rnd" };
extern void __elf_lazy_av_rescale_q_rnd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_rescale_q_rnd\n___elf_lazy_av_rescale_q_rnd:\n\tadrp x16, ___elf_lazy_symbol_av_rescale_q_rnd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_rescale_q_rnd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rescale_q_rnd = { 0, "av_rescale_q_rnd" };
__asm__(".text\n.align 2\n.globl _av_rescale_q_rnd\n_av_rescale_q_rnd:\n\tmflr r0\n\tbcl 20, 31, Lav_rescale_q_rnd$pb\nLav_rescale_q_rnd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_rescale_q_rnd-Lav_rescale_q_rnd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_rescale_q_rnd-Lav_rescale_q_rnd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_rescale_q_rnd() {
	__asm__(".symbol_resolver _av_rescale_q_rnd");
#if defined(__arm64__)
	return __elf_lazy_av_rescale_q_rnd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_rescale_q_rnd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rescale_rnd = { 0, "av_rescale_rnd" };
extern void __elf_lazy_av_rescale_rnd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_rescale_rnd\n___elf_lazy_av_rescale_rnd:\n\tadrp x16, ___elf_lazy_symbol_av_rescale_rnd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_rescale_rnd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_rescale_rnd = { 0, "av_rescale_rnd" };
__asm__(".text\n.align 2\n.globl _av_rescale_rnd\n_av_rescale_rnd:\n\tmflr r0\n\tbcl 20, 31, Lav_rescale_rnd$pb\nLav_rescale_rnd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_rescale_rnd-Lav_rescale_rnd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_rescale_rnd-Lav_rescale_rnd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_rescale_rnd() {
	__asm__(".symbol_resolver _av_rescale_rnd");
#if defined(__arm64__)
	return __elf_lazy_av_rescale_rnd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_rescale_rnd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_ripemd_alloc = { 0, "av_ripemd_alloc" };
extern void __elf_lazy_av_ripemd_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_ripemd_alloc\n___elf_lazy_av_ripemd_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_ripemd_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_ripemd_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_ripemd_alloc = { 0, "av_ripemd_alloc" };
__asm__(".text\n.align 2\n.globl _av_ripemd_alloc\n_av_ripemd_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_ripemd_alloc$pb\nLav_ripemd_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_ripemd_alloc-Lav_ripemd_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_ripemd_alloc-Lav_ripemd_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_ripemd_alloc() {
	__asm__(".symbol_resolver _av_ripemd_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_ripemd_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_ripemd_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_ripemd_final = { 0, "av_ripemd_final" };
extern void __elf_lazy_av_ripemd_final(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_ripemd_final\n___elf_lazy_av_ripemd_final:\n\tadrp x16, ___elf_lazy_symbol_av_ripemd_final@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_ripemd_final@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_ripemd_final = { 0, "av_ripemd_final" };
__asm__(".text\n.align 2\n.globl _av_ripemd_final\n_av_ripemd_final:\n\tmflr r0\n\tbcl 20, 31, Lav_ripemd_final$pb\nLav_ripemd_final$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_ripemd_final-Lav_ripemd_final$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_ripemd_final-Lav_ripemd_final$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_ripemd_final() {
	__asm__(".symbol_resolver _av_ripemd_final");
#if defined(__arm64__)
	return __elf_lazy_av_ripemd_final;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_ripemd_final");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_ripemd_init = { 0, "av_ripemd_init" };
extern void __elf_lazy_av_ripemd_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_ripemd_init\n___elf_lazy_av_ripemd_init:\n\tadrp x16, ___elf_lazy_symbol_av_ripemd_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_ripemd_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_ripemd_init = { 0, "av_ripemd_init" };
__asm__(".text\n.align 2\n.globl _av_ripemd_init\n_av_ripemd_init:\n\tmflr r0\n\tbcl 20, 31, Lav_ripemd_init$pb\nLav_ripemd_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_ripemd_init-Lav_ripemd_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_ripemd_init-Lav_ripemd_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_ripemd_init() {
	__asm__(".symbol_resolver _av_ripemd_init");
#if defined(__arm64__)
	return __elf_lazy_av_ripemd_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_ripemd_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_ripemd_update = { 0, "av_ripemd_update" };
extern void __elf_lazy_av_ripemd_update(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_ripemd_update\n___elf_lazy_av_ripemd_update:\n\tadrp x16, ___elf_lazy_symbol_av_ripemd_update@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_ripemd_update@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_ripemd_update = { 0, "av_ripemd_update" };
__asm__(".text\n.align 2\n.globl _av_ripemd_update\n_av_ripemd_update:\n\tmflr r0\n\tbcl 20, 31, Lav_ripemd_update$pb\nLav_ripemd_update$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_ripemd_update-Lav_ripemd_update$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_ripemd_update-Lav_ripemd_update$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_ripemd_update() {
	__asm__(".symbol_resolver _av_ripemd_update");
#if defined(__arm64__)
	return __elf_lazy_av_ripemd_update;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_ripemd_update");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sample_fmt_is_planar = { 0, "av_sample_fmt_is_planar" };
extern void __elf_lazy_av_sample_fmt_is_planar(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_sample_fmt_is_planar\n___elf_lazy_av_sample_fmt_is_planar:\n\tadrp x16, ___elf_lazy_symbol_av_sample_fmt_is_planar@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_sample_fmt_is_planar@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sample_fmt_is_planar = { 0, "av_sample_fmt_is_planar" };
__asm__(".text\n.align 2\n.globl _av_sample_fmt_is_planar\n_av_sample_fmt_is_planar:\n\tmflr r0\n\tbcl 20, 31, Lav_sample_fmt_is_planar$pb\nLav_sample_fmt_is_planar$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_sample_fmt_is_planar-Lav_sample_fmt_is_planar$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_sample_fmt_is_planar-Lav_sample_fmt_is_planar$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_sample_fmt_is_planar() {
	__asm__(".symbol_resolver _av_sample_fmt_is_planar");
#if defined(__arm64__)
	return __elf_lazy_av_sample_fmt_is_planar;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_sample_fmt_is_planar");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_samples_alloc = { 0, "av_samples_alloc" };
extern void __elf_lazy_av_samples_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_samples_alloc\n___elf_lazy_av_samples_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_samples_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_samples_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_samples_alloc = { 0, "av_samples_alloc" };
__asm__(".text\n.align 2\n.globl _av_samples_alloc\n_av_samples_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_samples_alloc$pb\nLav_samples_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_samples_alloc-Lav_samples_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_samples_alloc-Lav_samples_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_samples_alloc() {
	__asm__(".symbol_resolver _av_samples_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_samples_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_samples_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_samples_alloc_array_and_samples = { 0, "av_samples_alloc_array_and_samples" };
extern void __elf_lazy_av_samples_alloc_array_and_samples(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_samples_alloc_array_and_samples\n___elf_lazy_av_samples_alloc_array_and_samples:\n\tadrp x16, ___elf_lazy_symbol_av_samples_alloc_array_and_samples@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_samples_alloc_array_and_samples@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_samples_alloc_array_and_samples = { 0, "av_samples_alloc_array_and_samples" };
__asm__(".text\n.align 2\n.globl _av_samples_alloc_array_and_samples\n_av_samples_alloc_array_and_samples:\n\tmflr r0\n\tbcl 20, 31, Lav_samples_alloc_array_and_samples$pb\nLav_samples_alloc_array_and_samples$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_samples_alloc_array_and_samples-Lav_samples_alloc_array_and_samples$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_samples_alloc_array_and_samples-Lav_samples_alloc_array_and_samples$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_samples_alloc_array_and_samples() {
	__asm__(".symbol_resolver _av_samples_alloc_array_and_samples");
#if defined(__arm64__)
	return __elf_lazy_av_samples_alloc_array_and_samples;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_samples_alloc_array_and_samples");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_samples_copy = { 0, "av_samples_copy" };
extern void __elf_lazy_av_samples_copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_samples_copy\n___elf_lazy_av_samples_copy:\n\tadrp x16, ___elf_lazy_symbol_av_samples_copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_samples_copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_samples_copy = { 0, "av_samples_copy" };
__asm__(".text\n.align 2\n.globl _av_samples_copy\n_av_samples_copy:\n\tmflr r0\n\tbcl 20, 31, Lav_samples_copy$pb\nLav_samples_copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_samples_copy-Lav_samples_copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_samples_copy-Lav_samples_copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_samples_copy() {
	__asm__(".symbol_resolver _av_samples_copy");
#if defined(__arm64__)
	return __elf_lazy_av_samples_copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_samples_copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_samples_fill_arrays = { 0, "av_samples_fill_arrays" };
extern void __elf_lazy_av_samples_fill_arrays(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_samples_fill_arrays\n___elf_lazy_av_samples_fill_arrays:\n\tadrp x16, ___elf_lazy_symbol_av_samples_fill_arrays@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_samples_fill_arrays@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_samples_fill_arrays = { 0, "av_samples_fill_arrays" };
__asm__(".text\n.align 2\n.globl _av_samples_fill_arrays\n_av_samples_fill_arrays:\n\tmflr r0\n\tbcl 20, 31, Lav_samples_fill_arrays$pb\nLav_samples_fill_arrays$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_samples_fill_arrays-Lav_samples_fill_arrays$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_samples_fill_arrays-Lav_samples_fill_arrays$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_samples_fill_arrays() {
	__asm__(".symbol_resolver _av_samples_fill_arrays");
#if defined(__arm64__)
	return __elf_lazy_av_samples_fill_arrays;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_samples_fill_arrays");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_samples_get_buffer_size = { 0, "av_samples_get_buffer_size" };
extern void __elf_lazy_av_samples_get_buffer_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_samples_get_buffer_size\n___elf_lazy_av_samples_get_buffer_size:\n\tadrp x16, ___elf_lazy_symbol_av_samples_get_buffer_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_samples_get_buffer_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_samples_get_buffer_size = { 0, "av_samples_get_buffer_size" };
__asm__(".text\n.align 2\n.globl _av_samples_get_buffer_size\n_av_samples_get_buffer_size:\n\tmflr r0\n\tbcl 20, 31, Lav_samples_get_buffer_size$pb\nLav_samples_get_buffer_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_samples_get_buffer_size-Lav_samples_get_buffer_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_samples_get_buffer_size-Lav_samples_get_buffer_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_samples_get_buffer_size() {
	__asm__(".symbol_resolver _av_samples_get_buffer_size");
#if defined(__arm64__)
	return __elf_lazy_av_samples_get_buffer_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_samples_get_buffer_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_samples_set_silence = { 0, "av_samples_set_silence" };
extern void __elf_lazy_av_samples_set_silence(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_samples_set_silence\n___elf_lazy_av_samples_set_silence:\n\tadrp x16, ___elf_lazy_symbol_av_samples_set_silence@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_samples_set_silence@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_samples_set_silence = { 0, "av_samples_set_silence" };
__asm__(".text\n.align 2\n.globl _av_samples_set_silence\n_av_samples_set_silence:\n\tmflr r0\n\tbcl 20, 31, Lav_samples_set_silence$pb\nLav_samples_set_silence$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_samples_set_silence-Lav_samples_set_silence$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_samples_set_silence-Lav_samples_set_silence$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_samples_set_silence() {
	__asm__(".symbol_resolver _av_samples_set_silence");
#if defined(__arm64__)
	return __elf_lazy_av_samples_set_silence;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_samples_set_silence");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_set_options_string = { 0, "av_set_options_string" };
extern void __elf_lazy_av_set_options_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_set_options_string\n___elf_lazy_av_set_options_string:\n\tadrp x16, ___elf_lazy_symbol_av_set_options_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_set_options_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_set_options_string = { 0, "av_set_options_string" };
__asm__(".text\n.align 2\n.globl _av_set_options_string\n_av_set_options_string:\n\tmflr r0\n\tbcl 20, 31, Lav_set_options_string$pb\nLav_set_options_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_set_options_string-Lav_set_options_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_set_options_string-Lav_set_options_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_set_options_string() {
	__asm__(".symbol_resolver _av_set_options_string");
#if defined(__arm64__)
	return __elf_lazy_av_set_options_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_set_options_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha512_alloc = { 0, "av_sha512_alloc" };
extern void __elf_lazy_av_sha512_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_sha512_alloc\n___elf_lazy_av_sha512_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_sha512_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_sha512_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha512_alloc = { 0, "av_sha512_alloc" };
__asm__(".text\n.align 2\n.globl _av_sha512_alloc\n_av_sha512_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_sha512_alloc$pb\nLav_sha512_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_sha512_alloc-Lav_sha512_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_sha512_alloc-Lav_sha512_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_sha512_alloc() {
	__asm__(".symbol_resolver _av_sha512_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_sha512_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_sha512_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha512_final = { 0, "av_sha512_final" };
extern void __elf_lazy_av_sha512_final(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_sha512_final\n___elf_lazy_av_sha512_final:\n\tadrp x16, ___elf_lazy_symbol_av_sha512_final@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_sha512_final@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha512_final = { 0, "av_sha512_final" };
__asm__(".text\n.align 2\n.globl _av_sha512_final\n_av_sha512_final:\n\tmflr r0\n\tbcl 20, 31, Lav_sha512_final$pb\nLav_sha512_final$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_sha512_final-Lav_sha512_final$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_sha512_final-Lav_sha512_final$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_sha512_final() {
	__asm__(".symbol_resolver _av_sha512_final");
#if defined(__arm64__)
	return __elf_lazy_av_sha512_final;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_sha512_final");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha512_init = { 0, "av_sha512_init" };
extern void __elf_lazy_av_sha512_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_sha512_init\n___elf_lazy_av_sha512_init:\n\tadrp x16, ___elf_lazy_symbol_av_sha512_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_sha512_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha512_init = { 0, "av_sha512_init" };
__asm__(".text\n.align 2\n.globl _av_sha512_init\n_av_sha512_init:\n\tmflr r0\n\tbcl 20, 31, Lav_sha512_init$pb\nLav_sha512_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_sha512_init-Lav_sha512_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_sha512_init-Lav_sha512_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_sha512_init() {
	__asm__(".symbol_resolver _av_sha512_init");
#if defined(__arm64__)
	return __elf_lazy_av_sha512_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_sha512_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha512_update = { 0, "av_sha512_update" };
extern void __elf_lazy_av_sha512_update(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_sha512_update\n___elf_lazy_av_sha512_update:\n\tadrp x16, ___elf_lazy_symbol_av_sha512_update@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_sha512_update@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha512_update = { 0, "av_sha512_update" };
__asm__(".text\n.align 2\n.globl _av_sha512_update\n_av_sha512_update:\n\tmflr r0\n\tbcl 20, 31, Lav_sha512_update$pb\nLav_sha512_update$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_sha512_update-Lav_sha512_update$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_sha512_update-Lav_sha512_update$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_sha512_update() {
	__asm__(".symbol_resolver _av_sha512_update");
#if defined(__arm64__)
	return __elf_lazy_av_sha512_update;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_sha512_update");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha_alloc = { 0, "av_sha_alloc" };
extern void __elf_lazy_av_sha_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_sha_alloc\n___elf_lazy_av_sha_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_sha_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_sha_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha_alloc = { 0, "av_sha_alloc" };
__asm__(".text\n.align 2\n.globl _av_sha_alloc\n_av_sha_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_sha_alloc$pb\nLav_sha_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_sha_alloc-Lav_sha_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_sha_alloc-Lav_sha_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_sha_alloc() {
	__asm__(".symbol_resolver _av_sha_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_sha_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_sha_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha_final = { 0, "av_sha_final" };
extern void __elf_lazy_av_sha_final(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_sha_final\n___elf_lazy_av_sha_final:\n\tadrp x16, ___elf_lazy_symbol_av_sha_final@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_sha_final@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha_final = { 0, "av_sha_final" };
__asm__(".text\n.align 2\n.globl _av_sha_final\n_av_sha_final:\n\tmflr r0\n\tbcl 20, 31, Lav_sha_final$pb\nLav_sha_final$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_sha_final-Lav_sha_final$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_sha_final-Lav_sha_final$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_sha_final() {
	__asm__(".symbol_resolver _av_sha_final");
#if defined(__arm64__)
	return __elf_lazy_av_sha_final;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_sha_final");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha_init = { 0, "av_sha_init" };
extern void __elf_lazy_av_sha_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_sha_init\n___elf_lazy_av_sha_init:\n\tadrp x16, ___elf_lazy_symbol_av_sha_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_sha_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha_init = { 0, "av_sha_init" };
__asm__(".text\n.align 2\n.globl _av_sha_init\n_av_sha_init:\n\tmflr r0\n\tbcl 20, 31, Lav_sha_init$pb\nLav_sha_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_sha_init-Lav_sha_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_sha_init-Lav_sha_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_sha_init() {
	__asm__(".symbol_resolver _av_sha_init");
#if defined(__arm64__)
	return __elf_lazy_av_sha_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_sha_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha_update = { 0, "av_sha_update" };
extern void __elf_lazy_av_sha_update(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_sha_update\n___elf_lazy_av_sha_update:\n\tadrp x16, ___elf_lazy_symbol_av_sha_update@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_sha_update@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sha_update = { 0, "av_sha_update" };
__asm__(".text\n.align 2\n.globl _av_sha_update\n_av_sha_update:\n\tmflr r0\n\tbcl 20, 31, Lav_sha_update$pb\nLav_sha_update$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_sha_update-Lav_sha_update$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_sha_update-Lav_sha_update$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_sha_update() {
	__asm__(".symbol_resolver _av_sha_update");
#if defined(__arm64__)
	return __elf_lazy_av_sha_update;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_sha_update");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_shr_i = { 0, "av_shr_i" };
extern void __elf_lazy_av_shr_i(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_shr_i\n___elf_lazy_av_shr_i:\n\tadrp x16, ___elf_lazy_symbol_av_shr_i@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_shr_i@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_shr_i = { 0, "av_shr_i" };
__asm__(".text\n.align 2\n.globl _av_shr_i\n_av_shr_i:\n\tmflr r0\n\tbcl 20, 31, Lav_shr_i$pb\nLav_shr_i$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_shr_i-Lav_shr_i$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_shr_i-Lav_shr_i$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_shr_i() {
	__asm__(".symbol_resolver _av_shr_i");
#if defined(__arm64__)
	return __elf_lazy_av_shr_i;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_shr_i");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_size_mult = { 0, "av_size_mult" };
extern void __elf_lazy_av_size_mult(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_size_mult\n___elf_lazy_av_size_mult:\n\tadrp x16, ___elf_lazy_symbol_av_size_mult@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_size_mult@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_size_mult = { 0, "av_size_mult" };
__asm__(".text\n.align 2\n.globl _av_size_mult\n_av_size_mult:\n\tmflr r0\n\tbcl 20, 31, Lav_size_mult$pb\nLav_size_mult$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_size_mult-Lav_size_mult$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_size_mult-Lav_size_mult$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_size_mult() {
	__asm__(".symbol_resolver _av_size_mult");
#if defined(__arm64__)
	return __elf_lazy_av_size_mult;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_size_mult");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_small_strptime = { 0, "av_small_strptime" };
extern void __elf_lazy_av_small_strptime(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_small_strptime\n___elf_lazy_av_small_strptime:\n\tadrp x16, ___elf_lazy_symbol_av_small_strptime@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_small_strptime@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_small_strptime = { 0, "av_small_strptime" };
__asm__(".text\n.align 2\n.globl _av_small_strptime\n_av_small_strptime:\n\tmflr r0\n\tbcl 20, 31, Lav_small_strptime$pb\nLav_small_strptime$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_small_strptime-Lav_small_strptime$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_small_strptime-Lav_small_strptime$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_small_strptime() {
	__asm__(".symbol_resolver _av_small_strptime");
#if defined(__arm64__)
	return __elf_lazy_av_small_strptime;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_small_strptime");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_spherical_alloc = { 0, "av_spherical_alloc" };
extern void __elf_lazy_av_spherical_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_spherical_alloc\n___elf_lazy_av_spherical_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_spherical_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_spherical_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_spherical_alloc = { 0, "av_spherical_alloc" };
__asm__(".text\n.align 2\n.globl _av_spherical_alloc\n_av_spherical_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_spherical_alloc$pb\nLav_spherical_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_spherical_alloc-Lav_spherical_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_spherical_alloc-Lav_spherical_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_spherical_alloc() {
	__asm__(".symbol_resolver _av_spherical_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_spherical_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_spherical_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_spherical_from_name = { 0, "av_spherical_from_name" };
extern void __elf_lazy_av_spherical_from_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_spherical_from_name\n___elf_lazy_av_spherical_from_name:\n\tadrp x16, ___elf_lazy_symbol_av_spherical_from_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_spherical_from_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_spherical_from_name = { 0, "av_spherical_from_name" };
__asm__(".text\n.align 2\n.globl _av_spherical_from_name\n_av_spherical_from_name:\n\tmflr r0\n\tbcl 20, 31, Lav_spherical_from_name$pb\nLav_spherical_from_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_spherical_from_name-Lav_spherical_from_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_spherical_from_name-Lav_spherical_from_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_spherical_from_name() {
	__asm__(".symbol_resolver _av_spherical_from_name");
#if defined(__arm64__)
	return __elf_lazy_av_spherical_from_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_spherical_from_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_spherical_projection_name = { 0, "av_spherical_projection_name" };
extern void __elf_lazy_av_spherical_projection_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_spherical_projection_name\n___elf_lazy_av_spherical_projection_name:\n\tadrp x16, ___elf_lazy_symbol_av_spherical_projection_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_spherical_projection_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_spherical_projection_name = { 0, "av_spherical_projection_name" };
__asm__(".text\n.align 2\n.globl _av_spherical_projection_name\n_av_spherical_projection_name:\n\tmflr r0\n\tbcl 20, 31, Lav_spherical_projection_name$pb\nLav_spherical_projection_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_spherical_projection_name-Lav_spherical_projection_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_spherical_projection_name-Lav_spherical_projection_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_spherical_projection_name() {
	__asm__(".symbol_resolver _av_spherical_projection_name");
#if defined(__arm64__)
	return __elf_lazy_av_spherical_projection_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_spherical_projection_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_spherical_tile_bounds = { 0, "av_spherical_tile_bounds" };
extern void __elf_lazy_av_spherical_tile_bounds(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_spherical_tile_bounds\n___elf_lazy_av_spherical_tile_bounds:\n\tadrp x16, ___elf_lazy_symbol_av_spherical_tile_bounds@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_spherical_tile_bounds@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_spherical_tile_bounds = { 0, "av_spherical_tile_bounds" };
__asm__(".text\n.align 2\n.globl _av_spherical_tile_bounds\n_av_spherical_tile_bounds:\n\tmflr r0\n\tbcl 20, 31, Lav_spherical_tile_bounds$pb\nLav_spherical_tile_bounds$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_spherical_tile_bounds-Lav_spherical_tile_bounds$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_spherical_tile_bounds-Lav_spherical_tile_bounds$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_spherical_tile_bounds() {
	__asm__(".symbol_resolver _av_spherical_tile_bounds");
#if defined(__arm64__)
	return __elf_lazy_av_spherical_tile_bounds;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_spherical_tile_bounds");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sscanf = { 0, "av_sscanf" };
extern void __elf_lazy_av_sscanf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_sscanf\n___elf_lazy_av_sscanf:\n\tadrp x16, ___elf_lazy_symbol_av_sscanf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_sscanf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sscanf = { 0, "av_sscanf" };
__asm__(".text\n.align 2\n.globl _av_sscanf\n_av_sscanf:\n\tmflr r0\n\tbcl 20, 31, Lav_sscanf$pb\nLav_sscanf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_sscanf-Lav_sscanf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_sscanf-Lav_sscanf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_sscanf() {
	__asm__(".symbol_resolver _av_sscanf");
#if defined(__arm64__)
	return __elf_lazy_av_sscanf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_sscanf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_alloc = { 0, "av_stereo3d_alloc" };
extern void __elf_lazy_av_stereo3d_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stereo3d_alloc\n___elf_lazy_av_stereo3d_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_stereo3d_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stereo3d_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_alloc = { 0, "av_stereo3d_alloc" };
__asm__(".text\n.align 2\n.globl _av_stereo3d_alloc\n_av_stereo3d_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_stereo3d_alloc$pb\nLav_stereo3d_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stereo3d_alloc-Lav_stereo3d_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stereo3d_alloc-Lav_stereo3d_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stereo3d_alloc() {
	__asm__(".symbol_resolver _av_stereo3d_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_stereo3d_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stereo3d_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_alloc_size = { 0, "av_stereo3d_alloc_size" };
extern void __elf_lazy_av_stereo3d_alloc_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stereo3d_alloc_size\n___elf_lazy_av_stereo3d_alloc_size:\n\tadrp x16, ___elf_lazy_symbol_av_stereo3d_alloc_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stereo3d_alloc_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_alloc_size = { 0, "av_stereo3d_alloc_size" };
__asm__(".text\n.align 2\n.globl _av_stereo3d_alloc_size\n_av_stereo3d_alloc_size:\n\tmflr r0\n\tbcl 20, 31, Lav_stereo3d_alloc_size$pb\nLav_stereo3d_alloc_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stereo3d_alloc_size-Lav_stereo3d_alloc_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stereo3d_alloc_size-Lav_stereo3d_alloc_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stereo3d_alloc_size() {
	__asm__(".symbol_resolver _av_stereo3d_alloc_size");
#if defined(__arm64__)
	return __elf_lazy_av_stereo3d_alloc_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stereo3d_alloc_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_create_side_data = { 0, "av_stereo3d_create_side_data" };
extern void __elf_lazy_av_stereo3d_create_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stereo3d_create_side_data\n___elf_lazy_av_stereo3d_create_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_stereo3d_create_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stereo3d_create_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_create_side_data = { 0, "av_stereo3d_create_side_data" };
__asm__(".text\n.align 2\n.globl _av_stereo3d_create_side_data\n_av_stereo3d_create_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_stereo3d_create_side_data$pb\nLav_stereo3d_create_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stereo3d_create_side_data-Lav_stereo3d_create_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stereo3d_create_side_data-Lav_stereo3d_create_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stereo3d_create_side_data() {
	__asm__(".symbol_resolver _av_stereo3d_create_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_stereo3d_create_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stereo3d_create_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_from_name = { 0, "av_stereo3d_from_name" };
extern void __elf_lazy_av_stereo3d_from_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stereo3d_from_name\n___elf_lazy_av_stereo3d_from_name:\n\tadrp x16, ___elf_lazy_symbol_av_stereo3d_from_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stereo3d_from_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_from_name = { 0, "av_stereo3d_from_name" };
__asm__(".text\n.align 2\n.globl _av_stereo3d_from_name\n_av_stereo3d_from_name:\n\tmflr r0\n\tbcl 20, 31, Lav_stereo3d_from_name$pb\nLav_stereo3d_from_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stereo3d_from_name-Lav_stereo3d_from_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stereo3d_from_name-Lav_stereo3d_from_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stereo3d_from_name() {
	__asm__(".symbol_resolver _av_stereo3d_from_name");
#if defined(__arm64__)
	return __elf_lazy_av_stereo3d_from_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stereo3d_from_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_primary_eye_from_name = { 0, "av_stereo3d_primary_eye_from_name" };
extern void __elf_lazy_av_stereo3d_primary_eye_from_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stereo3d_primary_eye_from_name\n___elf_lazy_av_stereo3d_primary_eye_from_name:\n\tadrp x16, ___elf_lazy_symbol_av_stereo3d_primary_eye_from_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stereo3d_primary_eye_from_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_primary_eye_from_name = { 0, "av_stereo3d_primary_eye_from_name" };
__asm__(".text\n.align 2\n.globl _av_stereo3d_primary_eye_from_name\n_av_stereo3d_primary_eye_from_name:\n\tmflr r0\n\tbcl 20, 31, Lav_stereo3d_primary_eye_from_name$pb\nLav_stereo3d_primary_eye_from_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stereo3d_primary_eye_from_name-Lav_stereo3d_primary_eye_from_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stereo3d_primary_eye_from_name-Lav_stereo3d_primary_eye_from_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stereo3d_primary_eye_from_name() {
	__asm__(".symbol_resolver _av_stereo3d_primary_eye_from_name");
#if defined(__arm64__)
	return __elf_lazy_av_stereo3d_primary_eye_from_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stereo3d_primary_eye_from_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_primary_eye_name = { 0, "av_stereo3d_primary_eye_name" };
extern void __elf_lazy_av_stereo3d_primary_eye_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stereo3d_primary_eye_name\n___elf_lazy_av_stereo3d_primary_eye_name:\n\tadrp x16, ___elf_lazy_symbol_av_stereo3d_primary_eye_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stereo3d_primary_eye_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_primary_eye_name = { 0, "av_stereo3d_primary_eye_name" };
__asm__(".text\n.align 2\n.globl _av_stereo3d_primary_eye_name\n_av_stereo3d_primary_eye_name:\n\tmflr r0\n\tbcl 20, 31, Lav_stereo3d_primary_eye_name$pb\nLav_stereo3d_primary_eye_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stereo3d_primary_eye_name-Lav_stereo3d_primary_eye_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stereo3d_primary_eye_name-Lav_stereo3d_primary_eye_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stereo3d_primary_eye_name() {
	__asm__(".symbol_resolver _av_stereo3d_primary_eye_name");
#if defined(__arm64__)
	return __elf_lazy_av_stereo3d_primary_eye_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stereo3d_primary_eye_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_type_name = { 0, "av_stereo3d_type_name" };
extern void __elf_lazy_av_stereo3d_type_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stereo3d_type_name\n___elf_lazy_av_stereo3d_type_name:\n\tadrp x16, ___elf_lazy_symbol_av_stereo3d_type_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stereo3d_type_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_type_name = { 0, "av_stereo3d_type_name" };
__asm__(".text\n.align 2\n.globl _av_stereo3d_type_name\n_av_stereo3d_type_name:\n\tmflr r0\n\tbcl 20, 31, Lav_stereo3d_type_name$pb\nLav_stereo3d_type_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stereo3d_type_name-Lav_stereo3d_type_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stereo3d_type_name-Lav_stereo3d_type_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stereo3d_type_name() {
	__asm__(".symbol_resolver _av_stereo3d_type_name");
#if defined(__arm64__)
	return __elf_lazy_av_stereo3d_type_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stereo3d_type_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_view_from_name = { 0, "av_stereo3d_view_from_name" };
extern void __elf_lazy_av_stereo3d_view_from_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stereo3d_view_from_name\n___elf_lazy_av_stereo3d_view_from_name:\n\tadrp x16, ___elf_lazy_symbol_av_stereo3d_view_from_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stereo3d_view_from_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_view_from_name = { 0, "av_stereo3d_view_from_name" };
__asm__(".text\n.align 2\n.globl _av_stereo3d_view_from_name\n_av_stereo3d_view_from_name:\n\tmflr r0\n\tbcl 20, 31, Lav_stereo3d_view_from_name$pb\nLav_stereo3d_view_from_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stereo3d_view_from_name-Lav_stereo3d_view_from_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stereo3d_view_from_name-Lav_stereo3d_view_from_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stereo3d_view_from_name() {
	__asm__(".symbol_resolver _av_stereo3d_view_from_name");
#if defined(__arm64__)
	return __elf_lazy_av_stereo3d_view_from_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stereo3d_view_from_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_view_name = { 0, "av_stereo3d_view_name" };
extern void __elf_lazy_av_stereo3d_view_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stereo3d_view_name\n___elf_lazy_av_stereo3d_view_name:\n\tadrp x16, ___elf_lazy_symbol_av_stereo3d_view_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stereo3d_view_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stereo3d_view_name = { 0, "av_stereo3d_view_name" };
__asm__(".text\n.align 2\n.globl _av_stereo3d_view_name\n_av_stereo3d_view_name:\n\tmflr r0\n\tbcl 20, 31, Lav_stereo3d_view_name$pb\nLav_stereo3d_view_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stereo3d_view_name-Lav_stereo3d_view_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stereo3d_view_name-Lav_stereo3d_view_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stereo3d_view_name() {
	__asm__(".symbol_resolver _av_stereo3d_view_name");
#if defined(__arm64__)
	return __elf_lazy_av_stereo3d_view_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stereo3d_view_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strcasecmp = { 0, "av_strcasecmp" };
extern void __elf_lazy_av_strcasecmp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_strcasecmp\n___elf_lazy_av_strcasecmp:\n\tadrp x16, ___elf_lazy_symbol_av_strcasecmp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_strcasecmp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strcasecmp = { 0, "av_strcasecmp" };
__asm__(".text\n.align 2\n.globl _av_strcasecmp\n_av_strcasecmp:\n\tmflr r0\n\tbcl 20, 31, Lav_strcasecmp$pb\nLav_strcasecmp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_strcasecmp-Lav_strcasecmp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_strcasecmp-Lav_strcasecmp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_strcasecmp() {
	__asm__(".symbol_resolver _av_strcasecmp");
#if defined(__arm64__)
	return __elf_lazy_av_strcasecmp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_strcasecmp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strdup = { 0, "av_strdup" };
extern void __elf_lazy_av_strdup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_strdup\n___elf_lazy_av_strdup:\n\tadrp x16, ___elf_lazy_symbol_av_strdup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_strdup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strdup = { 0, "av_strdup" };
__asm__(".text\n.align 2\n.globl _av_strdup\n_av_strdup:\n\tmflr r0\n\tbcl 20, 31, Lav_strdup$pb\nLav_strdup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_strdup-Lav_strdup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_strdup-Lav_strdup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_strdup() {
	__asm__(".symbol_resolver _av_strdup");
#if defined(__arm64__)
	return __elf_lazy_av_strdup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_strdup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strerror = { 0, "av_strerror" };
extern void __elf_lazy_av_strerror(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_strerror\n___elf_lazy_av_strerror:\n\tadrp x16, ___elf_lazy_symbol_av_strerror@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_strerror@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strerror = { 0, "av_strerror" };
__asm__(".text\n.align 2\n.globl _av_strerror\n_av_strerror:\n\tmflr r0\n\tbcl 20, 31, Lav_strerror$pb\nLav_strerror$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_strerror-Lav_strerror$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_strerror-Lav_strerror$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_strerror() {
	__asm__(".symbol_resolver _av_strerror");
#if defined(__arm64__)
	return __elf_lazy_av_strerror;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_strerror");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strireplace = { 0, "av_strireplace" };
extern void __elf_lazy_av_strireplace(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_strireplace\n___elf_lazy_av_strireplace:\n\tadrp x16, ___elf_lazy_symbol_av_strireplace@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_strireplace@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strireplace = { 0, "av_strireplace" };
__asm__(".text\n.align 2\n.globl _av_strireplace\n_av_strireplace:\n\tmflr r0\n\tbcl 20, 31, Lav_strireplace$pb\nLav_strireplace$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_strireplace-Lav_strireplace$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_strireplace-Lav_strireplace$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_strireplace() {
	__asm__(".symbol_resolver _av_strireplace");
#if defined(__arm64__)
	return __elf_lazy_av_strireplace;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_strireplace");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stristart = { 0, "av_stristart" };
extern void __elf_lazy_av_stristart(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stristart\n___elf_lazy_av_stristart:\n\tadrp x16, ___elf_lazy_symbol_av_stristart@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stristart@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stristart = { 0, "av_stristart" };
__asm__(".text\n.align 2\n.globl _av_stristart\n_av_stristart:\n\tmflr r0\n\tbcl 20, 31, Lav_stristart$pb\nLav_stristart$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stristart-Lav_stristart$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stristart-Lav_stristart$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stristart() {
	__asm__(".symbol_resolver _av_stristart");
#if defined(__arm64__)
	return __elf_lazy_av_stristart;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stristart");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stristr = { 0, "av_stristr" };
extern void __elf_lazy_av_stristr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_stristr\n___elf_lazy_av_stristr:\n\tadrp x16, ___elf_lazy_symbol_av_stristr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_stristr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_stristr = { 0, "av_stristr" };
__asm__(".text\n.align 2\n.globl _av_stristr\n_av_stristr:\n\tmflr r0\n\tbcl 20, 31, Lav_stristr$pb\nLav_stristr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_stristr-Lav_stristr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_stristr-Lav_stristr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_stristr() {
	__asm__(".symbol_resolver _av_stristr");
#if defined(__arm64__)
	return __elf_lazy_av_stristr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_stristr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strlcat = { 0, "av_strlcat" };
extern void __elf_lazy_av_strlcat(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_strlcat\n___elf_lazy_av_strlcat:\n\tadrp x16, ___elf_lazy_symbol_av_strlcat@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_strlcat@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strlcat = { 0, "av_strlcat" };
__asm__(".text\n.align 2\n.globl _av_strlcat\n_av_strlcat:\n\tmflr r0\n\tbcl 20, 31, Lav_strlcat$pb\nLav_strlcat$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_strlcat-Lav_strlcat$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_strlcat-Lav_strlcat$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_strlcat() {
	__asm__(".symbol_resolver _av_strlcat");
#if defined(__arm64__)
	return __elf_lazy_av_strlcat;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_strlcat");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strlcatf = { 0, "av_strlcatf" };
extern void __elf_lazy_av_strlcatf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_strlcatf\n___elf_lazy_av_strlcatf:\n\tadrp x16, ___elf_lazy_symbol_av_strlcatf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_strlcatf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strlcatf = { 0, "av_strlcatf" };
__asm__(".text\n.align 2\n.globl _av_strlcatf\n_av_strlcatf:\n\tmflr r0\n\tbcl 20, 31, Lav_strlcatf$pb\nLav_strlcatf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_strlcatf-Lav_strlcatf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_strlcatf-Lav_strlcatf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_strlcatf() {
	__asm__(".symbol_resolver _av_strlcatf");
#if defined(__arm64__)
	return __elf_lazy_av_strlcatf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_strlcatf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strlcpy = { 0, "av_strlcpy" };
extern void __elf_lazy_av_strlcpy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_strlcpy\n___elf_lazy_av_strlcpy:\n\tadrp x16, ___elf_lazy_symbol_av_strlcpy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_strlcpy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strlcpy = { 0, "av_strlcpy" };
__asm__(".text\n.align 2\n.globl _av_strlcpy\n_av_strlcpy:\n\tmflr r0\n\tbcl 20, 31, Lav_strlcpy$pb\nLav_strlcpy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_strlcpy-Lav_strlcpy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_strlcpy-Lav_strlcpy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_strlcpy() {
	__asm__(".symbol_resolver _av_strlcpy");
#if defined(__arm64__)
	return __elf_lazy_av_strlcpy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_strlcpy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strncasecmp = { 0, "av_strncasecmp" };
extern void __elf_lazy_av_strncasecmp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_strncasecmp\n___elf_lazy_av_strncasecmp:\n\tadrp x16, ___elf_lazy_symbol_av_strncasecmp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_strncasecmp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strncasecmp = { 0, "av_strncasecmp" };
__asm__(".text\n.align 2\n.globl _av_strncasecmp\n_av_strncasecmp:\n\tmflr r0\n\tbcl 20, 31, Lav_strncasecmp$pb\nLav_strncasecmp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_strncasecmp-Lav_strncasecmp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_strncasecmp-Lav_strncasecmp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_strncasecmp() {
	__asm__(".symbol_resolver _av_strncasecmp");
#if defined(__arm64__)
	return __elf_lazy_av_strncasecmp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_strncasecmp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strndup = { 0, "av_strndup" };
extern void __elf_lazy_av_strndup(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_strndup\n___elf_lazy_av_strndup:\n\tadrp x16, ___elf_lazy_symbol_av_strndup@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_strndup@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strndup = { 0, "av_strndup" };
__asm__(".text\n.align 2\n.globl _av_strndup\n_av_strndup:\n\tmflr r0\n\tbcl 20, 31, Lav_strndup$pb\nLav_strndup$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_strndup-Lav_strndup$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_strndup-Lav_strndup$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_strndup() {
	__asm__(".symbol_resolver _av_strndup");
#if defined(__arm64__)
	return __elf_lazy_av_strndup;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_strndup");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strnstr = { 0, "av_strnstr" };
extern void __elf_lazy_av_strnstr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_strnstr\n___elf_lazy_av_strnstr:\n\tadrp x16, ___elf_lazy_symbol_av_strnstr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_strnstr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strnstr = { 0, "av_strnstr" };
__asm__(".text\n.align 2\n.globl _av_strnstr\n_av_strnstr:\n\tmflr r0\n\tbcl 20, 31, Lav_strnstr$pb\nLav_strnstr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_strnstr-Lav_strnstr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_strnstr-Lav_strnstr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_strnstr() {
	__asm__(".symbol_resolver _av_strnstr");
#if defined(__arm64__)
	return __elf_lazy_av_strnstr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_strnstr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strstart = { 0, "av_strstart" };
extern void __elf_lazy_av_strstart(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_strstart\n___elf_lazy_av_strstart:\n\tadrp x16, ___elf_lazy_symbol_av_strstart@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_strstart@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strstart = { 0, "av_strstart" };
__asm__(".text\n.align 2\n.globl _av_strstart\n_av_strstart:\n\tmflr r0\n\tbcl 20, 31, Lav_strstart$pb\nLav_strstart$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_strstart-Lav_strstart$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_strstart-Lav_strstart$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_strstart() {
	__asm__(".symbol_resolver _av_strstart");
#if defined(__arm64__)
	return __elf_lazy_av_strstart;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_strstart");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strtod = { 0, "av_strtod" };
extern void __elf_lazy_av_strtod(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_strtod\n___elf_lazy_av_strtod:\n\tadrp x16, ___elf_lazy_symbol_av_strtod@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_strtod@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strtod = { 0, "av_strtod" };
__asm__(".text\n.align 2\n.globl _av_strtod\n_av_strtod:\n\tmflr r0\n\tbcl 20, 31, Lav_strtod$pb\nLav_strtod$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_strtod-Lav_strtod$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_strtod-Lav_strtod$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_strtod() {
	__asm__(".symbol_resolver _av_strtod");
#if defined(__arm64__)
	return __elf_lazy_av_strtod;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_strtod");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strtok = { 0, "av_strtok" };
extern void __elf_lazy_av_strtok(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_strtok\n___elf_lazy_av_strtok:\n\tadrp x16, ___elf_lazy_symbol_av_strtok@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_strtok@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_strtok = { 0, "av_strtok" };
__asm__(".text\n.align 2\n.globl _av_strtok\n_av_strtok:\n\tmflr r0\n\tbcl 20, 31, Lav_strtok$pb\nLav_strtok$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_strtok-Lav_strtok$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_strtok-Lav_strtok$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_strtok() {
	__asm__(".symbol_resolver _av_strtok");
#if defined(__arm64__)
	return __elf_lazy_av_strtok;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_strtok");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sub_i = { 0, "av_sub_i" };
extern void __elf_lazy_av_sub_i(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_sub_i\n___elf_lazy_av_sub_i:\n\tadrp x16, ___elf_lazy_symbol_av_sub_i@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_sub_i@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sub_i = { 0, "av_sub_i" };
__asm__(".text\n.align 2\n.globl _av_sub_i\n_av_sub_i:\n\tmflr r0\n\tbcl 20, 31, Lav_sub_i$pb\nLav_sub_i$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_sub_i-Lav_sub_i$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_sub_i-Lav_sub_i$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_sub_i() {
	__asm__(".symbol_resolver _av_sub_i");
#if defined(__arm64__)
	return __elf_lazy_av_sub_i;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_sub_i");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sub_q = { 0, "av_sub_q" };
extern void __elf_lazy_av_sub_q(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_sub_q\n___elf_lazy_av_sub_q:\n\tadrp x16, ___elf_lazy_symbol_av_sub_q@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_sub_q@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_sub_q = { 0, "av_sub_q" };
__asm__(".text\n.align 2\n.globl _av_sub_q\n_av_sub_q:\n\tmflr r0\n\tbcl 20, 31, Lav_sub_q$pb\nLav_sub_q$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_sub_q-Lav_sub_q$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_sub_q-Lav_sub_q$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_sub_q() {
	__asm__(".symbol_resolver _av_sub_q");
#if defined(__arm64__)
	return __elf_lazy_av_sub_q;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_sub_q");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tdrdi_alloc = { 0, "av_tdrdi_alloc" };
extern void __elf_lazy_av_tdrdi_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_tdrdi_alloc\n___elf_lazy_av_tdrdi_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_tdrdi_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_tdrdi_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tdrdi_alloc = { 0, "av_tdrdi_alloc" };
__asm__(".text\n.align 2\n.globl _av_tdrdi_alloc\n_av_tdrdi_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_tdrdi_alloc$pb\nLav_tdrdi_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_tdrdi_alloc-Lav_tdrdi_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_tdrdi_alloc-Lav_tdrdi_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_tdrdi_alloc() {
	__asm__(".symbol_resolver _av_tdrdi_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_tdrdi_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_tdrdi_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tea_alloc = { 0, "av_tea_alloc" };
extern void __elf_lazy_av_tea_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_tea_alloc\n___elf_lazy_av_tea_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_tea_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_tea_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tea_alloc = { 0, "av_tea_alloc" };
__asm__(".text\n.align 2\n.globl _av_tea_alloc\n_av_tea_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_tea_alloc$pb\nLav_tea_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_tea_alloc-Lav_tea_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_tea_alloc-Lav_tea_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_tea_alloc() {
	__asm__(".symbol_resolver _av_tea_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_tea_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_tea_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tea_crypt = { 0, "av_tea_crypt" };
extern void __elf_lazy_av_tea_crypt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_tea_crypt\n___elf_lazy_av_tea_crypt:\n\tadrp x16, ___elf_lazy_symbol_av_tea_crypt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_tea_crypt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tea_crypt = { 0, "av_tea_crypt" };
__asm__(".text\n.align 2\n.globl _av_tea_crypt\n_av_tea_crypt:\n\tmflr r0\n\tbcl 20, 31, Lav_tea_crypt$pb\nLav_tea_crypt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_tea_crypt-Lav_tea_crypt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_tea_crypt-Lav_tea_crypt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_tea_crypt() {
	__asm__(".symbol_resolver _av_tea_crypt");
#if defined(__arm64__)
	return __elf_lazy_av_tea_crypt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_tea_crypt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tea_init = { 0, "av_tea_init" };
extern void __elf_lazy_av_tea_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_tea_init\n___elf_lazy_av_tea_init:\n\tadrp x16, ___elf_lazy_symbol_av_tea_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_tea_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tea_init = { 0, "av_tea_init" };
__asm__(".text\n.align 2\n.globl _av_tea_init\n_av_tea_init:\n\tmflr r0\n\tbcl 20, 31, Lav_tea_init$pb\nLav_tea_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_tea_init-Lav_tea_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_tea_init-Lav_tea_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_tea_init() {
	__asm__(".symbol_resolver _av_tea_init");
#if defined(__arm64__)
	return __elf_lazy_av_tea_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_tea_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_flush = { 0, "av_thread_message_flush" };
extern void __elf_lazy_av_thread_message_flush(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_thread_message_flush\n___elf_lazy_av_thread_message_flush:\n\tadrp x16, ___elf_lazy_symbol_av_thread_message_flush@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_thread_message_flush@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_flush = { 0, "av_thread_message_flush" };
__asm__(".text\n.align 2\n.globl _av_thread_message_flush\n_av_thread_message_flush:\n\tmflr r0\n\tbcl 20, 31, Lav_thread_message_flush$pb\nLav_thread_message_flush$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_thread_message_flush-Lav_thread_message_flush$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_thread_message_flush-Lav_thread_message_flush$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_thread_message_flush() {
	__asm__(".symbol_resolver _av_thread_message_flush");
#if defined(__arm64__)
	return __elf_lazy_av_thread_message_flush;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_thread_message_flush");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_alloc = { 0, "av_thread_message_queue_alloc" };
extern void __elf_lazy_av_thread_message_queue_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_thread_message_queue_alloc\n___elf_lazy_av_thread_message_queue_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_thread_message_queue_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_thread_message_queue_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_alloc = { 0, "av_thread_message_queue_alloc" };
__asm__(".text\n.align 2\n.globl _av_thread_message_queue_alloc\n_av_thread_message_queue_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_thread_message_queue_alloc$pb\nLav_thread_message_queue_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_thread_message_queue_alloc-Lav_thread_message_queue_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_thread_message_queue_alloc-Lav_thread_message_queue_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_thread_message_queue_alloc() {
	__asm__(".symbol_resolver _av_thread_message_queue_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_thread_message_queue_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_thread_message_queue_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_free = { 0, "av_thread_message_queue_free" };
extern void __elf_lazy_av_thread_message_queue_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_thread_message_queue_free\n___elf_lazy_av_thread_message_queue_free:\n\tadrp x16, ___elf_lazy_symbol_av_thread_message_queue_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_thread_message_queue_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_free = { 0, "av_thread_message_queue_free" };
__asm__(".text\n.align 2\n.globl _av_thread_message_queue_free\n_av_thread_message_queue_free:\n\tmflr r0\n\tbcl 20, 31, Lav_thread_message_queue_free$pb\nLav_thread_message_queue_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_thread_message_queue_free-Lav_thread_message_queue_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_thread_message_queue_free-Lav_thread_message_queue_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_thread_message_queue_free() {
	__asm__(".symbol_resolver _av_thread_message_queue_free");
#if defined(__arm64__)
	return __elf_lazy_av_thread_message_queue_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_thread_message_queue_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_nb_elems = { 0, "av_thread_message_queue_nb_elems" };
extern void __elf_lazy_av_thread_message_queue_nb_elems(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_thread_message_queue_nb_elems\n___elf_lazy_av_thread_message_queue_nb_elems:\n\tadrp x16, ___elf_lazy_symbol_av_thread_message_queue_nb_elems@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_thread_message_queue_nb_elems@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_nb_elems = { 0, "av_thread_message_queue_nb_elems" };
__asm__(".text\n.align 2\n.globl _av_thread_message_queue_nb_elems\n_av_thread_message_queue_nb_elems:\n\tmflr r0\n\tbcl 20, 31, Lav_thread_message_queue_nb_elems$pb\nLav_thread_message_queue_nb_elems$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_thread_message_queue_nb_elems-Lav_thread_message_queue_nb_elems$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_thread_message_queue_nb_elems-Lav_thread_message_queue_nb_elems$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_thread_message_queue_nb_elems() {
	__asm__(".symbol_resolver _av_thread_message_queue_nb_elems");
#if defined(__arm64__)
	return __elf_lazy_av_thread_message_queue_nb_elems;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_thread_message_queue_nb_elems");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_recv = { 0, "av_thread_message_queue_recv" };
extern void __elf_lazy_av_thread_message_queue_recv(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_thread_message_queue_recv\n___elf_lazy_av_thread_message_queue_recv:\n\tadrp x16, ___elf_lazy_symbol_av_thread_message_queue_recv@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_thread_message_queue_recv@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_recv = { 0, "av_thread_message_queue_recv" };
__asm__(".text\n.align 2\n.globl _av_thread_message_queue_recv\n_av_thread_message_queue_recv:\n\tmflr r0\n\tbcl 20, 31, Lav_thread_message_queue_recv$pb\nLav_thread_message_queue_recv$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_thread_message_queue_recv-Lav_thread_message_queue_recv$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_thread_message_queue_recv-Lav_thread_message_queue_recv$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_thread_message_queue_recv() {
	__asm__(".symbol_resolver _av_thread_message_queue_recv");
#if defined(__arm64__)
	return __elf_lazy_av_thread_message_queue_recv;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_thread_message_queue_recv");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_send = { 0, "av_thread_message_queue_send" };
extern void __elf_lazy_av_thread_message_queue_send(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_thread_message_queue_send\n___elf_lazy_av_thread_message_queue_send:\n\tadrp x16, ___elf_lazy_symbol_av_thread_message_queue_send@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_thread_message_queue_send@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_send = { 0, "av_thread_message_queue_send" };
__asm__(".text\n.align 2\n.globl _av_thread_message_queue_send\n_av_thread_message_queue_send:\n\tmflr r0\n\tbcl 20, 31, Lav_thread_message_queue_send$pb\nLav_thread_message_queue_send$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_thread_message_queue_send-Lav_thread_message_queue_send$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_thread_message_queue_send-Lav_thread_message_queue_send$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_thread_message_queue_send() {
	__asm__(".symbol_resolver _av_thread_message_queue_send");
#if defined(__arm64__)
	return __elf_lazy_av_thread_message_queue_send;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_thread_message_queue_send");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_set_err_recv = { 0, "av_thread_message_queue_set_err_recv" };
extern void __elf_lazy_av_thread_message_queue_set_err_recv(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_thread_message_queue_set_err_recv\n___elf_lazy_av_thread_message_queue_set_err_recv:\n\tadrp x16, ___elf_lazy_symbol_av_thread_message_queue_set_err_recv@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_thread_message_queue_set_err_recv@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_set_err_recv = { 0, "av_thread_message_queue_set_err_recv" };
__asm__(".text\n.align 2\n.globl _av_thread_message_queue_set_err_recv\n_av_thread_message_queue_set_err_recv:\n\tmflr r0\n\tbcl 20, 31, Lav_thread_message_queue_set_err_recv$pb\nLav_thread_message_queue_set_err_recv$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_thread_message_queue_set_err_recv-Lav_thread_message_queue_set_err_recv$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_thread_message_queue_set_err_recv-Lav_thread_message_queue_set_err_recv$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_thread_message_queue_set_err_recv() {
	__asm__(".symbol_resolver _av_thread_message_queue_set_err_recv");
#if defined(__arm64__)
	return __elf_lazy_av_thread_message_queue_set_err_recv;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_thread_message_queue_set_err_recv");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_set_err_send = { 0, "av_thread_message_queue_set_err_send" };
extern void __elf_lazy_av_thread_message_queue_set_err_send(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_thread_message_queue_set_err_send\n___elf_lazy_av_thread_message_queue_set_err_send:\n\tadrp x16, ___elf_lazy_symbol_av_thread_message_queue_set_err_send@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_thread_message_queue_set_err_send@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_set_err_send = { 0, "av_thread_message_queue_set_err_send" };
__asm__(".text\n.align 2\n.globl _av_thread_message_queue_set_err_send\n_av_thread_message_queue_set_err_send:\n\tmflr r0\n\tbcl 20, 31, Lav_thread_message_queue_set_err_send$pb\nLav_thread_message_queue_set_err_send$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_thread_message_queue_set_err_send-Lav_thread_message_queue_set_err_send$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_thread_message_queue_set_err_send-Lav_thread_message_queue_set_err_send$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_thread_message_queue_set_err_send() {
	__asm__(".symbol_resolver _av_thread_message_queue_set_err_send");
#if defined(__arm64__)
	return __elf_lazy_av_thread_message_queue_set_err_send;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_thread_message_queue_set_err_send");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_set_free_func = { 0, "av_thread_message_queue_set_free_func" };
extern void __elf_lazy_av_thread_message_queue_set_free_func(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_thread_message_queue_set_free_func\n___elf_lazy_av_thread_message_queue_set_free_func:\n\tadrp x16, ___elf_lazy_symbol_av_thread_message_queue_set_free_func@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_thread_message_queue_set_free_func@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_thread_message_queue_set_free_func = { 0, "av_thread_message_queue_set_free_func" };
__asm__(".text\n.align 2\n.globl _av_thread_message_queue_set_free_func\n_av_thread_message_queue_set_free_func:\n\tmflr r0\n\tbcl 20, 31, Lav_thread_message_queue_set_free_func$pb\nLav_thread_message_queue_set_free_func$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_thread_message_queue_set_free_func-Lav_thread_message_queue_set_free_func$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_thread_message_queue_set_free_func-Lav_thread_message_queue_set_free_func$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_thread_message_queue_set_free_func() {
	__asm__(".symbol_resolver _av_thread_message_queue_set_free_func");
#if defined(__arm64__)
	return __elf_lazy_av_thread_message_queue_set_free_func;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_thread_message_queue_set_free_func");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_adjust_ntsc_framenum2 = { 0, "av_timecode_adjust_ntsc_framenum2" };
extern void __elf_lazy_av_timecode_adjust_ntsc_framenum2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_timecode_adjust_ntsc_framenum2\n___elf_lazy_av_timecode_adjust_ntsc_framenum2:\n\tadrp x16, ___elf_lazy_symbol_av_timecode_adjust_ntsc_framenum2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_timecode_adjust_ntsc_framenum2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_adjust_ntsc_framenum2 = { 0, "av_timecode_adjust_ntsc_framenum2" };
__asm__(".text\n.align 2\n.globl _av_timecode_adjust_ntsc_framenum2\n_av_timecode_adjust_ntsc_framenum2:\n\tmflr r0\n\tbcl 20, 31, Lav_timecode_adjust_ntsc_framenum2$pb\nLav_timecode_adjust_ntsc_framenum2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_timecode_adjust_ntsc_framenum2-Lav_timecode_adjust_ntsc_framenum2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_timecode_adjust_ntsc_framenum2-Lav_timecode_adjust_ntsc_framenum2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_timecode_adjust_ntsc_framenum2() {
	__asm__(".symbol_resolver _av_timecode_adjust_ntsc_framenum2");
#if defined(__arm64__)
	return __elf_lazy_av_timecode_adjust_ntsc_framenum2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_timecode_adjust_ntsc_framenum2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_check_frame_rate = { 0, "av_timecode_check_frame_rate" };
extern void __elf_lazy_av_timecode_check_frame_rate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_timecode_check_frame_rate\n___elf_lazy_av_timecode_check_frame_rate:\n\tadrp x16, ___elf_lazy_symbol_av_timecode_check_frame_rate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_timecode_check_frame_rate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_check_frame_rate = { 0, "av_timecode_check_frame_rate" };
__asm__(".text\n.align 2\n.globl _av_timecode_check_frame_rate\n_av_timecode_check_frame_rate:\n\tmflr r0\n\tbcl 20, 31, Lav_timecode_check_frame_rate$pb\nLav_timecode_check_frame_rate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_timecode_check_frame_rate-Lav_timecode_check_frame_rate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_timecode_check_frame_rate-Lav_timecode_check_frame_rate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_timecode_check_frame_rate() {
	__asm__(".symbol_resolver _av_timecode_check_frame_rate");
#if defined(__arm64__)
	return __elf_lazy_av_timecode_check_frame_rate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_timecode_check_frame_rate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_get_smpte = { 0, "av_timecode_get_smpte" };
extern void __elf_lazy_av_timecode_get_smpte(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_timecode_get_smpte\n___elf_lazy_av_timecode_get_smpte:\n\tadrp x16, ___elf_lazy_symbol_av_timecode_get_smpte@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_timecode_get_smpte@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_get_smpte = { 0, "av_timecode_get_smpte" };
__asm__(".text\n.align 2\n.globl _av_timecode_get_smpte\n_av_timecode_get_smpte:\n\tmflr r0\n\tbcl 20, 31, Lav_timecode_get_smpte$pb\nLav_timecode_get_smpte$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_timecode_get_smpte-Lav_timecode_get_smpte$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_timecode_get_smpte-Lav_timecode_get_smpte$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_timecode_get_smpte() {
	__asm__(".symbol_resolver _av_timecode_get_smpte");
#if defined(__arm64__)
	return __elf_lazy_av_timecode_get_smpte;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_timecode_get_smpte");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_get_smpte_from_framenum = { 0, "av_timecode_get_smpte_from_framenum" };
extern void __elf_lazy_av_timecode_get_smpte_from_framenum(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_timecode_get_smpte_from_framenum\n___elf_lazy_av_timecode_get_smpte_from_framenum:\n\tadrp x16, ___elf_lazy_symbol_av_timecode_get_smpte_from_framenum@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_timecode_get_smpte_from_framenum@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_get_smpte_from_framenum = { 0, "av_timecode_get_smpte_from_framenum" };
__asm__(".text\n.align 2\n.globl _av_timecode_get_smpte_from_framenum\n_av_timecode_get_smpte_from_framenum:\n\tmflr r0\n\tbcl 20, 31, Lav_timecode_get_smpte_from_framenum$pb\nLav_timecode_get_smpte_from_framenum$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_timecode_get_smpte_from_framenum-Lav_timecode_get_smpte_from_framenum$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_timecode_get_smpte_from_framenum-Lav_timecode_get_smpte_from_framenum$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_timecode_get_smpte_from_framenum() {
	__asm__(".symbol_resolver _av_timecode_get_smpte_from_framenum");
#if defined(__arm64__)
	return __elf_lazy_av_timecode_get_smpte_from_framenum;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_timecode_get_smpte_from_framenum");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_init = { 0, "av_timecode_init" };
extern void __elf_lazy_av_timecode_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_timecode_init\n___elf_lazy_av_timecode_init:\n\tadrp x16, ___elf_lazy_symbol_av_timecode_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_timecode_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_init = { 0, "av_timecode_init" };
__asm__(".text\n.align 2\n.globl _av_timecode_init\n_av_timecode_init:\n\tmflr r0\n\tbcl 20, 31, Lav_timecode_init$pb\nLav_timecode_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_timecode_init-Lav_timecode_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_timecode_init-Lav_timecode_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_timecode_init() {
	__asm__(".symbol_resolver _av_timecode_init");
#if defined(__arm64__)
	return __elf_lazy_av_timecode_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_timecode_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_init_from_components = { 0, "av_timecode_init_from_components" };
extern void __elf_lazy_av_timecode_init_from_components(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_timecode_init_from_components\n___elf_lazy_av_timecode_init_from_components:\n\tadrp x16, ___elf_lazy_symbol_av_timecode_init_from_components@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_timecode_init_from_components@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_init_from_components = { 0, "av_timecode_init_from_components" };
__asm__(".text\n.align 2\n.globl _av_timecode_init_from_components\n_av_timecode_init_from_components:\n\tmflr r0\n\tbcl 20, 31, Lav_timecode_init_from_components$pb\nLav_timecode_init_from_components$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_timecode_init_from_components-Lav_timecode_init_from_components$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_timecode_init_from_components-Lav_timecode_init_from_components$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_timecode_init_from_components() {
	__asm__(".symbol_resolver _av_timecode_init_from_components");
#if defined(__arm64__)
	return __elf_lazy_av_timecode_init_from_components;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_timecode_init_from_components");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_init_from_string = { 0, "av_timecode_init_from_string" };
extern void __elf_lazy_av_timecode_init_from_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_timecode_init_from_string\n___elf_lazy_av_timecode_init_from_string:\n\tadrp x16, ___elf_lazy_symbol_av_timecode_init_from_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_timecode_init_from_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_init_from_string = { 0, "av_timecode_init_from_string" };
__asm__(".text\n.align 2\n.globl _av_timecode_init_from_string\n_av_timecode_init_from_string:\n\tmflr r0\n\tbcl 20, 31, Lav_timecode_init_from_string$pb\nLav_timecode_init_from_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_timecode_init_from_string-Lav_timecode_init_from_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_timecode_init_from_string-Lav_timecode_init_from_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_timecode_init_from_string() {
	__asm__(".symbol_resolver _av_timecode_init_from_string");
#if defined(__arm64__)
	return __elf_lazy_av_timecode_init_from_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_timecode_init_from_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_make_mpeg_tc_string = { 0, "av_timecode_make_mpeg_tc_string" };
extern void __elf_lazy_av_timecode_make_mpeg_tc_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_timecode_make_mpeg_tc_string\n___elf_lazy_av_timecode_make_mpeg_tc_string:\n\tadrp x16, ___elf_lazy_symbol_av_timecode_make_mpeg_tc_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_timecode_make_mpeg_tc_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_make_mpeg_tc_string = { 0, "av_timecode_make_mpeg_tc_string" };
__asm__(".text\n.align 2\n.globl _av_timecode_make_mpeg_tc_string\n_av_timecode_make_mpeg_tc_string:\n\tmflr r0\n\tbcl 20, 31, Lav_timecode_make_mpeg_tc_string$pb\nLav_timecode_make_mpeg_tc_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_timecode_make_mpeg_tc_string-Lav_timecode_make_mpeg_tc_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_timecode_make_mpeg_tc_string-Lav_timecode_make_mpeg_tc_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_timecode_make_mpeg_tc_string() {
	__asm__(".symbol_resolver _av_timecode_make_mpeg_tc_string");
#if defined(__arm64__)
	return __elf_lazy_av_timecode_make_mpeg_tc_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_timecode_make_mpeg_tc_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_make_smpte_tc_string = { 0, "av_timecode_make_smpte_tc_string" };
extern void __elf_lazy_av_timecode_make_smpte_tc_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_timecode_make_smpte_tc_string\n___elf_lazy_av_timecode_make_smpte_tc_string:\n\tadrp x16, ___elf_lazy_symbol_av_timecode_make_smpte_tc_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_timecode_make_smpte_tc_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_make_smpte_tc_string = { 0, "av_timecode_make_smpte_tc_string" };
__asm__(".text\n.align 2\n.globl _av_timecode_make_smpte_tc_string\n_av_timecode_make_smpte_tc_string:\n\tmflr r0\n\tbcl 20, 31, Lav_timecode_make_smpte_tc_string$pb\nLav_timecode_make_smpte_tc_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_timecode_make_smpte_tc_string-Lav_timecode_make_smpte_tc_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_timecode_make_smpte_tc_string-Lav_timecode_make_smpte_tc_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_timecode_make_smpte_tc_string() {
	__asm__(".symbol_resolver _av_timecode_make_smpte_tc_string");
#if defined(__arm64__)
	return __elf_lazy_av_timecode_make_smpte_tc_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_timecode_make_smpte_tc_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_make_smpte_tc_string2 = { 0, "av_timecode_make_smpte_tc_string2" };
extern void __elf_lazy_av_timecode_make_smpte_tc_string2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_timecode_make_smpte_tc_string2\n___elf_lazy_av_timecode_make_smpte_tc_string2:\n\tadrp x16, ___elf_lazy_symbol_av_timecode_make_smpte_tc_string2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_timecode_make_smpte_tc_string2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_make_smpte_tc_string2 = { 0, "av_timecode_make_smpte_tc_string2" };
__asm__(".text\n.align 2\n.globl _av_timecode_make_smpte_tc_string2\n_av_timecode_make_smpte_tc_string2:\n\tmflr r0\n\tbcl 20, 31, Lav_timecode_make_smpte_tc_string2$pb\nLav_timecode_make_smpte_tc_string2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_timecode_make_smpte_tc_string2-Lav_timecode_make_smpte_tc_string2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_timecode_make_smpte_tc_string2-Lav_timecode_make_smpte_tc_string2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_timecode_make_smpte_tc_string2() {
	__asm__(".symbol_resolver _av_timecode_make_smpte_tc_string2");
#if defined(__arm64__)
	return __elf_lazy_av_timecode_make_smpte_tc_string2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_timecode_make_smpte_tc_string2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_make_string = { 0, "av_timecode_make_string" };
extern void __elf_lazy_av_timecode_make_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_timecode_make_string\n___elf_lazy_av_timecode_make_string:\n\tadrp x16, ___elf_lazy_symbol_av_timecode_make_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_timecode_make_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timecode_make_string = { 0, "av_timecode_make_string" };
__asm__(".text\n.align 2\n.globl _av_timecode_make_string\n_av_timecode_make_string:\n\tmflr r0\n\tbcl 20, 31, Lav_timecode_make_string$pb\nLav_timecode_make_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_timecode_make_string-Lav_timecode_make_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_timecode_make_string-Lav_timecode_make_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_timecode_make_string() {
	__asm__(".symbol_resolver _av_timecode_make_string");
#if defined(__arm64__)
	return __elf_lazy_av_timecode_make_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_timecode_make_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timegm = { 0, "av_timegm" };
extern void __elf_lazy_av_timegm(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_timegm\n___elf_lazy_av_timegm:\n\tadrp x16, ___elf_lazy_symbol_av_timegm@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_timegm@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_timegm = { 0, "av_timegm" };
__asm__(".text\n.align 2\n.globl _av_timegm\n_av_timegm:\n\tmflr r0\n\tbcl 20, 31, Lav_timegm$pb\nLav_timegm$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_timegm-Lav_timegm$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_timegm-Lav_timegm$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_timegm() {
	__asm__(".symbol_resolver _av_timegm");
#if defined(__arm64__)
	return __elf_lazy_av_timegm;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_timegm");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tree_destroy = { 0, "av_tree_destroy" };
extern void __elf_lazy_av_tree_destroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_tree_destroy\n___elf_lazy_av_tree_destroy:\n\tadrp x16, ___elf_lazy_symbol_av_tree_destroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_tree_destroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tree_destroy = { 0, "av_tree_destroy" };
__asm__(".text\n.align 2\n.globl _av_tree_destroy\n_av_tree_destroy:\n\tmflr r0\n\tbcl 20, 31, Lav_tree_destroy$pb\nLav_tree_destroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_tree_destroy-Lav_tree_destroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_tree_destroy-Lav_tree_destroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_tree_destroy() {
	__asm__(".symbol_resolver _av_tree_destroy");
#if defined(__arm64__)
	return __elf_lazy_av_tree_destroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_tree_destroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tree_enumerate = { 0, "av_tree_enumerate" };
extern void __elf_lazy_av_tree_enumerate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_tree_enumerate\n___elf_lazy_av_tree_enumerate:\n\tadrp x16, ___elf_lazy_symbol_av_tree_enumerate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_tree_enumerate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tree_enumerate = { 0, "av_tree_enumerate" };
__asm__(".text\n.align 2\n.globl _av_tree_enumerate\n_av_tree_enumerate:\n\tmflr r0\n\tbcl 20, 31, Lav_tree_enumerate$pb\nLav_tree_enumerate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_tree_enumerate-Lav_tree_enumerate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_tree_enumerate-Lav_tree_enumerate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_tree_enumerate() {
	__asm__(".symbol_resolver _av_tree_enumerate");
#if defined(__arm64__)
	return __elf_lazy_av_tree_enumerate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_tree_enumerate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tree_find = { 0, "av_tree_find" };
extern void __elf_lazy_av_tree_find(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_tree_find\n___elf_lazy_av_tree_find:\n\tadrp x16, ___elf_lazy_symbol_av_tree_find@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_tree_find@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tree_find = { 0, "av_tree_find" };
__asm__(".text\n.align 2\n.globl _av_tree_find\n_av_tree_find:\n\tmflr r0\n\tbcl 20, 31, Lav_tree_find$pb\nLav_tree_find$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_tree_find-Lav_tree_find$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_tree_find-Lav_tree_find$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_tree_find() {
	__asm__(".symbol_resolver _av_tree_find");
#if defined(__arm64__)
	return __elf_lazy_av_tree_find;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_tree_find");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tree_insert = { 0, "av_tree_insert" };
extern void __elf_lazy_av_tree_insert(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_tree_insert\n___elf_lazy_av_tree_insert:\n\tadrp x16, ___elf_lazy_symbol_av_tree_insert@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_tree_insert@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tree_insert = { 0, "av_tree_insert" };
__asm__(".text\n.align 2\n.globl _av_tree_insert\n_av_tree_insert:\n\tmflr r0\n\tbcl 20, 31, Lav_tree_insert$pb\nLav_tree_insert$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_tree_insert-Lav_tree_insert$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_tree_insert-Lav_tree_insert$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_tree_insert() {
	__asm__(".symbol_resolver _av_tree_insert");
#if defined(__arm64__)
	return __elf_lazy_av_tree_insert;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_tree_insert");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tree_node_alloc = { 0, "av_tree_node_alloc" };
extern void __elf_lazy_av_tree_node_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_tree_node_alloc\n___elf_lazy_av_tree_node_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_tree_node_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_tree_node_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tree_node_alloc = { 0, "av_tree_node_alloc" };
__asm__(".text\n.align 2\n.globl _av_tree_node_alloc\n_av_tree_node_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_tree_node_alloc$pb\nLav_tree_node_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_tree_node_alloc-Lav_tree_node_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_tree_node_alloc-Lav_tree_node_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_tree_node_alloc() {
	__asm__(".symbol_resolver _av_tree_node_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_tree_node_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_tree_node_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_ts_make_time_string2 = { 0, "av_ts_make_time_string2" };
extern void __elf_lazy_av_ts_make_time_string2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_ts_make_time_string2\n___elf_lazy_av_ts_make_time_string2:\n\tadrp x16, ___elf_lazy_symbol_av_ts_make_time_string2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_ts_make_time_string2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_ts_make_time_string2 = { 0, "av_ts_make_time_string2" };
__asm__(".text\n.align 2\n.globl _av_ts_make_time_string2\n_av_ts_make_time_string2:\n\tmflr r0\n\tbcl 20, 31, Lav_ts_make_time_string2$pb\nLav_ts_make_time_string2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_ts_make_time_string2-Lav_ts_make_time_string2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_ts_make_time_string2-Lav_ts_make_time_string2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_ts_make_time_string2() {
	__asm__(".symbol_resolver _av_ts_make_time_string2");
#if defined(__arm64__)
	return __elf_lazy_av_ts_make_time_string2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_ts_make_time_string2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_twofish_alloc = { 0, "av_twofish_alloc" };
extern void __elf_lazy_av_twofish_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_twofish_alloc\n___elf_lazy_av_twofish_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_twofish_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_twofish_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_twofish_alloc = { 0, "av_twofish_alloc" };
__asm__(".text\n.align 2\n.globl _av_twofish_alloc\n_av_twofish_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_twofish_alloc$pb\nLav_twofish_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_twofish_alloc-Lav_twofish_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_twofish_alloc-Lav_twofish_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_twofish_alloc() {
	__asm__(".symbol_resolver _av_twofish_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_twofish_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_twofish_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_twofish_crypt = { 0, "av_twofish_crypt" };
extern void __elf_lazy_av_twofish_crypt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_twofish_crypt\n___elf_lazy_av_twofish_crypt:\n\tadrp x16, ___elf_lazy_symbol_av_twofish_crypt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_twofish_crypt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_twofish_crypt = { 0, "av_twofish_crypt" };
__asm__(".text\n.align 2\n.globl _av_twofish_crypt\n_av_twofish_crypt:\n\tmflr r0\n\tbcl 20, 31, Lav_twofish_crypt$pb\nLav_twofish_crypt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_twofish_crypt-Lav_twofish_crypt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_twofish_crypt-Lav_twofish_crypt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_twofish_crypt() {
	__asm__(".symbol_resolver _av_twofish_crypt");
#if defined(__arm64__)
	return __elf_lazy_av_twofish_crypt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_twofish_crypt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_twofish_init = { 0, "av_twofish_init" };
extern void __elf_lazy_av_twofish_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_twofish_init\n___elf_lazy_av_twofish_init:\n\tadrp x16, ___elf_lazy_symbol_av_twofish_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_twofish_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_twofish_init = { 0, "av_twofish_init" };
__asm__(".text\n.align 2\n.globl _av_twofish_init\n_av_twofish_init:\n\tmflr r0\n\tbcl 20, 31, Lav_twofish_init$pb\nLav_twofish_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_twofish_init-Lav_twofish_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_twofish_init-Lav_twofish_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_twofish_init() {
	__asm__(".symbol_resolver _av_twofish_init");
#if defined(__arm64__)
	return __elf_lazy_av_twofish_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_twofish_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tx_init = { 0, "av_tx_init" };
extern void __elf_lazy_av_tx_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_tx_init\n___elf_lazy_av_tx_init:\n\tadrp x16, ___elf_lazy_symbol_av_tx_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_tx_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tx_init = { 0, "av_tx_init" };
__asm__(".text\n.align 2\n.globl _av_tx_init\n_av_tx_init:\n\tmflr r0\n\tbcl 20, 31, Lav_tx_init$pb\nLav_tx_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_tx_init-Lav_tx_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_tx_init-Lav_tx_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_tx_init() {
	__asm__(".symbol_resolver _av_tx_init");
#if defined(__arm64__)
	return __elf_lazy_av_tx_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_tx_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tx_uninit = { 0, "av_tx_uninit" };
extern void __elf_lazy_av_tx_uninit(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_tx_uninit\n___elf_lazy_av_tx_uninit:\n\tadrp x16, ___elf_lazy_symbol_av_tx_uninit@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_tx_uninit@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_tx_uninit = { 0, "av_tx_uninit" };
__asm__(".text\n.align 2\n.globl _av_tx_uninit\n_av_tx_uninit:\n\tmflr r0\n\tbcl 20, 31, Lav_tx_uninit$pb\nLav_tx_uninit$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_tx_uninit-Lav_tx_uninit$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_tx_uninit-Lav_tx_uninit$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_tx_uninit() {
	__asm__(".symbol_resolver _av_tx_uninit");
#if defined(__arm64__)
	return __elf_lazy_av_tx_uninit;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_tx_uninit");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_usleep = { 0, "av_usleep" };
extern void __elf_lazy_av_usleep(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_usleep\n___elf_lazy_av_usleep:\n\tadrp x16, ___elf_lazy_symbol_av_usleep@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_usleep@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_usleep = { 0, "av_usleep" };
__asm__(".text\n.align 2\n.globl _av_usleep\n_av_usleep:\n\tmflr r0\n\tbcl 20, 31, Lav_usleep$pb\nLav_usleep$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_usleep-Lav_usleep$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_usleep-Lav_usleep$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_usleep() {
	__asm__(".symbol_resolver _av_usleep");
#if defined(__arm64__)
	return __elf_lazy_av_usleep;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_usleep");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_utf8_decode = { 0, "av_utf8_decode" };
extern void __elf_lazy_av_utf8_decode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_utf8_decode\n___elf_lazy_av_utf8_decode:\n\tadrp x16, ___elf_lazy_symbol_av_utf8_decode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_utf8_decode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_utf8_decode = { 0, "av_utf8_decode" };
__asm__(".text\n.align 2\n.globl _av_utf8_decode\n_av_utf8_decode:\n\tmflr r0\n\tbcl 20, 31, Lav_utf8_decode$pb\nLav_utf8_decode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_utf8_decode-Lav_utf8_decode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_utf8_decode-Lav_utf8_decode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_utf8_decode() {
	__asm__(".symbol_resolver _av_utf8_decode");
#if defined(__arm64__)
	return __elf_lazy_av_utf8_decode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_utf8_decode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_uuid_parse = { 0, "av_uuid_parse" };
extern void __elf_lazy_av_uuid_parse(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_uuid_parse\n___elf_lazy_av_uuid_parse:\n\tadrp x16, ___elf_lazy_symbol_av_uuid_parse@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_uuid_parse@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_uuid_parse = { 0, "av_uuid_parse" };
__asm__(".text\n.align 2\n.globl _av_uuid_parse\n_av_uuid_parse:\n\tmflr r0\n\tbcl 20, 31, Lav_uuid_parse$pb\nLav_uuid_parse$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_uuid_parse-Lav_uuid_parse$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_uuid_parse-Lav_uuid_parse$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_uuid_parse() {
	__asm__(".symbol_resolver _av_uuid_parse");
#if defined(__arm64__)
	return __elf_lazy_av_uuid_parse;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_uuid_parse");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_uuid_parse_range = { 0, "av_uuid_parse_range" };
extern void __elf_lazy_av_uuid_parse_range(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_uuid_parse_range\n___elf_lazy_av_uuid_parse_range:\n\tadrp x16, ___elf_lazy_symbol_av_uuid_parse_range@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_uuid_parse_range@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_uuid_parse_range = { 0, "av_uuid_parse_range" };
__asm__(".text\n.align 2\n.globl _av_uuid_parse_range\n_av_uuid_parse_range:\n\tmflr r0\n\tbcl 20, 31, Lav_uuid_parse_range$pb\nLav_uuid_parse_range$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_uuid_parse_range-Lav_uuid_parse_range$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_uuid_parse_range-Lav_uuid_parse_range$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_uuid_parse_range() {
	__asm__(".symbol_resolver _av_uuid_parse_range");
#if defined(__arm64__)
	return __elf_lazy_av_uuid_parse_range;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_uuid_parse_range");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_uuid_unparse = { 0, "av_uuid_unparse" };
extern void __elf_lazy_av_uuid_unparse(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_uuid_unparse\n___elf_lazy_av_uuid_unparse:\n\tadrp x16, ___elf_lazy_symbol_av_uuid_unparse@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_uuid_unparse@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_uuid_unparse = { 0, "av_uuid_unparse" };
__asm__(".text\n.align 2\n.globl _av_uuid_unparse\n_av_uuid_unparse:\n\tmflr r0\n\tbcl 20, 31, Lav_uuid_unparse$pb\nLav_uuid_unparse$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_uuid_unparse-Lav_uuid_unparse$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_uuid_unparse-Lav_uuid_unparse$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_uuid_unparse() {
	__asm__(".symbol_resolver _av_uuid_unparse");
#if defined(__arm64__)
	return __elf_lazy_av_uuid_unparse;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_uuid_unparse");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_uuid_urn_parse = { 0, "av_uuid_urn_parse" };
extern void __elf_lazy_av_uuid_urn_parse(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_uuid_urn_parse\n___elf_lazy_av_uuid_urn_parse:\n\tadrp x16, ___elf_lazy_symbol_av_uuid_urn_parse@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_uuid_urn_parse@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_uuid_urn_parse = { 0, "av_uuid_urn_parse" };
__asm__(".text\n.align 2\n.globl _av_uuid_urn_parse\n_av_uuid_urn_parse:\n\tmflr r0\n\tbcl 20, 31, Lav_uuid_urn_parse$pb\nLav_uuid_urn_parse$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_uuid_urn_parse-Lav_uuid_urn_parse$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_uuid_urn_parse-Lav_uuid_urn_parse$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_uuid_urn_parse() {
	__asm__(".symbol_resolver _av_uuid_urn_parse");
#if defined(__arm64__)
	return __elf_lazy_av_uuid_urn_parse;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_uuid_urn_parse");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vbprintf = { 0, "av_vbprintf" };
extern void __elf_lazy_av_vbprintf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_vbprintf\n___elf_lazy_av_vbprintf:\n\tadrp x16, ___elf_lazy_symbol_av_vbprintf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_vbprintf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vbprintf = { 0, "av_vbprintf" };
__asm__(".text\n.align 2\n.globl _av_vbprintf\n_av_vbprintf:\n\tmflr r0\n\tbcl 20, 31, Lav_vbprintf$pb\nLav_vbprintf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_vbprintf-Lav_vbprintf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_vbprintf-Lav_vbprintf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_vbprintf() {
	__asm__(".symbol_resolver _av_vbprintf");
#if defined(__arm64__)
	return __elf_lazy_av_vbprintf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_vbprintf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_version_info = { 0, "av_version_info" };
extern void __elf_lazy_av_version_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_version_info\n___elf_lazy_av_version_info:\n\tadrp x16, ___elf_lazy_symbol_av_version_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_version_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_version_info = { 0, "av_version_info" };
__asm__(".text\n.align 2\n.globl _av_version_info\n_av_version_info:\n\tmflr r0\n\tbcl 20, 31, Lav_version_info$pb\nLav_version_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_version_info-Lav_version_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_version_info-Lav_version_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_version_info() {
	__asm__(".symbol_resolver _av_version_info");
#if defined(__arm64__)
	return __elf_lazy_av_version_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_version_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_video_enc_params_alloc = { 0, "av_video_enc_params_alloc" };
extern void __elf_lazy_av_video_enc_params_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_video_enc_params_alloc\n___elf_lazy_av_video_enc_params_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_video_enc_params_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_video_enc_params_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_video_enc_params_alloc = { 0, "av_video_enc_params_alloc" };
__asm__(".text\n.align 2\n.globl _av_video_enc_params_alloc\n_av_video_enc_params_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_video_enc_params_alloc$pb\nLav_video_enc_params_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_video_enc_params_alloc-Lav_video_enc_params_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_video_enc_params_alloc-Lav_video_enc_params_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_video_enc_params_alloc() {
	__asm__(".symbol_resolver _av_video_enc_params_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_video_enc_params_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_video_enc_params_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_video_enc_params_create_side_data = { 0, "av_video_enc_params_create_side_data" };
extern void __elf_lazy_av_video_enc_params_create_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_video_enc_params_create_side_data\n___elf_lazy_av_video_enc_params_create_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_video_enc_params_create_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_video_enc_params_create_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_video_enc_params_create_side_data = { 0, "av_video_enc_params_create_side_data" };
__asm__(".text\n.align 2\n.globl _av_video_enc_params_create_side_data\n_av_video_enc_params_create_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_video_enc_params_create_side_data$pb\nLav_video_enc_params_create_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_video_enc_params_create_side_data-Lav_video_enc_params_create_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_video_enc_params_create_side_data-Lav_video_enc_params_create_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_video_enc_params_create_side_data() {
	__asm__(".symbol_resolver _av_video_enc_params_create_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_video_enc_params_create_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_video_enc_params_create_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_video_hint_alloc = { 0, "av_video_hint_alloc" };
extern void __elf_lazy_av_video_hint_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_video_hint_alloc\n___elf_lazy_av_video_hint_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_video_hint_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_video_hint_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_video_hint_alloc = { 0, "av_video_hint_alloc" };
__asm__(".text\n.align 2\n.globl _av_video_hint_alloc\n_av_video_hint_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_video_hint_alloc$pb\nLav_video_hint_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_video_hint_alloc-Lav_video_hint_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_video_hint_alloc-Lav_video_hint_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_video_hint_alloc() {
	__asm__(".symbol_resolver _av_video_hint_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_video_hint_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_video_hint_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_video_hint_create_side_data = { 0, "av_video_hint_create_side_data" };
extern void __elf_lazy_av_video_hint_create_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_video_hint_create_side_data\n___elf_lazy_av_video_hint_create_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_video_hint_create_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_video_hint_create_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_video_hint_create_side_data = { 0, "av_video_hint_create_side_data" };
__asm__(".text\n.align 2\n.globl _av_video_hint_create_side_data\n_av_video_hint_create_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_video_hint_create_side_data$pb\nLav_video_hint_create_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_video_hint_create_side_data-Lav_video_hint_create_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_video_hint_create_side_data-Lav_video_hint_create_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_video_hint_create_side_data() {
	__asm__(".symbol_resolver _av_video_hint_create_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_video_hint_create_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_video_hint_create_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vk_frame_alloc = { 0, "av_vk_frame_alloc" };
extern void __elf_lazy_av_vk_frame_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_vk_frame_alloc\n___elf_lazy_av_vk_frame_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_vk_frame_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_vk_frame_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vk_frame_alloc = { 0, "av_vk_frame_alloc" };
__asm__(".text\n.align 2\n.globl _av_vk_frame_alloc\n_av_vk_frame_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_vk_frame_alloc$pb\nLav_vk_frame_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_vk_frame_alloc-Lav_vk_frame_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_vk_frame_alloc-Lav_vk_frame_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_vk_frame_alloc() {
	__asm__(".symbol_resolver _av_vk_frame_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_vk_frame_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_vk_frame_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vk_get_optional_device_extensions = { 0, "av_vk_get_optional_device_extensions" };
extern void __elf_lazy_av_vk_get_optional_device_extensions(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_vk_get_optional_device_extensions\n___elf_lazy_av_vk_get_optional_device_extensions:\n\tadrp x16, ___elf_lazy_symbol_av_vk_get_optional_device_extensions@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_vk_get_optional_device_extensions@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vk_get_optional_device_extensions = { 0, "av_vk_get_optional_device_extensions" };
__asm__(".text\n.align 2\n.globl _av_vk_get_optional_device_extensions\n_av_vk_get_optional_device_extensions:\n\tmflr r0\n\tbcl 20, 31, Lav_vk_get_optional_device_extensions$pb\nLav_vk_get_optional_device_extensions$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_vk_get_optional_device_extensions-Lav_vk_get_optional_device_extensions$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_vk_get_optional_device_extensions-Lav_vk_get_optional_device_extensions$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_vk_get_optional_device_extensions() {
	__asm__(".symbol_resolver _av_vk_get_optional_device_extensions");
#if defined(__arm64__)
	return __elf_lazy_av_vk_get_optional_device_extensions;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_vk_get_optional_device_extensions");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vk_get_optional_instance_extensions = { 0, "av_vk_get_optional_instance_extensions" };
extern void __elf_lazy_av_vk_get_optional_instance_extensions(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_vk_get_optional_instance_extensions\n___elf_lazy_av_vk_get_optional_instance_extensions:\n\tadrp x16, ___elf_lazy_symbol_av_vk_get_optional_instance_extensions@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_vk_get_optional_instance_extensions@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vk_get_optional_instance_extensions = { 0, "av_vk_get_optional_instance_extensions" };
__asm__(".text\n.align 2\n.globl _av_vk_get_optional_instance_extensions\n_av_vk_get_optional_instance_extensions:\n\tmflr r0\n\tbcl 20, 31, Lav_vk_get_optional_instance_extensions$pb\nLav_vk_get_optional_instance_extensions$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_vk_get_optional_instance_extensions-Lav_vk_get_optional_instance_extensions$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_vk_get_optional_instance_extensions-Lav_vk_get_optional_instance_extensions$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_vk_get_optional_instance_extensions() {
	__asm__(".symbol_resolver _av_vk_get_optional_instance_extensions");
#if defined(__arm64__)
	return __elf_lazy_av_vk_get_optional_instance_extensions;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_vk_get_optional_instance_extensions");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vkfmt_from_pixfmt = { 0, "av_vkfmt_from_pixfmt" };
extern void __elf_lazy_av_vkfmt_from_pixfmt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_vkfmt_from_pixfmt\n___elf_lazy_av_vkfmt_from_pixfmt:\n\tadrp x16, ___elf_lazy_symbol_av_vkfmt_from_pixfmt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_vkfmt_from_pixfmt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vkfmt_from_pixfmt = { 0, "av_vkfmt_from_pixfmt" };
__asm__(".text\n.align 2\n.globl _av_vkfmt_from_pixfmt\n_av_vkfmt_from_pixfmt:\n\tmflr r0\n\tbcl 20, 31, Lav_vkfmt_from_pixfmt$pb\nLav_vkfmt_from_pixfmt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_vkfmt_from_pixfmt-Lav_vkfmt_from_pixfmt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_vkfmt_from_pixfmt-Lav_vkfmt_from_pixfmt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_vkfmt_from_pixfmt() {
	__asm__(".symbol_resolver _av_vkfmt_from_pixfmt");
#if defined(__arm64__)
	return __elf_lazy_av_vkfmt_from_pixfmt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_vkfmt_from_pixfmt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vlog = { 0, "av_vlog" };
extern void __elf_lazy_av_vlog(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_vlog\n___elf_lazy_av_vlog:\n\tadrp x16, ___elf_lazy_symbol_av_vlog@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_vlog@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vlog = { 0, "av_vlog" };
__asm__(".text\n.align 2\n.globl _av_vlog\n_av_vlog:\n\tmflr r0\n\tbcl 20, 31, Lav_vlog$pb\nLav_vlog$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_vlog-Lav_vlog$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_vlog-Lav_vlog$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_vlog() {
	__asm__(".symbol_resolver _av_vlog");
#if defined(__arm64__)
	return __elf_lazy_av_vlog;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_vlog");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_write_image_line = { 0, "av_write_image_line" };
extern void __elf_lazy_av_write_image_line(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_write_image_line\n___elf_lazy_av_write_image_line:\n\tadrp x16, ___elf_lazy_symbol_av_write_image_line@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_write_image_line@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_write_image_line = { 0, "av_write_image_line" };
__asm__(".text\n.align 2\n.globl _av_write_image_line\n_av_write_image_line:\n\tmflr r0\n\tbcl 20, 31, Lav_write_image_line$pb\nLav_write_image_line$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_write_image_line-Lav_write_image_line$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_write_image_line-Lav_write_image_line$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_write_image_line() {
	__asm__(".symbol_resolver _av_write_image_line");
#if defined(__arm64__)
	return __elf_lazy_av_write_image_line;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_write_image_line");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_write_image_line2 = { 0, "av_write_image_line2" };
extern void __elf_lazy_av_write_image_line2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_write_image_line2\n___elf_lazy_av_write_image_line2:\n\tadrp x16, ___elf_lazy_symbol_av_write_image_line2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_write_image_line2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_write_image_line2 = { 0, "av_write_image_line2" };
__asm__(".text\n.align 2\n.globl _av_write_image_line2\n_av_write_image_line2:\n\tmflr r0\n\tbcl 20, 31, Lav_write_image_line2$pb\nLav_write_image_line2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_write_image_line2-Lav_write_image_line2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_write_image_line2-Lav_write_image_line2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_write_image_line2() {
	__asm__(".symbol_resolver _av_write_image_line2");
#if defined(__arm64__)
	return __elf_lazy_av_write_image_line2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_write_image_line2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_xtea_alloc = { 0, "av_xtea_alloc" };
extern void __elf_lazy_av_xtea_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_xtea_alloc\n___elf_lazy_av_xtea_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_xtea_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_xtea_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_xtea_alloc = { 0, "av_xtea_alloc" };
__asm__(".text\n.align 2\n.globl _av_xtea_alloc\n_av_xtea_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_xtea_alloc$pb\nLav_xtea_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_xtea_alloc-Lav_xtea_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_xtea_alloc-Lav_xtea_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_xtea_alloc() {
	__asm__(".symbol_resolver _av_xtea_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_xtea_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_xtea_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_xtea_crypt = { 0, "av_xtea_crypt" };
extern void __elf_lazy_av_xtea_crypt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_xtea_crypt\n___elf_lazy_av_xtea_crypt:\n\tadrp x16, ___elf_lazy_symbol_av_xtea_crypt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_xtea_crypt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_xtea_crypt = { 0, "av_xtea_crypt" };
__asm__(".text\n.align 2\n.globl _av_xtea_crypt\n_av_xtea_crypt:\n\tmflr r0\n\tbcl 20, 31, Lav_xtea_crypt$pb\nLav_xtea_crypt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_xtea_crypt-Lav_xtea_crypt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_xtea_crypt-Lav_xtea_crypt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_xtea_crypt() {
	__asm__(".symbol_resolver _av_xtea_crypt");
#if defined(__arm64__)
	return __elf_lazy_av_xtea_crypt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_xtea_crypt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_xtea_init = { 0, "av_xtea_init" };
extern void __elf_lazy_av_xtea_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_xtea_init\n___elf_lazy_av_xtea_init:\n\tadrp x16, ___elf_lazy_symbol_av_xtea_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_xtea_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_xtea_init = { 0, "av_xtea_init" };
__asm__(".text\n.align 2\n.globl _av_xtea_init\n_av_xtea_init:\n\tmflr r0\n\tbcl 20, 31, Lav_xtea_init$pb\nLav_xtea_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_xtea_init-Lav_xtea_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_xtea_init-Lav_xtea_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_xtea_init() {
	__asm__(".symbol_resolver _av_xtea_init");
#if defined(__arm64__)
	return __elf_lazy_av_xtea_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_xtea_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_xtea_le_crypt = { 0, "av_xtea_le_crypt" };
extern void __elf_lazy_av_xtea_le_crypt(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_xtea_le_crypt\n___elf_lazy_av_xtea_le_crypt:\n\tadrp x16, ___elf_lazy_symbol_av_xtea_le_crypt@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_xtea_le_crypt@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_xtea_le_crypt = { 0, "av_xtea_le_crypt" };
__asm__(".text\n.align 2\n.globl _av_xtea_le_crypt\n_av_xtea_le_crypt:\n\tmflr r0\n\tbcl 20, 31, Lav_xtea_le_crypt$pb\nLav_xtea_le_crypt$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_xtea_le_crypt-Lav_xtea_le_crypt$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_xtea_le_crypt-Lav_xtea_le_crypt$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_xtea_le_crypt() {
	__asm__(".symbol_resolver _av_xtea_le_crypt");
#if defined(__arm64__)
	return __elf_lazy_av_xtea_le_crypt;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_xtea_le_crypt");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_xtea_le_init = { 0, "av_xtea_le_init" };
extern void __elf_lazy_av_xtea_le_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_xtea_le_init\n___elf_lazy_av_xtea_le_init:\n\tadrp x16, ___elf_lazy_symbol_av_xtea_le_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_xtea_le_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_xtea_le_init = { 0, "av_xtea_le_init" };
__asm__(".text\n.align 2\n.globl _av_xtea_le_init\n_av_xtea_le_init:\n\tmflr r0\n\tbcl 20, 31, Lav_xtea_le_init$pb\nLav_xtea_le_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_xtea_le_init-Lav_xtea_le_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_xtea_le_init-Lav_xtea_le_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_xtea_le_init() {
	__asm__(".symbol_resolver _av_xtea_le_init");
#if defined(__arm64__)
	return __elf_lazy_av_xtea_le_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_xtea_le_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_alloc_fixed_dsp = { 0, "avpriv_alloc_fixed_dsp" };
extern void __elf_lazy_avpriv_alloc_fixed_dsp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_alloc_fixed_dsp\n___elf_lazy_avpriv_alloc_fixed_dsp:\n\tadrp x16, ___elf_lazy_symbol_avpriv_alloc_fixed_dsp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_alloc_fixed_dsp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_alloc_fixed_dsp = { 0, "avpriv_alloc_fixed_dsp" };
__asm__(".text\n.align 2\n.globl _avpriv_alloc_fixed_dsp\n_avpriv_alloc_fixed_dsp:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_alloc_fixed_dsp$pb\nLavpriv_alloc_fixed_dsp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_alloc_fixed_dsp-Lavpriv_alloc_fixed_dsp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_alloc_fixed_dsp-Lavpriv_alloc_fixed_dsp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_alloc_fixed_dsp() {
	__asm__(".symbol_resolver _avpriv_alloc_fixed_dsp");
#if defined(__arm64__)
	return __elf_lazy_avpriv_alloc_fixed_dsp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_alloc_fixed_dsp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_cga_font_get = { 0, "avpriv_cga_font_get" };
extern void __elf_lazy_avpriv_cga_font_get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_cga_font_get\n___elf_lazy_avpriv_cga_font_get:\n\tadrp x16, ___elf_lazy_symbol_avpriv_cga_font_get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_cga_font_get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_cga_font_get = { 0, "avpriv_cga_font_get" };
__asm__(".text\n.align 2\n.globl _avpriv_cga_font_get\n_avpriv_cga_font_get:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_cga_font_get$pb\nLavpriv_cga_font_get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_cga_font_get-Lavpriv_cga_font_get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_cga_font_get-Lavpriv_cga_font_get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_cga_font_get() {
	__asm__(".symbol_resolver _avpriv_cga_font_get");
#if defined(__arm64__)
	return __elf_lazy_avpriv_cga_font_get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_cga_font_get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_float_dsp_alloc = { 0, "avpriv_float_dsp_alloc" };
extern void __elf_lazy_avpriv_float_dsp_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_float_dsp_alloc\n___elf_lazy_avpriv_float_dsp_alloc:\n\tadrp x16, ___elf_lazy_symbol_avpriv_float_dsp_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_float_dsp_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_float_dsp_alloc = { 0, "avpriv_float_dsp_alloc" };
__asm__(".text\n.align 2\n.globl _avpriv_float_dsp_alloc\n_avpriv_float_dsp_alloc:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_float_dsp_alloc$pb\nLavpriv_float_dsp_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_float_dsp_alloc-Lavpriv_float_dsp_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_float_dsp_alloc-Lavpriv_float_dsp_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_float_dsp_alloc() {
	__asm__(".symbol_resolver _avpriv_float_dsp_alloc");
#if defined(__arm64__)
	return __elf_lazy_avpriv_float_dsp_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_float_dsp_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_fopen_utf8 = { 0, "avpriv_fopen_utf8" };
extern void __elf_lazy_avpriv_fopen_utf8(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_fopen_utf8\n___elf_lazy_avpriv_fopen_utf8:\n\tadrp x16, ___elf_lazy_symbol_avpriv_fopen_utf8@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_fopen_utf8@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_fopen_utf8 = { 0, "avpriv_fopen_utf8" };
__asm__(".text\n.align 2\n.globl _avpriv_fopen_utf8\n_avpriv_fopen_utf8:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_fopen_utf8$pb\nLavpriv_fopen_utf8$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_fopen_utf8-Lavpriv_fopen_utf8$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_fopen_utf8-Lavpriv_fopen_utf8$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_fopen_utf8() {
	__asm__(".symbol_resolver _avpriv_fopen_utf8");
#if defined(__arm64__)
	return __elf_lazy_avpriv_fopen_utf8;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_fopen_utf8");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_init_lls = { 0, "avpriv_init_lls" };
extern void __elf_lazy_avpriv_init_lls(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_init_lls\n___elf_lazy_avpriv_init_lls:\n\tadrp x16, ___elf_lazy_symbol_avpriv_init_lls@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_init_lls@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_init_lls = { 0, "avpriv_init_lls" };
__asm__(".text\n.align 2\n.globl _avpriv_init_lls\n_avpriv_init_lls:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_init_lls$pb\nLavpriv_init_lls$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_init_lls-Lavpriv_init_lls$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_init_lls-Lavpriv_init_lls$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_init_lls() {
	__asm__(".symbol_resolver _avpriv_init_lls");
#if defined(__arm64__)
	return __elf_lazy_avpriv_init_lls;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_init_lls");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_open = { 0, "avpriv_open" };
extern void __elf_lazy_avpriv_open(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_open\n___elf_lazy_avpriv_open:\n\tadrp x16, ___elf_lazy_symbol_avpriv_open@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_open@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_open = { 0, "avpriv_open" };
__asm__(".text\n.align 2\n.globl _avpriv_open\n_avpriv_open:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_open$pb\nLavpriv_open$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_open-Lavpriv_open$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_open-Lavpriv_open$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_open() {
	__asm__(".symbol_resolver _avpriv_open");
#if defined(__arm64__)
	return __elf_lazy_avpriv_open;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_open");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_report_missing_feature = { 0, "avpriv_report_missing_feature" };
extern void __elf_lazy_avpriv_report_missing_feature(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_report_missing_feature\n___elf_lazy_avpriv_report_missing_feature:\n\tadrp x16, ___elf_lazy_symbol_avpriv_report_missing_feature@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_report_missing_feature@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_report_missing_feature = { 0, "avpriv_report_missing_feature" };
__asm__(".text\n.align 2\n.globl _avpriv_report_missing_feature\n_avpriv_report_missing_feature:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_report_missing_feature$pb\nLavpriv_report_missing_feature$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_report_missing_feature-Lavpriv_report_missing_feature$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_report_missing_feature-Lavpriv_report_missing_feature$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_report_missing_feature() {
	__asm__(".symbol_resolver _avpriv_report_missing_feature");
#if defined(__arm64__)
	return __elf_lazy_avpriv_report_missing_feature;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_report_missing_feature");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_request_sample = { 0, "avpriv_request_sample" };
extern void __elf_lazy_avpriv_request_sample(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_request_sample\n___elf_lazy_avpriv_request_sample:\n\tadrp x16, ___elf_lazy_symbol_avpriv_request_sample@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_request_sample@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_request_sample = { 0, "avpriv_request_sample" };
__asm__(".text\n.align 2\n.globl _avpriv_request_sample\n_avpriv_request_sample:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_request_sample$pb\nLavpriv_request_sample$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_request_sample-Lavpriv_request_sample$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_request_sample-Lavpriv_request_sample$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_request_sample() {
	__asm__(".symbol_resolver _avpriv_request_sample");
#if defined(__arm64__)
	return __elf_lazy_avpriv_request_sample;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_request_sample");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_set_systematic_pal2 = { 0, "avpriv_set_systematic_pal2" };
extern void __elf_lazy_avpriv_set_systematic_pal2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_set_systematic_pal2\n___elf_lazy_avpriv_set_systematic_pal2:\n\tadrp x16, ___elf_lazy_symbol_avpriv_set_systematic_pal2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_set_systematic_pal2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_set_systematic_pal2 = { 0, "avpriv_set_systematic_pal2" };
__asm__(".text\n.align 2\n.globl _avpriv_set_systematic_pal2\n_avpriv_set_systematic_pal2:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_set_systematic_pal2$pb\nLavpriv_set_systematic_pal2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_set_systematic_pal2-Lavpriv_set_systematic_pal2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_set_systematic_pal2-Lavpriv_set_systematic_pal2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_set_systematic_pal2() {
	__asm__(".symbol_resolver _avpriv_set_systematic_pal2");
#if defined(__arm64__)
	return __elf_lazy_avpriv_set_systematic_pal2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_set_systematic_pal2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_slicethread_create = { 0, "avpriv_slicethread_create" };
extern void __elf_lazy_avpriv_slicethread_create(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_slicethread_create\n___elf_lazy_avpriv_slicethread_create:\n\tadrp x16, ___elf_lazy_symbol_avpriv_slicethread_create@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_slicethread_create@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_slicethread_create = { 0, "avpriv_slicethread_create" };
__asm__(".text\n.align 2\n.globl _avpriv_slicethread_create\n_avpriv_slicethread_create:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_slicethread_create$pb\nLavpriv_slicethread_create$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_slicethread_create-Lavpriv_slicethread_create$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_slicethread_create-Lavpriv_slicethread_create$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_slicethread_create() {
	__asm__(".symbol_resolver _avpriv_slicethread_create");
#if defined(__arm64__)
	return __elf_lazy_avpriv_slicethread_create;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_slicethread_create");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_slicethread_execute = { 0, "avpriv_slicethread_execute" };
extern void __elf_lazy_avpriv_slicethread_execute(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_slicethread_execute\n___elf_lazy_avpriv_slicethread_execute:\n\tadrp x16, ___elf_lazy_symbol_avpriv_slicethread_execute@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_slicethread_execute@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_slicethread_execute = { 0, "avpriv_slicethread_execute" };
__asm__(".text\n.align 2\n.globl _avpriv_slicethread_execute\n_avpriv_slicethread_execute:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_slicethread_execute$pb\nLavpriv_slicethread_execute$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_slicethread_execute-Lavpriv_slicethread_execute$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_slicethread_execute-Lavpriv_slicethread_execute$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_slicethread_execute() {
	__asm__(".symbol_resolver _avpriv_slicethread_execute");
#if defined(__arm64__)
	return __elf_lazy_avpriv_slicethread_execute;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_slicethread_execute");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_slicethread_free = { 0, "avpriv_slicethread_free" };
extern void __elf_lazy_avpriv_slicethread_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_slicethread_free\n___elf_lazy_avpriv_slicethread_free:\n\tadrp x16, ___elf_lazy_symbol_avpriv_slicethread_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_slicethread_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_slicethread_free = { 0, "avpriv_slicethread_free" };
__asm__(".text\n.align 2\n.globl _avpriv_slicethread_free\n_avpriv_slicethread_free:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_slicethread_free$pb\nLavpriv_slicethread_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_slicethread_free-Lavpriv_slicethread_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_slicethread_free-Lavpriv_slicethread_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_slicethread_free() {
	__asm__(".symbol_resolver _avpriv_slicethread_free");
#if defined(__arm64__)
	return __elf_lazy_avpriv_slicethread_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_slicethread_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_solve_lls = { 0, "avpriv_solve_lls" };
extern void __elf_lazy_avpriv_solve_lls(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_solve_lls\n___elf_lazy_avpriv_solve_lls:\n\tadrp x16, ___elf_lazy_symbol_avpriv_solve_lls@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_solve_lls@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_solve_lls = { 0, "avpriv_solve_lls" };
__asm__(".text\n.align 2\n.globl _avpriv_solve_lls\n_avpriv_solve_lls:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_solve_lls$pb\nLavpriv_solve_lls$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_solve_lls-Lavpriv_solve_lls$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_solve_lls-Lavpriv_solve_lls$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_solve_lls() {
	__asm__(".symbol_resolver _avpriv_solve_lls");
#if defined(__arm64__)
	return __elf_lazy_avpriv_solve_lls;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_solve_lls");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_tempfile = { 0, "avpriv_tempfile" };
extern void __elf_lazy_avpriv_tempfile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_tempfile\n___elf_lazy_avpriv_tempfile:\n\tadrp x16, ___elf_lazy_symbol_avpriv_tempfile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_tempfile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_tempfile = { 0, "avpriv_tempfile" };
__asm__(".text\n.align 2\n.globl _avpriv_tempfile\n_avpriv_tempfile:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_tempfile$pb\nLavpriv_tempfile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_tempfile-Lavpriv_tempfile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_tempfile-Lavpriv_tempfile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_tempfile() {
	__asm__(".symbol_resolver _avpriv_tempfile");
#if defined(__arm64__)
	return __elf_lazy_avpriv_tempfile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_tempfile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_vga16_font_get = { 0, "avpriv_vga16_font_get" };
extern void __elf_lazy_avpriv_vga16_font_get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_vga16_font_get\n___elf_lazy_avpriv_vga16_font_get:\n\tadrp x16, ___elf_lazy_symbol_avpriv_vga16_font_get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_vga16_font_get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_vga16_font_get = { 0, "avpriv_vga16_font_get" };
__asm__(".text\n.align 2\n.globl _avpriv_vga16_font_get\n_avpriv_vga16_font_get:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_vga16_font_get$pb\nLavpriv_vga16_font_get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_vga16_font_get-Lavpriv_vga16_font_get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_vga16_font_get-Lavpriv_vga16_font_get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_vga16_font_get() {
	__asm__(".symbol_resolver _avpriv_vga16_font_get");
#if defined(__arm64__)
	return __elf_lazy_avpriv_vga16_font_get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_vga16_font_get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avutil_configuration = { 0, "avutil_configuration" };
extern void __elf_lazy_avutil_configuration(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avutil_configuration\n___elf_lazy_avutil_configuration:\n\tadrp x16, ___elf_lazy_symbol_avutil_configuration@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avutil_configuration@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avutil_configuration = { 0, "avutil_configuration" };
__asm__(".text\n.align 2\n.globl _avutil_configuration\n_avutil_configuration:\n\tmflr r0\n\tbcl 20, 31, Lavutil_configuration$pb\nLavutil_configuration$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avutil_configuration-Lavutil_configuration$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avutil_configuration-Lavutil_configuration$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avutil_configuration() {
	__asm__(".symbol_resolver _avutil_configuration");
#if defined(__arm64__)
	return __elf_lazy_avutil_configuration;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avutil_configuration");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avutil_license = { 0, "avutil_license" };
extern void __elf_lazy_avutil_license(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avutil_license\n___elf_lazy_avutil_license:\n\tadrp x16, ___elf_lazy_symbol_avutil_license@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avutil_license@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avutil_license = { 0, "avutil_license" };
__asm__(".text\n.align 2\n.globl _avutil_license\n_avutil_license:\n\tmflr r0\n\tbcl 20, 31, Lavutil_license$pb\nLavutil_license$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avutil_license-Lavutil_license$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avutil_license-Lavutil_license$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avutil_license() {
	__asm__(".symbol_resolver _avutil_license");
#if defined(__arm64__)
	return __elf_lazy_avutil_license;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avutil_license");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avutil_version = { 0, "avutil_version" };
extern void __elf_lazy_avutil_version(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avutil_version\n___elf_lazy_avutil_version:\n\tadrp x16, ___elf_lazy_symbol_avutil_version@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avutil_version@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avutil_version = { 0, "avutil_version" };
__asm__(".text\n.align 2\n.globl _avutil_version\n_avutil_version:\n\tmflr r0\n\tbcl 20, 31, Lavutil_version$pb\nLavutil_version$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avutil_version-Lavutil_version$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avutil_version-Lavutil_version$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avutil_version() {
	__asm__(".symbol_resolver _avutil_version");
#if defined(__arm64__)
	return __elf_lazy_avutil_version;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avutil_version");
}
#endif

asm(".section __TEXT,__elfname\n.private_extern ___elfname\n___elfname: .asciz \"libavutil.so.60\"");
void* __elf_get_av_aes_size(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_aes_size");
}

void* __elf_get_av_camellia_size(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_camellia_size");
}

void* __elf_get_av_cast5_size(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_cast5_size");
}

void* __elf_get_av_md5_size(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_md5_size");
}

void* __elf_get_av_ripemd_size(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_ripemd_size");
}

void* __elf_get_av_sha512_size(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_sha512_size");
}

void* __elf_get_av_sha_size(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_sha_size");
}

void* __elf_get_av_tea_size(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_tea_size");
}

void* __elf_get_av_tree_node_size(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_tree_node_size");
}

void* __elf_get_av_twofish_size(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_twofish_size");
}

void* __elf_get_av_util_ffversion(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_util_ffversion");
}

void* __elf_get_avpriv_cga_font(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_cga_font");
}

void* __elf_get_avpriv_vga16_font(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_vga16_font");
}

