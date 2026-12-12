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
struct lazy_symbol __elf_lazy_symbol_j12copy_sample_rows = { 0, "j12copy_sample_rows" };
extern void __elf_lazy_j12copy_sample_rows(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12copy_sample_rows\n___elf_lazy_j12copy_sample_rows:\n\tadrp x16, ___elf_lazy_symbol_j12copy_sample_rows@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12copy_sample_rows@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12copy_sample_rows = { 0, "j12copy_sample_rows" };
__asm__(".text\n.align 2\n.globl _j12copy_sample_rows\n_j12copy_sample_rows:\n\tmflr r0\n\tbcl 20, 31, Lj12copy_sample_rows$pb\nLj12copy_sample_rows$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12copy_sample_rows-Lj12copy_sample_rows$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12copy_sample_rows-Lj12copy_sample_rows$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12copy_sample_rows() {
	__asm__(".symbol_resolver _j12copy_sample_rows");
#if defined(__arm64__)
	return __elf_lazy_j12copy_sample_rows;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12copy_sample_rows");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_1pass_quantizer = { 0, "j12init_1pass_quantizer" };
extern void __elf_lazy_j12init_1pass_quantizer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_1pass_quantizer\n___elf_lazy_j12init_1pass_quantizer:\n\tadrp x16, ___elf_lazy_symbol_j12init_1pass_quantizer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_1pass_quantizer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_1pass_quantizer = { 0, "j12init_1pass_quantizer" };
__asm__(".text\n.align 2\n.globl _j12init_1pass_quantizer\n_j12init_1pass_quantizer:\n\tmflr r0\n\tbcl 20, 31, Lj12init_1pass_quantizer$pb\nLj12init_1pass_quantizer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_1pass_quantizer-Lj12init_1pass_quantizer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_1pass_quantizer-Lj12init_1pass_quantizer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_1pass_quantizer() {
	__asm__(".symbol_resolver _j12init_1pass_quantizer");
#if defined(__arm64__)
	return __elf_lazy_j12init_1pass_quantizer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_1pass_quantizer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_2pass_quantizer = { 0, "j12init_2pass_quantizer" };
extern void __elf_lazy_j12init_2pass_quantizer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_2pass_quantizer\n___elf_lazy_j12init_2pass_quantizer:\n\tadrp x16, ___elf_lazy_symbol_j12init_2pass_quantizer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_2pass_quantizer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_2pass_quantizer = { 0, "j12init_2pass_quantizer" };
__asm__(".text\n.align 2\n.globl _j12init_2pass_quantizer\n_j12init_2pass_quantizer:\n\tmflr r0\n\tbcl 20, 31, Lj12init_2pass_quantizer$pb\nLj12init_2pass_quantizer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_2pass_quantizer-Lj12init_2pass_quantizer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_2pass_quantizer-Lj12init_2pass_quantizer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_2pass_quantizer() {
	__asm__(".symbol_resolver _j12init_2pass_quantizer");
#if defined(__arm64__)
	return __elf_lazy_j12init_2pass_quantizer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_2pass_quantizer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_c_coef_controller = { 0, "j12init_c_coef_controller" };
extern void __elf_lazy_j12init_c_coef_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_c_coef_controller\n___elf_lazy_j12init_c_coef_controller:\n\tadrp x16, ___elf_lazy_symbol_j12init_c_coef_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_c_coef_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_c_coef_controller = { 0, "j12init_c_coef_controller" };
__asm__(".text\n.align 2\n.globl _j12init_c_coef_controller\n_j12init_c_coef_controller:\n\tmflr r0\n\tbcl 20, 31, Lj12init_c_coef_controller$pb\nLj12init_c_coef_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_c_coef_controller-Lj12init_c_coef_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_c_coef_controller-Lj12init_c_coef_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_c_coef_controller() {
	__asm__(".symbol_resolver _j12init_c_coef_controller");
#if defined(__arm64__)
	return __elf_lazy_j12init_c_coef_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_c_coef_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_c_diff_controller = { 0, "j12init_c_diff_controller" };
extern void __elf_lazy_j12init_c_diff_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_c_diff_controller\n___elf_lazy_j12init_c_diff_controller:\n\tadrp x16, ___elf_lazy_symbol_j12init_c_diff_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_c_diff_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_c_diff_controller = { 0, "j12init_c_diff_controller" };
__asm__(".text\n.align 2\n.globl _j12init_c_diff_controller\n_j12init_c_diff_controller:\n\tmflr r0\n\tbcl 20, 31, Lj12init_c_diff_controller$pb\nLj12init_c_diff_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_c_diff_controller-Lj12init_c_diff_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_c_diff_controller-Lj12init_c_diff_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_c_diff_controller() {
	__asm__(".symbol_resolver _j12init_c_diff_controller");
#if defined(__arm64__)
	return __elf_lazy_j12init_c_diff_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_c_diff_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_c_main_controller = { 0, "j12init_c_main_controller" };
extern void __elf_lazy_j12init_c_main_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_c_main_controller\n___elf_lazy_j12init_c_main_controller:\n\tadrp x16, ___elf_lazy_symbol_j12init_c_main_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_c_main_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_c_main_controller = { 0, "j12init_c_main_controller" };
__asm__(".text\n.align 2\n.globl _j12init_c_main_controller\n_j12init_c_main_controller:\n\tmflr r0\n\tbcl 20, 31, Lj12init_c_main_controller$pb\nLj12init_c_main_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_c_main_controller-Lj12init_c_main_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_c_main_controller-Lj12init_c_main_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_c_main_controller() {
	__asm__(".symbol_resolver _j12init_c_main_controller");
#if defined(__arm64__)
	return __elf_lazy_j12init_c_main_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_c_main_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_c_prep_controller = { 0, "j12init_c_prep_controller" };
extern void __elf_lazy_j12init_c_prep_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_c_prep_controller\n___elf_lazy_j12init_c_prep_controller:\n\tadrp x16, ___elf_lazy_symbol_j12init_c_prep_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_c_prep_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_c_prep_controller = { 0, "j12init_c_prep_controller" };
__asm__(".text\n.align 2\n.globl _j12init_c_prep_controller\n_j12init_c_prep_controller:\n\tmflr r0\n\tbcl 20, 31, Lj12init_c_prep_controller$pb\nLj12init_c_prep_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_c_prep_controller-Lj12init_c_prep_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_c_prep_controller-Lj12init_c_prep_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_c_prep_controller() {
	__asm__(".symbol_resolver _j12init_c_prep_controller");
#if defined(__arm64__)
	return __elf_lazy_j12init_c_prep_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_c_prep_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_color_converter = { 0, "j12init_color_converter" };
extern void __elf_lazy_j12init_color_converter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_color_converter\n___elf_lazy_j12init_color_converter:\n\tadrp x16, ___elf_lazy_symbol_j12init_color_converter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_color_converter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_color_converter = { 0, "j12init_color_converter" };
__asm__(".text\n.align 2\n.globl _j12init_color_converter\n_j12init_color_converter:\n\tmflr r0\n\tbcl 20, 31, Lj12init_color_converter$pb\nLj12init_color_converter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_color_converter-Lj12init_color_converter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_color_converter-Lj12init_color_converter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_color_converter() {
	__asm__(".symbol_resolver _j12init_color_converter");
#if defined(__arm64__)
	return __elf_lazy_j12init_color_converter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_color_converter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_color_deconverter = { 0, "j12init_color_deconverter" };
extern void __elf_lazy_j12init_color_deconverter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_color_deconverter\n___elf_lazy_j12init_color_deconverter:\n\tadrp x16, ___elf_lazy_symbol_j12init_color_deconverter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_color_deconverter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_color_deconverter = { 0, "j12init_color_deconverter" };
__asm__(".text\n.align 2\n.globl _j12init_color_deconverter\n_j12init_color_deconverter:\n\tmflr r0\n\tbcl 20, 31, Lj12init_color_deconverter$pb\nLj12init_color_deconverter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_color_deconverter-Lj12init_color_deconverter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_color_deconverter-Lj12init_color_deconverter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_color_deconverter() {
	__asm__(".symbol_resolver _j12init_color_deconverter");
#if defined(__arm64__)
	return __elf_lazy_j12init_color_deconverter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_color_deconverter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_d_coef_controller = { 0, "j12init_d_coef_controller" };
extern void __elf_lazy_j12init_d_coef_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_d_coef_controller\n___elf_lazy_j12init_d_coef_controller:\n\tadrp x16, ___elf_lazy_symbol_j12init_d_coef_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_d_coef_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_d_coef_controller = { 0, "j12init_d_coef_controller" };
__asm__(".text\n.align 2\n.globl _j12init_d_coef_controller\n_j12init_d_coef_controller:\n\tmflr r0\n\tbcl 20, 31, Lj12init_d_coef_controller$pb\nLj12init_d_coef_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_d_coef_controller-Lj12init_d_coef_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_d_coef_controller-Lj12init_d_coef_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_d_coef_controller() {
	__asm__(".symbol_resolver _j12init_d_coef_controller");
#if defined(__arm64__)
	return __elf_lazy_j12init_d_coef_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_d_coef_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_d_diff_controller = { 0, "j12init_d_diff_controller" };
extern void __elf_lazy_j12init_d_diff_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_d_diff_controller\n___elf_lazy_j12init_d_diff_controller:\n\tadrp x16, ___elf_lazy_symbol_j12init_d_diff_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_d_diff_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_d_diff_controller = { 0, "j12init_d_diff_controller" };
__asm__(".text\n.align 2\n.globl _j12init_d_diff_controller\n_j12init_d_diff_controller:\n\tmflr r0\n\tbcl 20, 31, Lj12init_d_diff_controller$pb\nLj12init_d_diff_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_d_diff_controller-Lj12init_d_diff_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_d_diff_controller-Lj12init_d_diff_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_d_diff_controller() {
	__asm__(".symbol_resolver _j12init_d_diff_controller");
#if defined(__arm64__)
	return __elf_lazy_j12init_d_diff_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_d_diff_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_d_main_controller = { 0, "j12init_d_main_controller" };
extern void __elf_lazy_j12init_d_main_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_d_main_controller\n___elf_lazy_j12init_d_main_controller:\n\tadrp x16, ___elf_lazy_symbol_j12init_d_main_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_d_main_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_d_main_controller = { 0, "j12init_d_main_controller" };
__asm__(".text\n.align 2\n.globl _j12init_d_main_controller\n_j12init_d_main_controller:\n\tmflr r0\n\tbcl 20, 31, Lj12init_d_main_controller$pb\nLj12init_d_main_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_d_main_controller-Lj12init_d_main_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_d_main_controller-Lj12init_d_main_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_d_main_controller() {
	__asm__(".symbol_resolver _j12init_d_main_controller");
#if defined(__arm64__)
	return __elf_lazy_j12init_d_main_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_d_main_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_d_post_controller = { 0, "j12init_d_post_controller" };
extern void __elf_lazy_j12init_d_post_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_d_post_controller\n___elf_lazy_j12init_d_post_controller:\n\tadrp x16, ___elf_lazy_symbol_j12init_d_post_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_d_post_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_d_post_controller = { 0, "j12init_d_post_controller" };
__asm__(".text\n.align 2\n.globl _j12init_d_post_controller\n_j12init_d_post_controller:\n\tmflr r0\n\tbcl 20, 31, Lj12init_d_post_controller$pb\nLj12init_d_post_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_d_post_controller-Lj12init_d_post_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_d_post_controller-Lj12init_d_post_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_d_post_controller() {
	__asm__(".symbol_resolver _j12init_d_post_controller");
#if defined(__arm64__)
	return __elf_lazy_j12init_d_post_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_d_post_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_downsampler = { 0, "j12init_downsampler" };
extern void __elf_lazy_j12init_downsampler(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_downsampler\n___elf_lazy_j12init_downsampler:\n\tadrp x16, ___elf_lazy_symbol_j12init_downsampler@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_downsampler@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_downsampler = { 0, "j12init_downsampler" };
__asm__(".text\n.align 2\n.globl _j12init_downsampler\n_j12init_downsampler:\n\tmflr r0\n\tbcl 20, 31, Lj12init_downsampler$pb\nLj12init_downsampler$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_downsampler-Lj12init_downsampler$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_downsampler-Lj12init_downsampler$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_downsampler() {
	__asm__(".symbol_resolver _j12init_downsampler");
#if defined(__arm64__)
	return __elf_lazy_j12init_downsampler;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_downsampler");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_forward_dct = { 0, "j12init_forward_dct" };
extern void __elf_lazy_j12init_forward_dct(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_forward_dct\n___elf_lazy_j12init_forward_dct:\n\tadrp x16, ___elf_lazy_symbol_j12init_forward_dct@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_forward_dct@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_forward_dct = { 0, "j12init_forward_dct" };
__asm__(".text\n.align 2\n.globl _j12init_forward_dct\n_j12init_forward_dct:\n\tmflr r0\n\tbcl 20, 31, Lj12init_forward_dct$pb\nLj12init_forward_dct$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_forward_dct-Lj12init_forward_dct$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_forward_dct-Lj12init_forward_dct$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_forward_dct() {
	__asm__(".symbol_resolver _j12init_forward_dct");
#if defined(__arm64__)
	return __elf_lazy_j12init_forward_dct;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_forward_dct");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_inverse_dct = { 0, "j12init_inverse_dct" };
extern void __elf_lazy_j12init_inverse_dct(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_inverse_dct\n___elf_lazy_j12init_inverse_dct:\n\tadrp x16, ___elf_lazy_symbol_j12init_inverse_dct@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_inverse_dct@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_inverse_dct = { 0, "j12init_inverse_dct" };
__asm__(".text\n.align 2\n.globl _j12init_inverse_dct\n_j12init_inverse_dct:\n\tmflr r0\n\tbcl 20, 31, Lj12init_inverse_dct$pb\nLj12init_inverse_dct$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_inverse_dct-Lj12init_inverse_dct$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_inverse_dct-Lj12init_inverse_dct$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_inverse_dct() {
	__asm__(".symbol_resolver _j12init_inverse_dct");
#if defined(__arm64__)
	return __elf_lazy_j12init_inverse_dct;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_inverse_dct");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_lossless_compressor = { 0, "j12init_lossless_compressor" };
extern void __elf_lazy_j12init_lossless_compressor(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_lossless_compressor\n___elf_lazy_j12init_lossless_compressor:\n\tadrp x16, ___elf_lazy_symbol_j12init_lossless_compressor@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_lossless_compressor@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_lossless_compressor = { 0, "j12init_lossless_compressor" };
__asm__(".text\n.align 2\n.globl _j12init_lossless_compressor\n_j12init_lossless_compressor:\n\tmflr r0\n\tbcl 20, 31, Lj12init_lossless_compressor$pb\nLj12init_lossless_compressor$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_lossless_compressor-Lj12init_lossless_compressor$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_lossless_compressor-Lj12init_lossless_compressor$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_lossless_compressor() {
	__asm__(".symbol_resolver _j12init_lossless_compressor");
#if defined(__arm64__)
	return __elf_lazy_j12init_lossless_compressor;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_lossless_compressor");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_lossless_decompressor = { 0, "j12init_lossless_decompressor" };
extern void __elf_lazy_j12init_lossless_decompressor(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_lossless_decompressor\n___elf_lazy_j12init_lossless_decompressor:\n\tadrp x16, ___elf_lazy_symbol_j12init_lossless_decompressor@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_lossless_decompressor@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_lossless_decompressor = { 0, "j12init_lossless_decompressor" };
__asm__(".text\n.align 2\n.globl _j12init_lossless_decompressor\n_j12init_lossless_decompressor:\n\tmflr r0\n\tbcl 20, 31, Lj12init_lossless_decompressor$pb\nLj12init_lossless_decompressor$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_lossless_decompressor-Lj12init_lossless_decompressor$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_lossless_decompressor-Lj12init_lossless_decompressor$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_lossless_decompressor() {
	__asm__(".symbol_resolver _j12init_lossless_decompressor");
#if defined(__arm64__)
	return __elf_lazy_j12init_lossless_decompressor;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_lossless_decompressor");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_merged_upsampler = { 0, "j12init_merged_upsampler" };
extern void __elf_lazy_j12init_merged_upsampler(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_merged_upsampler\n___elf_lazy_j12init_merged_upsampler:\n\tadrp x16, ___elf_lazy_symbol_j12init_merged_upsampler@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_merged_upsampler@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_merged_upsampler = { 0, "j12init_merged_upsampler" };
__asm__(".text\n.align 2\n.globl _j12init_merged_upsampler\n_j12init_merged_upsampler:\n\tmflr r0\n\tbcl 20, 31, Lj12init_merged_upsampler$pb\nLj12init_merged_upsampler$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_merged_upsampler-Lj12init_merged_upsampler$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_merged_upsampler-Lj12init_merged_upsampler$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_merged_upsampler() {
	__asm__(".symbol_resolver _j12init_merged_upsampler");
#if defined(__arm64__)
	return __elf_lazy_j12init_merged_upsampler;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_merged_upsampler");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_upsampler = { 0, "j12init_upsampler" };
extern void __elf_lazy_j12init_upsampler(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j12init_upsampler\n___elf_lazy_j12init_upsampler:\n\tadrp x16, ___elf_lazy_symbol_j12init_upsampler@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j12init_upsampler@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j12init_upsampler = { 0, "j12init_upsampler" };
__asm__(".text\n.align 2\n.globl _j12init_upsampler\n_j12init_upsampler:\n\tmflr r0\n\tbcl 20, 31, Lj12init_upsampler$pb\nLj12init_upsampler$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j12init_upsampler-Lj12init_upsampler$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j12init_upsampler-Lj12init_upsampler$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j12init_upsampler() {
	__asm__(".symbol_resolver _j12init_upsampler");
#if defined(__arm64__)
	return __elf_lazy_j12init_upsampler;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j12init_upsampler");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16copy_sample_rows = { 0, "j16copy_sample_rows" };
extern void __elf_lazy_j16copy_sample_rows(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j16copy_sample_rows\n___elf_lazy_j16copy_sample_rows:\n\tadrp x16, ___elf_lazy_symbol_j16copy_sample_rows@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j16copy_sample_rows@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16copy_sample_rows = { 0, "j16copy_sample_rows" };
__asm__(".text\n.align 2\n.globl _j16copy_sample_rows\n_j16copy_sample_rows:\n\tmflr r0\n\tbcl 20, 31, Lj16copy_sample_rows$pb\nLj16copy_sample_rows$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j16copy_sample_rows-Lj16copy_sample_rows$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j16copy_sample_rows-Lj16copy_sample_rows$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j16copy_sample_rows() {
	__asm__(".symbol_resolver _j16copy_sample_rows");
#if defined(__arm64__)
	return __elf_lazy_j16copy_sample_rows;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j16copy_sample_rows");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_c_diff_controller = { 0, "j16init_c_diff_controller" };
extern void __elf_lazy_j16init_c_diff_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j16init_c_diff_controller\n___elf_lazy_j16init_c_diff_controller:\n\tadrp x16, ___elf_lazy_symbol_j16init_c_diff_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j16init_c_diff_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_c_diff_controller = { 0, "j16init_c_diff_controller" };
__asm__(".text\n.align 2\n.globl _j16init_c_diff_controller\n_j16init_c_diff_controller:\n\tmflr r0\n\tbcl 20, 31, Lj16init_c_diff_controller$pb\nLj16init_c_diff_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j16init_c_diff_controller-Lj16init_c_diff_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j16init_c_diff_controller-Lj16init_c_diff_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j16init_c_diff_controller() {
	__asm__(".symbol_resolver _j16init_c_diff_controller");
#if defined(__arm64__)
	return __elf_lazy_j16init_c_diff_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j16init_c_diff_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_c_main_controller = { 0, "j16init_c_main_controller" };
extern void __elf_lazy_j16init_c_main_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j16init_c_main_controller\n___elf_lazy_j16init_c_main_controller:\n\tadrp x16, ___elf_lazy_symbol_j16init_c_main_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j16init_c_main_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_c_main_controller = { 0, "j16init_c_main_controller" };
__asm__(".text\n.align 2\n.globl _j16init_c_main_controller\n_j16init_c_main_controller:\n\tmflr r0\n\tbcl 20, 31, Lj16init_c_main_controller$pb\nLj16init_c_main_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j16init_c_main_controller-Lj16init_c_main_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j16init_c_main_controller-Lj16init_c_main_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j16init_c_main_controller() {
	__asm__(".symbol_resolver _j16init_c_main_controller");
#if defined(__arm64__)
	return __elf_lazy_j16init_c_main_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j16init_c_main_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_c_prep_controller = { 0, "j16init_c_prep_controller" };
extern void __elf_lazy_j16init_c_prep_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j16init_c_prep_controller\n___elf_lazy_j16init_c_prep_controller:\n\tadrp x16, ___elf_lazy_symbol_j16init_c_prep_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j16init_c_prep_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_c_prep_controller = { 0, "j16init_c_prep_controller" };
__asm__(".text\n.align 2\n.globl _j16init_c_prep_controller\n_j16init_c_prep_controller:\n\tmflr r0\n\tbcl 20, 31, Lj16init_c_prep_controller$pb\nLj16init_c_prep_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j16init_c_prep_controller-Lj16init_c_prep_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j16init_c_prep_controller-Lj16init_c_prep_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j16init_c_prep_controller() {
	__asm__(".symbol_resolver _j16init_c_prep_controller");
#if defined(__arm64__)
	return __elf_lazy_j16init_c_prep_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j16init_c_prep_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_color_converter = { 0, "j16init_color_converter" };
extern void __elf_lazy_j16init_color_converter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j16init_color_converter\n___elf_lazy_j16init_color_converter:\n\tadrp x16, ___elf_lazy_symbol_j16init_color_converter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j16init_color_converter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_color_converter = { 0, "j16init_color_converter" };
__asm__(".text\n.align 2\n.globl _j16init_color_converter\n_j16init_color_converter:\n\tmflr r0\n\tbcl 20, 31, Lj16init_color_converter$pb\nLj16init_color_converter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j16init_color_converter-Lj16init_color_converter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j16init_color_converter-Lj16init_color_converter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j16init_color_converter() {
	__asm__(".symbol_resolver _j16init_color_converter");
#if defined(__arm64__)
	return __elf_lazy_j16init_color_converter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j16init_color_converter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_color_deconverter = { 0, "j16init_color_deconverter" };
extern void __elf_lazy_j16init_color_deconverter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j16init_color_deconverter\n___elf_lazy_j16init_color_deconverter:\n\tadrp x16, ___elf_lazy_symbol_j16init_color_deconverter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j16init_color_deconverter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_color_deconverter = { 0, "j16init_color_deconverter" };
__asm__(".text\n.align 2\n.globl _j16init_color_deconverter\n_j16init_color_deconverter:\n\tmflr r0\n\tbcl 20, 31, Lj16init_color_deconverter$pb\nLj16init_color_deconverter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j16init_color_deconverter-Lj16init_color_deconverter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j16init_color_deconverter-Lj16init_color_deconverter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j16init_color_deconverter() {
	__asm__(".symbol_resolver _j16init_color_deconverter");
#if defined(__arm64__)
	return __elf_lazy_j16init_color_deconverter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j16init_color_deconverter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_d_diff_controller = { 0, "j16init_d_diff_controller" };
extern void __elf_lazy_j16init_d_diff_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j16init_d_diff_controller\n___elf_lazy_j16init_d_diff_controller:\n\tadrp x16, ___elf_lazy_symbol_j16init_d_diff_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j16init_d_diff_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_d_diff_controller = { 0, "j16init_d_diff_controller" };
__asm__(".text\n.align 2\n.globl _j16init_d_diff_controller\n_j16init_d_diff_controller:\n\tmflr r0\n\tbcl 20, 31, Lj16init_d_diff_controller$pb\nLj16init_d_diff_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j16init_d_diff_controller-Lj16init_d_diff_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j16init_d_diff_controller-Lj16init_d_diff_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j16init_d_diff_controller() {
	__asm__(".symbol_resolver _j16init_d_diff_controller");
#if defined(__arm64__)
	return __elf_lazy_j16init_d_diff_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j16init_d_diff_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_d_main_controller = { 0, "j16init_d_main_controller" };
extern void __elf_lazy_j16init_d_main_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j16init_d_main_controller\n___elf_lazy_j16init_d_main_controller:\n\tadrp x16, ___elf_lazy_symbol_j16init_d_main_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j16init_d_main_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_d_main_controller = { 0, "j16init_d_main_controller" };
__asm__(".text\n.align 2\n.globl _j16init_d_main_controller\n_j16init_d_main_controller:\n\tmflr r0\n\tbcl 20, 31, Lj16init_d_main_controller$pb\nLj16init_d_main_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j16init_d_main_controller-Lj16init_d_main_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j16init_d_main_controller-Lj16init_d_main_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j16init_d_main_controller() {
	__asm__(".symbol_resolver _j16init_d_main_controller");
#if defined(__arm64__)
	return __elf_lazy_j16init_d_main_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j16init_d_main_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_d_post_controller = { 0, "j16init_d_post_controller" };
extern void __elf_lazy_j16init_d_post_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j16init_d_post_controller\n___elf_lazy_j16init_d_post_controller:\n\tadrp x16, ___elf_lazy_symbol_j16init_d_post_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j16init_d_post_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_d_post_controller = { 0, "j16init_d_post_controller" };
__asm__(".text\n.align 2\n.globl _j16init_d_post_controller\n_j16init_d_post_controller:\n\tmflr r0\n\tbcl 20, 31, Lj16init_d_post_controller$pb\nLj16init_d_post_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j16init_d_post_controller-Lj16init_d_post_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j16init_d_post_controller-Lj16init_d_post_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j16init_d_post_controller() {
	__asm__(".symbol_resolver _j16init_d_post_controller");
#if defined(__arm64__)
	return __elf_lazy_j16init_d_post_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j16init_d_post_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_downsampler = { 0, "j16init_downsampler" };
extern void __elf_lazy_j16init_downsampler(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j16init_downsampler\n___elf_lazy_j16init_downsampler:\n\tadrp x16, ___elf_lazy_symbol_j16init_downsampler@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j16init_downsampler@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_downsampler = { 0, "j16init_downsampler" };
__asm__(".text\n.align 2\n.globl _j16init_downsampler\n_j16init_downsampler:\n\tmflr r0\n\tbcl 20, 31, Lj16init_downsampler$pb\nLj16init_downsampler$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j16init_downsampler-Lj16init_downsampler$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j16init_downsampler-Lj16init_downsampler$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j16init_downsampler() {
	__asm__(".symbol_resolver _j16init_downsampler");
#if defined(__arm64__)
	return __elf_lazy_j16init_downsampler;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j16init_downsampler");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_lossless_compressor = { 0, "j16init_lossless_compressor" };
extern void __elf_lazy_j16init_lossless_compressor(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j16init_lossless_compressor\n___elf_lazy_j16init_lossless_compressor:\n\tadrp x16, ___elf_lazy_symbol_j16init_lossless_compressor@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j16init_lossless_compressor@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_lossless_compressor = { 0, "j16init_lossless_compressor" };
__asm__(".text\n.align 2\n.globl _j16init_lossless_compressor\n_j16init_lossless_compressor:\n\tmflr r0\n\tbcl 20, 31, Lj16init_lossless_compressor$pb\nLj16init_lossless_compressor$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j16init_lossless_compressor-Lj16init_lossless_compressor$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j16init_lossless_compressor-Lj16init_lossless_compressor$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j16init_lossless_compressor() {
	__asm__(".symbol_resolver _j16init_lossless_compressor");
#if defined(__arm64__)
	return __elf_lazy_j16init_lossless_compressor;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j16init_lossless_compressor");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_lossless_decompressor = { 0, "j16init_lossless_decompressor" };
extern void __elf_lazy_j16init_lossless_decompressor(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j16init_lossless_decompressor\n___elf_lazy_j16init_lossless_decompressor:\n\tadrp x16, ___elf_lazy_symbol_j16init_lossless_decompressor@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j16init_lossless_decompressor@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_lossless_decompressor = { 0, "j16init_lossless_decompressor" };
__asm__(".text\n.align 2\n.globl _j16init_lossless_decompressor\n_j16init_lossless_decompressor:\n\tmflr r0\n\tbcl 20, 31, Lj16init_lossless_decompressor$pb\nLj16init_lossless_decompressor$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j16init_lossless_decompressor-Lj16init_lossless_decompressor$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j16init_lossless_decompressor-Lj16init_lossless_decompressor$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j16init_lossless_decompressor() {
	__asm__(".symbol_resolver _j16init_lossless_decompressor");
#if defined(__arm64__)
	return __elf_lazy_j16init_lossless_decompressor;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j16init_lossless_decompressor");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_upsampler = { 0, "j16init_upsampler" };
extern void __elf_lazy_j16init_upsampler(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_j16init_upsampler\n___elf_lazy_j16init_upsampler:\n\tadrp x16, ___elf_lazy_symbol_j16init_upsampler@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_j16init_upsampler@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_j16init_upsampler = { 0, "j16init_upsampler" };
__asm__(".text\n.align 2\n.globl _j16init_upsampler\n_j16init_upsampler:\n\tmflr r0\n\tbcl 20, 31, Lj16init_upsampler$pb\nLj16init_upsampler$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_j16init_upsampler-Lj16init_upsampler$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_j16init_upsampler-Lj16init_upsampler$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* j16init_upsampler() {
	__asm__(".symbol_resolver _j16init_upsampler");
#if defined(__arm64__)
	return __elf_lazy_j16init_upsampler;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "j16init_upsampler");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jcopy_block_row = { 0, "jcopy_block_row" };
extern void __elf_lazy_jcopy_block_row(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jcopy_block_row\n___elf_lazy_jcopy_block_row:\n\tadrp x16, ___elf_lazy_symbol_jcopy_block_row@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jcopy_block_row@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jcopy_block_row = { 0, "jcopy_block_row" };
__asm__(".text\n.align 2\n.globl _jcopy_block_row\n_jcopy_block_row:\n\tmflr r0\n\tbcl 20, 31, Ljcopy_block_row$pb\nLjcopy_block_row$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jcopy_block_row-Ljcopy_block_row$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jcopy_block_row-Ljcopy_block_row$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jcopy_block_row() {
	__asm__(".symbol_resolver _jcopy_block_row");
#if defined(__arm64__)
	return __elf_lazy_jcopy_block_row;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jcopy_block_row");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jcopy_sample_rows = { 0, "jcopy_sample_rows" };
extern void __elf_lazy_jcopy_sample_rows(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jcopy_sample_rows\n___elf_lazy_jcopy_sample_rows:\n\tadrp x16, ___elf_lazy_symbol_jcopy_sample_rows@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jcopy_sample_rows@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jcopy_sample_rows = { 0, "jcopy_sample_rows" };
__asm__(".text\n.align 2\n.globl _jcopy_sample_rows\n_jcopy_sample_rows:\n\tmflr r0\n\tbcl 20, 31, Ljcopy_sample_rows$pb\nLjcopy_sample_rows$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jcopy_sample_rows-Ljcopy_sample_rows$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jcopy_sample_rows-Ljcopy_sample_rows$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jcopy_sample_rows() {
	__asm__(".symbol_resolver _jcopy_sample_rows");
#if defined(__arm64__)
	return __elf_lazy_jcopy_sample_rows;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jcopy_sample_rows");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jdiv_round_up = { 0, "jdiv_round_up" };
extern void __elf_lazy_jdiv_round_up(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jdiv_round_up\n___elf_lazy_jdiv_round_up:\n\tadrp x16, ___elf_lazy_symbol_jdiv_round_up@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jdiv_round_up@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jdiv_round_up = { 0, "jdiv_round_up" };
__asm__(".text\n.align 2\n.globl _jdiv_round_up\n_jdiv_round_up:\n\tmflr r0\n\tbcl 20, 31, Ljdiv_round_up$pb\nLjdiv_round_up$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jdiv_round_up-Ljdiv_round_up$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jdiv_round_up-Ljdiv_round_up$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jdiv_round_up() {
	__asm__(".symbol_resolver _jdiv_round_up");
#if defined(__arm64__)
	return __elf_lazy_jdiv_round_up;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jdiv_round_up");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_1pass_quantizer = { 0, "jinit_1pass_quantizer" };
extern void __elf_lazy_jinit_1pass_quantizer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_1pass_quantizer\n___elf_lazy_jinit_1pass_quantizer:\n\tadrp x16, ___elf_lazy_symbol_jinit_1pass_quantizer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_1pass_quantizer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_1pass_quantizer = { 0, "jinit_1pass_quantizer" };
__asm__(".text\n.align 2\n.globl _jinit_1pass_quantizer\n_jinit_1pass_quantizer:\n\tmflr r0\n\tbcl 20, 31, Ljinit_1pass_quantizer$pb\nLjinit_1pass_quantizer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_1pass_quantizer-Ljinit_1pass_quantizer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_1pass_quantizer-Ljinit_1pass_quantizer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_1pass_quantizer() {
	__asm__(".symbol_resolver _jinit_1pass_quantizer");
#if defined(__arm64__)
	return __elf_lazy_jinit_1pass_quantizer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_1pass_quantizer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_2pass_quantizer = { 0, "jinit_2pass_quantizer" };
extern void __elf_lazy_jinit_2pass_quantizer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_2pass_quantizer\n___elf_lazy_jinit_2pass_quantizer:\n\tadrp x16, ___elf_lazy_symbol_jinit_2pass_quantizer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_2pass_quantizer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_2pass_quantizer = { 0, "jinit_2pass_quantizer" };
__asm__(".text\n.align 2\n.globl _jinit_2pass_quantizer\n_jinit_2pass_quantizer:\n\tmflr r0\n\tbcl 20, 31, Ljinit_2pass_quantizer$pb\nLjinit_2pass_quantizer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_2pass_quantizer-Ljinit_2pass_quantizer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_2pass_quantizer-Ljinit_2pass_quantizer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_2pass_quantizer() {
	__asm__(".symbol_resolver _jinit_2pass_quantizer");
#if defined(__arm64__)
	return __elf_lazy_jinit_2pass_quantizer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_2pass_quantizer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_arith_decoder = { 0, "jinit_arith_decoder" };
extern void __elf_lazy_jinit_arith_decoder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_arith_decoder\n___elf_lazy_jinit_arith_decoder:\n\tadrp x16, ___elf_lazy_symbol_jinit_arith_decoder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_arith_decoder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_arith_decoder = { 0, "jinit_arith_decoder" };
__asm__(".text\n.align 2\n.globl _jinit_arith_decoder\n_jinit_arith_decoder:\n\tmflr r0\n\tbcl 20, 31, Ljinit_arith_decoder$pb\nLjinit_arith_decoder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_arith_decoder-Ljinit_arith_decoder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_arith_decoder-Ljinit_arith_decoder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_arith_decoder() {
	__asm__(".symbol_resolver _jinit_arith_decoder");
#if defined(__arm64__)
	return __elf_lazy_jinit_arith_decoder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_arith_decoder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_arith_encoder = { 0, "jinit_arith_encoder" };
extern void __elf_lazy_jinit_arith_encoder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_arith_encoder\n___elf_lazy_jinit_arith_encoder:\n\tadrp x16, ___elf_lazy_symbol_jinit_arith_encoder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_arith_encoder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_arith_encoder = { 0, "jinit_arith_encoder" };
__asm__(".text\n.align 2\n.globl _jinit_arith_encoder\n_jinit_arith_encoder:\n\tmflr r0\n\tbcl 20, 31, Ljinit_arith_encoder$pb\nLjinit_arith_encoder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_arith_encoder-Ljinit_arith_encoder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_arith_encoder-Ljinit_arith_encoder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_arith_encoder() {
	__asm__(".symbol_resolver _jinit_arith_encoder");
#if defined(__arm64__)
	return __elf_lazy_jinit_arith_encoder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_arith_encoder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_c_coef_controller = { 0, "jinit_c_coef_controller" };
extern void __elf_lazy_jinit_c_coef_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_c_coef_controller\n___elf_lazy_jinit_c_coef_controller:\n\tadrp x16, ___elf_lazy_symbol_jinit_c_coef_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_c_coef_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_c_coef_controller = { 0, "jinit_c_coef_controller" };
__asm__(".text\n.align 2\n.globl _jinit_c_coef_controller\n_jinit_c_coef_controller:\n\tmflr r0\n\tbcl 20, 31, Ljinit_c_coef_controller$pb\nLjinit_c_coef_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_c_coef_controller-Ljinit_c_coef_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_c_coef_controller-Ljinit_c_coef_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_c_coef_controller() {
	__asm__(".symbol_resolver _jinit_c_coef_controller");
#if defined(__arm64__)
	return __elf_lazy_jinit_c_coef_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_c_coef_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_c_diff_controller = { 0, "jinit_c_diff_controller" };
extern void __elf_lazy_jinit_c_diff_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_c_diff_controller\n___elf_lazy_jinit_c_diff_controller:\n\tadrp x16, ___elf_lazy_symbol_jinit_c_diff_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_c_diff_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_c_diff_controller = { 0, "jinit_c_diff_controller" };
__asm__(".text\n.align 2\n.globl _jinit_c_diff_controller\n_jinit_c_diff_controller:\n\tmflr r0\n\tbcl 20, 31, Ljinit_c_diff_controller$pb\nLjinit_c_diff_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_c_diff_controller-Ljinit_c_diff_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_c_diff_controller-Ljinit_c_diff_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_c_diff_controller() {
	__asm__(".symbol_resolver _jinit_c_diff_controller");
#if defined(__arm64__)
	return __elf_lazy_jinit_c_diff_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_c_diff_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_c_main_controller = { 0, "jinit_c_main_controller" };
extern void __elf_lazy_jinit_c_main_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_c_main_controller\n___elf_lazy_jinit_c_main_controller:\n\tadrp x16, ___elf_lazy_symbol_jinit_c_main_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_c_main_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_c_main_controller = { 0, "jinit_c_main_controller" };
__asm__(".text\n.align 2\n.globl _jinit_c_main_controller\n_jinit_c_main_controller:\n\tmflr r0\n\tbcl 20, 31, Ljinit_c_main_controller$pb\nLjinit_c_main_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_c_main_controller-Ljinit_c_main_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_c_main_controller-Ljinit_c_main_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_c_main_controller() {
	__asm__(".symbol_resolver _jinit_c_main_controller");
#if defined(__arm64__)
	return __elf_lazy_jinit_c_main_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_c_main_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_c_master_control = { 0, "jinit_c_master_control" };
extern void __elf_lazy_jinit_c_master_control(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_c_master_control\n___elf_lazy_jinit_c_master_control:\n\tadrp x16, ___elf_lazy_symbol_jinit_c_master_control@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_c_master_control@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_c_master_control = { 0, "jinit_c_master_control" };
__asm__(".text\n.align 2\n.globl _jinit_c_master_control\n_jinit_c_master_control:\n\tmflr r0\n\tbcl 20, 31, Ljinit_c_master_control$pb\nLjinit_c_master_control$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_c_master_control-Ljinit_c_master_control$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_c_master_control-Ljinit_c_master_control$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_c_master_control() {
	__asm__(".symbol_resolver _jinit_c_master_control");
#if defined(__arm64__)
	return __elf_lazy_jinit_c_master_control;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_c_master_control");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_c_prep_controller = { 0, "jinit_c_prep_controller" };
extern void __elf_lazy_jinit_c_prep_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_c_prep_controller\n___elf_lazy_jinit_c_prep_controller:\n\tadrp x16, ___elf_lazy_symbol_jinit_c_prep_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_c_prep_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_c_prep_controller = { 0, "jinit_c_prep_controller" };
__asm__(".text\n.align 2\n.globl _jinit_c_prep_controller\n_jinit_c_prep_controller:\n\tmflr r0\n\tbcl 20, 31, Ljinit_c_prep_controller$pb\nLjinit_c_prep_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_c_prep_controller-Ljinit_c_prep_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_c_prep_controller-Ljinit_c_prep_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_c_prep_controller() {
	__asm__(".symbol_resolver _jinit_c_prep_controller");
#if defined(__arm64__)
	return __elf_lazy_jinit_c_prep_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_c_prep_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_color_converter = { 0, "jinit_color_converter" };
extern void __elf_lazy_jinit_color_converter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_color_converter\n___elf_lazy_jinit_color_converter:\n\tadrp x16, ___elf_lazy_symbol_jinit_color_converter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_color_converter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_color_converter = { 0, "jinit_color_converter" };
__asm__(".text\n.align 2\n.globl _jinit_color_converter\n_jinit_color_converter:\n\tmflr r0\n\tbcl 20, 31, Ljinit_color_converter$pb\nLjinit_color_converter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_color_converter-Ljinit_color_converter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_color_converter-Ljinit_color_converter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_color_converter() {
	__asm__(".symbol_resolver _jinit_color_converter");
#if defined(__arm64__)
	return __elf_lazy_jinit_color_converter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_color_converter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_color_deconverter = { 0, "jinit_color_deconverter" };
extern void __elf_lazy_jinit_color_deconverter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_color_deconverter\n___elf_lazy_jinit_color_deconverter:\n\tadrp x16, ___elf_lazy_symbol_jinit_color_deconverter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_color_deconverter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_color_deconverter = { 0, "jinit_color_deconverter" };
__asm__(".text\n.align 2\n.globl _jinit_color_deconverter\n_jinit_color_deconverter:\n\tmflr r0\n\tbcl 20, 31, Ljinit_color_deconverter$pb\nLjinit_color_deconverter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_color_deconverter-Ljinit_color_deconverter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_color_deconverter-Ljinit_color_deconverter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_color_deconverter() {
	__asm__(".symbol_resolver _jinit_color_deconverter");
#if defined(__arm64__)
	return __elf_lazy_jinit_color_deconverter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_color_deconverter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_compress_master = { 0, "jinit_compress_master" };
extern void __elf_lazy_jinit_compress_master(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_compress_master\n___elf_lazy_jinit_compress_master:\n\tadrp x16, ___elf_lazy_symbol_jinit_compress_master@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_compress_master@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_compress_master = { 0, "jinit_compress_master" };
__asm__(".text\n.align 2\n.globl _jinit_compress_master\n_jinit_compress_master:\n\tmflr r0\n\tbcl 20, 31, Ljinit_compress_master$pb\nLjinit_compress_master$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_compress_master-Ljinit_compress_master$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_compress_master-Ljinit_compress_master$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_compress_master() {
	__asm__(".symbol_resolver _jinit_compress_master");
#if defined(__arm64__)
	return __elf_lazy_jinit_compress_master;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_compress_master");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_d_coef_controller = { 0, "jinit_d_coef_controller" };
extern void __elf_lazy_jinit_d_coef_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_d_coef_controller\n___elf_lazy_jinit_d_coef_controller:\n\tadrp x16, ___elf_lazy_symbol_jinit_d_coef_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_d_coef_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_d_coef_controller = { 0, "jinit_d_coef_controller" };
__asm__(".text\n.align 2\n.globl _jinit_d_coef_controller\n_jinit_d_coef_controller:\n\tmflr r0\n\tbcl 20, 31, Ljinit_d_coef_controller$pb\nLjinit_d_coef_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_d_coef_controller-Ljinit_d_coef_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_d_coef_controller-Ljinit_d_coef_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_d_coef_controller() {
	__asm__(".symbol_resolver _jinit_d_coef_controller");
#if defined(__arm64__)
	return __elf_lazy_jinit_d_coef_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_d_coef_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_d_diff_controller = { 0, "jinit_d_diff_controller" };
extern void __elf_lazy_jinit_d_diff_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_d_diff_controller\n___elf_lazy_jinit_d_diff_controller:\n\tadrp x16, ___elf_lazy_symbol_jinit_d_diff_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_d_diff_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_d_diff_controller = { 0, "jinit_d_diff_controller" };
__asm__(".text\n.align 2\n.globl _jinit_d_diff_controller\n_jinit_d_diff_controller:\n\tmflr r0\n\tbcl 20, 31, Ljinit_d_diff_controller$pb\nLjinit_d_diff_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_d_diff_controller-Ljinit_d_diff_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_d_diff_controller-Ljinit_d_diff_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_d_diff_controller() {
	__asm__(".symbol_resolver _jinit_d_diff_controller");
#if defined(__arm64__)
	return __elf_lazy_jinit_d_diff_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_d_diff_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_d_main_controller = { 0, "jinit_d_main_controller" };
extern void __elf_lazy_jinit_d_main_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_d_main_controller\n___elf_lazy_jinit_d_main_controller:\n\tadrp x16, ___elf_lazy_symbol_jinit_d_main_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_d_main_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_d_main_controller = { 0, "jinit_d_main_controller" };
__asm__(".text\n.align 2\n.globl _jinit_d_main_controller\n_jinit_d_main_controller:\n\tmflr r0\n\tbcl 20, 31, Ljinit_d_main_controller$pb\nLjinit_d_main_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_d_main_controller-Ljinit_d_main_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_d_main_controller-Ljinit_d_main_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_d_main_controller() {
	__asm__(".symbol_resolver _jinit_d_main_controller");
#if defined(__arm64__)
	return __elf_lazy_jinit_d_main_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_d_main_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_d_post_controller = { 0, "jinit_d_post_controller" };
extern void __elf_lazy_jinit_d_post_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_d_post_controller\n___elf_lazy_jinit_d_post_controller:\n\tadrp x16, ___elf_lazy_symbol_jinit_d_post_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_d_post_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_d_post_controller = { 0, "jinit_d_post_controller" };
__asm__(".text\n.align 2\n.globl _jinit_d_post_controller\n_jinit_d_post_controller:\n\tmflr r0\n\tbcl 20, 31, Ljinit_d_post_controller$pb\nLjinit_d_post_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_d_post_controller-Ljinit_d_post_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_d_post_controller-Ljinit_d_post_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_d_post_controller() {
	__asm__(".symbol_resolver _jinit_d_post_controller");
#if defined(__arm64__)
	return __elf_lazy_jinit_d_post_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_d_post_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_downsampler = { 0, "jinit_downsampler" };
extern void __elf_lazy_jinit_downsampler(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_downsampler\n___elf_lazy_jinit_downsampler:\n\tadrp x16, ___elf_lazy_symbol_jinit_downsampler@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_downsampler@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_downsampler = { 0, "jinit_downsampler" };
__asm__(".text\n.align 2\n.globl _jinit_downsampler\n_jinit_downsampler:\n\tmflr r0\n\tbcl 20, 31, Ljinit_downsampler$pb\nLjinit_downsampler$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_downsampler-Ljinit_downsampler$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_downsampler-Ljinit_downsampler$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_downsampler() {
	__asm__(".symbol_resolver _jinit_downsampler");
#if defined(__arm64__)
	return __elf_lazy_jinit_downsampler;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_downsampler");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_forward_dct = { 0, "jinit_forward_dct" };
extern void __elf_lazy_jinit_forward_dct(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_forward_dct\n___elf_lazy_jinit_forward_dct:\n\tadrp x16, ___elf_lazy_symbol_jinit_forward_dct@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_forward_dct@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_forward_dct = { 0, "jinit_forward_dct" };
__asm__(".text\n.align 2\n.globl _jinit_forward_dct\n_jinit_forward_dct:\n\tmflr r0\n\tbcl 20, 31, Ljinit_forward_dct$pb\nLjinit_forward_dct$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_forward_dct-Ljinit_forward_dct$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_forward_dct-Ljinit_forward_dct$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_forward_dct() {
	__asm__(".symbol_resolver _jinit_forward_dct");
#if defined(__arm64__)
	return __elf_lazy_jinit_forward_dct;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_forward_dct");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_huff_decoder = { 0, "jinit_huff_decoder" };
extern void __elf_lazy_jinit_huff_decoder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_huff_decoder\n___elf_lazy_jinit_huff_decoder:\n\tadrp x16, ___elf_lazy_symbol_jinit_huff_decoder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_huff_decoder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_huff_decoder = { 0, "jinit_huff_decoder" };
__asm__(".text\n.align 2\n.globl _jinit_huff_decoder\n_jinit_huff_decoder:\n\tmflr r0\n\tbcl 20, 31, Ljinit_huff_decoder$pb\nLjinit_huff_decoder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_huff_decoder-Ljinit_huff_decoder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_huff_decoder-Ljinit_huff_decoder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_huff_decoder() {
	__asm__(".symbol_resolver _jinit_huff_decoder");
#if defined(__arm64__)
	return __elf_lazy_jinit_huff_decoder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_huff_decoder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_huff_encoder = { 0, "jinit_huff_encoder" };
extern void __elf_lazy_jinit_huff_encoder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_huff_encoder\n___elf_lazy_jinit_huff_encoder:\n\tadrp x16, ___elf_lazy_symbol_jinit_huff_encoder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_huff_encoder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_huff_encoder = { 0, "jinit_huff_encoder" };
__asm__(".text\n.align 2\n.globl _jinit_huff_encoder\n_jinit_huff_encoder:\n\tmflr r0\n\tbcl 20, 31, Ljinit_huff_encoder$pb\nLjinit_huff_encoder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_huff_encoder-Ljinit_huff_encoder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_huff_encoder-Ljinit_huff_encoder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_huff_encoder() {
	__asm__(".symbol_resolver _jinit_huff_encoder");
#if defined(__arm64__)
	return __elf_lazy_jinit_huff_encoder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_huff_encoder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_input_controller = { 0, "jinit_input_controller" };
extern void __elf_lazy_jinit_input_controller(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_input_controller\n___elf_lazy_jinit_input_controller:\n\tadrp x16, ___elf_lazy_symbol_jinit_input_controller@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_input_controller@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_input_controller = { 0, "jinit_input_controller" };
__asm__(".text\n.align 2\n.globl _jinit_input_controller\n_jinit_input_controller:\n\tmflr r0\n\tbcl 20, 31, Ljinit_input_controller$pb\nLjinit_input_controller$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_input_controller-Ljinit_input_controller$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_input_controller-Ljinit_input_controller$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_input_controller() {
	__asm__(".symbol_resolver _jinit_input_controller");
#if defined(__arm64__)
	return __elf_lazy_jinit_input_controller;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_input_controller");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_inverse_dct = { 0, "jinit_inverse_dct" };
extern void __elf_lazy_jinit_inverse_dct(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_inverse_dct\n___elf_lazy_jinit_inverse_dct:\n\tadrp x16, ___elf_lazy_symbol_jinit_inverse_dct@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_inverse_dct@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_inverse_dct = { 0, "jinit_inverse_dct" };
__asm__(".text\n.align 2\n.globl _jinit_inverse_dct\n_jinit_inverse_dct:\n\tmflr r0\n\tbcl 20, 31, Ljinit_inverse_dct$pb\nLjinit_inverse_dct$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_inverse_dct-Ljinit_inverse_dct$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_inverse_dct-Ljinit_inverse_dct$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_inverse_dct() {
	__asm__(".symbol_resolver _jinit_inverse_dct");
#if defined(__arm64__)
	return __elf_lazy_jinit_inverse_dct;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_inverse_dct");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_lhuff_decoder = { 0, "jinit_lhuff_decoder" };
extern void __elf_lazy_jinit_lhuff_decoder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_lhuff_decoder\n___elf_lazy_jinit_lhuff_decoder:\n\tadrp x16, ___elf_lazy_symbol_jinit_lhuff_decoder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_lhuff_decoder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_lhuff_decoder = { 0, "jinit_lhuff_decoder" };
__asm__(".text\n.align 2\n.globl _jinit_lhuff_decoder\n_jinit_lhuff_decoder:\n\tmflr r0\n\tbcl 20, 31, Ljinit_lhuff_decoder$pb\nLjinit_lhuff_decoder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_lhuff_decoder-Ljinit_lhuff_decoder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_lhuff_decoder-Ljinit_lhuff_decoder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_lhuff_decoder() {
	__asm__(".symbol_resolver _jinit_lhuff_decoder");
#if defined(__arm64__)
	return __elf_lazy_jinit_lhuff_decoder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_lhuff_decoder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_lhuff_encoder = { 0, "jinit_lhuff_encoder" };
extern void __elf_lazy_jinit_lhuff_encoder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_lhuff_encoder\n___elf_lazy_jinit_lhuff_encoder:\n\tadrp x16, ___elf_lazy_symbol_jinit_lhuff_encoder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_lhuff_encoder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_lhuff_encoder = { 0, "jinit_lhuff_encoder" };
__asm__(".text\n.align 2\n.globl _jinit_lhuff_encoder\n_jinit_lhuff_encoder:\n\tmflr r0\n\tbcl 20, 31, Ljinit_lhuff_encoder$pb\nLjinit_lhuff_encoder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_lhuff_encoder-Ljinit_lhuff_encoder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_lhuff_encoder-Ljinit_lhuff_encoder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_lhuff_encoder() {
	__asm__(".symbol_resolver _jinit_lhuff_encoder");
#if defined(__arm64__)
	return __elf_lazy_jinit_lhuff_encoder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_lhuff_encoder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_lossless_compressor = { 0, "jinit_lossless_compressor" };
extern void __elf_lazy_jinit_lossless_compressor(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_lossless_compressor\n___elf_lazy_jinit_lossless_compressor:\n\tadrp x16, ___elf_lazy_symbol_jinit_lossless_compressor@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_lossless_compressor@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_lossless_compressor = { 0, "jinit_lossless_compressor" };
__asm__(".text\n.align 2\n.globl _jinit_lossless_compressor\n_jinit_lossless_compressor:\n\tmflr r0\n\tbcl 20, 31, Ljinit_lossless_compressor$pb\nLjinit_lossless_compressor$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_lossless_compressor-Ljinit_lossless_compressor$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_lossless_compressor-Ljinit_lossless_compressor$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_lossless_compressor() {
	__asm__(".symbol_resolver _jinit_lossless_compressor");
#if defined(__arm64__)
	return __elf_lazy_jinit_lossless_compressor;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_lossless_compressor");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_lossless_decompressor = { 0, "jinit_lossless_decompressor" };
extern void __elf_lazy_jinit_lossless_decompressor(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_lossless_decompressor\n___elf_lazy_jinit_lossless_decompressor:\n\tadrp x16, ___elf_lazy_symbol_jinit_lossless_decompressor@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_lossless_decompressor@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_lossless_decompressor = { 0, "jinit_lossless_decompressor" };
__asm__(".text\n.align 2\n.globl _jinit_lossless_decompressor\n_jinit_lossless_decompressor:\n\tmflr r0\n\tbcl 20, 31, Ljinit_lossless_decompressor$pb\nLjinit_lossless_decompressor$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_lossless_decompressor-Ljinit_lossless_decompressor$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_lossless_decompressor-Ljinit_lossless_decompressor$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_lossless_decompressor() {
	__asm__(".symbol_resolver _jinit_lossless_decompressor");
#if defined(__arm64__)
	return __elf_lazy_jinit_lossless_decompressor;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_lossless_decompressor");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_marker_reader = { 0, "jinit_marker_reader" };
extern void __elf_lazy_jinit_marker_reader(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_marker_reader\n___elf_lazy_jinit_marker_reader:\n\tadrp x16, ___elf_lazy_symbol_jinit_marker_reader@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_marker_reader@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_marker_reader = { 0, "jinit_marker_reader" };
__asm__(".text\n.align 2\n.globl _jinit_marker_reader\n_jinit_marker_reader:\n\tmflr r0\n\tbcl 20, 31, Ljinit_marker_reader$pb\nLjinit_marker_reader$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_marker_reader-Ljinit_marker_reader$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_marker_reader-Ljinit_marker_reader$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_marker_reader() {
	__asm__(".symbol_resolver _jinit_marker_reader");
#if defined(__arm64__)
	return __elf_lazy_jinit_marker_reader;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_marker_reader");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_marker_writer = { 0, "jinit_marker_writer" };
extern void __elf_lazy_jinit_marker_writer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_marker_writer\n___elf_lazy_jinit_marker_writer:\n\tadrp x16, ___elf_lazy_symbol_jinit_marker_writer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_marker_writer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_marker_writer = { 0, "jinit_marker_writer" };
__asm__(".text\n.align 2\n.globl _jinit_marker_writer\n_jinit_marker_writer:\n\tmflr r0\n\tbcl 20, 31, Ljinit_marker_writer$pb\nLjinit_marker_writer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_marker_writer-Ljinit_marker_writer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_marker_writer-Ljinit_marker_writer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_marker_writer() {
	__asm__(".symbol_resolver _jinit_marker_writer");
#if defined(__arm64__)
	return __elf_lazy_jinit_marker_writer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_marker_writer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_master_decompress = { 0, "jinit_master_decompress" };
extern void __elf_lazy_jinit_master_decompress(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_master_decompress\n___elf_lazy_jinit_master_decompress:\n\tadrp x16, ___elf_lazy_symbol_jinit_master_decompress@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_master_decompress@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_master_decompress = { 0, "jinit_master_decompress" };
__asm__(".text\n.align 2\n.globl _jinit_master_decompress\n_jinit_master_decompress:\n\tmflr r0\n\tbcl 20, 31, Ljinit_master_decompress$pb\nLjinit_master_decompress$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_master_decompress-Ljinit_master_decompress$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_master_decompress-Ljinit_master_decompress$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_master_decompress() {
	__asm__(".symbol_resolver _jinit_master_decompress");
#if defined(__arm64__)
	return __elf_lazy_jinit_master_decompress;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_master_decompress");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_memory_mgr = { 0, "jinit_memory_mgr" };
extern void __elf_lazy_jinit_memory_mgr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_memory_mgr\n___elf_lazy_jinit_memory_mgr:\n\tadrp x16, ___elf_lazy_symbol_jinit_memory_mgr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_memory_mgr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_memory_mgr = { 0, "jinit_memory_mgr" };
__asm__(".text\n.align 2\n.globl _jinit_memory_mgr\n_jinit_memory_mgr:\n\tmflr r0\n\tbcl 20, 31, Ljinit_memory_mgr$pb\nLjinit_memory_mgr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_memory_mgr-Ljinit_memory_mgr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_memory_mgr-Ljinit_memory_mgr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_memory_mgr() {
	__asm__(".symbol_resolver _jinit_memory_mgr");
#if defined(__arm64__)
	return __elf_lazy_jinit_memory_mgr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_memory_mgr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_merged_upsampler = { 0, "jinit_merged_upsampler" };
extern void __elf_lazy_jinit_merged_upsampler(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_merged_upsampler\n___elf_lazy_jinit_merged_upsampler:\n\tadrp x16, ___elf_lazy_symbol_jinit_merged_upsampler@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_merged_upsampler@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_merged_upsampler = { 0, "jinit_merged_upsampler" };
__asm__(".text\n.align 2\n.globl _jinit_merged_upsampler\n_jinit_merged_upsampler:\n\tmflr r0\n\tbcl 20, 31, Ljinit_merged_upsampler$pb\nLjinit_merged_upsampler$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_merged_upsampler-Ljinit_merged_upsampler$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_merged_upsampler-Ljinit_merged_upsampler$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_merged_upsampler() {
	__asm__(".symbol_resolver _jinit_merged_upsampler");
#if defined(__arm64__)
	return __elf_lazy_jinit_merged_upsampler;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_merged_upsampler");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_phuff_decoder = { 0, "jinit_phuff_decoder" };
extern void __elf_lazy_jinit_phuff_decoder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_phuff_decoder\n___elf_lazy_jinit_phuff_decoder:\n\tadrp x16, ___elf_lazy_symbol_jinit_phuff_decoder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_phuff_decoder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_phuff_decoder = { 0, "jinit_phuff_decoder" };
__asm__(".text\n.align 2\n.globl _jinit_phuff_decoder\n_jinit_phuff_decoder:\n\tmflr r0\n\tbcl 20, 31, Ljinit_phuff_decoder$pb\nLjinit_phuff_decoder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_phuff_decoder-Ljinit_phuff_decoder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_phuff_decoder-Ljinit_phuff_decoder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_phuff_decoder() {
	__asm__(".symbol_resolver _jinit_phuff_decoder");
#if defined(__arm64__)
	return __elf_lazy_jinit_phuff_decoder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_phuff_decoder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_phuff_encoder = { 0, "jinit_phuff_encoder" };
extern void __elf_lazy_jinit_phuff_encoder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_phuff_encoder\n___elf_lazy_jinit_phuff_encoder:\n\tadrp x16, ___elf_lazy_symbol_jinit_phuff_encoder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_phuff_encoder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_phuff_encoder = { 0, "jinit_phuff_encoder" };
__asm__(".text\n.align 2\n.globl _jinit_phuff_encoder\n_jinit_phuff_encoder:\n\tmflr r0\n\tbcl 20, 31, Ljinit_phuff_encoder$pb\nLjinit_phuff_encoder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_phuff_encoder-Ljinit_phuff_encoder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_phuff_encoder-Ljinit_phuff_encoder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_phuff_encoder() {
	__asm__(".symbol_resolver _jinit_phuff_encoder");
#if defined(__arm64__)
	return __elf_lazy_jinit_phuff_encoder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_phuff_encoder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_upsampler = { 0, "jinit_upsampler" };
extern void __elf_lazy_jinit_upsampler(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jinit_upsampler\n___elf_lazy_jinit_upsampler:\n\tadrp x16, ___elf_lazy_symbol_jinit_upsampler@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jinit_upsampler@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jinit_upsampler = { 0, "jinit_upsampler" };
__asm__(".text\n.align 2\n.globl _jinit_upsampler\n_jinit_upsampler:\n\tmflr r0\n\tbcl 20, 31, Ljinit_upsampler$pb\nLjinit_upsampler$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jinit_upsampler-Ljinit_upsampler$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jinit_upsampler-Ljinit_upsampler$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jinit_upsampler() {
	__asm__(".symbol_resolver _jinit_upsampler");
#if defined(__arm64__)
	return __elf_lazy_jinit_upsampler;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jinit_upsampler");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_crop_scanline = { 0, "jpeg12_crop_scanline" };
extern void __elf_lazy_jpeg12_crop_scanline(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_crop_scanline\n___elf_lazy_jpeg12_crop_scanline:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_crop_scanline@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_crop_scanline@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_crop_scanline = { 0, "jpeg12_crop_scanline" };
__asm__(".text\n.align 2\n.globl _jpeg12_crop_scanline\n_jpeg12_crop_scanline:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_crop_scanline$pb\nLjpeg12_crop_scanline$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_crop_scanline-Ljpeg12_crop_scanline$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_crop_scanline-Ljpeg12_crop_scanline$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_crop_scanline() {
	__asm__(".symbol_resolver _jpeg12_crop_scanline");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_crop_scanline;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_crop_scanline");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_fdct_ifast = { 0, "jpeg12_fdct_ifast" };
extern void __elf_lazy_jpeg12_fdct_ifast(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_fdct_ifast\n___elf_lazy_jpeg12_fdct_ifast:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_fdct_ifast@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_fdct_ifast@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_fdct_ifast = { 0, "jpeg12_fdct_ifast" };
__asm__(".text\n.align 2\n.globl _jpeg12_fdct_ifast\n_jpeg12_fdct_ifast:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_fdct_ifast$pb\nLjpeg12_fdct_ifast$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_fdct_ifast-Ljpeg12_fdct_ifast$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_fdct_ifast-Ljpeg12_fdct_ifast$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_fdct_ifast() {
	__asm__(".symbol_resolver _jpeg12_fdct_ifast");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_fdct_ifast;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_fdct_ifast");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_fdct_islow = { 0, "jpeg12_fdct_islow" };
extern void __elf_lazy_jpeg12_fdct_islow(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_fdct_islow\n___elf_lazy_jpeg12_fdct_islow:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_fdct_islow@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_fdct_islow@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_fdct_islow = { 0, "jpeg12_fdct_islow" };
__asm__(".text\n.align 2\n.globl _jpeg12_fdct_islow\n_jpeg12_fdct_islow:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_fdct_islow$pb\nLjpeg12_fdct_islow$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_fdct_islow-Ljpeg12_fdct_islow$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_fdct_islow-Ljpeg12_fdct_islow$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_fdct_islow() {
	__asm__(".symbol_resolver _jpeg12_fdct_islow");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_fdct_islow;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_fdct_islow");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_10x10 = { 0, "jpeg12_idct_10x10" };
extern void __elf_lazy_jpeg12_idct_10x10(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_10x10\n___elf_lazy_jpeg12_idct_10x10:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_10x10@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_10x10@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_10x10 = { 0, "jpeg12_idct_10x10" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_10x10\n_jpeg12_idct_10x10:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_10x10$pb\nLjpeg12_idct_10x10$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_10x10-Ljpeg12_idct_10x10$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_10x10-Ljpeg12_idct_10x10$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_10x10() {
	__asm__(".symbol_resolver _jpeg12_idct_10x10");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_10x10;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_10x10");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_11x11 = { 0, "jpeg12_idct_11x11" };
extern void __elf_lazy_jpeg12_idct_11x11(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_11x11\n___elf_lazy_jpeg12_idct_11x11:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_11x11@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_11x11@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_11x11 = { 0, "jpeg12_idct_11x11" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_11x11\n_jpeg12_idct_11x11:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_11x11$pb\nLjpeg12_idct_11x11$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_11x11-Ljpeg12_idct_11x11$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_11x11-Ljpeg12_idct_11x11$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_11x11() {
	__asm__(".symbol_resolver _jpeg12_idct_11x11");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_11x11;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_11x11");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_12x12 = { 0, "jpeg12_idct_12x12" };
extern void __elf_lazy_jpeg12_idct_12x12(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_12x12\n___elf_lazy_jpeg12_idct_12x12:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_12x12@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_12x12@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_12x12 = { 0, "jpeg12_idct_12x12" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_12x12\n_jpeg12_idct_12x12:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_12x12$pb\nLjpeg12_idct_12x12$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_12x12-Ljpeg12_idct_12x12$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_12x12-Ljpeg12_idct_12x12$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_12x12() {
	__asm__(".symbol_resolver _jpeg12_idct_12x12");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_12x12;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_12x12");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_13x13 = { 0, "jpeg12_idct_13x13" };
extern void __elf_lazy_jpeg12_idct_13x13(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_13x13\n___elf_lazy_jpeg12_idct_13x13:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_13x13@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_13x13@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_13x13 = { 0, "jpeg12_idct_13x13" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_13x13\n_jpeg12_idct_13x13:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_13x13$pb\nLjpeg12_idct_13x13$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_13x13-Ljpeg12_idct_13x13$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_13x13-Ljpeg12_idct_13x13$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_13x13() {
	__asm__(".symbol_resolver _jpeg12_idct_13x13");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_13x13;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_13x13");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_14x14 = { 0, "jpeg12_idct_14x14" };
extern void __elf_lazy_jpeg12_idct_14x14(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_14x14\n___elf_lazy_jpeg12_idct_14x14:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_14x14@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_14x14@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_14x14 = { 0, "jpeg12_idct_14x14" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_14x14\n_jpeg12_idct_14x14:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_14x14$pb\nLjpeg12_idct_14x14$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_14x14-Ljpeg12_idct_14x14$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_14x14-Ljpeg12_idct_14x14$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_14x14() {
	__asm__(".symbol_resolver _jpeg12_idct_14x14");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_14x14;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_14x14");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_15x15 = { 0, "jpeg12_idct_15x15" };
extern void __elf_lazy_jpeg12_idct_15x15(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_15x15\n___elf_lazy_jpeg12_idct_15x15:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_15x15@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_15x15@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_15x15 = { 0, "jpeg12_idct_15x15" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_15x15\n_jpeg12_idct_15x15:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_15x15$pb\nLjpeg12_idct_15x15$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_15x15-Ljpeg12_idct_15x15$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_15x15-Ljpeg12_idct_15x15$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_15x15() {
	__asm__(".symbol_resolver _jpeg12_idct_15x15");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_15x15;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_15x15");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_16x16 = { 0, "jpeg12_idct_16x16" };
extern void __elf_lazy_jpeg12_idct_16x16(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_16x16\n___elf_lazy_jpeg12_idct_16x16:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_16x16@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_16x16@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_16x16 = { 0, "jpeg12_idct_16x16" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_16x16\n_jpeg12_idct_16x16:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_16x16$pb\nLjpeg12_idct_16x16$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_16x16-Ljpeg12_idct_16x16$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_16x16-Ljpeg12_idct_16x16$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_16x16() {
	__asm__(".symbol_resolver _jpeg12_idct_16x16");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_16x16;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_16x16");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_1x1 = { 0, "jpeg12_idct_1x1" };
extern void __elf_lazy_jpeg12_idct_1x1(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_1x1\n___elf_lazy_jpeg12_idct_1x1:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_1x1@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_1x1@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_1x1 = { 0, "jpeg12_idct_1x1" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_1x1\n_jpeg12_idct_1x1:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_1x1$pb\nLjpeg12_idct_1x1$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_1x1-Ljpeg12_idct_1x1$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_1x1-Ljpeg12_idct_1x1$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_1x1() {
	__asm__(".symbol_resolver _jpeg12_idct_1x1");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_1x1;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_1x1");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_2x2 = { 0, "jpeg12_idct_2x2" };
extern void __elf_lazy_jpeg12_idct_2x2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_2x2\n___elf_lazy_jpeg12_idct_2x2:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_2x2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_2x2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_2x2 = { 0, "jpeg12_idct_2x2" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_2x2\n_jpeg12_idct_2x2:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_2x2$pb\nLjpeg12_idct_2x2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_2x2-Ljpeg12_idct_2x2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_2x2-Ljpeg12_idct_2x2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_2x2() {
	__asm__(".symbol_resolver _jpeg12_idct_2x2");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_2x2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_2x2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_3x3 = { 0, "jpeg12_idct_3x3" };
extern void __elf_lazy_jpeg12_idct_3x3(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_3x3\n___elf_lazy_jpeg12_idct_3x3:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_3x3@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_3x3@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_3x3 = { 0, "jpeg12_idct_3x3" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_3x3\n_jpeg12_idct_3x3:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_3x3$pb\nLjpeg12_idct_3x3$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_3x3-Ljpeg12_idct_3x3$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_3x3-Ljpeg12_idct_3x3$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_3x3() {
	__asm__(".symbol_resolver _jpeg12_idct_3x3");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_3x3;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_3x3");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_4x4 = { 0, "jpeg12_idct_4x4" };
extern void __elf_lazy_jpeg12_idct_4x4(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_4x4\n___elf_lazy_jpeg12_idct_4x4:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_4x4@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_4x4@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_4x4 = { 0, "jpeg12_idct_4x4" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_4x4\n_jpeg12_idct_4x4:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_4x4$pb\nLjpeg12_idct_4x4$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_4x4-Ljpeg12_idct_4x4$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_4x4-Ljpeg12_idct_4x4$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_4x4() {
	__asm__(".symbol_resolver _jpeg12_idct_4x4");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_4x4;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_4x4");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_5x5 = { 0, "jpeg12_idct_5x5" };
extern void __elf_lazy_jpeg12_idct_5x5(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_5x5\n___elf_lazy_jpeg12_idct_5x5:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_5x5@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_5x5@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_5x5 = { 0, "jpeg12_idct_5x5" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_5x5\n_jpeg12_idct_5x5:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_5x5$pb\nLjpeg12_idct_5x5$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_5x5-Ljpeg12_idct_5x5$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_5x5-Ljpeg12_idct_5x5$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_5x5() {
	__asm__(".symbol_resolver _jpeg12_idct_5x5");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_5x5;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_5x5");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_6x6 = { 0, "jpeg12_idct_6x6" };
extern void __elf_lazy_jpeg12_idct_6x6(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_6x6\n___elf_lazy_jpeg12_idct_6x6:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_6x6@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_6x6@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_6x6 = { 0, "jpeg12_idct_6x6" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_6x6\n_jpeg12_idct_6x6:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_6x6$pb\nLjpeg12_idct_6x6$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_6x6-Ljpeg12_idct_6x6$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_6x6-Ljpeg12_idct_6x6$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_6x6() {
	__asm__(".symbol_resolver _jpeg12_idct_6x6");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_6x6;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_6x6");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_7x7 = { 0, "jpeg12_idct_7x7" };
extern void __elf_lazy_jpeg12_idct_7x7(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_7x7\n___elf_lazy_jpeg12_idct_7x7:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_7x7@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_7x7@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_7x7 = { 0, "jpeg12_idct_7x7" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_7x7\n_jpeg12_idct_7x7:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_7x7$pb\nLjpeg12_idct_7x7$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_7x7-Ljpeg12_idct_7x7$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_7x7-Ljpeg12_idct_7x7$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_7x7() {
	__asm__(".symbol_resolver _jpeg12_idct_7x7");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_7x7;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_7x7");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_9x9 = { 0, "jpeg12_idct_9x9" };
extern void __elf_lazy_jpeg12_idct_9x9(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_9x9\n___elf_lazy_jpeg12_idct_9x9:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_9x9@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_9x9@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_9x9 = { 0, "jpeg12_idct_9x9" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_9x9\n_jpeg12_idct_9x9:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_9x9$pb\nLjpeg12_idct_9x9$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_9x9-Ljpeg12_idct_9x9$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_9x9-Ljpeg12_idct_9x9$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_9x9() {
	__asm__(".symbol_resolver _jpeg12_idct_9x9");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_9x9;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_9x9");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_float = { 0, "jpeg12_idct_float" };
extern void __elf_lazy_jpeg12_idct_float(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_float\n___elf_lazy_jpeg12_idct_float:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_float@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_float@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_float = { 0, "jpeg12_idct_float" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_float\n_jpeg12_idct_float:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_float$pb\nLjpeg12_idct_float$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_float-Ljpeg12_idct_float$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_float-Ljpeg12_idct_float$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_float() {
	__asm__(".symbol_resolver _jpeg12_idct_float");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_float;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_float");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_ifast = { 0, "jpeg12_idct_ifast" };
extern void __elf_lazy_jpeg12_idct_ifast(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_ifast\n___elf_lazy_jpeg12_idct_ifast:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_ifast@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_ifast@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_ifast = { 0, "jpeg12_idct_ifast" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_ifast\n_jpeg12_idct_ifast:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_ifast$pb\nLjpeg12_idct_ifast$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_ifast-Ljpeg12_idct_ifast$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_ifast-Ljpeg12_idct_ifast$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_ifast() {
	__asm__(".symbol_resolver _jpeg12_idct_ifast");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_ifast;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_ifast");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_islow = { 0, "jpeg12_idct_islow" };
extern void __elf_lazy_jpeg12_idct_islow(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_idct_islow\n___elf_lazy_jpeg12_idct_islow:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_idct_islow@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_idct_islow@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_idct_islow = { 0, "jpeg12_idct_islow" };
__asm__(".text\n.align 2\n.globl _jpeg12_idct_islow\n_jpeg12_idct_islow:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_idct_islow$pb\nLjpeg12_idct_islow$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_idct_islow-Ljpeg12_idct_islow$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_idct_islow-Ljpeg12_idct_islow$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_idct_islow() {
	__asm__(".symbol_resolver _jpeg12_idct_islow");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_idct_islow;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_idct_islow");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_read_raw_data = { 0, "jpeg12_read_raw_data" };
extern void __elf_lazy_jpeg12_read_raw_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_read_raw_data\n___elf_lazy_jpeg12_read_raw_data:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_read_raw_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_read_raw_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_read_raw_data = { 0, "jpeg12_read_raw_data" };
__asm__(".text\n.align 2\n.globl _jpeg12_read_raw_data\n_jpeg12_read_raw_data:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_read_raw_data$pb\nLjpeg12_read_raw_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_read_raw_data-Ljpeg12_read_raw_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_read_raw_data-Ljpeg12_read_raw_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_read_raw_data() {
	__asm__(".symbol_resolver _jpeg12_read_raw_data");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_read_raw_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_read_raw_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_read_scanlines = { 0, "jpeg12_read_scanlines" };
extern void __elf_lazy_jpeg12_read_scanlines(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_read_scanlines\n___elf_lazy_jpeg12_read_scanlines:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_read_scanlines@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_read_scanlines@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_read_scanlines = { 0, "jpeg12_read_scanlines" };
__asm__(".text\n.align 2\n.globl _jpeg12_read_scanlines\n_jpeg12_read_scanlines:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_read_scanlines$pb\nLjpeg12_read_scanlines$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_read_scanlines-Ljpeg12_read_scanlines$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_read_scanlines-Ljpeg12_read_scanlines$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_read_scanlines() {
	__asm__(".symbol_resolver _jpeg12_read_scanlines");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_read_scanlines;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_read_scanlines");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_skip_scanlines = { 0, "jpeg12_skip_scanlines" };
extern void __elf_lazy_jpeg12_skip_scanlines(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_skip_scanlines\n___elf_lazy_jpeg12_skip_scanlines:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_skip_scanlines@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_skip_scanlines@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_skip_scanlines = { 0, "jpeg12_skip_scanlines" };
__asm__(".text\n.align 2\n.globl _jpeg12_skip_scanlines\n_jpeg12_skip_scanlines:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_skip_scanlines$pb\nLjpeg12_skip_scanlines$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_skip_scanlines-Ljpeg12_skip_scanlines$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_skip_scanlines-Ljpeg12_skip_scanlines$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_skip_scanlines() {
	__asm__(".symbol_resolver _jpeg12_skip_scanlines");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_skip_scanlines;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_skip_scanlines");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_write_raw_data = { 0, "jpeg12_write_raw_data" };
extern void __elf_lazy_jpeg12_write_raw_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_write_raw_data\n___elf_lazy_jpeg12_write_raw_data:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_write_raw_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_write_raw_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_write_raw_data = { 0, "jpeg12_write_raw_data" };
__asm__(".text\n.align 2\n.globl _jpeg12_write_raw_data\n_jpeg12_write_raw_data:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_write_raw_data$pb\nLjpeg12_write_raw_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_write_raw_data-Ljpeg12_write_raw_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_write_raw_data-Ljpeg12_write_raw_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_write_raw_data() {
	__asm__(".symbol_resolver _jpeg12_write_raw_data");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_write_raw_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_write_raw_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_write_scanlines = { 0, "jpeg12_write_scanlines" };
extern void __elf_lazy_jpeg12_write_scanlines(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg12_write_scanlines\n___elf_lazy_jpeg12_write_scanlines:\n\tadrp x16, ___elf_lazy_symbol_jpeg12_write_scanlines@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg12_write_scanlines@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg12_write_scanlines = { 0, "jpeg12_write_scanlines" };
__asm__(".text\n.align 2\n.globl _jpeg12_write_scanlines\n_jpeg12_write_scanlines:\n\tmflr r0\n\tbcl 20, 31, Ljpeg12_write_scanlines$pb\nLjpeg12_write_scanlines$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg12_write_scanlines-Ljpeg12_write_scanlines$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg12_write_scanlines-Ljpeg12_write_scanlines$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg12_write_scanlines() {
	__asm__(".symbol_resolver _jpeg12_write_scanlines");
#if defined(__arm64__)
	return __elf_lazy_jpeg12_write_scanlines;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg12_write_scanlines");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg16_read_scanlines = { 0, "jpeg16_read_scanlines" };
extern void __elf_lazy_jpeg16_read_scanlines(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg16_read_scanlines\n___elf_lazy_jpeg16_read_scanlines:\n\tadrp x16, ___elf_lazy_symbol_jpeg16_read_scanlines@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg16_read_scanlines@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg16_read_scanlines = { 0, "jpeg16_read_scanlines" };
__asm__(".text\n.align 2\n.globl _jpeg16_read_scanlines\n_jpeg16_read_scanlines:\n\tmflr r0\n\tbcl 20, 31, Ljpeg16_read_scanlines$pb\nLjpeg16_read_scanlines$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg16_read_scanlines-Ljpeg16_read_scanlines$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg16_read_scanlines-Ljpeg16_read_scanlines$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg16_read_scanlines() {
	__asm__(".symbol_resolver _jpeg16_read_scanlines");
#if defined(__arm64__)
	return __elf_lazy_jpeg16_read_scanlines;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg16_read_scanlines");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg16_write_scanlines = { 0, "jpeg16_write_scanlines" };
extern void __elf_lazy_jpeg16_write_scanlines(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg16_write_scanlines\n___elf_lazy_jpeg16_write_scanlines:\n\tadrp x16, ___elf_lazy_symbol_jpeg16_write_scanlines@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg16_write_scanlines@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg16_write_scanlines = { 0, "jpeg16_write_scanlines" };
__asm__(".text\n.align 2\n.globl _jpeg16_write_scanlines\n_jpeg16_write_scanlines:\n\tmflr r0\n\tbcl 20, 31, Ljpeg16_write_scanlines$pb\nLjpeg16_write_scanlines$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg16_write_scanlines-Ljpeg16_write_scanlines$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg16_write_scanlines-Ljpeg16_write_scanlines$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg16_write_scanlines() {
	__asm__(".symbol_resolver _jpeg16_write_scanlines");
#if defined(__arm64__)
	return __elf_lazy_jpeg16_write_scanlines;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg16_write_scanlines");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_CreateCompress = { 0, "jpeg_CreateCompress" };
extern void __elf_lazy_jpeg_CreateCompress(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_CreateCompress\n___elf_lazy_jpeg_CreateCompress:\n\tadrp x16, ___elf_lazy_symbol_jpeg_CreateCompress@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_CreateCompress@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_CreateCompress = { 0, "jpeg_CreateCompress" };
__asm__(".text\n.align 2\n.globl _jpeg_CreateCompress\n_jpeg_CreateCompress:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_CreateCompress$pb\nLjpeg_CreateCompress$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_CreateCompress-Ljpeg_CreateCompress$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_CreateCompress-Ljpeg_CreateCompress$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_CreateCompress() {
	__asm__(".symbol_resolver _jpeg_CreateCompress");
#if defined(__arm64__)
	return __elf_lazy_jpeg_CreateCompress;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_CreateCompress");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_CreateDecompress = { 0, "jpeg_CreateDecompress" };
extern void __elf_lazy_jpeg_CreateDecompress(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_CreateDecompress\n___elf_lazy_jpeg_CreateDecompress:\n\tadrp x16, ___elf_lazy_symbol_jpeg_CreateDecompress@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_CreateDecompress@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_CreateDecompress = { 0, "jpeg_CreateDecompress" };
__asm__(".text\n.align 2\n.globl _jpeg_CreateDecompress\n_jpeg_CreateDecompress:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_CreateDecompress$pb\nLjpeg_CreateDecompress$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_CreateDecompress-Ljpeg_CreateDecompress$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_CreateDecompress-Ljpeg_CreateDecompress$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_CreateDecompress() {
	__asm__(".symbol_resolver _jpeg_CreateDecompress");
#if defined(__arm64__)
	return __elf_lazy_jpeg_CreateDecompress;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_CreateDecompress");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_abort = { 0, "jpeg_abort" };
extern void __elf_lazy_jpeg_abort(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_abort\n___elf_lazy_jpeg_abort:\n\tadrp x16, ___elf_lazy_symbol_jpeg_abort@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_abort@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_abort = { 0, "jpeg_abort" };
__asm__(".text\n.align 2\n.globl _jpeg_abort\n_jpeg_abort:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_abort$pb\nLjpeg_abort$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_abort-Ljpeg_abort$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_abort-Ljpeg_abort$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_abort() {
	__asm__(".symbol_resolver _jpeg_abort");
#if defined(__arm64__)
	return __elf_lazy_jpeg_abort;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_abort");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_abort_compress = { 0, "jpeg_abort_compress" };
extern void __elf_lazy_jpeg_abort_compress(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_abort_compress\n___elf_lazy_jpeg_abort_compress:\n\tadrp x16, ___elf_lazy_symbol_jpeg_abort_compress@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_abort_compress@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_abort_compress = { 0, "jpeg_abort_compress" };
__asm__(".text\n.align 2\n.globl _jpeg_abort_compress\n_jpeg_abort_compress:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_abort_compress$pb\nLjpeg_abort_compress$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_abort_compress-Ljpeg_abort_compress$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_abort_compress-Ljpeg_abort_compress$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_abort_compress() {
	__asm__(".symbol_resolver _jpeg_abort_compress");
#if defined(__arm64__)
	return __elf_lazy_jpeg_abort_compress;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_abort_compress");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_abort_decompress = { 0, "jpeg_abort_decompress" };
extern void __elf_lazy_jpeg_abort_decompress(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_abort_decompress\n___elf_lazy_jpeg_abort_decompress:\n\tadrp x16, ___elf_lazy_symbol_jpeg_abort_decompress@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_abort_decompress@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_abort_decompress = { 0, "jpeg_abort_decompress" };
__asm__(".text\n.align 2\n.globl _jpeg_abort_decompress\n_jpeg_abort_decompress:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_abort_decompress$pb\nLjpeg_abort_decompress$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_abort_decompress-Ljpeg_abort_decompress$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_abort_decompress-Ljpeg_abort_decompress$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_abort_decompress() {
	__asm__(".symbol_resolver _jpeg_abort_decompress");
#if defined(__arm64__)
	return __elf_lazy_jpeg_abort_decompress;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_abort_decompress");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_add_quant_table = { 0, "jpeg_add_quant_table" };
extern void __elf_lazy_jpeg_add_quant_table(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_add_quant_table\n___elf_lazy_jpeg_add_quant_table:\n\tadrp x16, ___elf_lazy_symbol_jpeg_add_quant_table@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_add_quant_table@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_add_quant_table = { 0, "jpeg_add_quant_table" };
__asm__(".text\n.align 2\n.globl _jpeg_add_quant_table\n_jpeg_add_quant_table:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_add_quant_table$pb\nLjpeg_add_quant_table$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_add_quant_table-Ljpeg_add_quant_table$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_add_quant_table-Ljpeg_add_quant_table$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_add_quant_table() {
	__asm__(".symbol_resolver _jpeg_add_quant_table");
#if defined(__arm64__)
	return __elf_lazy_jpeg_add_quant_table;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_add_quant_table");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_alloc_huff_table = { 0, "jpeg_alloc_huff_table" };
extern void __elf_lazy_jpeg_alloc_huff_table(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_alloc_huff_table\n___elf_lazy_jpeg_alloc_huff_table:\n\tadrp x16, ___elf_lazy_symbol_jpeg_alloc_huff_table@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_alloc_huff_table@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_alloc_huff_table = { 0, "jpeg_alloc_huff_table" };
__asm__(".text\n.align 2\n.globl _jpeg_alloc_huff_table\n_jpeg_alloc_huff_table:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_alloc_huff_table$pb\nLjpeg_alloc_huff_table$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_alloc_huff_table-Ljpeg_alloc_huff_table$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_alloc_huff_table-Ljpeg_alloc_huff_table$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_alloc_huff_table() {
	__asm__(".symbol_resolver _jpeg_alloc_huff_table");
#if defined(__arm64__)
	return __elf_lazy_jpeg_alloc_huff_table;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_alloc_huff_table");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_alloc_quant_table = { 0, "jpeg_alloc_quant_table" };
extern void __elf_lazy_jpeg_alloc_quant_table(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_alloc_quant_table\n___elf_lazy_jpeg_alloc_quant_table:\n\tadrp x16, ___elf_lazy_symbol_jpeg_alloc_quant_table@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_alloc_quant_table@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_alloc_quant_table = { 0, "jpeg_alloc_quant_table" };
__asm__(".text\n.align 2\n.globl _jpeg_alloc_quant_table\n_jpeg_alloc_quant_table:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_alloc_quant_table$pb\nLjpeg_alloc_quant_table$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_alloc_quant_table-Ljpeg_alloc_quant_table$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_alloc_quant_table-Ljpeg_alloc_quant_table$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_alloc_quant_table() {
	__asm__(".symbol_resolver _jpeg_alloc_quant_table");
#if defined(__arm64__)
	return __elf_lazy_jpeg_alloc_quant_table;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_alloc_quant_table");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_calc_output_dimensions = { 0, "jpeg_calc_output_dimensions" };
extern void __elf_lazy_jpeg_calc_output_dimensions(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_calc_output_dimensions\n___elf_lazy_jpeg_calc_output_dimensions:\n\tadrp x16, ___elf_lazy_symbol_jpeg_calc_output_dimensions@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_calc_output_dimensions@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_calc_output_dimensions = { 0, "jpeg_calc_output_dimensions" };
__asm__(".text\n.align 2\n.globl _jpeg_calc_output_dimensions\n_jpeg_calc_output_dimensions:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_calc_output_dimensions$pb\nLjpeg_calc_output_dimensions$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_calc_output_dimensions-Ljpeg_calc_output_dimensions$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_calc_output_dimensions-Ljpeg_calc_output_dimensions$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_calc_output_dimensions() {
	__asm__(".symbol_resolver _jpeg_calc_output_dimensions");
#if defined(__arm64__)
	return __elf_lazy_jpeg_calc_output_dimensions;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_calc_output_dimensions");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_consume_input = { 0, "jpeg_consume_input" };
extern void __elf_lazy_jpeg_consume_input(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_consume_input\n___elf_lazy_jpeg_consume_input:\n\tadrp x16, ___elf_lazy_symbol_jpeg_consume_input@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_consume_input@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_consume_input = { 0, "jpeg_consume_input" };
__asm__(".text\n.align 2\n.globl _jpeg_consume_input\n_jpeg_consume_input:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_consume_input$pb\nLjpeg_consume_input$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_consume_input-Ljpeg_consume_input$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_consume_input-Ljpeg_consume_input$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_consume_input() {
	__asm__(".symbol_resolver _jpeg_consume_input");
#if defined(__arm64__)
	return __elf_lazy_jpeg_consume_input;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_consume_input");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_copy_critical_parameters = { 0, "jpeg_copy_critical_parameters" };
extern void __elf_lazy_jpeg_copy_critical_parameters(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_copy_critical_parameters\n___elf_lazy_jpeg_copy_critical_parameters:\n\tadrp x16, ___elf_lazy_symbol_jpeg_copy_critical_parameters@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_copy_critical_parameters@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_copy_critical_parameters = { 0, "jpeg_copy_critical_parameters" };
__asm__(".text\n.align 2\n.globl _jpeg_copy_critical_parameters\n_jpeg_copy_critical_parameters:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_copy_critical_parameters$pb\nLjpeg_copy_critical_parameters$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_copy_critical_parameters-Ljpeg_copy_critical_parameters$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_copy_critical_parameters-Ljpeg_copy_critical_parameters$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_copy_critical_parameters() {
	__asm__(".symbol_resolver _jpeg_copy_critical_parameters");
#if defined(__arm64__)
	return __elf_lazy_jpeg_copy_critical_parameters;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_copy_critical_parameters");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_crop_scanline = { 0, "jpeg_crop_scanline" };
extern void __elf_lazy_jpeg_crop_scanline(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_crop_scanline\n___elf_lazy_jpeg_crop_scanline:\n\tadrp x16, ___elf_lazy_symbol_jpeg_crop_scanline@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_crop_scanline@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_crop_scanline = { 0, "jpeg_crop_scanline" };
__asm__(".text\n.align 2\n.globl _jpeg_crop_scanline\n_jpeg_crop_scanline:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_crop_scanline$pb\nLjpeg_crop_scanline$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_crop_scanline-Ljpeg_crop_scanline$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_crop_scanline-Ljpeg_crop_scanline$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_crop_scanline() {
	__asm__(".symbol_resolver _jpeg_crop_scanline");
#if defined(__arm64__)
	return __elf_lazy_jpeg_crop_scanline;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_crop_scanline");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_default_colorspace = { 0, "jpeg_default_colorspace" };
extern void __elf_lazy_jpeg_default_colorspace(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_default_colorspace\n___elf_lazy_jpeg_default_colorspace:\n\tadrp x16, ___elf_lazy_symbol_jpeg_default_colorspace@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_default_colorspace@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_default_colorspace = { 0, "jpeg_default_colorspace" };
__asm__(".text\n.align 2\n.globl _jpeg_default_colorspace\n_jpeg_default_colorspace:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_default_colorspace$pb\nLjpeg_default_colorspace$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_default_colorspace-Ljpeg_default_colorspace$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_default_colorspace-Ljpeg_default_colorspace$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_default_colorspace() {
	__asm__(".symbol_resolver _jpeg_default_colorspace");
#if defined(__arm64__)
	return __elf_lazy_jpeg_default_colorspace;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_default_colorspace");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_destroy = { 0, "jpeg_destroy" };
extern void __elf_lazy_jpeg_destroy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_destroy\n___elf_lazy_jpeg_destroy:\n\tadrp x16, ___elf_lazy_symbol_jpeg_destroy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_destroy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_destroy = { 0, "jpeg_destroy" };
__asm__(".text\n.align 2\n.globl _jpeg_destroy\n_jpeg_destroy:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_destroy$pb\nLjpeg_destroy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_destroy-Ljpeg_destroy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_destroy-Ljpeg_destroy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_destroy() {
	__asm__(".symbol_resolver _jpeg_destroy");
#if defined(__arm64__)
	return __elf_lazy_jpeg_destroy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_destroy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_destroy_compress = { 0, "jpeg_destroy_compress" };
extern void __elf_lazy_jpeg_destroy_compress(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_destroy_compress\n___elf_lazy_jpeg_destroy_compress:\n\tadrp x16, ___elf_lazy_symbol_jpeg_destroy_compress@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_destroy_compress@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_destroy_compress = { 0, "jpeg_destroy_compress" };
__asm__(".text\n.align 2\n.globl _jpeg_destroy_compress\n_jpeg_destroy_compress:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_destroy_compress$pb\nLjpeg_destroy_compress$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_destroy_compress-Ljpeg_destroy_compress$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_destroy_compress-Ljpeg_destroy_compress$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_destroy_compress() {
	__asm__(".symbol_resolver _jpeg_destroy_compress");
#if defined(__arm64__)
	return __elf_lazy_jpeg_destroy_compress;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_destroy_compress");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_destroy_decompress = { 0, "jpeg_destroy_decompress" };
extern void __elf_lazy_jpeg_destroy_decompress(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_destroy_decompress\n___elf_lazy_jpeg_destroy_decompress:\n\tadrp x16, ___elf_lazy_symbol_jpeg_destroy_decompress@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_destroy_decompress@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_destroy_decompress = { 0, "jpeg_destroy_decompress" };
__asm__(".text\n.align 2\n.globl _jpeg_destroy_decompress\n_jpeg_destroy_decompress:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_destroy_decompress$pb\nLjpeg_destroy_decompress$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_destroy_decompress-Ljpeg_destroy_decompress$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_destroy_decompress-Ljpeg_destroy_decompress$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_destroy_decompress() {
	__asm__(".symbol_resolver _jpeg_destroy_decompress");
#if defined(__arm64__)
	return __elf_lazy_jpeg_destroy_decompress;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_destroy_decompress");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_enable_lossless = { 0, "jpeg_enable_lossless" };
extern void __elf_lazy_jpeg_enable_lossless(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_enable_lossless\n___elf_lazy_jpeg_enable_lossless:\n\tadrp x16, ___elf_lazy_symbol_jpeg_enable_lossless@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_enable_lossless@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_enable_lossless = { 0, "jpeg_enable_lossless" };
__asm__(".text\n.align 2\n.globl _jpeg_enable_lossless\n_jpeg_enable_lossless:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_enable_lossless$pb\nLjpeg_enable_lossless$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_enable_lossless-Ljpeg_enable_lossless$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_enable_lossless-Ljpeg_enable_lossless$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_enable_lossless() {
	__asm__(".symbol_resolver _jpeg_enable_lossless");
#if defined(__arm64__)
	return __elf_lazy_jpeg_enable_lossless;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_enable_lossless");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_fdct_float = { 0, "jpeg_fdct_float" };
extern void __elf_lazy_jpeg_fdct_float(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_fdct_float\n___elf_lazy_jpeg_fdct_float:\n\tadrp x16, ___elf_lazy_symbol_jpeg_fdct_float@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_fdct_float@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_fdct_float = { 0, "jpeg_fdct_float" };
__asm__(".text\n.align 2\n.globl _jpeg_fdct_float\n_jpeg_fdct_float:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_fdct_float$pb\nLjpeg_fdct_float$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_fdct_float-Ljpeg_fdct_float$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_fdct_float-Ljpeg_fdct_float$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_fdct_float() {
	__asm__(".symbol_resolver _jpeg_fdct_float");
#if defined(__arm64__)
	return __elf_lazy_jpeg_fdct_float;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_fdct_float");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_fdct_ifast = { 0, "jpeg_fdct_ifast" };
extern void __elf_lazy_jpeg_fdct_ifast(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_fdct_ifast\n___elf_lazy_jpeg_fdct_ifast:\n\tadrp x16, ___elf_lazy_symbol_jpeg_fdct_ifast@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_fdct_ifast@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_fdct_ifast = { 0, "jpeg_fdct_ifast" };
__asm__(".text\n.align 2\n.globl _jpeg_fdct_ifast\n_jpeg_fdct_ifast:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_fdct_ifast$pb\nLjpeg_fdct_ifast$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_fdct_ifast-Ljpeg_fdct_ifast$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_fdct_ifast-Ljpeg_fdct_ifast$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_fdct_ifast() {
	__asm__(".symbol_resolver _jpeg_fdct_ifast");
#if defined(__arm64__)
	return __elf_lazy_jpeg_fdct_ifast;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_fdct_ifast");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_fdct_islow = { 0, "jpeg_fdct_islow" };
extern void __elf_lazy_jpeg_fdct_islow(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_fdct_islow\n___elf_lazy_jpeg_fdct_islow:\n\tadrp x16, ___elf_lazy_symbol_jpeg_fdct_islow@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_fdct_islow@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_fdct_islow = { 0, "jpeg_fdct_islow" };
__asm__(".text\n.align 2\n.globl _jpeg_fdct_islow\n_jpeg_fdct_islow:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_fdct_islow$pb\nLjpeg_fdct_islow$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_fdct_islow-Ljpeg_fdct_islow$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_fdct_islow-Ljpeg_fdct_islow$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_fdct_islow() {
	__asm__(".symbol_resolver _jpeg_fdct_islow");
#if defined(__arm64__)
	return __elf_lazy_jpeg_fdct_islow;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_fdct_islow");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_fill_bit_buffer = { 0, "jpeg_fill_bit_buffer" };
extern void __elf_lazy_jpeg_fill_bit_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_fill_bit_buffer\n___elf_lazy_jpeg_fill_bit_buffer:\n\tadrp x16, ___elf_lazy_symbol_jpeg_fill_bit_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_fill_bit_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_fill_bit_buffer = { 0, "jpeg_fill_bit_buffer" };
__asm__(".text\n.align 2\n.globl _jpeg_fill_bit_buffer\n_jpeg_fill_bit_buffer:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_fill_bit_buffer$pb\nLjpeg_fill_bit_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_fill_bit_buffer-Ljpeg_fill_bit_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_fill_bit_buffer-Ljpeg_fill_bit_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_fill_bit_buffer() {
	__asm__(".symbol_resolver _jpeg_fill_bit_buffer");
#if defined(__arm64__)
	return __elf_lazy_jpeg_fill_bit_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_fill_bit_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_finish_compress = { 0, "jpeg_finish_compress" };
extern void __elf_lazy_jpeg_finish_compress(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_finish_compress\n___elf_lazy_jpeg_finish_compress:\n\tadrp x16, ___elf_lazy_symbol_jpeg_finish_compress@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_finish_compress@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_finish_compress = { 0, "jpeg_finish_compress" };
__asm__(".text\n.align 2\n.globl _jpeg_finish_compress\n_jpeg_finish_compress:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_finish_compress$pb\nLjpeg_finish_compress$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_finish_compress-Ljpeg_finish_compress$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_finish_compress-Ljpeg_finish_compress$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_finish_compress() {
	__asm__(".symbol_resolver _jpeg_finish_compress");
#if defined(__arm64__)
	return __elf_lazy_jpeg_finish_compress;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_finish_compress");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_finish_decompress = { 0, "jpeg_finish_decompress" };
extern void __elf_lazy_jpeg_finish_decompress(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_finish_decompress\n___elf_lazy_jpeg_finish_decompress:\n\tadrp x16, ___elf_lazy_symbol_jpeg_finish_decompress@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_finish_decompress@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_finish_decompress = { 0, "jpeg_finish_decompress" };
__asm__(".text\n.align 2\n.globl _jpeg_finish_decompress\n_jpeg_finish_decompress:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_finish_decompress$pb\nLjpeg_finish_decompress$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_finish_decompress-Ljpeg_finish_decompress$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_finish_decompress-Ljpeg_finish_decompress$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_finish_decompress() {
	__asm__(".symbol_resolver _jpeg_finish_decompress");
#if defined(__arm64__)
	return __elf_lazy_jpeg_finish_decompress;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_finish_decompress");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_finish_output = { 0, "jpeg_finish_output" };
extern void __elf_lazy_jpeg_finish_output(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_finish_output\n___elf_lazy_jpeg_finish_output:\n\tadrp x16, ___elf_lazy_symbol_jpeg_finish_output@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_finish_output@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_finish_output = { 0, "jpeg_finish_output" };
__asm__(".text\n.align 2\n.globl _jpeg_finish_output\n_jpeg_finish_output:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_finish_output$pb\nLjpeg_finish_output$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_finish_output-Ljpeg_finish_output$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_finish_output-Ljpeg_finish_output$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_finish_output() {
	__asm__(".symbol_resolver _jpeg_finish_output");
#if defined(__arm64__)
	return __elf_lazy_jpeg_finish_output;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_finish_output");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_free_large = { 0, "jpeg_free_large" };
extern void __elf_lazy_jpeg_free_large(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_free_large\n___elf_lazy_jpeg_free_large:\n\tadrp x16, ___elf_lazy_symbol_jpeg_free_large@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_free_large@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_free_large = { 0, "jpeg_free_large" };
__asm__(".text\n.align 2\n.globl _jpeg_free_large\n_jpeg_free_large:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_free_large$pb\nLjpeg_free_large$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_free_large-Ljpeg_free_large$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_free_large-Ljpeg_free_large$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_free_large() {
	__asm__(".symbol_resolver _jpeg_free_large");
#if defined(__arm64__)
	return __elf_lazy_jpeg_free_large;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_free_large");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_free_small = { 0, "jpeg_free_small" };
extern void __elf_lazy_jpeg_free_small(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_free_small\n___elf_lazy_jpeg_free_small:\n\tadrp x16, ___elf_lazy_symbol_jpeg_free_small@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_free_small@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_free_small = { 0, "jpeg_free_small" };
__asm__(".text\n.align 2\n.globl _jpeg_free_small\n_jpeg_free_small:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_free_small$pb\nLjpeg_free_small$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_free_small-Ljpeg_free_small$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_free_small-Ljpeg_free_small$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_free_small() {
	__asm__(".symbol_resolver _jpeg_free_small");
#if defined(__arm64__)
	return __elf_lazy_jpeg_free_small;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_free_small");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_gen_optimal_table = { 0, "jpeg_gen_optimal_table" };
extern void __elf_lazy_jpeg_gen_optimal_table(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_gen_optimal_table\n___elf_lazy_jpeg_gen_optimal_table:\n\tadrp x16, ___elf_lazy_symbol_jpeg_gen_optimal_table@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_gen_optimal_table@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_gen_optimal_table = { 0, "jpeg_gen_optimal_table" };
__asm__(".text\n.align 2\n.globl _jpeg_gen_optimal_table\n_jpeg_gen_optimal_table:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_gen_optimal_table$pb\nLjpeg_gen_optimal_table$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_gen_optimal_table-Ljpeg_gen_optimal_table$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_gen_optimal_table-Ljpeg_gen_optimal_table$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_gen_optimal_table() {
	__asm__(".symbol_resolver _jpeg_gen_optimal_table");
#if defined(__arm64__)
	return __elf_lazy_jpeg_gen_optimal_table;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_gen_optimal_table");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_get_large = { 0, "jpeg_get_large" };
extern void __elf_lazy_jpeg_get_large(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_get_large\n___elf_lazy_jpeg_get_large:\n\tadrp x16, ___elf_lazy_symbol_jpeg_get_large@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_get_large@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_get_large = { 0, "jpeg_get_large" };
__asm__(".text\n.align 2\n.globl _jpeg_get_large\n_jpeg_get_large:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_get_large$pb\nLjpeg_get_large$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_get_large-Ljpeg_get_large$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_get_large-Ljpeg_get_large$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_get_large() {
	__asm__(".symbol_resolver _jpeg_get_large");
#if defined(__arm64__)
	return __elf_lazy_jpeg_get_large;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_get_large");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_get_small = { 0, "jpeg_get_small" };
extern void __elf_lazy_jpeg_get_small(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_get_small\n___elf_lazy_jpeg_get_small:\n\tadrp x16, ___elf_lazy_symbol_jpeg_get_small@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_get_small@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_get_small = { 0, "jpeg_get_small" };
__asm__(".text\n.align 2\n.globl _jpeg_get_small\n_jpeg_get_small:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_get_small$pb\nLjpeg_get_small$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_get_small-Ljpeg_get_small$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_get_small-Ljpeg_get_small$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_get_small() {
	__asm__(".symbol_resolver _jpeg_get_small");
#if defined(__arm64__)
	return __elf_lazy_jpeg_get_small;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_get_small");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_has_multiple_scans = { 0, "jpeg_has_multiple_scans" };
extern void __elf_lazy_jpeg_has_multiple_scans(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_has_multiple_scans\n___elf_lazy_jpeg_has_multiple_scans:\n\tadrp x16, ___elf_lazy_symbol_jpeg_has_multiple_scans@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_has_multiple_scans@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_has_multiple_scans = { 0, "jpeg_has_multiple_scans" };
__asm__(".text\n.align 2\n.globl _jpeg_has_multiple_scans\n_jpeg_has_multiple_scans:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_has_multiple_scans$pb\nLjpeg_has_multiple_scans$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_has_multiple_scans-Ljpeg_has_multiple_scans$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_has_multiple_scans-Ljpeg_has_multiple_scans$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_has_multiple_scans() {
	__asm__(".symbol_resolver _jpeg_has_multiple_scans");
#if defined(__arm64__)
	return __elf_lazy_jpeg_has_multiple_scans;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_has_multiple_scans");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_huff_decode = { 0, "jpeg_huff_decode" };
extern void __elf_lazy_jpeg_huff_decode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_huff_decode\n___elf_lazy_jpeg_huff_decode:\n\tadrp x16, ___elf_lazy_symbol_jpeg_huff_decode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_huff_decode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_huff_decode = { 0, "jpeg_huff_decode" };
__asm__(".text\n.align 2\n.globl _jpeg_huff_decode\n_jpeg_huff_decode:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_huff_decode$pb\nLjpeg_huff_decode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_huff_decode-Ljpeg_huff_decode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_huff_decode-Ljpeg_huff_decode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_huff_decode() {
	__asm__(".symbol_resolver _jpeg_huff_decode");
#if defined(__arm64__)
	return __elf_lazy_jpeg_huff_decode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_huff_decode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_10x10 = { 0, "jpeg_idct_10x10" };
extern void __elf_lazy_jpeg_idct_10x10(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_10x10\n___elf_lazy_jpeg_idct_10x10:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_10x10@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_10x10@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_10x10 = { 0, "jpeg_idct_10x10" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_10x10\n_jpeg_idct_10x10:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_10x10$pb\nLjpeg_idct_10x10$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_10x10-Ljpeg_idct_10x10$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_10x10-Ljpeg_idct_10x10$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_10x10() {
	__asm__(".symbol_resolver _jpeg_idct_10x10");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_10x10;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_10x10");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_11x11 = { 0, "jpeg_idct_11x11" };
extern void __elf_lazy_jpeg_idct_11x11(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_11x11\n___elf_lazy_jpeg_idct_11x11:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_11x11@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_11x11@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_11x11 = { 0, "jpeg_idct_11x11" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_11x11\n_jpeg_idct_11x11:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_11x11$pb\nLjpeg_idct_11x11$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_11x11-Ljpeg_idct_11x11$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_11x11-Ljpeg_idct_11x11$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_11x11() {
	__asm__(".symbol_resolver _jpeg_idct_11x11");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_11x11;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_11x11");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_12x12 = { 0, "jpeg_idct_12x12" };
extern void __elf_lazy_jpeg_idct_12x12(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_12x12\n___elf_lazy_jpeg_idct_12x12:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_12x12@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_12x12@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_12x12 = { 0, "jpeg_idct_12x12" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_12x12\n_jpeg_idct_12x12:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_12x12$pb\nLjpeg_idct_12x12$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_12x12-Ljpeg_idct_12x12$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_12x12-Ljpeg_idct_12x12$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_12x12() {
	__asm__(".symbol_resolver _jpeg_idct_12x12");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_12x12;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_12x12");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_13x13 = { 0, "jpeg_idct_13x13" };
extern void __elf_lazy_jpeg_idct_13x13(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_13x13\n___elf_lazy_jpeg_idct_13x13:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_13x13@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_13x13@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_13x13 = { 0, "jpeg_idct_13x13" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_13x13\n_jpeg_idct_13x13:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_13x13$pb\nLjpeg_idct_13x13$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_13x13-Ljpeg_idct_13x13$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_13x13-Ljpeg_idct_13x13$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_13x13() {
	__asm__(".symbol_resolver _jpeg_idct_13x13");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_13x13;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_13x13");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_14x14 = { 0, "jpeg_idct_14x14" };
extern void __elf_lazy_jpeg_idct_14x14(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_14x14\n___elf_lazy_jpeg_idct_14x14:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_14x14@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_14x14@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_14x14 = { 0, "jpeg_idct_14x14" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_14x14\n_jpeg_idct_14x14:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_14x14$pb\nLjpeg_idct_14x14$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_14x14-Ljpeg_idct_14x14$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_14x14-Ljpeg_idct_14x14$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_14x14() {
	__asm__(".symbol_resolver _jpeg_idct_14x14");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_14x14;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_14x14");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_15x15 = { 0, "jpeg_idct_15x15" };
extern void __elf_lazy_jpeg_idct_15x15(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_15x15\n___elf_lazy_jpeg_idct_15x15:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_15x15@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_15x15@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_15x15 = { 0, "jpeg_idct_15x15" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_15x15\n_jpeg_idct_15x15:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_15x15$pb\nLjpeg_idct_15x15$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_15x15-Ljpeg_idct_15x15$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_15x15-Ljpeg_idct_15x15$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_15x15() {
	__asm__(".symbol_resolver _jpeg_idct_15x15");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_15x15;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_15x15");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_16x16 = { 0, "jpeg_idct_16x16" };
extern void __elf_lazy_jpeg_idct_16x16(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_16x16\n___elf_lazy_jpeg_idct_16x16:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_16x16@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_16x16@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_16x16 = { 0, "jpeg_idct_16x16" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_16x16\n_jpeg_idct_16x16:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_16x16$pb\nLjpeg_idct_16x16$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_16x16-Ljpeg_idct_16x16$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_16x16-Ljpeg_idct_16x16$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_16x16() {
	__asm__(".symbol_resolver _jpeg_idct_16x16");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_16x16;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_16x16");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_1x1 = { 0, "jpeg_idct_1x1" };
extern void __elf_lazy_jpeg_idct_1x1(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_1x1\n___elf_lazy_jpeg_idct_1x1:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_1x1@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_1x1@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_1x1 = { 0, "jpeg_idct_1x1" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_1x1\n_jpeg_idct_1x1:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_1x1$pb\nLjpeg_idct_1x1$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_1x1-Ljpeg_idct_1x1$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_1x1-Ljpeg_idct_1x1$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_1x1() {
	__asm__(".symbol_resolver _jpeg_idct_1x1");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_1x1;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_1x1");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_2x2 = { 0, "jpeg_idct_2x2" };
extern void __elf_lazy_jpeg_idct_2x2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_2x2\n___elf_lazy_jpeg_idct_2x2:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_2x2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_2x2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_2x2 = { 0, "jpeg_idct_2x2" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_2x2\n_jpeg_idct_2x2:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_2x2$pb\nLjpeg_idct_2x2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_2x2-Ljpeg_idct_2x2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_2x2-Ljpeg_idct_2x2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_2x2() {
	__asm__(".symbol_resolver _jpeg_idct_2x2");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_2x2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_2x2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_3x3 = { 0, "jpeg_idct_3x3" };
extern void __elf_lazy_jpeg_idct_3x3(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_3x3\n___elf_lazy_jpeg_idct_3x3:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_3x3@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_3x3@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_3x3 = { 0, "jpeg_idct_3x3" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_3x3\n_jpeg_idct_3x3:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_3x3$pb\nLjpeg_idct_3x3$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_3x3-Ljpeg_idct_3x3$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_3x3-Ljpeg_idct_3x3$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_3x3() {
	__asm__(".symbol_resolver _jpeg_idct_3x3");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_3x3;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_3x3");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_4x4 = { 0, "jpeg_idct_4x4" };
extern void __elf_lazy_jpeg_idct_4x4(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_4x4\n___elf_lazy_jpeg_idct_4x4:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_4x4@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_4x4@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_4x4 = { 0, "jpeg_idct_4x4" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_4x4\n_jpeg_idct_4x4:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_4x4$pb\nLjpeg_idct_4x4$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_4x4-Ljpeg_idct_4x4$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_4x4-Ljpeg_idct_4x4$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_4x4() {
	__asm__(".symbol_resolver _jpeg_idct_4x4");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_4x4;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_4x4");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_5x5 = { 0, "jpeg_idct_5x5" };
extern void __elf_lazy_jpeg_idct_5x5(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_5x5\n___elf_lazy_jpeg_idct_5x5:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_5x5@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_5x5@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_5x5 = { 0, "jpeg_idct_5x5" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_5x5\n_jpeg_idct_5x5:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_5x5$pb\nLjpeg_idct_5x5$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_5x5-Ljpeg_idct_5x5$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_5x5-Ljpeg_idct_5x5$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_5x5() {
	__asm__(".symbol_resolver _jpeg_idct_5x5");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_5x5;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_5x5");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_6x6 = { 0, "jpeg_idct_6x6" };
extern void __elf_lazy_jpeg_idct_6x6(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_6x6\n___elf_lazy_jpeg_idct_6x6:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_6x6@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_6x6@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_6x6 = { 0, "jpeg_idct_6x6" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_6x6\n_jpeg_idct_6x6:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_6x6$pb\nLjpeg_idct_6x6$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_6x6-Ljpeg_idct_6x6$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_6x6-Ljpeg_idct_6x6$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_6x6() {
	__asm__(".symbol_resolver _jpeg_idct_6x6");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_6x6;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_6x6");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_7x7 = { 0, "jpeg_idct_7x7" };
extern void __elf_lazy_jpeg_idct_7x7(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_7x7\n___elf_lazy_jpeg_idct_7x7:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_7x7@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_7x7@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_7x7 = { 0, "jpeg_idct_7x7" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_7x7\n_jpeg_idct_7x7:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_7x7$pb\nLjpeg_idct_7x7$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_7x7-Ljpeg_idct_7x7$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_7x7-Ljpeg_idct_7x7$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_7x7() {
	__asm__(".symbol_resolver _jpeg_idct_7x7");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_7x7;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_7x7");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_9x9 = { 0, "jpeg_idct_9x9" };
extern void __elf_lazy_jpeg_idct_9x9(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_9x9\n___elf_lazy_jpeg_idct_9x9:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_9x9@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_9x9@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_9x9 = { 0, "jpeg_idct_9x9" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_9x9\n_jpeg_idct_9x9:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_9x9$pb\nLjpeg_idct_9x9$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_9x9-Ljpeg_idct_9x9$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_9x9-Ljpeg_idct_9x9$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_9x9() {
	__asm__(".symbol_resolver _jpeg_idct_9x9");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_9x9;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_9x9");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_float = { 0, "jpeg_idct_float" };
extern void __elf_lazy_jpeg_idct_float(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_float\n___elf_lazy_jpeg_idct_float:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_float@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_float@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_float = { 0, "jpeg_idct_float" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_float\n_jpeg_idct_float:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_float$pb\nLjpeg_idct_float$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_float-Ljpeg_idct_float$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_float-Ljpeg_idct_float$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_float() {
	__asm__(".symbol_resolver _jpeg_idct_float");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_float;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_float");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_ifast = { 0, "jpeg_idct_ifast" };
extern void __elf_lazy_jpeg_idct_ifast(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_ifast\n___elf_lazy_jpeg_idct_ifast:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_ifast@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_ifast@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_ifast = { 0, "jpeg_idct_ifast" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_ifast\n_jpeg_idct_ifast:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_ifast$pb\nLjpeg_idct_ifast$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_ifast-Ljpeg_idct_ifast$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_ifast-Ljpeg_idct_ifast$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_ifast() {
	__asm__(".symbol_resolver _jpeg_idct_ifast");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_ifast;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_ifast");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_islow = { 0, "jpeg_idct_islow" };
extern void __elf_lazy_jpeg_idct_islow(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_idct_islow\n___elf_lazy_jpeg_idct_islow:\n\tadrp x16, ___elf_lazy_symbol_jpeg_idct_islow@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_idct_islow@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_idct_islow = { 0, "jpeg_idct_islow" };
__asm__(".text\n.align 2\n.globl _jpeg_idct_islow\n_jpeg_idct_islow:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_idct_islow$pb\nLjpeg_idct_islow$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_idct_islow-Ljpeg_idct_islow$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_idct_islow-Ljpeg_idct_islow$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_idct_islow() {
	__asm__(".symbol_resolver _jpeg_idct_islow");
#if defined(__arm64__)
	return __elf_lazy_jpeg_idct_islow;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_idct_islow");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_input_complete = { 0, "jpeg_input_complete" };
extern void __elf_lazy_jpeg_input_complete(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_input_complete\n___elf_lazy_jpeg_input_complete:\n\tadrp x16, ___elf_lazy_symbol_jpeg_input_complete@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_input_complete@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_input_complete = { 0, "jpeg_input_complete" };
__asm__(".text\n.align 2\n.globl _jpeg_input_complete\n_jpeg_input_complete:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_input_complete$pb\nLjpeg_input_complete$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_input_complete-Ljpeg_input_complete$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_input_complete-Ljpeg_input_complete$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_input_complete() {
	__asm__(".symbol_resolver _jpeg_input_complete");
#if defined(__arm64__)
	return __elf_lazy_jpeg_input_complete;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_input_complete");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_make_c_derived_tbl = { 0, "jpeg_make_c_derived_tbl" };
extern void __elf_lazy_jpeg_make_c_derived_tbl(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_make_c_derived_tbl\n___elf_lazy_jpeg_make_c_derived_tbl:\n\tadrp x16, ___elf_lazy_symbol_jpeg_make_c_derived_tbl@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_make_c_derived_tbl@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_make_c_derived_tbl = { 0, "jpeg_make_c_derived_tbl" };
__asm__(".text\n.align 2\n.globl _jpeg_make_c_derived_tbl\n_jpeg_make_c_derived_tbl:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_make_c_derived_tbl$pb\nLjpeg_make_c_derived_tbl$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_make_c_derived_tbl-Ljpeg_make_c_derived_tbl$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_make_c_derived_tbl-Ljpeg_make_c_derived_tbl$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_make_c_derived_tbl() {
	__asm__(".symbol_resolver _jpeg_make_c_derived_tbl");
#if defined(__arm64__)
	return __elf_lazy_jpeg_make_c_derived_tbl;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_make_c_derived_tbl");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_make_d_derived_tbl = { 0, "jpeg_make_d_derived_tbl" };
extern void __elf_lazy_jpeg_make_d_derived_tbl(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_make_d_derived_tbl\n___elf_lazy_jpeg_make_d_derived_tbl:\n\tadrp x16, ___elf_lazy_symbol_jpeg_make_d_derived_tbl@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_make_d_derived_tbl@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_make_d_derived_tbl = { 0, "jpeg_make_d_derived_tbl" };
__asm__(".text\n.align 2\n.globl _jpeg_make_d_derived_tbl\n_jpeg_make_d_derived_tbl:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_make_d_derived_tbl$pb\nLjpeg_make_d_derived_tbl$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_make_d_derived_tbl-Ljpeg_make_d_derived_tbl$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_make_d_derived_tbl-Ljpeg_make_d_derived_tbl$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_make_d_derived_tbl() {
	__asm__(".symbol_resolver _jpeg_make_d_derived_tbl");
#if defined(__arm64__)
	return __elf_lazy_jpeg_make_d_derived_tbl;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_make_d_derived_tbl");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_mem_available = { 0, "jpeg_mem_available" };
extern void __elf_lazy_jpeg_mem_available(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_mem_available\n___elf_lazy_jpeg_mem_available:\n\tadrp x16, ___elf_lazy_symbol_jpeg_mem_available@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_mem_available@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_mem_available = { 0, "jpeg_mem_available" };
__asm__(".text\n.align 2\n.globl _jpeg_mem_available\n_jpeg_mem_available:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_mem_available$pb\nLjpeg_mem_available$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_mem_available-Ljpeg_mem_available$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_mem_available-Ljpeg_mem_available$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_mem_available() {
	__asm__(".symbol_resolver _jpeg_mem_available");
#if defined(__arm64__)
	return __elf_lazy_jpeg_mem_available;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_mem_available");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_mem_dest = { 0, "jpeg_mem_dest" };
extern void __elf_lazy_jpeg_mem_dest(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_mem_dest\n___elf_lazy_jpeg_mem_dest:\n\tadrp x16, ___elf_lazy_symbol_jpeg_mem_dest@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_mem_dest@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_mem_dest = { 0, "jpeg_mem_dest" };
__asm__(".text\n.align 2\n.globl _jpeg_mem_dest\n_jpeg_mem_dest:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_mem_dest$pb\nLjpeg_mem_dest$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_mem_dest-Ljpeg_mem_dest$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_mem_dest-Ljpeg_mem_dest$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_mem_dest() {
	__asm__(".symbol_resolver _jpeg_mem_dest");
#if defined(__arm64__)
	return __elf_lazy_jpeg_mem_dest;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_mem_dest");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_mem_init = { 0, "jpeg_mem_init" };
extern void __elf_lazy_jpeg_mem_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_mem_init\n___elf_lazy_jpeg_mem_init:\n\tadrp x16, ___elf_lazy_symbol_jpeg_mem_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_mem_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_mem_init = { 0, "jpeg_mem_init" };
__asm__(".text\n.align 2\n.globl _jpeg_mem_init\n_jpeg_mem_init:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_mem_init$pb\nLjpeg_mem_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_mem_init-Ljpeg_mem_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_mem_init-Ljpeg_mem_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_mem_init() {
	__asm__(".symbol_resolver _jpeg_mem_init");
#if defined(__arm64__)
	return __elf_lazy_jpeg_mem_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_mem_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_mem_src = { 0, "jpeg_mem_src" };
extern void __elf_lazy_jpeg_mem_src(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_mem_src\n___elf_lazy_jpeg_mem_src:\n\tadrp x16, ___elf_lazy_symbol_jpeg_mem_src@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_mem_src@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_mem_src = { 0, "jpeg_mem_src" };
__asm__(".text\n.align 2\n.globl _jpeg_mem_src\n_jpeg_mem_src:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_mem_src$pb\nLjpeg_mem_src$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_mem_src-Ljpeg_mem_src$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_mem_src-Ljpeg_mem_src$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_mem_src() {
	__asm__(".symbol_resolver _jpeg_mem_src");
#if defined(__arm64__)
	return __elf_lazy_jpeg_mem_src;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_mem_src");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_mem_term = { 0, "jpeg_mem_term" };
extern void __elf_lazy_jpeg_mem_term(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_mem_term\n___elf_lazy_jpeg_mem_term:\n\tadrp x16, ___elf_lazy_symbol_jpeg_mem_term@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_mem_term@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_mem_term = { 0, "jpeg_mem_term" };
__asm__(".text\n.align 2\n.globl _jpeg_mem_term\n_jpeg_mem_term:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_mem_term$pb\nLjpeg_mem_term$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_mem_term-Ljpeg_mem_term$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_mem_term-Ljpeg_mem_term$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_mem_term() {
	__asm__(".symbol_resolver _jpeg_mem_term");
#if defined(__arm64__)
	return __elf_lazy_jpeg_mem_term;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_mem_term");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_new_colormap = { 0, "jpeg_new_colormap" };
extern void __elf_lazy_jpeg_new_colormap(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_new_colormap\n___elf_lazy_jpeg_new_colormap:\n\tadrp x16, ___elf_lazy_symbol_jpeg_new_colormap@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_new_colormap@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_new_colormap = { 0, "jpeg_new_colormap" };
__asm__(".text\n.align 2\n.globl _jpeg_new_colormap\n_jpeg_new_colormap:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_new_colormap$pb\nLjpeg_new_colormap$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_new_colormap-Ljpeg_new_colormap$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_new_colormap-Ljpeg_new_colormap$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_new_colormap() {
	__asm__(".symbol_resolver _jpeg_new_colormap");
#if defined(__arm64__)
	return __elf_lazy_jpeg_new_colormap;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_new_colormap");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_open_backing_store = { 0, "jpeg_open_backing_store" };
extern void __elf_lazy_jpeg_open_backing_store(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_open_backing_store\n___elf_lazy_jpeg_open_backing_store:\n\tadrp x16, ___elf_lazy_symbol_jpeg_open_backing_store@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_open_backing_store@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_open_backing_store = { 0, "jpeg_open_backing_store" };
__asm__(".text\n.align 2\n.globl _jpeg_open_backing_store\n_jpeg_open_backing_store:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_open_backing_store$pb\nLjpeg_open_backing_store$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_open_backing_store-Ljpeg_open_backing_store$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_open_backing_store-Ljpeg_open_backing_store$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_open_backing_store() {
	__asm__(".symbol_resolver _jpeg_open_backing_store");
#if defined(__arm64__)
	return __elf_lazy_jpeg_open_backing_store;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_open_backing_store");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_quality_scaling = { 0, "jpeg_quality_scaling" };
extern void __elf_lazy_jpeg_quality_scaling(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_quality_scaling\n___elf_lazy_jpeg_quality_scaling:\n\tadrp x16, ___elf_lazy_symbol_jpeg_quality_scaling@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_quality_scaling@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_quality_scaling = { 0, "jpeg_quality_scaling" };
__asm__(".text\n.align 2\n.globl _jpeg_quality_scaling\n_jpeg_quality_scaling:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_quality_scaling$pb\nLjpeg_quality_scaling$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_quality_scaling-Ljpeg_quality_scaling$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_quality_scaling-Ljpeg_quality_scaling$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_quality_scaling() {
	__asm__(".symbol_resolver _jpeg_quality_scaling");
#if defined(__arm64__)
	return __elf_lazy_jpeg_quality_scaling;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_quality_scaling");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_read_coefficients = { 0, "jpeg_read_coefficients" };
extern void __elf_lazy_jpeg_read_coefficients(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_read_coefficients\n___elf_lazy_jpeg_read_coefficients:\n\tadrp x16, ___elf_lazy_symbol_jpeg_read_coefficients@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_read_coefficients@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_read_coefficients = { 0, "jpeg_read_coefficients" };
__asm__(".text\n.align 2\n.globl _jpeg_read_coefficients\n_jpeg_read_coefficients:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_read_coefficients$pb\nLjpeg_read_coefficients$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_read_coefficients-Ljpeg_read_coefficients$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_read_coefficients-Ljpeg_read_coefficients$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_read_coefficients() {
	__asm__(".symbol_resolver _jpeg_read_coefficients");
#if defined(__arm64__)
	return __elf_lazy_jpeg_read_coefficients;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_read_coefficients");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_read_header = { 0, "jpeg_read_header" };
extern void __elf_lazy_jpeg_read_header(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_read_header\n___elf_lazy_jpeg_read_header:\n\tadrp x16, ___elf_lazy_symbol_jpeg_read_header@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_read_header@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_read_header = { 0, "jpeg_read_header" };
__asm__(".text\n.align 2\n.globl _jpeg_read_header\n_jpeg_read_header:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_read_header$pb\nLjpeg_read_header$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_read_header-Ljpeg_read_header$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_read_header-Ljpeg_read_header$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_read_header() {
	__asm__(".symbol_resolver _jpeg_read_header");
#if defined(__arm64__)
	return __elf_lazy_jpeg_read_header;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_read_header");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_read_icc_profile = { 0, "jpeg_read_icc_profile" };
extern void __elf_lazy_jpeg_read_icc_profile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_read_icc_profile\n___elf_lazy_jpeg_read_icc_profile:\n\tadrp x16, ___elf_lazy_symbol_jpeg_read_icc_profile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_read_icc_profile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_read_icc_profile = { 0, "jpeg_read_icc_profile" };
__asm__(".text\n.align 2\n.globl _jpeg_read_icc_profile\n_jpeg_read_icc_profile:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_read_icc_profile$pb\nLjpeg_read_icc_profile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_read_icc_profile-Ljpeg_read_icc_profile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_read_icc_profile-Ljpeg_read_icc_profile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_read_icc_profile() {
	__asm__(".symbol_resolver _jpeg_read_icc_profile");
#if defined(__arm64__)
	return __elf_lazy_jpeg_read_icc_profile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_read_icc_profile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_read_raw_data = { 0, "jpeg_read_raw_data" };
extern void __elf_lazy_jpeg_read_raw_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_read_raw_data\n___elf_lazy_jpeg_read_raw_data:\n\tadrp x16, ___elf_lazy_symbol_jpeg_read_raw_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_read_raw_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_read_raw_data = { 0, "jpeg_read_raw_data" };
__asm__(".text\n.align 2\n.globl _jpeg_read_raw_data\n_jpeg_read_raw_data:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_read_raw_data$pb\nLjpeg_read_raw_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_read_raw_data-Ljpeg_read_raw_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_read_raw_data-Ljpeg_read_raw_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_read_raw_data() {
	__asm__(".symbol_resolver _jpeg_read_raw_data");
#if defined(__arm64__)
	return __elf_lazy_jpeg_read_raw_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_read_raw_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_read_scanlines = { 0, "jpeg_read_scanlines" };
extern void __elf_lazy_jpeg_read_scanlines(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_read_scanlines\n___elf_lazy_jpeg_read_scanlines:\n\tadrp x16, ___elf_lazy_symbol_jpeg_read_scanlines@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_read_scanlines@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_read_scanlines = { 0, "jpeg_read_scanlines" };
__asm__(".text\n.align 2\n.globl _jpeg_read_scanlines\n_jpeg_read_scanlines:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_read_scanlines$pb\nLjpeg_read_scanlines$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_read_scanlines-Ljpeg_read_scanlines$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_read_scanlines-Ljpeg_read_scanlines$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_read_scanlines() {
	__asm__(".symbol_resolver _jpeg_read_scanlines");
#if defined(__arm64__)
	return __elf_lazy_jpeg_read_scanlines;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_read_scanlines");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_resync_to_restart = { 0, "jpeg_resync_to_restart" };
extern void __elf_lazy_jpeg_resync_to_restart(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_resync_to_restart\n___elf_lazy_jpeg_resync_to_restart:\n\tadrp x16, ___elf_lazy_symbol_jpeg_resync_to_restart@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_resync_to_restart@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_resync_to_restart = { 0, "jpeg_resync_to_restart" };
__asm__(".text\n.align 2\n.globl _jpeg_resync_to_restart\n_jpeg_resync_to_restart:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_resync_to_restart$pb\nLjpeg_resync_to_restart$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_resync_to_restart-Ljpeg_resync_to_restart$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_resync_to_restart-Ljpeg_resync_to_restart$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_resync_to_restart() {
	__asm__(".symbol_resolver _jpeg_resync_to_restart");
#if defined(__arm64__)
	return __elf_lazy_jpeg_resync_to_restart;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_resync_to_restart");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_save_markers = { 0, "jpeg_save_markers" };
extern void __elf_lazy_jpeg_save_markers(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_save_markers\n___elf_lazy_jpeg_save_markers:\n\tadrp x16, ___elf_lazy_symbol_jpeg_save_markers@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_save_markers@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_save_markers = { 0, "jpeg_save_markers" };
__asm__(".text\n.align 2\n.globl _jpeg_save_markers\n_jpeg_save_markers:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_save_markers$pb\nLjpeg_save_markers$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_save_markers-Ljpeg_save_markers$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_save_markers-Ljpeg_save_markers$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_save_markers() {
	__asm__(".symbol_resolver _jpeg_save_markers");
#if defined(__arm64__)
	return __elf_lazy_jpeg_save_markers;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_save_markers");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_set_colorspace = { 0, "jpeg_set_colorspace" };
extern void __elf_lazy_jpeg_set_colorspace(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_set_colorspace\n___elf_lazy_jpeg_set_colorspace:\n\tadrp x16, ___elf_lazy_symbol_jpeg_set_colorspace@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_set_colorspace@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_set_colorspace = { 0, "jpeg_set_colorspace" };
__asm__(".text\n.align 2\n.globl _jpeg_set_colorspace\n_jpeg_set_colorspace:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_set_colorspace$pb\nLjpeg_set_colorspace$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_set_colorspace-Ljpeg_set_colorspace$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_set_colorspace-Ljpeg_set_colorspace$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_set_colorspace() {
	__asm__(".symbol_resolver _jpeg_set_colorspace");
#if defined(__arm64__)
	return __elf_lazy_jpeg_set_colorspace;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_set_colorspace");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_set_defaults = { 0, "jpeg_set_defaults" };
extern void __elf_lazy_jpeg_set_defaults(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_set_defaults\n___elf_lazy_jpeg_set_defaults:\n\tadrp x16, ___elf_lazy_symbol_jpeg_set_defaults@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_set_defaults@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_set_defaults = { 0, "jpeg_set_defaults" };
__asm__(".text\n.align 2\n.globl _jpeg_set_defaults\n_jpeg_set_defaults:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_set_defaults$pb\nLjpeg_set_defaults$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_set_defaults-Ljpeg_set_defaults$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_set_defaults-Ljpeg_set_defaults$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_set_defaults() {
	__asm__(".symbol_resolver _jpeg_set_defaults");
#if defined(__arm64__)
	return __elf_lazy_jpeg_set_defaults;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_set_defaults");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_set_linear_quality = { 0, "jpeg_set_linear_quality" };
extern void __elf_lazy_jpeg_set_linear_quality(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_set_linear_quality\n___elf_lazy_jpeg_set_linear_quality:\n\tadrp x16, ___elf_lazy_symbol_jpeg_set_linear_quality@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_set_linear_quality@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_set_linear_quality = { 0, "jpeg_set_linear_quality" };
__asm__(".text\n.align 2\n.globl _jpeg_set_linear_quality\n_jpeg_set_linear_quality:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_set_linear_quality$pb\nLjpeg_set_linear_quality$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_set_linear_quality-Ljpeg_set_linear_quality$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_set_linear_quality-Ljpeg_set_linear_quality$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_set_linear_quality() {
	__asm__(".symbol_resolver _jpeg_set_linear_quality");
#if defined(__arm64__)
	return __elf_lazy_jpeg_set_linear_quality;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_set_linear_quality");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_set_marker_processor = { 0, "jpeg_set_marker_processor" };
extern void __elf_lazy_jpeg_set_marker_processor(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_set_marker_processor\n___elf_lazy_jpeg_set_marker_processor:\n\tadrp x16, ___elf_lazy_symbol_jpeg_set_marker_processor@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_set_marker_processor@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_set_marker_processor = { 0, "jpeg_set_marker_processor" };
__asm__(".text\n.align 2\n.globl _jpeg_set_marker_processor\n_jpeg_set_marker_processor:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_set_marker_processor$pb\nLjpeg_set_marker_processor$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_set_marker_processor-Ljpeg_set_marker_processor$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_set_marker_processor-Ljpeg_set_marker_processor$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_set_marker_processor() {
	__asm__(".symbol_resolver _jpeg_set_marker_processor");
#if defined(__arm64__)
	return __elf_lazy_jpeg_set_marker_processor;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_set_marker_processor");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_set_quality = { 0, "jpeg_set_quality" };
extern void __elf_lazy_jpeg_set_quality(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_set_quality\n___elf_lazy_jpeg_set_quality:\n\tadrp x16, ___elf_lazy_symbol_jpeg_set_quality@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_set_quality@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_set_quality = { 0, "jpeg_set_quality" };
__asm__(".text\n.align 2\n.globl _jpeg_set_quality\n_jpeg_set_quality:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_set_quality$pb\nLjpeg_set_quality$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_set_quality-Ljpeg_set_quality$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_set_quality-Ljpeg_set_quality$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_set_quality() {
	__asm__(".symbol_resolver _jpeg_set_quality");
#if defined(__arm64__)
	return __elf_lazy_jpeg_set_quality;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_set_quality");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_simple_progression = { 0, "jpeg_simple_progression" };
extern void __elf_lazy_jpeg_simple_progression(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_simple_progression\n___elf_lazy_jpeg_simple_progression:\n\tadrp x16, ___elf_lazy_symbol_jpeg_simple_progression@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_simple_progression@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_simple_progression = { 0, "jpeg_simple_progression" };
__asm__(".text\n.align 2\n.globl _jpeg_simple_progression\n_jpeg_simple_progression:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_simple_progression$pb\nLjpeg_simple_progression$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_simple_progression-Ljpeg_simple_progression$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_simple_progression-Ljpeg_simple_progression$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_simple_progression() {
	__asm__(".symbol_resolver _jpeg_simple_progression");
#if defined(__arm64__)
	return __elf_lazy_jpeg_simple_progression;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_simple_progression");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_skip_scanlines = { 0, "jpeg_skip_scanlines" };
extern void __elf_lazy_jpeg_skip_scanlines(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_skip_scanlines\n___elf_lazy_jpeg_skip_scanlines:\n\tadrp x16, ___elf_lazy_symbol_jpeg_skip_scanlines@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_skip_scanlines@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_skip_scanlines = { 0, "jpeg_skip_scanlines" };
__asm__(".text\n.align 2\n.globl _jpeg_skip_scanlines\n_jpeg_skip_scanlines:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_skip_scanlines$pb\nLjpeg_skip_scanlines$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_skip_scanlines-Ljpeg_skip_scanlines$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_skip_scanlines-Ljpeg_skip_scanlines$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_skip_scanlines() {
	__asm__(".symbol_resolver _jpeg_skip_scanlines");
#if defined(__arm64__)
	return __elf_lazy_jpeg_skip_scanlines;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_skip_scanlines");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_start_compress = { 0, "jpeg_start_compress" };
extern void __elf_lazy_jpeg_start_compress(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_start_compress\n___elf_lazy_jpeg_start_compress:\n\tadrp x16, ___elf_lazy_symbol_jpeg_start_compress@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_start_compress@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_start_compress = { 0, "jpeg_start_compress" };
__asm__(".text\n.align 2\n.globl _jpeg_start_compress\n_jpeg_start_compress:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_start_compress$pb\nLjpeg_start_compress$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_start_compress-Ljpeg_start_compress$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_start_compress-Ljpeg_start_compress$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_start_compress() {
	__asm__(".symbol_resolver _jpeg_start_compress");
#if defined(__arm64__)
	return __elf_lazy_jpeg_start_compress;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_start_compress");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_start_decompress = { 0, "jpeg_start_decompress" };
extern void __elf_lazy_jpeg_start_decompress(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_start_decompress\n___elf_lazy_jpeg_start_decompress:\n\tadrp x16, ___elf_lazy_symbol_jpeg_start_decompress@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_start_decompress@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_start_decompress = { 0, "jpeg_start_decompress" };
__asm__(".text\n.align 2\n.globl _jpeg_start_decompress\n_jpeg_start_decompress:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_start_decompress$pb\nLjpeg_start_decompress$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_start_decompress-Ljpeg_start_decompress$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_start_decompress-Ljpeg_start_decompress$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_start_decompress() {
	__asm__(".symbol_resolver _jpeg_start_decompress");
#if defined(__arm64__)
	return __elf_lazy_jpeg_start_decompress;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_start_decompress");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_start_output = { 0, "jpeg_start_output" };
extern void __elf_lazy_jpeg_start_output(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_start_output\n___elf_lazy_jpeg_start_output:\n\tadrp x16, ___elf_lazy_symbol_jpeg_start_output@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_start_output@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_start_output = { 0, "jpeg_start_output" };
__asm__(".text\n.align 2\n.globl _jpeg_start_output\n_jpeg_start_output:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_start_output$pb\nLjpeg_start_output$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_start_output-Ljpeg_start_output$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_start_output-Ljpeg_start_output$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_start_output() {
	__asm__(".symbol_resolver _jpeg_start_output");
#if defined(__arm64__)
	return __elf_lazy_jpeg_start_output;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_start_output");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_std_error = { 0, "jpeg_std_error" };
extern void __elf_lazy_jpeg_std_error(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_std_error\n___elf_lazy_jpeg_std_error:\n\tadrp x16, ___elf_lazy_symbol_jpeg_std_error@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_std_error@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_std_error = { 0, "jpeg_std_error" };
__asm__(".text\n.align 2\n.globl _jpeg_std_error\n_jpeg_std_error:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_std_error$pb\nLjpeg_std_error$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_std_error-Ljpeg_std_error$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_std_error-Ljpeg_std_error$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_std_error() {
	__asm__(".symbol_resolver _jpeg_std_error");
#if defined(__arm64__)
	return __elf_lazy_jpeg_std_error;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_std_error");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_stdio_dest = { 0, "jpeg_stdio_dest" };
extern void __elf_lazy_jpeg_stdio_dest(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_stdio_dest\n___elf_lazy_jpeg_stdio_dest:\n\tadrp x16, ___elf_lazy_symbol_jpeg_stdio_dest@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_stdio_dest@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_stdio_dest = { 0, "jpeg_stdio_dest" };
__asm__(".text\n.align 2\n.globl _jpeg_stdio_dest\n_jpeg_stdio_dest:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_stdio_dest$pb\nLjpeg_stdio_dest$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_stdio_dest-Ljpeg_stdio_dest$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_stdio_dest-Ljpeg_stdio_dest$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_stdio_dest() {
	__asm__(".symbol_resolver _jpeg_stdio_dest");
#if defined(__arm64__)
	return __elf_lazy_jpeg_stdio_dest;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_stdio_dest");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_stdio_src = { 0, "jpeg_stdio_src" };
extern void __elf_lazy_jpeg_stdio_src(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_stdio_src\n___elf_lazy_jpeg_stdio_src:\n\tadrp x16, ___elf_lazy_symbol_jpeg_stdio_src@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_stdio_src@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_stdio_src = { 0, "jpeg_stdio_src" };
__asm__(".text\n.align 2\n.globl _jpeg_stdio_src\n_jpeg_stdio_src:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_stdio_src$pb\nLjpeg_stdio_src$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_stdio_src-Ljpeg_stdio_src$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_stdio_src-Ljpeg_stdio_src$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_stdio_src() {
	__asm__(".symbol_resolver _jpeg_stdio_src");
#if defined(__arm64__)
	return __elf_lazy_jpeg_stdio_src;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_stdio_src");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_suppress_tables = { 0, "jpeg_suppress_tables" };
extern void __elf_lazy_jpeg_suppress_tables(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_suppress_tables\n___elf_lazy_jpeg_suppress_tables:\n\tadrp x16, ___elf_lazy_symbol_jpeg_suppress_tables@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_suppress_tables@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_suppress_tables = { 0, "jpeg_suppress_tables" };
__asm__(".text\n.align 2\n.globl _jpeg_suppress_tables\n_jpeg_suppress_tables:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_suppress_tables$pb\nLjpeg_suppress_tables$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_suppress_tables-Ljpeg_suppress_tables$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_suppress_tables-Ljpeg_suppress_tables$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_suppress_tables() {
	__asm__(".symbol_resolver _jpeg_suppress_tables");
#if defined(__arm64__)
	return __elf_lazy_jpeg_suppress_tables;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_suppress_tables");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_coefficients = { 0, "jpeg_write_coefficients" };
extern void __elf_lazy_jpeg_write_coefficients(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_write_coefficients\n___elf_lazy_jpeg_write_coefficients:\n\tadrp x16, ___elf_lazy_symbol_jpeg_write_coefficients@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_write_coefficients@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_coefficients = { 0, "jpeg_write_coefficients" };
__asm__(".text\n.align 2\n.globl _jpeg_write_coefficients\n_jpeg_write_coefficients:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_write_coefficients$pb\nLjpeg_write_coefficients$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_write_coefficients-Ljpeg_write_coefficients$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_write_coefficients-Ljpeg_write_coefficients$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_write_coefficients() {
	__asm__(".symbol_resolver _jpeg_write_coefficients");
#if defined(__arm64__)
	return __elf_lazy_jpeg_write_coefficients;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_write_coefficients");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_icc_profile = { 0, "jpeg_write_icc_profile" };
extern void __elf_lazy_jpeg_write_icc_profile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_write_icc_profile\n___elf_lazy_jpeg_write_icc_profile:\n\tadrp x16, ___elf_lazy_symbol_jpeg_write_icc_profile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_write_icc_profile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_icc_profile = { 0, "jpeg_write_icc_profile" };
__asm__(".text\n.align 2\n.globl _jpeg_write_icc_profile\n_jpeg_write_icc_profile:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_write_icc_profile$pb\nLjpeg_write_icc_profile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_write_icc_profile-Ljpeg_write_icc_profile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_write_icc_profile-Ljpeg_write_icc_profile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_write_icc_profile() {
	__asm__(".symbol_resolver _jpeg_write_icc_profile");
#if defined(__arm64__)
	return __elf_lazy_jpeg_write_icc_profile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_write_icc_profile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_m_byte = { 0, "jpeg_write_m_byte" };
extern void __elf_lazy_jpeg_write_m_byte(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_write_m_byte\n___elf_lazy_jpeg_write_m_byte:\n\tadrp x16, ___elf_lazy_symbol_jpeg_write_m_byte@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_write_m_byte@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_m_byte = { 0, "jpeg_write_m_byte" };
__asm__(".text\n.align 2\n.globl _jpeg_write_m_byte\n_jpeg_write_m_byte:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_write_m_byte$pb\nLjpeg_write_m_byte$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_write_m_byte-Ljpeg_write_m_byte$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_write_m_byte-Ljpeg_write_m_byte$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_write_m_byte() {
	__asm__(".symbol_resolver _jpeg_write_m_byte");
#if defined(__arm64__)
	return __elf_lazy_jpeg_write_m_byte;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_write_m_byte");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_m_header = { 0, "jpeg_write_m_header" };
extern void __elf_lazy_jpeg_write_m_header(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_write_m_header\n___elf_lazy_jpeg_write_m_header:\n\tadrp x16, ___elf_lazy_symbol_jpeg_write_m_header@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_write_m_header@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_m_header = { 0, "jpeg_write_m_header" };
__asm__(".text\n.align 2\n.globl _jpeg_write_m_header\n_jpeg_write_m_header:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_write_m_header$pb\nLjpeg_write_m_header$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_write_m_header-Ljpeg_write_m_header$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_write_m_header-Ljpeg_write_m_header$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_write_m_header() {
	__asm__(".symbol_resolver _jpeg_write_m_header");
#if defined(__arm64__)
	return __elf_lazy_jpeg_write_m_header;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_write_m_header");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_marker = { 0, "jpeg_write_marker" };
extern void __elf_lazy_jpeg_write_marker(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_write_marker\n___elf_lazy_jpeg_write_marker:\n\tadrp x16, ___elf_lazy_symbol_jpeg_write_marker@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_write_marker@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_marker = { 0, "jpeg_write_marker" };
__asm__(".text\n.align 2\n.globl _jpeg_write_marker\n_jpeg_write_marker:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_write_marker$pb\nLjpeg_write_marker$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_write_marker-Ljpeg_write_marker$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_write_marker-Ljpeg_write_marker$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_write_marker() {
	__asm__(".symbol_resolver _jpeg_write_marker");
#if defined(__arm64__)
	return __elf_lazy_jpeg_write_marker;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_write_marker");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_raw_data = { 0, "jpeg_write_raw_data" };
extern void __elf_lazy_jpeg_write_raw_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_write_raw_data\n___elf_lazy_jpeg_write_raw_data:\n\tadrp x16, ___elf_lazy_symbol_jpeg_write_raw_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_write_raw_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_raw_data = { 0, "jpeg_write_raw_data" };
__asm__(".text\n.align 2\n.globl _jpeg_write_raw_data\n_jpeg_write_raw_data:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_write_raw_data$pb\nLjpeg_write_raw_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_write_raw_data-Ljpeg_write_raw_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_write_raw_data-Ljpeg_write_raw_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_write_raw_data() {
	__asm__(".symbol_resolver _jpeg_write_raw_data");
#if defined(__arm64__)
	return __elf_lazy_jpeg_write_raw_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_write_raw_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_scanlines = { 0, "jpeg_write_scanlines" };
extern void __elf_lazy_jpeg_write_scanlines(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_write_scanlines\n___elf_lazy_jpeg_write_scanlines:\n\tadrp x16, ___elf_lazy_symbol_jpeg_write_scanlines@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_write_scanlines@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_scanlines = { 0, "jpeg_write_scanlines" };
__asm__(".text\n.align 2\n.globl _jpeg_write_scanlines\n_jpeg_write_scanlines:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_write_scanlines$pb\nLjpeg_write_scanlines$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_write_scanlines-Ljpeg_write_scanlines$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_write_scanlines-Ljpeg_write_scanlines$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_write_scanlines() {
	__asm__(".symbol_resolver _jpeg_write_scanlines");
#if defined(__arm64__)
	return __elf_lazy_jpeg_write_scanlines;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_write_scanlines");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_tables = { 0, "jpeg_write_tables" };
extern void __elf_lazy_jpeg_write_tables(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jpeg_write_tables\n___elf_lazy_jpeg_write_tables:\n\tadrp x16, ___elf_lazy_symbol_jpeg_write_tables@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jpeg_write_tables@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jpeg_write_tables = { 0, "jpeg_write_tables" };
__asm__(".text\n.align 2\n.globl _jpeg_write_tables\n_jpeg_write_tables:\n\tmflr r0\n\tbcl 20, 31, Ljpeg_write_tables$pb\nLjpeg_write_tables$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jpeg_write_tables-Ljpeg_write_tables$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jpeg_write_tables-Ljpeg_write_tables$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jpeg_write_tables() {
	__asm__(".symbol_resolver _jpeg_write_tables");
#if defined(__arm64__)
	return __elf_lazy_jpeg_write_tables;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_write_tables");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jround_up = { 0, "jround_up" };
extern void __elf_lazy_jround_up(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jround_up\n___elf_lazy_jround_up:\n\tadrp x16, ___elf_lazy_symbol_jround_up@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jround_up@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jround_up = { 0, "jround_up" };
__asm__(".text\n.align 2\n.globl _jround_up\n_jround_up:\n\tmflr r0\n\tbcl 20, 31, Ljround_up$pb\nLjround_up$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jround_up-Ljround_up$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jround_up-Ljround_up$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jround_up() {
	__asm__(".symbol_resolver _jround_up");
#if defined(__arm64__)
	return __elf_lazy_jround_up;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jround_up");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jzero_far = { 0, "jzero_far" };
extern void __elf_lazy_jzero_far(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_jzero_far\n___elf_lazy_jzero_far:\n\tadrp x16, ___elf_lazy_symbol_jzero_far@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_jzero_far@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_jzero_far = { 0, "jzero_far" };
__asm__(".text\n.align 2\n.globl _jzero_far\n_jzero_far:\n\tmflr r0\n\tbcl 20, 31, Ljzero_far$pb\nLjzero_far$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_jzero_far-Ljzero_far$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_jzero_far-Ljzero_far$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* jzero_far() {
	__asm__(".symbol_resolver _jzero_far");
#if defined(__arm64__)
	return __elf_lazy_jzero_far;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jzero_far");
}
#endif

asm(".section __TEXT,__elfname\n.private_extern ___elfname\n___elfname: .asciz \"libjpeg.so.62\"");
void* __elf_get_jpeg_aritab(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_aritab");
}

void* __elf_get_jpeg_natural_order(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "jpeg_natural_order");
}

