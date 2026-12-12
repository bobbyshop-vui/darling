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

__attribute__((visibility("default"))) int darling_swresample_available(void) {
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
struct lazy_symbol __elf_lazy_symbol_swr_alloc = { 0, "swr_alloc" };
extern void __elf_lazy_swr_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_alloc\n___elf_lazy_swr_alloc:\n\tadrp x16, ___elf_lazy_symbol_swr_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_alloc = { 0, "swr_alloc" };
__asm__(".text\n.align 2\n.globl _swr_alloc\n_swr_alloc:\n\tmflr r0\n\tbcl 20, 31, Lswr_alloc$pb\nLswr_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_alloc-Lswr_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_alloc-Lswr_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_alloc() {
	__asm__(".symbol_resolver _swr_alloc");
#if defined(__arm64__)
	return __elf_lazy_swr_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_alloc_set_opts2 = { 0, "swr_alloc_set_opts2" };
extern void __elf_lazy_swr_alloc_set_opts2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_alloc_set_opts2\n___elf_lazy_swr_alloc_set_opts2:\n\tadrp x16, ___elf_lazy_symbol_swr_alloc_set_opts2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_alloc_set_opts2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_alloc_set_opts2 = { 0, "swr_alloc_set_opts2" };
__asm__(".text\n.align 2\n.globl _swr_alloc_set_opts2\n_swr_alloc_set_opts2:\n\tmflr r0\n\tbcl 20, 31, Lswr_alloc_set_opts2$pb\nLswr_alloc_set_opts2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_alloc_set_opts2-Lswr_alloc_set_opts2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_alloc_set_opts2-Lswr_alloc_set_opts2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_alloc_set_opts2() {
	__asm__(".symbol_resolver _swr_alloc_set_opts2");
#if defined(__arm64__)
	return __elf_lazy_swr_alloc_set_opts2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_alloc_set_opts2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_build_matrix2 = { 0, "swr_build_matrix2" };
extern void __elf_lazy_swr_build_matrix2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_build_matrix2\n___elf_lazy_swr_build_matrix2:\n\tadrp x16, ___elf_lazy_symbol_swr_build_matrix2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_build_matrix2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_build_matrix2 = { 0, "swr_build_matrix2" };
__asm__(".text\n.align 2\n.globl _swr_build_matrix2\n_swr_build_matrix2:\n\tmflr r0\n\tbcl 20, 31, Lswr_build_matrix2$pb\nLswr_build_matrix2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_build_matrix2-Lswr_build_matrix2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_build_matrix2-Lswr_build_matrix2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_build_matrix2() {
	__asm__(".symbol_resolver _swr_build_matrix2");
#if defined(__arm64__)
	return __elf_lazy_swr_build_matrix2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_build_matrix2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_close = { 0, "swr_close" };
extern void __elf_lazy_swr_close(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_close\n___elf_lazy_swr_close:\n\tadrp x16, ___elf_lazy_symbol_swr_close@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_close@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_close = { 0, "swr_close" };
__asm__(".text\n.align 2\n.globl _swr_close\n_swr_close:\n\tmflr r0\n\tbcl 20, 31, Lswr_close$pb\nLswr_close$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_close-Lswr_close$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_close-Lswr_close$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_close() {
	__asm__(".symbol_resolver _swr_close");
#if defined(__arm64__)
	return __elf_lazy_swr_close;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_close");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_config_frame = { 0, "swr_config_frame" };
extern void __elf_lazy_swr_config_frame(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_config_frame\n___elf_lazy_swr_config_frame:\n\tadrp x16, ___elf_lazy_symbol_swr_config_frame@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_config_frame@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_config_frame = { 0, "swr_config_frame" };
__asm__(".text\n.align 2\n.globl _swr_config_frame\n_swr_config_frame:\n\tmflr r0\n\tbcl 20, 31, Lswr_config_frame$pb\nLswr_config_frame$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_config_frame-Lswr_config_frame$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_config_frame-Lswr_config_frame$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_config_frame() {
	__asm__(".symbol_resolver _swr_config_frame");
#if defined(__arm64__)
	return __elf_lazy_swr_config_frame;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_config_frame");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_convert = { 0, "swr_convert" };
extern void __elf_lazy_swr_convert(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_convert\n___elf_lazy_swr_convert:\n\tadrp x16, ___elf_lazy_symbol_swr_convert@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_convert@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_convert = { 0, "swr_convert" };
__asm__(".text\n.align 2\n.globl _swr_convert\n_swr_convert:\n\tmflr r0\n\tbcl 20, 31, Lswr_convert$pb\nLswr_convert$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_convert-Lswr_convert$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_convert-Lswr_convert$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_convert() {
	__asm__(".symbol_resolver _swr_convert");
#if defined(__arm64__)
	return __elf_lazy_swr_convert;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_convert");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_convert_frame = { 0, "swr_convert_frame" };
extern void __elf_lazy_swr_convert_frame(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_convert_frame\n___elf_lazy_swr_convert_frame:\n\tadrp x16, ___elf_lazy_symbol_swr_convert_frame@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_convert_frame@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_convert_frame = { 0, "swr_convert_frame" };
__asm__(".text\n.align 2\n.globl _swr_convert_frame\n_swr_convert_frame:\n\tmflr r0\n\tbcl 20, 31, Lswr_convert_frame$pb\nLswr_convert_frame$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_convert_frame-Lswr_convert_frame$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_convert_frame-Lswr_convert_frame$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_convert_frame() {
	__asm__(".symbol_resolver _swr_convert_frame");
#if defined(__arm64__)
	return __elf_lazy_swr_convert_frame;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_convert_frame");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_drop_output = { 0, "swr_drop_output" };
extern void __elf_lazy_swr_drop_output(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_drop_output\n___elf_lazy_swr_drop_output:\n\tadrp x16, ___elf_lazy_symbol_swr_drop_output@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_drop_output@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_drop_output = { 0, "swr_drop_output" };
__asm__(".text\n.align 2\n.globl _swr_drop_output\n_swr_drop_output:\n\tmflr r0\n\tbcl 20, 31, Lswr_drop_output$pb\nLswr_drop_output$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_drop_output-Lswr_drop_output$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_drop_output-Lswr_drop_output$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_drop_output() {
	__asm__(".symbol_resolver _swr_drop_output");
#if defined(__arm64__)
	return __elf_lazy_swr_drop_output;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_drop_output");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_free = { 0, "swr_free" };
extern void __elf_lazy_swr_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_free\n___elf_lazy_swr_free:\n\tadrp x16, ___elf_lazy_symbol_swr_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_free = { 0, "swr_free" };
__asm__(".text\n.align 2\n.globl _swr_free\n_swr_free:\n\tmflr r0\n\tbcl 20, 31, Lswr_free$pb\nLswr_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_free-Lswr_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_free-Lswr_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_free() {
	__asm__(".symbol_resolver _swr_free");
#if defined(__arm64__)
	return __elf_lazy_swr_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_get_class = { 0, "swr_get_class" };
extern void __elf_lazy_swr_get_class(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_get_class\n___elf_lazy_swr_get_class:\n\tadrp x16, ___elf_lazy_symbol_swr_get_class@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_get_class@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_get_class = { 0, "swr_get_class" };
__asm__(".text\n.align 2\n.globl _swr_get_class\n_swr_get_class:\n\tmflr r0\n\tbcl 20, 31, Lswr_get_class$pb\nLswr_get_class$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_get_class-Lswr_get_class$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_get_class-Lswr_get_class$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_get_class() {
	__asm__(".symbol_resolver _swr_get_class");
#if defined(__arm64__)
	return __elf_lazy_swr_get_class;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_get_class");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_get_delay = { 0, "swr_get_delay" };
extern void __elf_lazy_swr_get_delay(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_get_delay\n___elf_lazy_swr_get_delay:\n\tadrp x16, ___elf_lazy_symbol_swr_get_delay@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_get_delay@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_get_delay = { 0, "swr_get_delay" };
__asm__(".text\n.align 2\n.globl _swr_get_delay\n_swr_get_delay:\n\tmflr r0\n\tbcl 20, 31, Lswr_get_delay$pb\nLswr_get_delay$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_get_delay-Lswr_get_delay$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_get_delay-Lswr_get_delay$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_get_delay() {
	__asm__(".symbol_resolver _swr_get_delay");
#if defined(__arm64__)
	return __elf_lazy_swr_get_delay;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_get_delay");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_get_out_samples = { 0, "swr_get_out_samples" };
extern void __elf_lazy_swr_get_out_samples(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_get_out_samples\n___elf_lazy_swr_get_out_samples:\n\tadrp x16, ___elf_lazy_symbol_swr_get_out_samples@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_get_out_samples@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_get_out_samples = { 0, "swr_get_out_samples" };
__asm__(".text\n.align 2\n.globl _swr_get_out_samples\n_swr_get_out_samples:\n\tmflr r0\n\tbcl 20, 31, Lswr_get_out_samples$pb\nLswr_get_out_samples$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_get_out_samples-Lswr_get_out_samples$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_get_out_samples-Lswr_get_out_samples$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_get_out_samples() {
	__asm__(".symbol_resolver _swr_get_out_samples");
#if defined(__arm64__)
	return __elf_lazy_swr_get_out_samples;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_get_out_samples");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_init = { 0, "swr_init" };
extern void __elf_lazy_swr_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_init\n___elf_lazy_swr_init:\n\tadrp x16, ___elf_lazy_symbol_swr_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_init = { 0, "swr_init" };
__asm__(".text\n.align 2\n.globl _swr_init\n_swr_init:\n\tmflr r0\n\tbcl 20, 31, Lswr_init$pb\nLswr_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_init-Lswr_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_init-Lswr_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_init() {
	__asm__(".symbol_resolver _swr_init");
#if defined(__arm64__)
	return __elf_lazy_swr_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_inject_silence = { 0, "swr_inject_silence" };
extern void __elf_lazy_swr_inject_silence(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_inject_silence\n___elf_lazy_swr_inject_silence:\n\tadrp x16, ___elf_lazy_symbol_swr_inject_silence@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_inject_silence@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_inject_silence = { 0, "swr_inject_silence" };
__asm__(".text\n.align 2\n.globl _swr_inject_silence\n_swr_inject_silence:\n\tmflr r0\n\tbcl 20, 31, Lswr_inject_silence$pb\nLswr_inject_silence$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_inject_silence-Lswr_inject_silence$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_inject_silence-Lswr_inject_silence$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_inject_silence() {
	__asm__(".symbol_resolver _swr_inject_silence");
#if defined(__arm64__)
	return __elf_lazy_swr_inject_silence;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_inject_silence");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_is_initialized = { 0, "swr_is_initialized" };
extern void __elf_lazy_swr_is_initialized(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_is_initialized\n___elf_lazy_swr_is_initialized:\n\tadrp x16, ___elf_lazy_symbol_swr_is_initialized@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_is_initialized@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_is_initialized = { 0, "swr_is_initialized" };
__asm__(".text\n.align 2\n.globl _swr_is_initialized\n_swr_is_initialized:\n\tmflr r0\n\tbcl 20, 31, Lswr_is_initialized$pb\nLswr_is_initialized$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_is_initialized-Lswr_is_initialized$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_is_initialized-Lswr_is_initialized$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_is_initialized() {
	__asm__(".symbol_resolver _swr_is_initialized");
#if defined(__arm64__)
	return __elf_lazy_swr_is_initialized;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_is_initialized");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_next_pts = { 0, "swr_next_pts" };
extern void __elf_lazy_swr_next_pts(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_next_pts\n___elf_lazy_swr_next_pts:\n\tadrp x16, ___elf_lazy_symbol_swr_next_pts@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_next_pts@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_next_pts = { 0, "swr_next_pts" };
__asm__(".text\n.align 2\n.globl _swr_next_pts\n_swr_next_pts:\n\tmflr r0\n\tbcl 20, 31, Lswr_next_pts$pb\nLswr_next_pts$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_next_pts-Lswr_next_pts$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_next_pts-Lswr_next_pts$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_next_pts() {
	__asm__(".symbol_resolver _swr_next_pts");
#if defined(__arm64__)
	return __elf_lazy_swr_next_pts;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_next_pts");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_set_channel_mapping = { 0, "swr_set_channel_mapping" };
extern void __elf_lazy_swr_set_channel_mapping(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_set_channel_mapping\n___elf_lazy_swr_set_channel_mapping:\n\tadrp x16, ___elf_lazy_symbol_swr_set_channel_mapping@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_set_channel_mapping@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_set_channel_mapping = { 0, "swr_set_channel_mapping" };
__asm__(".text\n.align 2\n.globl _swr_set_channel_mapping\n_swr_set_channel_mapping:\n\tmflr r0\n\tbcl 20, 31, Lswr_set_channel_mapping$pb\nLswr_set_channel_mapping$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_set_channel_mapping-Lswr_set_channel_mapping$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_set_channel_mapping-Lswr_set_channel_mapping$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_set_channel_mapping() {
	__asm__(".symbol_resolver _swr_set_channel_mapping");
#if defined(__arm64__)
	return __elf_lazy_swr_set_channel_mapping;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_set_channel_mapping");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_set_compensation = { 0, "swr_set_compensation" };
extern void __elf_lazy_swr_set_compensation(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_set_compensation\n___elf_lazy_swr_set_compensation:\n\tadrp x16, ___elf_lazy_symbol_swr_set_compensation@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_set_compensation@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_set_compensation = { 0, "swr_set_compensation" };
__asm__(".text\n.align 2\n.globl _swr_set_compensation\n_swr_set_compensation:\n\tmflr r0\n\tbcl 20, 31, Lswr_set_compensation$pb\nLswr_set_compensation$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_set_compensation-Lswr_set_compensation$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_set_compensation-Lswr_set_compensation$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_set_compensation() {
	__asm__(".symbol_resolver _swr_set_compensation");
#if defined(__arm64__)
	return __elf_lazy_swr_set_compensation;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_set_compensation");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_set_matrix = { 0, "swr_set_matrix" };
extern void __elf_lazy_swr_set_matrix(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swr_set_matrix\n___elf_lazy_swr_set_matrix:\n\tadrp x16, ___elf_lazy_symbol_swr_set_matrix@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swr_set_matrix@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swr_set_matrix = { 0, "swr_set_matrix" };
__asm__(".text\n.align 2\n.globl _swr_set_matrix\n_swr_set_matrix:\n\tmflr r0\n\tbcl 20, 31, Lswr_set_matrix$pb\nLswr_set_matrix$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swr_set_matrix-Lswr_set_matrix$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swr_set_matrix-Lswr_set_matrix$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swr_set_matrix() {
	__asm__(".symbol_resolver _swr_set_matrix");
#if defined(__arm64__)
	return __elf_lazy_swr_set_matrix;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_set_matrix");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swresample_configuration = { 0, "swresample_configuration" };
extern void __elf_lazy_swresample_configuration(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swresample_configuration\n___elf_lazy_swresample_configuration:\n\tadrp x16, ___elf_lazy_symbol_swresample_configuration@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swresample_configuration@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swresample_configuration = { 0, "swresample_configuration" };
__asm__(".text\n.align 2\n.globl _swresample_configuration\n_swresample_configuration:\n\tmflr r0\n\tbcl 20, 31, Lswresample_configuration$pb\nLswresample_configuration$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swresample_configuration-Lswresample_configuration$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swresample_configuration-Lswresample_configuration$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swresample_configuration() {
	__asm__(".symbol_resolver _swresample_configuration");
#if defined(__arm64__)
	return __elf_lazy_swresample_configuration;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swresample_configuration");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swresample_license = { 0, "swresample_license" };
extern void __elf_lazy_swresample_license(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swresample_license\n___elf_lazy_swresample_license:\n\tadrp x16, ___elf_lazy_symbol_swresample_license@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swresample_license@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swresample_license = { 0, "swresample_license" };
__asm__(".text\n.align 2\n.globl _swresample_license\n_swresample_license:\n\tmflr r0\n\tbcl 20, 31, Lswresample_license$pb\nLswresample_license$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swresample_license-Lswresample_license$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swresample_license-Lswresample_license$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swresample_license() {
	__asm__(".symbol_resolver _swresample_license");
#if defined(__arm64__)
	return __elf_lazy_swresample_license;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swresample_license");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swresample_version = { 0, "swresample_version" };
extern void __elf_lazy_swresample_version(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_swresample_version\n___elf_lazy_swresample_version:\n\tadrp x16, ___elf_lazy_symbol_swresample_version@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_swresample_version@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_swresample_version = { 0, "swresample_version" };
__asm__(".text\n.align 2\n.globl _swresample_version\n_swresample_version:\n\tmflr r0\n\tbcl 20, 31, Lswresample_version$pb\nLswresample_version$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_swresample_version-Lswresample_version$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_swresample_version-Lswresample_version$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* swresample_version() {
	__asm__(".symbol_resolver _swresample_version");
#if defined(__arm64__)
	return __elf_lazy_swresample_version;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swresample_version");
}
#endif

asm(".section __TEXT,__elfname\n.private_extern ___elfname\n___elfname: .asciz \"libswresample.so.6\"");
void* __elf_get_swr_ffversion(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "swr_ffversion");
}

