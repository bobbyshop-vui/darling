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
struct lazy_symbol __elf_lazy_symbol_png_access_version_number = { 0, "png_access_version_number" };
extern void __elf_lazy_png_access_version_number(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_access_version_number\n___elf_lazy_png_access_version_number:\n\tadrp x16, ___elf_lazy_symbol_png_access_version_number@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_access_version_number@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_access_version_number = { 0, "png_access_version_number" };
__asm__(".text\n.align 2\n.globl _png_access_version_number\n_png_access_version_number:\n\tmflr r0\n\tbcl 20, 31, Lpng_access_version_number$pb\nLpng_access_version_number$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_access_version_number-Lpng_access_version_number$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_access_version_number-Lpng_access_version_number$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_access_version_number() {
	__asm__(".symbol_resolver _png_access_version_number");
#if defined(__arm64__)
	return __elf_lazy_png_access_version_number;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_access_version_number");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_benign_error = { 0, "png_benign_error" };
extern void __elf_lazy_png_benign_error(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_benign_error\n___elf_lazy_png_benign_error:\n\tadrp x16, ___elf_lazy_symbol_png_benign_error@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_benign_error@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_benign_error = { 0, "png_benign_error" };
__asm__(".text\n.align 2\n.globl _png_benign_error\n_png_benign_error:\n\tmflr r0\n\tbcl 20, 31, Lpng_benign_error$pb\nLpng_benign_error$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_benign_error-Lpng_benign_error$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_benign_error-Lpng_benign_error$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_benign_error() {
	__asm__(".symbol_resolver _png_benign_error");
#if defined(__arm64__)
	return __elf_lazy_png_benign_error;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_benign_error");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_build_grayscale_palette = { 0, "png_build_grayscale_palette" };
extern void __elf_lazy_png_build_grayscale_palette(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_build_grayscale_palette\n___elf_lazy_png_build_grayscale_palette:\n\tadrp x16, ___elf_lazy_symbol_png_build_grayscale_palette@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_build_grayscale_palette@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_build_grayscale_palette = { 0, "png_build_grayscale_palette" };
__asm__(".text\n.align 2\n.globl _png_build_grayscale_palette\n_png_build_grayscale_palette:\n\tmflr r0\n\tbcl 20, 31, Lpng_build_grayscale_palette$pb\nLpng_build_grayscale_palette$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_build_grayscale_palette-Lpng_build_grayscale_palette$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_build_grayscale_palette-Lpng_build_grayscale_palette$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_build_grayscale_palette() {
	__asm__(".symbol_resolver _png_build_grayscale_palette");
#if defined(__arm64__)
	return __elf_lazy_png_build_grayscale_palette;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_build_grayscale_palette");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_calloc = { 0, "png_calloc" };
extern void __elf_lazy_png_calloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_calloc\n___elf_lazy_png_calloc:\n\tadrp x16, ___elf_lazy_symbol_png_calloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_calloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_calloc = { 0, "png_calloc" };
__asm__(".text\n.align 2\n.globl _png_calloc\n_png_calloc:\n\tmflr r0\n\tbcl 20, 31, Lpng_calloc$pb\nLpng_calloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_calloc-Lpng_calloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_calloc-Lpng_calloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_calloc() {
	__asm__(".symbol_resolver _png_calloc");
#if defined(__arm64__)
	return __elf_lazy_png_calloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_calloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_chunk_benign_error = { 0, "png_chunk_benign_error" };
extern void __elf_lazy_png_chunk_benign_error(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_chunk_benign_error\n___elf_lazy_png_chunk_benign_error:\n\tadrp x16, ___elf_lazy_symbol_png_chunk_benign_error@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_chunk_benign_error@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_chunk_benign_error = { 0, "png_chunk_benign_error" };
__asm__(".text\n.align 2\n.globl _png_chunk_benign_error\n_png_chunk_benign_error:\n\tmflr r0\n\tbcl 20, 31, Lpng_chunk_benign_error$pb\nLpng_chunk_benign_error$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_chunk_benign_error-Lpng_chunk_benign_error$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_chunk_benign_error-Lpng_chunk_benign_error$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_chunk_benign_error() {
	__asm__(".symbol_resolver _png_chunk_benign_error");
#if defined(__arm64__)
	return __elf_lazy_png_chunk_benign_error;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_chunk_benign_error");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_chunk_error = { 0, "png_chunk_error" };
extern void __elf_lazy_png_chunk_error(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_chunk_error\n___elf_lazy_png_chunk_error:\n\tadrp x16, ___elf_lazy_symbol_png_chunk_error@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_chunk_error@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_chunk_error = { 0, "png_chunk_error" };
__asm__(".text\n.align 2\n.globl _png_chunk_error\n_png_chunk_error:\n\tmflr r0\n\tbcl 20, 31, Lpng_chunk_error$pb\nLpng_chunk_error$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_chunk_error-Lpng_chunk_error$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_chunk_error-Lpng_chunk_error$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_chunk_error() {
	__asm__(".symbol_resolver _png_chunk_error");
#if defined(__arm64__)
	return __elf_lazy_png_chunk_error;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_chunk_error");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_chunk_warning = { 0, "png_chunk_warning" };
extern void __elf_lazy_png_chunk_warning(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_chunk_warning\n___elf_lazy_png_chunk_warning:\n\tadrp x16, ___elf_lazy_symbol_png_chunk_warning@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_chunk_warning@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_chunk_warning = { 0, "png_chunk_warning" };
__asm__(".text\n.align 2\n.globl _png_chunk_warning\n_png_chunk_warning:\n\tmflr r0\n\tbcl 20, 31, Lpng_chunk_warning$pb\nLpng_chunk_warning$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_chunk_warning-Lpng_chunk_warning$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_chunk_warning-Lpng_chunk_warning$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_chunk_warning() {
	__asm__(".symbol_resolver _png_chunk_warning");
#if defined(__arm64__)
	return __elf_lazy_png_chunk_warning;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_chunk_warning");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_convert_from_struct_tm = { 0, "png_convert_from_struct_tm" };
extern void __elf_lazy_png_convert_from_struct_tm(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_convert_from_struct_tm\n___elf_lazy_png_convert_from_struct_tm:\n\tadrp x16, ___elf_lazy_symbol_png_convert_from_struct_tm@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_convert_from_struct_tm@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_convert_from_struct_tm = { 0, "png_convert_from_struct_tm" };
__asm__(".text\n.align 2\n.globl _png_convert_from_struct_tm\n_png_convert_from_struct_tm:\n\tmflr r0\n\tbcl 20, 31, Lpng_convert_from_struct_tm$pb\nLpng_convert_from_struct_tm$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_convert_from_struct_tm-Lpng_convert_from_struct_tm$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_convert_from_struct_tm-Lpng_convert_from_struct_tm$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_convert_from_struct_tm() {
	__asm__(".symbol_resolver _png_convert_from_struct_tm");
#if defined(__arm64__)
	return __elf_lazy_png_convert_from_struct_tm;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_convert_from_struct_tm");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_convert_from_time_t = { 0, "png_convert_from_time_t" };
extern void __elf_lazy_png_convert_from_time_t(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_convert_from_time_t\n___elf_lazy_png_convert_from_time_t:\n\tadrp x16, ___elf_lazy_symbol_png_convert_from_time_t@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_convert_from_time_t@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_convert_from_time_t = { 0, "png_convert_from_time_t" };
__asm__(".text\n.align 2\n.globl _png_convert_from_time_t\n_png_convert_from_time_t:\n\tmflr r0\n\tbcl 20, 31, Lpng_convert_from_time_t$pb\nLpng_convert_from_time_t$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_convert_from_time_t-Lpng_convert_from_time_t$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_convert_from_time_t-Lpng_convert_from_time_t$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_convert_from_time_t() {
	__asm__(".symbol_resolver _png_convert_from_time_t");
#if defined(__arm64__)
	return __elf_lazy_png_convert_from_time_t;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_convert_from_time_t");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_convert_to_rfc1123 = { 0, "png_convert_to_rfc1123" };
extern void __elf_lazy_png_convert_to_rfc1123(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_convert_to_rfc1123\n___elf_lazy_png_convert_to_rfc1123:\n\tadrp x16, ___elf_lazy_symbol_png_convert_to_rfc1123@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_convert_to_rfc1123@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_convert_to_rfc1123 = { 0, "png_convert_to_rfc1123" };
__asm__(".text\n.align 2\n.globl _png_convert_to_rfc1123\n_png_convert_to_rfc1123:\n\tmflr r0\n\tbcl 20, 31, Lpng_convert_to_rfc1123$pb\nLpng_convert_to_rfc1123$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_convert_to_rfc1123-Lpng_convert_to_rfc1123$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_convert_to_rfc1123-Lpng_convert_to_rfc1123$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_convert_to_rfc1123() {
	__asm__(".symbol_resolver _png_convert_to_rfc1123");
#if defined(__arm64__)
	return __elf_lazy_png_convert_to_rfc1123;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_convert_to_rfc1123");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_convert_to_rfc1123_buffer = { 0, "png_convert_to_rfc1123_buffer" };
extern void __elf_lazy_png_convert_to_rfc1123_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_convert_to_rfc1123_buffer\n___elf_lazy_png_convert_to_rfc1123_buffer:\n\tadrp x16, ___elf_lazy_symbol_png_convert_to_rfc1123_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_convert_to_rfc1123_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_convert_to_rfc1123_buffer = { 0, "png_convert_to_rfc1123_buffer" };
__asm__(".text\n.align 2\n.globl _png_convert_to_rfc1123_buffer\n_png_convert_to_rfc1123_buffer:\n\tmflr r0\n\tbcl 20, 31, Lpng_convert_to_rfc1123_buffer$pb\nLpng_convert_to_rfc1123_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_convert_to_rfc1123_buffer-Lpng_convert_to_rfc1123_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_convert_to_rfc1123_buffer-Lpng_convert_to_rfc1123_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_convert_to_rfc1123_buffer() {
	__asm__(".symbol_resolver _png_convert_to_rfc1123_buffer");
#if defined(__arm64__)
	return __elf_lazy_png_convert_to_rfc1123_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_convert_to_rfc1123_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_create_info_struct = { 0, "png_create_info_struct" };
extern void __elf_lazy_png_create_info_struct(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_create_info_struct\n___elf_lazy_png_create_info_struct:\n\tadrp x16, ___elf_lazy_symbol_png_create_info_struct@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_create_info_struct@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_create_info_struct = { 0, "png_create_info_struct" };
__asm__(".text\n.align 2\n.globl _png_create_info_struct\n_png_create_info_struct:\n\tmflr r0\n\tbcl 20, 31, Lpng_create_info_struct$pb\nLpng_create_info_struct$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_create_info_struct-Lpng_create_info_struct$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_create_info_struct-Lpng_create_info_struct$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_create_info_struct() {
	__asm__(".symbol_resolver _png_create_info_struct");
#if defined(__arm64__)
	return __elf_lazy_png_create_info_struct;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_create_info_struct");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_create_read_struct = { 0, "png_create_read_struct" };
extern void __elf_lazy_png_create_read_struct(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_create_read_struct\n___elf_lazy_png_create_read_struct:\n\tadrp x16, ___elf_lazy_symbol_png_create_read_struct@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_create_read_struct@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_create_read_struct = { 0, "png_create_read_struct" };
__asm__(".text\n.align 2\n.globl _png_create_read_struct\n_png_create_read_struct:\n\tmflr r0\n\tbcl 20, 31, Lpng_create_read_struct$pb\nLpng_create_read_struct$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_create_read_struct-Lpng_create_read_struct$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_create_read_struct-Lpng_create_read_struct$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_create_read_struct() {
	__asm__(".symbol_resolver _png_create_read_struct");
#if defined(__arm64__)
	return __elf_lazy_png_create_read_struct;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_create_read_struct");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_create_read_struct_2 = { 0, "png_create_read_struct_2" };
extern void __elf_lazy_png_create_read_struct_2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_create_read_struct_2\n___elf_lazy_png_create_read_struct_2:\n\tadrp x16, ___elf_lazy_symbol_png_create_read_struct_2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_create_read_struct_2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_create_read_struct_2 = { 0, "png_create_read_struct_2" };
__asm__(".text\n.align 2\n.globl _png_create_read_struct_2\n_png_create_read_struct_2:\n\tmflr r0\n\tbcl 20, 31, Lpng_create_read_struct_2$pb\nLpng_create_read_struct_2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_create_read_struct_2-Lpng_create_read_struct_2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_create_read_struct_2-Lpng_create_read_struct_2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_create_read_struct_2() {
	__asm__(".symbol_resolver _png_create_read_struct_2");
#if defined(__arm64__)
	return __elf_lazy_png_create_read_struct_2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_create_read_struct_2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_create_write_struct = { 0, "png_create_write_struct" };
extern void __elf_lazy_png_create_write_struct(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_create_write_struct\n___elf_lazy_png_create_write_struct:\n\tadrp x16, ___elf_lazy_symbol_png_create_write_struct@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_create_write_struct@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_create_write_struct = { 0, "png_create_write_struct" };
__asm__(".text\n.align 2\n.globl _png_create_write_struct\n_png_create_write_struct:\n\tmflr r0\n\tbcl 20, 31, Lpng_create_write_struct$pb\nLpng_create_write_struct$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_create_write_struct-Lpng_create_write_struct$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_create_write_struct-Lpng_create_write_struct$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_create_write_struct() {
	__asm__(".symbol_resolver _png_create_write_struct");
#if defined(__arm64__)
	return __elf_lazy_png_create_write_struct;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_create_write_struct");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_create_write_struct_2 = { 0, "png_create_write_struct_2" };
extern void __elf_lazy_png_create_write_struct_2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_create_write_struct_2\n___elf_lazy_png_create_write_struct_2:\n\tadrp x16, ___elf_lazy_symbol_png_create_write_struct_2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_create_write_struct_2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_create_write_struct_2 = { 0, "png_create_write_struct_2" };
__asm__(".text\n.align 2\n.globl _png_create_write_struct_2\n_png_create_write_struct_2:\n\tmflr r0\n\tbcl 20, 31, Lpng_create_write_struct_2$pb\nLpng_create_write_struct_2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_create_write_struct_2-Lpng_create_write_struct_2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_create_write_struct_2-Lpng_create_write_struct_2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_create_write_struct_2() {
	__asm__(".symbol_resolver _png_create_write_struct_2");
#if defined(__arm64__)
	return __elf_lazy_png_create_write_struct_2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_create_write_struct_2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_data_freer = { 0, "png_data_freer" };
extern void __elf_lazy_png_data_freer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_data_freer\n___elf_lazy_png_data_freer:\n\tadrp x16, ___elf_lazy_symbol_png_data_freer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_data_freer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_data_freer = { 0, "png_data_freer" };
__asm__(".text\n.align 2\n.globl _png_data_freer\n_png_data_freer:\n\tmflr r0\n\tbcl 20, 31, Lpng_data_freer$pb\nLpng_data_freer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_data_freer-Lpng_data_freer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_data_freer-Lpng_data_freer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_data_freer() {
	__asm__(".symbol_resolver _png_data_freer");
#if defined(__arm64__)
	return __elf_lazy_png_data_freer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_data_freer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_destroy_info_struct = { 0, "png_destroy_info_struct" };
extern void __elf_lazy_png_destroy_info_struct(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_destroy_info_struct\n___elf_lazy_png_destroy_info_struct:\n\tadrp x16, ___elf_lazy_symbol_png_destroy_info_struct@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_destroy_info_struct@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_destroy_info_struct = { 0, "png_destroy_info_struct" };
__asm__(".text\n.align 2\n.globl _png_destroy_info_struct\n_png_destroy_info_struct:\n\tmflr r0\n\tbcl 20, 31, Lpng_destroy_info_struct$pb\nLpng_destroy_info_struct$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_destroy_info_struct-Lpng_destroy_info_struct$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_destroy_info_struct-Lpng_destroy_info_struct$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_destroy_info_struct() {
	__asm__(".symbol_resolver _png_destroy_info_struct");
#if defined(__arm64__)
	return __elf_lazy_png_destroy_info_struct;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_destroy_info_struct");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_destroy_read_struct = { 0, "png_destroy_read_struct" };
extern void __elf_lazy_png_destroy_read_struct(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_destroy_read_struct\n___elf_lazy_png_destroy_read_struct:\n\tadrp x16, ___elf_lazy_symbol_png_destroy_read_struct@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_destroy_read_struct@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_destroy_read_struct = { 0, "png_destroy_read_struct" };
__asm__(".text\n.align 2\n.globl _png_destroy_read_struct\n_png_destroy_read_struct:\n\tmflr r0\n\tbcl 20, 31, Lpng_destroy_read_struct$pb\nLpng_destroy_read_struct$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_destroy_read_struct-Lpng_destroy_read_struct$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_destroy_read_struct-Lpng_destroy_read_struct$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_destroy_read_struct() {
	__asm__(".symbol_resolver _png_destroy_read_struct");
#if defined(__arm64__)
	return __elf_lazy_png_destroy_read_struct;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_destroy_read_struct");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_destroy_write_struct = { 0, "png_destroy_write_struct" };
extern void __elf_lazy_png_destroy_write_struct(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_destroy_write_struct\n___elf_lazy_png_destroy_write_struct:\n\tadrp x16, ___elf_lazy_symbol_png_destroy_write_struct@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_destroy_write_struct@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_destroy_write_struct = { 0, "png_destroy_write_struct" };
__asm__(".text\n.align 2\n.globl _png_destroy_write_struct\n_png_destroy_write_struct:\n\tmflr r0\n\tbcl 20, 31, Lpng_destroy_write_struct$pb\nLpng_destroy_write_struct$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_destroy_write_struct-Lpng_destroy_write_struct$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_destroy_write_struct-Lpng_destroy_write_struct$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_destroy_write_struct() {
	__asm__(".symbol_resolver _png_destroy_write_struct");
#if defined(__arm64__)
	return __elf_lazy_png_destroy_write_struct;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_destroy_write_struct");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_error = { 0, "png_error" };
extern void __elf_lazy_png_error(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_error\n___elf_lazy_png_error:\n\tadrp x16, ___elf_lazy_symbol_png_error@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_error@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_error = { 0, "png_error" };
__asm__(".text\n.align 2\n.globl _png_error\n_png_error:\n\tmflr r0\n\tbcl 20, 31, Lpng_error$pb\nLpng_error$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_error-Lpng_error$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_error-Lpng_error$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_error() {
	__asm__(".symbol_resolver _png_error");
#if defined(__arm64__)
	return __elf_lazy_png_error;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_error");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_free = { 0, "png_free" };
extern void __elf_lazy_png_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_free\n___elf_lazy_png_free:\n\tadrp x16, ___elf_lazy_symbol_png_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_free = { 0, "png_free" };
__asm__(".text\n.align 2\n.globl _png_free\n_png_free:\n\tmflr r0\n\tbcl 20, 31, Lpng_free$pb\nLpng_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_free-Lpng_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_free-Lpng_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_free() {
	__asm__(".symbol_resolver _png_free");
#if defined(__arm64__)
	return __elf_lazy_png_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_free_data = { 0, "png_free_data" };
extern void __elf_lazy_png_free_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_free_data\n___elf_lazy_png_free_data:\n\tadrp x16, ___elf_lazy_symbol_png_free_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_free_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_free_data = { 0, "png_free_data" };
__asm__(".text\n.align 2\n.globl _png_free_data\n_png_free_data:\n\tmflr r0\n\tbcl 20, 31, Lpng_free_data$pb\nLpng_free_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_free_data-Lpng_free_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_free_data-Lpng_free_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_free_data() {
	__asm__(".symbol_resolver _png_free_data");
#if defined(__arm64__)
	return __elf_lazy_png_free_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_free_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_free_default = { 0, "png_free_default" };
extern void __elf_lazy_png_free_default(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_free_default\n___elf_lazy_png_free_default:\n\tadrp x16, ___elf_lazy_symbol_png_free_default@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_free_default@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_free_default = { 0, "png_free_default" };
__asm__(".text\n.align 2\n.globl _png_free_default\n_png_free_default:\n\tmflr r0\n\tbcl 20, 31, Lpng_free_default$pb\nLpng_free_default$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_free_default-Lpng_free_default$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_free_default-Lpng_free_default$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_free_default() {
	__asm__(".symbol_resolver _png_free_default");
#if defined(__arm64__)
	return __elf_lazy_png_free_default;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_free_default");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_IHDR = { 0, "png_get_IHDR" };
extern void __elf_lazy_png_get_IHDR(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_IHDR\n___elf_lazy_png_get_IHDR:\n\tadrp x16, ___elf_lazy_symbol_png_get_IHDR@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_IHDR@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_IHDR = { 0, "png_get_IHDR" };
__asm__(".text\n.align 2\n.globl _png_get_IHDR\n_png_get_IHDR:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_IHDR$pb\nLpng_get_IHDR$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_IHDR-Lpng_get_IHDR$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_IHDR-Lpng_get_IHDR$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_IHDR() {
	__asm__(".symbol_resolver _png_get_IHDR");
#if defined(__arm64__)
	return __elf_lazy_png_get_IHDR;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_IHDR");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_PLTE = { 0, "png_get_PLTE" };
extern void __elf_lazy_png_get_PLTE(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_PLTE\n___elf_lazy_png_get_PLTE:\n\tadrp x16, ___elf_lazy_symbol_png_get_PLTE@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_PLTE@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_PLTE = { 0, "png_get_PLTE" };
__asm__(".text\n.align 2\n.globl _png_get_PLTE\n_png_get_PLTE:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_PLTE$pb\nLpng_get_PLTE$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_PLTE-Lpng_get_PLTE$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_PLTE-Lpng_get_PLTE$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_PLTE() {
	__asm__(".symbol_resolver _png_get_PLTE");
#if defined(__arm64__)
	return __elf_lazy_png_get_PLTE;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_PLTE");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_bKGD = { 0, "png_get_bKGD" };
extern void __elf_lazy_png_get_bKGD(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_bKGD\n___elf_lazy_png_get_bKGD:\n\tadrp x16, ___elf_lazy_symbol_png_get_bKGD@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_bKGD@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_bKGD = { 0, "png_get_bKGD" };
__asm__(".text\n.align 2\n.globl _png_get_bKGD\n_png_get_bKGD:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_bKGD$pb\nLpng_get_bKGD$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_bKGD-Lpng_get_bKGD$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_bKGD-Lpng_get_bKGD$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_bKGD() {
	__asm__(".symbol_resolver _png_get_bKGD");
#if defined(__arm64__)
	return __elf_lazy_png_get_bKGD;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_bKGD");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_bit_depth = { 0, "png_get_bit_depth" };
extern void __elf_lazy_png_get_bit_depth(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_bit_depth\n___elf_lazy_png_get_bit_depth:\n\tadrp x16, ___elf_lazy_symbol_png_get_bit_depth@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_bit_depth@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_bit_depth = { 0, "png_get_bit_depth" };
__asm__(".text\n.align 2\n.globl _png_get_bit_depth\n_png_get_bit_depth:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_bit_depth$pb\nLpng_get_bit_depth$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_bit_depth-Lpng_get_bit_depth$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_bit_depth-Lpng_get_bit_depth$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_bit_depth() {
	__asm__(".symbol_resolver _png_get_bit_depth");
#if defined(__arm64__)
	return __elf_lazy_png_get_bit_depth;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_bit_depth");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_cHRM = { 0, "png_get_cHRM" };
extern void __elf_lazy_png_get_cHRM(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_cHRM\n___elf_lazy_png_get_cHRM:\n\tadrp x16, ___elf_lazy_symbol_png_get_cHRM@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_cHRM@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_cHRM = { 0, "png_get_cHRM" };
__asm__(".text\n.align 2\n.globl _png_get_cHRM\n_png_get_cHRM:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_cHRM$pb\nLpng_get_cHRM$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_cHRM-Lpng_get_cHRM$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_cHRM-Lpng_get_cHRM$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_cHRM() {
	__asm__(".symbol_resolver _png_get_cHRM");
#if defined(__arm64__)
	return __elf_lazy_png_get_cHRM;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_cHRM");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_cHRM_XYZ = { 0, "png_get_cHRM_XYZ" };
extern void __elf_lazy_png_get_cHRM_XYZ(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_cHRM_XYZ\n___elf_lazy_png_get_cHRM_XYZ:\n\tadrp x16, ___elf_lazy_symbol_png_get_cHRM_XYZ@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_cHRM_XYZ@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_cHRM_XYZ = { 0, "png_get_cHRM_XYZ" };
__asm__(".text\n.align 2\n.globl _png_get_cHRM_XYZ\n_png_get_cHRM_XYZ:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_cHRM_XYZ$pb\nLpng_get_cHRM_XYZ$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_cHRM_XYZ-Lpng_get_cHRM_XYZ$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_cHRM_XYZ-Lpng_get_cHRM_XYZ$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_cHRM_XYZ() {
	__asm__(".symbol_resolver _png_get_cHRM_XYZ");
#if defined(__arm64__)
	return __elf_lazy_png_get_cHRM_XYZ;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_cHRM_XYZ");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_cHRM_XYZ_fixed = { 0, "png_get_cHRM_XYZ_fixed" };
extern void __elf_lazy_png_get_cHRM_XYZ_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_cHRM_XYZ_fixed\n___elf_lazy_png_get_cHRM_XYZ_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_get_cHRM_XYZ_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_cHRM_XYZ_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_cHRM_XYZ_fixed = { 0, "png_get_cHRM_XYZ_fixed" };
__asm__(".text\n.align 2\n.globl _png_get_cHRM_XYZ_fixed\n_png_get_cHRM_XYZ_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_cHRM_XYZ_fixed$pb\nLpng_get_cHRM_XYZ_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_cHRM_XYZ_fixed-Lpng_get_cHRM_XYZ_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_cHRM_XYZ_fixed-Lpng_get_cHRM_XYZ_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_cHRM_XYZ_fixed() {
	__asm__(".symbol_resolver _png_get_cHRM_XYZ_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_get_cHRM_XYZ_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_cHRM_XYZ_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_cHRM_fixed = { 0, "png_get_cHRM_fixed" };
extern void __elf_lazy_png_get_cHRM_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_cHRM_fixed\n___elf_lazy_png_get_cHRM_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_get_cHRM_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_cHRM_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_cHRM_fixed = { 0, "png_get_cHRM_fixed" };
__asm__(".text\n.align 2\n.globl _png_get_cHRM_fixed\n_png_get_cHRM_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_cHRM_fixed$pb\nLpng_get_cHRM_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_cHRM_fixed-Lpng_get_cHRM_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_cHRM_fixed-Lpng_get_cHRM_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_cHRM_fixed() {
	__asm__(".symbol_resolver _png_get_cHRM_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_get_cHRM_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_cHRM_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_cICP = { 0, "png_get_cICP" };
extern void __elf_lazy_png_get_cICP(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_cICP\n___elf_lazy_png_get_cICP:\n\tadrp x16, ___elf_lazy_symbol_png_get_cICP@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_cICP@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_cICP = { 0, "png_get_cICP" };
__asm__(".text\n.align 2\n.globl _png_get_cICP\n_png_get_cICP:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_cICP$pb\nLpng_get_cICP$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_cICP-Lpng_get_cICP$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_cICP-Lpng_get_cICP$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_cICP() {
	__asm__(".symbol_resolver _png_get_cICP");
#if defined(__arm64__)
	return __elf_lazy_png_get_cICP;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_cICP");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_cLLI = { 0, "png_get_cLLI" };
extern void __elf_lazy_png_get_cLLI(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_cLLI\n___elf_lazy_png_get_cLLI:\n\tadrp x16, ___elf_lazy_symbol_png_get_cLLI@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_cLLI@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_cLLI = { 0, "png_get_cLLI" };
__asm__(".text\n.align 2\n.globl _png_get_cLLI\n_png_get_cLLI:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_cLLI$pb\nLpng_get_cLLI$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_cLLI-Lpng_get_cLLI$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_cLLI-Lpng_get_cLLI$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_cLLI() {
	__asm__(".symbol_resolver _png_get_cLLI");
#if defined(__arm64__)
	return __elf_lazy_png_get_cLLI;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_cLLI");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_cLLI_fixed = { 0, "png_get_cLLI_fixed" };
extern void __elf_lazy_png_get_cLLI_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_cLLI_fixed\n___elf_lazy_png_get_cLLI_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_get_cLLI_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_cLLI_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_cLLI_fixed = { 0, "png_get_cLLI_fixed" };
__asm__(".text\n.align 2\n.globl _png_get_cLLI_fixed\n_png_get_cLLI_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_cLLI_fixed$pb\nLpng_get_cLLI_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_cLLI_fixed-Lpng_get_cLLI_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_cLLI_fixed-Lpng_get_cLLI_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_cLLI_fixed() {
	__asm__(".symbol_resolver _png_get_cLLI_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_get_cLLI_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_cLLI_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_channels = { 0, "png_get_channels" };
extern void __elf_lazy_png_get_channels(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_channels\n___elf_lazy_png_get_channels:\n\tadrp x16, ___elf_lazy_symbol_png_get_channels@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_channels@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_channels = { 0, "png_get_channels" };
__asm__(".text\n.align 2\n.globl _png_get_channels\n_png_get_channels:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_channels$pb\nLpng_get_channels$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_channels-Lpng_get_channels$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_channels-Lpng_get_channels$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_channels() {
	__asm__(".symbol_resolver _png_get_channels");
#if defined(__arm64__)
	return __elf_lazy_png_get_channels;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_channels");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_chunk_cache_max = { 0, "png_get_chunk_cache_max" };
extern void __elf_lazy_png_get_chunk_cache_max(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_chunk_cache_max\n___elf_lazy_png_get_chunk_cache_max:\n\tadrp x16, ___elf_lazy_symbol_png_get_chunk_cache_max@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_chunk_cache_max@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_chunk_cache_max = { 0, "png_get_chunk_cache_max" };
__asm__(".text\n.align 2\n.globl _png_get_chunk_cache_max\n_png_get_chunk_cache_max:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_chunk_cache_max$pb\nLpng_get_chunk_cache_max$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_chunk_cache_max-Lpng_get_chunk_cache_max$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_chunk_cache_max-Lpng_get_chunk_cache_max$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_chunk_cache_max() {
	__asm__(".symbol_resolver _png_get_chunk_cache_max");
#if defined(__arm64__)
	return __elf_lazy_png_get_chunk_cache_max;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_chunk_cache_max");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_chunk_malloc_max = { 0, "png_get_chunk_malloc_max" };
extern void __elf_lazy_png_get_chunk_malloc_max(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_chunk_malloc_max\n___elf_lazy_png_get_chunk_malloc_max:\n\tadrp x16, ___elf_lazy_symbol_png_get_chunk_malloc_max@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_chunk_malloc_max@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_chunk_malloc_max = { 0, "png_get_chunk_malloc_max" };
__asm__(".text\n.align 2\n.globl _png_get_chunk_malloc_max\n_png_get_chunk_malloc_max:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_chunk_malloc_max$pb\nLpng_get_chunk_malloc_max$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_chunk_malloc_max-Lpng_get_chunk_malloc_max$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_chunk_malloc_max-Lpng_get_chunk_malloc_max$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_chunk_malloc_max() {
	__asm__(".symbol_resolver _png_get_chunk_malloc_max");
#if defined(__arm64__)
	return __elf_lazy_png_get_chunk_malloc_max;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_chunk_malloc_max");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_color_type = { 0, "png_get_color_type" };
extern void __elf_lazy_png_get_color_type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_color_type\n___elf_lazy_png_get_color_type:\n\tadrp x16, ___elf_lazy_symbol_png_get_color_type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_color_type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_color_type = { 0, "png_get_color_type" };
__asm__(".text\n.align 2\n.globl _png_get_color_type\n_png_get_color_type:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_color_type$pb\nLpng_get_color_type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_color_type-Lpng_get_color_type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_color_type-Lpng_get_color_type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_color_type() {
	__asm__(".symbol_resolver _png_get_color_type");
#if defined(__arm64__)
	return __elf_lazy_png_get_color_type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_color_type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_compression_buffer_size = { 0, "png_get_compression_buffer_size" };
extern void __elf_lazy_png_get_compression_buffer_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_compression_buffer_size\n___elf_lazy_png_get_compression_buffer_size:\n\tadrp x16, ___elf_lazy_symbol_png_get_compression_buffer_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_compression_buffer_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_compression_buffer_size = { 0, "png_get_compression_buffer_size" };
__asm__(".text\n.align 2\n.globl _png_get_compression_buffer_size\n_png_get_compression_buffer_size:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_compression_buffer_size$pb\nLpng_get_compression_buffer_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_compression_buffer_size-Lpng_get_compression_buffer_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_compression_buffer_size-Lpng_get_compression_buffer_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_compression_buffer_size() {
	__asm__(".symbol_resolver _png_get_compression_buffer_size");
#if defined(__arm64__)
	return __elf_lazy_png_get_compression_buffer_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_compression_buffer_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_compression_type = { 0, "png_get_compression_type" };
extern void __elf_lazy_png_get_compression_type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_compression_type\n___elf_lazy_png_get_compression_type:\n\tadrp x16, ___elf_lazy_symbol_png_get_compression_type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_compression_type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_compression_type = { 0, "png_get_compression_type" };
__asm__(".text\n.align 2\n.globl _png_get_compression_type\n_png_get_compression_type:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_compression_type$pb\nLpng_get_compression_type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_compression_type-Lpng_get_compression_type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_compression_type-Lpng_get_compression_type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_compression_type() {
	__asm__(".symbol_resolver _png_get_compression_type");
#if defined(__arm64__)
	return __elf_lazy_png_get_compression_type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_compression_type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_copyright = { 0, "png_get_copyright" };
extern void __elf_lazy_png_get_copyright(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_copyright\n___elf_lazy_png_get_copyright:\n\tadrp x16, ___elf_lazy_symbol_png_get_copyright@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_copyright@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_copyright = { 0, "png_get_copyright" };
__asm__(".text\n.align 2\n.globl _png_get_copyright\n_png_get_copyright:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_copyright$pb\nLpng_get_copyright$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_copyright-Lpng_get_copyright$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_copyright-Lpng_get_copyright$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_copyright() {
	__asm__(".symbol_resolver _png_get_copyright");
#if defined(__arm64__)
	return __elf_lazy_png_get_copyright;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_copyright");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_current_pass_number = { 0, "png_get_current_pass_number" };
extern void __elf_lazy_png_get_current_pass_number(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_current_pass_number\n___elf_lazy_png_get_current_pass_number:\n\tadrp x16, ___elf_lazy_symbol_png_get_current_pass_number@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_current_pass_number@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_current_pass_number = { 0, "png_get_current_pass_number" };
__asm__(".text\n.align 2\n.globl _png_get_current_pass_number\n_png_get_current_pass_number:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_current_pass_number$pb\nLpng_get_current_pass_number$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_current_pass_number-Lpng_get_current_pass_number$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_current_pass_number-Lpng_get_current_pass_number$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_current_pass_number() {
	__asm__(".symbol_resolver _png_get_current_pass_number");
#if defined(__arm64__)
	return __elf_lazy_png_get_current_pass_number;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_current_pass_number");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_current_row_number = { 0, "png_get_current_row_number" };
extern void __elf_lazy_png_get_current_row_number(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_current_row_number\n___elf_lazy_png_get_current_row_number:\n\tadrp x16, ___elf_lazy_symbol_png_get_current_row_number@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_current_row_number@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_current_row_number = { 0, "png_get_current_row_number" };
__asm__(".text\n.align 2\n.globl _png_get_current_row_number\n_png_get_current_row_number:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_current_row_number$pb\nLpng_get_current_row_number$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_current_row_number-Lpng_get_current_row_number$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_current_row_number-Lpng_get_current_row_number$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_current_row_number() {
	__asm__(".symbol_resolver _png_get_current_row_number");
#if defined(__arm64__)
	return __elf_lazy_png_get_current_row_number;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_current_row_number");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_eXIf = { 0, "png_get_eXIf" };
extern void __elf_lazy_png_get_eXIf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_eXIf\n___elf_lazy_png_get_eXIf:\n\tadrp x16, ___elf_lazy_symbol_png_get_eXIf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_eXIf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_eXIf = { 0, "png_get_eXIf" };
__asm__(".text\n.align 2\n.globl _png_get_eXIf\n_png_get_eXIf:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_eXIf$pb\nLpng_get_eXIf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_eXIf-Lpng_get_eXIf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_eXIf-Lpng_get_eXIf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_eXIf() {
	__asm__(".symbol_resolver _png_get_eXIf");
#if defined(__arm64__)
	return __elf_lazy_png_get_eXIf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_eXIf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_eXIf_1 = { 0, "png_get_eXIf_1" };
extern void __elf_lazy_png_get_eXIf_1(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_eXIf_1\n___elf_lazy_png_get_eXIf_1:\n\tadrp x16, ___elf_lazy_symbol_png_get_eXIf_1@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_eXIf_1@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_eXIf_1 = { 0, "png_get_eXIf_1" };
__asm__(".text\n.align 2\n.globl _png_get_eXIf_1\n_png_get_eXIf_1:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_eXIf_1$pb\nLpng_get_eXIf_1$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_eXIf_1-Lpng_get_eXIf_1$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_eXIf_1-Lpng_get_eXIf_1$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_eXIf_1() {
	__asm__(".symbol_resolver _png_get_eXIf_1");
#if defined(__arm64__)
	return __elf_lazy_png_get_eXIf_1;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_eXIf_1");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_error_ptr = { 0, "png_get_error_ptr" };
extern void __elf_lazy_png_get_error_ptr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_error_ptr\n___elf_lazy_png_get_error_ptr:\n\tadrp x16, ___elf_lazy_symbol_png_get_error_ptr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_error_ptr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_error_ptr = { 0, "png_get_error_ptr" };
__asm__(".text\n.align 2\n.globl _png_get_error_ptr\n_png_get_error_ptr:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_error_ptr$pb\nLpng_get_error_ptr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_error_ptr-Lpng_get_error_ptr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_error_ptr-Lpng_get_error_ptr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_error_ptr() {
	__asm__(".symbol_resolver _png_get_error_ptr");
#if defined(__arm64__)
	return __elf_lazy_png_get_error_ptr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_error_ptr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_filter_type = { 0, "png_get_filter_type" };
extern void __elf_lazy_png_get_filter_type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_filter_type\n___elf_lazy_png_get_filter_type:\n\tadrp x16, ___elf_lazy_symbol_png_get_filter_type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_filter_type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_filter_type = { 0, "png_get_filter_type" };
__asm__(".text\n.align 2\n.globl _png_get_filter_type\n_png_get_filter_type:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_filter_type$pb\nLpng_get_filter_type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_filter_type-Lpng_get_filter_type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_filter_type-Lpng_get_filter_type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_filter_type() {
	__asm__(".symbol_resolver _png_get_filter_type");
#if defined(__arm64__)
	return __elf_lazy_png_get_filter_type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_filter_type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_gAMA = { 0, "png_get_gAMA" };
extern void __elf_lazy_png_get_gAMA(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_gAMA\n___elf_lazy_png_get_gAMA:\n\tadrp x16, ___elf_lazy_symbol_png_get_gAMA@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_gAMA@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_gAMA = { 0, "png_get_gAMA" };
__asm__(".text\n.align 2\n.globl _png_get_gAMA\n_png_get_gAMA:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_gAMA$pb\nLpng_get_gAMA$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_gAMA-Lpng_get_gAMA$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_gAMA-Lpng_get_gAMA$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_gAMA() {
	__asm__(".symbol_resolver _png_get_gAMA");
#if defined(__arm64__)
	return __elf_lazy_png_get_gAMA;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_gAMA");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_gAMA_fixed = { 0, "png_get_gAMA_fixed" };
extern void __elf_lazy_png_get_gAMA_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_gAMA_fixed\n___elf_lazy_png_get_gAMA_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_get_gAMA_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_gAMA_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_gAMA_fixed = { 0, "png_get_gAMA_fixed" };
__asm__(".text\n.align 2\n.globl _png_get_gAMA_fixed\n_png_get_gAMA_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_gAMA_fixed$pb\nLpng_get_gAMA_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_gAMA_fixed-Lpng_get_gAMA_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_gAMA_fixed-Lpng_get_gAMA_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_gAMA_fixed() {
	__asm__(".symbol_resolver _png_get_gAMA_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_get_gAMA_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_gAMA_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_hIST = { 0, "png_get_hIST" };
extern void __elf_lazy_png_get_hIST(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_hIST\n___elf_lazy_png_get_hIST:\n\tadrp x16, ___elf_lazy_symbol_png_get_hIST@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_hIST@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_hIST = { 0, "png_get_hIST" };
__asm__(".text\n.align 2\n.globl _png_get_hIST\n_png_get_hIST:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_hIST$pb\nLpng_get_hIST$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_hIST-Lpng_get_hIST$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_hIST-Lpng_get_hIST$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_hIST() {
	__asm__(".symbol_resolver _png_get_hIST");
#if defined(__arm64__)
	return __elf_lazy_png_get_hIST;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_hIST");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_header_ver = { 0, "png_get_header_ver" };
extern void __elf_lazy_png_get_header_ver(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_header_ver\n___elf_lazy_png_get_header_ver:\n\tadrp x16, ___elf_lazy_symbol_png_get_header_ver@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_header_ver@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_header_ver = { 0, "png_get_header_ver" };
__asm__(".text\n.align 2\n.globl _png_get_header_ver\n_png_get_header_ver:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_header_ver$pb\nLpng_get_header_ver$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_header_ver-Lpng_get_header_ver$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_header_ver-Lpng_get_header_ver$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_header_ver() {
	__asm__(".symbol_resolver _png_get_header_ver");
#if defined(__arm64__)
	return __elf_lazy_png_get_header_ver;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_header_ver");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_header_version = { 0, "png_get_header_version" };
extern void __elf_lazy_png_get_header_version(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_header_version\n___elf_lazy_png_get_header_version:\n\tadrp x16, ___elf_lazy_symbol_png_get_header_version@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_header_version@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_header_version = { 0, "png_get_header_version" };
__asm__(".text\n.align 2\n.globl _png_get_header_version\n_png_get_header_version:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_header_version$pb\nLpng_get_header_version$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_header_version-Lpng_get_header_version$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_header_version-Lpng_get_header_version$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_header_version() {
	__asm__(".symbol_resolver _png_get_header_version");
#if defined(__arm64__)
	return __elf_lazy_png_get_header_version;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_header_version");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_iCCP = { 0, "png_get_iCCP" };
extern void __elf_lazy_png_get_iCCP(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_iCCP\n___elf_lazy_png_get_iCCP:\n\tadrp x16, ___elf_lazy_symbol_png_get_iCCP@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_iCCP@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_iCCP = { 0, "png_get_iCCP" };
__asm__(".text\n.align 2\n.globl _png_get_iCCP\n_png_get_iCCP:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_iCCP$pb\nLpng_get_iCCP$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_iCCP-Lpng_get_iCCP$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_iCCP-Lpng_get_iCCP$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_iCCP() {
	__asm__(".symbol_resolver _png_get_iCCP");
#if defined(__arm64__)
	return __elf_lazy_png_get_iCCP;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_iCCP");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_image_height = { 0, "png_get_image_height" };
extern void __elf_lazy_png_get_image_height(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_image_height\n___elf_lazy_png_get_image_height:\n\tadrp x16, ___elf_lazy_symbol_png_get_image_height@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_image_height@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_image_height = { 0, "png_get_image_height" };
__asm__(".text\n.align 2\n.globl _png_get_image_height\n_png_get_image_height:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_image_height$pb\nLpng_get_image_height$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_image_height-Lpng_get_image_height$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_image_height-Lpng_get_image_height$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_image_height() {
	__asm__(".symbol_resolver _png_get_image_height");
#if defined(__arm64__)
	return __elf_lazy_png_get_image_height;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_image_height");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_image_width = { 0, "png_get_image_width" };
extern void __elf_lazy_png_get_image_width(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_image_width\n___elf_lazy_png_get_image_width:\n\tadrp x16, ___elf_lazy_symbol_png_get_image_width@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_image_width@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_image_width = { 0, "png_get_image_width" };
__asm__(".text\n.align 2\n.globl _png_get_image_width\n_png_get_image_width:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_image_width$pb\nLpng_get_image_width$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_image_width-Lpng_get_image_width$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_image_width-Lpng_get_image_width$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_image_width() {
	__asm__(".symbol_resolver _png_get_image_width");
#if defined(__arm64__)
	return __elf_lazy_png_get_image_width;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_image_width");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_int_32 = { 0, "png_get_int_32" };
extern void __elf_lazy_png_get_int_32(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_int_32\n___elf_lazy_png_get_int_32:\n\tadrp x16, ___elf_lazy_symbol_png_get_int_32@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_int_32@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_int_32 = { 0, "png_get_int_32" };
__asm__(".text\n.align 2\n.globl _png_get_int_32\n_png_get_int_32:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_int_32$pb\nLpng_get_int_32$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_int_32-Lpng_get_int_32$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_int_32-Lpng_get_int_32$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_int_32() {
	__asm__(".symbol_resolver _png_get_int_32");
#if defined(__arm64__)
	return __elf_lazy_png_get_int_32;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_int_32");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_interlace_type = { 0, "png_get_interlace_type" };
extern void __elf_lazy_png_get_interlace_type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_interlace_type\n___elf_lazy_png_get_interlace_type:\n\tadrp x16, ___elf_lazy_symbol_png_get_interlace_type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_interlace_type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_interlace_type = { 0, "png_get_interlace_type" };
__asm__(".text\n.align 2\n.globl _png_get_interlace_type\n_png_get_interlace_type:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_interlace_type$pb\nLpng_get_interlace_type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_interlace_type-Lpng_get_interlace_type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_interlace_type-Lpng_get_interlace_type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_interlace_type() {
	__asm__(".symbol_resolver _png_get_interlace_type");
#if defined(__arm64__)
	return __elf_lazy_png_get_interlace_type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_interlace_type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_io_chunk_type = { 0, "png_get_io_chunk_type" };
extern void __elf_lazy_png_get_io_chunk_type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_io_chunk_type\n___elf_lazy_png_get_io_chunk_type:\n\tadrp x16, ___elf_lazy_symbol_png_get_io_chunk_type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_io_chunk_type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_io_chunk_type = { 0, "png_get_io_chunk_type" };
__asm__(".text\n.align 2\n.globl _png_get_io_chunk_type\n_png_get_io_chunk_type:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_io_chunk_type$pb\nLpng_get_io_chunk_type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_io_chunk_type-Lpng_get_io_chunk_type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_io_chunk_type-Lpng_get_io_chunk_type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_io_chunk_type() {
	__asm__(".symbol_resolver _png_get_io_chunk_type");
#if defined(__arm64__)
	return __elf_lazy_png_get_io_chunk_type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_io_chunk_type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_io_ptr = { 0, "png_get_io_ptr" };
extern void __elf_lazy_png_get_io_ptr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_io_ptr\n___elf_lazy_png_get_io_ptr:\n\tadrp x16, ___elf_lazy_symbol_png_get_io_ptr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_io_ptr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_io_ptr = { 0, "png_get_io_ptr" };
__asm__(".text\n.align 2\n.globl _png_get_io_ptr\n_png_get_io_ptr:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_io_ptr$pb\nLpng_get_io_ptr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_io_ptr-Lpng_get_io_ptr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_io_ptr-Lpng_get_io_ptr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_io_ptr() {
	__asm__(".symbol_resolver _png_get_io_ptr");
#if defined(__arm64__)
	return __elf_lazy_png_get_io_ptr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_io_ptr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_io_state = { 0, "png_get_io_state" };
extern void __elf_lazy_png_get_io_state(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_io_state\n___elf_lazy_png_get_io_state:\n\tadrp x16, ___elf_lazy_symbol_png_get_io_state@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_io_state@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_io_state = { 0, "png_get_io_state" };
__asm__(".text\n.align 2\n.globl _png_get_io_state\n_png_get_io_state:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_io_state$pb\nLpng_get_io_state$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_io_state-Lpng_get_io_state$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_io_state-Lpng_get_io_state$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_io_state() {
	__asm__(".symbol_resolver _png_get_io_state");
#if defined(__arm64__)
	return __elf_lazy_png_get_io_state;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_io_state");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_libpng_ver = { 0, "png_get_libpng_ver" };
extern void __elf_lazy_png_get_libpng_ver(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_libpng_ver\n___elf_lazy_png_get_libpng_ver:\n\tadrp x16, ___elf_lazy_symbol_png_get_libpng_ver@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_libpng_ver@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_libpng_ver = { 0, "png_get_libpng_ver" };
__asm__(".text\n.align 2\n.globl _png_get_libpng_ver\n_png_get_libpng_ver:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_libpng_ver$pb\nLpng_get_libpng_ver$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_libpng_ver-Lpng_get_libpng_ver$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_libpng_ver-Lpng_get_libpng_ver$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_libpng_ver() {
	__asm__(".symbol_resolver _png_get_libpng_ver");
#if defined(__arm64__)
	return __elf_lazy_png_get_libpng_ver;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_libpng_ver");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_mDCV = { 0, "png_get_mDCV" };
extern void __elf_lazy_png_get_mDCV(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_mDCV\n___elf_lazy_png_get_mDCV:\n\tadrp x16, ___elf_lazy_symbol_png_get_mDCV@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_mDCV@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_mDCV = { 0, "png_get_mDCV" };
__asm__(".text\n.align 2\n.globl _png_get_mDCV\n_png_get_mDCV:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_mDCV$pb\nLpng_get_mDCV$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_mDCV-Lpng_get_mDCV$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_mDCV-Lpng_get_mDCV$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_mDCV() {
	__asm__(".symbol_resolver _png_get_mDCV");
#if defined(__arm64__)
	return __elf_lazy_png_get_mDCV;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_mDCV");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_mDCV_fixed = { 0, "png_get_mDCV_fixed" };
extern void __elf_lazy_png_get_mDCV_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_mDCV_fixed\n___elf_lazy_png_get_mDCV_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_get_mDCV_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_mDCV_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_mDCV_fixed = { 0, "png_get_mDCV_fixed" };
__asm__(".text\n.align 2\n.globl _png_get_mDCV_fixed\n_png_get_mDCV_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_mDCV_fixed$pb\nLpng_get_mDCV_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_mDCV_fixed-Lpng_get_mDCV_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_mDCV_fixed-Lpng_get_mDCV_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_mDCV_fixed() {
	__asm__(".symbol_resolver _png_get_mDCV_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_get_mDCV_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_mDCV_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_mem_ptr = { 0, "png_get_mem_ptr" };
extern void __elf_lazy_png_get_mem_ptr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_mem_ptr\n___elf_lazy_png_get_mem_ptr:\n\tadrp x16, ___elf_lazy_symbol_png_get_mem_ptr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_mem_ptr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_mem_ptr = { 0, "png_get_mem_ptr" };
__asm__(".text\n.align 2\n.globl _png_get_mem_ptr\n_png_get_mem_ptr:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_mem_ptr$pb\nLpng_get_mem_ptr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_mem_ptr-Lpng_get_mem_ptr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_mem_ptr-Lpng_get_mem_ptr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_mem_ptr() {
	__asm__(".symbol_resolver _png_get_mem_ptr");
#if defined(__arm64__)
	return __elf_lazy_png_get_mem_ptr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_mem_ptr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_oFFs = { 0, "png_get_oFFs" };
extern void __elf_lazy_png_get_oFFs(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_oFFs\n___elf_lazy_png_get_oFFs:\n\tadrp x16, ___elf_lazy_symbol_png_get_oFFs@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_oFFs@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_oFFs = { 0, "png_get_oFFs" };
__asm__(".text\n.align 2\n.globl _png_get_oFFs\n_png_get_oFFs:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_oFFs$pb\nLpng_get_oFFs$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_oFFs-Lpng_get_oFFs$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_oFFs-Lpng_get_oFFs$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_oFFs() {
	__asm__(".symbol_resolver _png_get_oFFs");
#if defined(__arm64__)
	return __elf_lazy_png_get_oFFs;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_oFFs");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_pCAL = { 0, "png_get_pCAL" };
extern void __elf_lazy_png_get_pCAL(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_pCAL\n___elf_lazy_png_get_pCAL:\n\tadrp x16, ___elf_lazy_symbol_png_get_pCAL@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_pCAL@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_pCAL = { 0, "png_get_pCAL" };
__asm__(".text\n.align 2\n.globl _png_get_pCAL\n_png_get_pCAL:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_pCAL$pb\nLpng_get_pCAL$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_pCAL-Lpng_get_pCAL$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_pCAL-Lpng_get_pCAL$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_pCAL() {
	__asm__(".symbol_resolver _png_get_pCAL");
#if defined(__arm64__)
	return __elf_lazy_png_get_pCAL;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_pCAL");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_pHYs = { 0, "png_get_pHYs" };
extern void __elf_lazy_png_get_pHYs(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_pHYs\n___elf_lazy_png_get_pHYs:\n\tadrp x16, ___elf_lazy_symbol_png_get_pHYs@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_pHYs@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_pHYs = { 0, "png_get_pHYs" };
__asm__(".text\n.align 2\n.globl _png_get_pHYs\n_png_get_pHYs:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_pHYs$pb\nLpng_get_pHYs$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_pHYs-Lpng_get_pHYs$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_pHYs-Lpng_get_pHYs$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_pHYs() {
	__asm__(".symbol_resolver _png_get_pHYs");
#if defined(__arm64__)
	return __elf_lazy_png_get_pHYs;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_pHYs");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_pHYs_dpi = { 0, "png_get_pHYs_dpi" };
extern void __elf_lazy_png_get_pHYs_dpi(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_pHYs_dpi\n___elf_lazy_png_get_pHYs_dpi:\n\tadrp x16, ___elf_lazy_symbol_png_get_pHYs_dpi@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_pHYs_dpi@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_pHYs_dpi = { 0, "png_get_pHYs_dpi" };
__asm__(".text\n.align 2\n.globl _png_get_pHYs_dpi\n_png_get_pHYs_dpi:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_pHYs_dpi$pb\nLpng_get_pHYs_dpi$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_pHYs_dpi-Lpng_get_pHYs_dpi$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_pHYs_dpi-Lpng_get_pHYs_dpi$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_pHYs_dpi() {
	__asm__(".symbol_resolver _png_get_pHYs_dpi");
#if defined(__arm64__)
	return __elf_lazy_png_get_pHYs_dpi;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_pHYs_dpi");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_palette_max = { 0, "png_get_palette_max" };
extern void __elf_lazy_png_get_palette_max(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_palette_max\n___elf_lazy_png_get_palette_max:\n\tadrp x16, ___elf_lazy_symbol_png_get_palette_max@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_palette_max@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_palette_max = { 0, "png_get_palette_max" };
__asm__(".text\n.align 2\n.globl _png_get_palette_max\n_png_get_palette_max:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_palette_max$pb\nLpng_get_palette_max$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_palette_max-Lpng_get_palette_max$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_palette_max-Lpng_get_palette_max$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_palette_max() {
	__asm__(".symbol_resolver _png_get_palette_max");
#if defined(__arm64__)
	return __elf_lazy_png_get_palette_max;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_palette_max");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_pixel_aspect_ratio = { 0, "png_get_pixel_aspect_ratio" };
extern void __elf_lazy_png_get_pixel_aspect_ratio(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_pixel_aspect_ratio\n___elf_lazy_png_get_pixel_aspect_ratio:\n\tadrp x16, ___elf_lazy_symbol_png_get_pixel_aspect_ratio@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_pixel_aspect_ratio@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_pixel_aspect_ratio = { 0, "png_get_pixel_aspect_ratio" };
__asm__(".text\n.align 2\n.globl _png_get_pixel_aspect_ratio\n_png_get_pixel_aspect_ratio:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_pixel_aspect_ratio$pb\nLpng_get_pixel_aspect_ratio$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_pixel_aspect_ratio-Lpng_get_pixel_aspect_ratio$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_pixel_aspect_ratio-Lpng_get_pixel_aspect_ratio$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_pixel_aspect_ratio() {
	__asm__(".symbol_resolver _png_get_pixel_aspect_ratio");
#if defined(__arm64__)
	return __elf_lazy_png_get_pixel_aspect_ratio;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_pixel_aspect_ratio");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_pixel_aspect_ratio_fixed = { 0, "png_get_pixel_aspect_ratio_fixed" };
extern void __elf_lazy_png_get_pixel_aspect_ratio_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_pixel_aspect_ratio_fixed\n___elf_lazy_png_get_pixel_aspect_ratio_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_get_pixel_aspect_ratio_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_pixel_aspect_ratio_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_pixel_aspect_ratio_fixed = { 0, "png_get_pixel_aspect_ratio_fixed" };
__asm__(".text\n.align 2\n.globl _png_get_pixel_aspect_ratio_fixed\n_png_get_pixel_aspect_ratio_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_pixel_aspect_ratio_fixed$pb\nLpng_get_pixel_aspect_ratio_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_pixel_aspect_ratio_fixed-Lpng_get_pixel_aspect_ratio_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_pixel_aspect_ratio_fixed-Lpng_get_pixel_aspect_ratio_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_pixel_aspect_ratio_fixed() {
	__asm__(".symbol_resolver _png_get_pixel_aspect_ratio_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_get_pixel_aspect_ratio_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_pixel_aspect_ratio_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_pixels_per_inch = { 0, "png_get_pixels_per_inch" };
extern void __elf_lazy_png_get_pixels_per_inch(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_pixels_per_inch\n___elf_lazy_png_get_pixels_per_inch:\n\tadrp x16, ___elf_lazy_symbol_png_get_pixels_per_inch@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_pixels_per_inch@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_pixels_per_inch = { 0, "png_get_pixels_per_inch" };
__asm__(".text\n.align 2\n.globl _png_get_pixels_per_inch\n_png_get_pixels_per_inch:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_pixels_per_inch$pb\nLpng_get_pixels_per_inch$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_pixels_per_inch-Lpng_get_pixels_per_inch$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_pixels_per_inch-Lpng_get_pixels_per_inch$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_pixels_per_inch() {
	__asm__(".symbol_resolver _png_get_pixels_per_inch");
#if defined(__arm64__)
	return __elf_lazy_png_get_pixels_per_inch;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_pixels_per_inch");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_pixels_per_meter = { 0, "png_get_pixels_per_meter" };
extern void __elf_lazy_png_get_pixels_per_meter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_pixels_per_meter\n___elf_lazy_png_get_pixels_per_meter:\n\tadrp x16, ___elf_lazy_symbol_png_get_pixels_per_meter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_pixels_per_meter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_pixels_per_meter = { 0, "png_get_pixels_per_meter" };
__asm__(".text\n.align 2\n.globl _png_get_pixels_per_meter\n_png_get_pixels_per_meter:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_pixels_per_meter$pb\nLpng_get_pixels_per_meter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_pixels_per_meter-Lpng_get_pixels_per_meter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_pixels_per_meter-Lpng_get_pixels_per_meter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_pixels_per_meter() {
	__asm__(".symbol_resolver _png_get_pixels_per_meter");
#if defined(__arm64__)
	return __elf_lazy_png_get_pixels_per_meter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_pixels_per_meter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_progressive_ptr = { 0, "png_get_progressive_ptr" };
extern void __elf_lazy_png_get_progressive_ptr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_progressive_ptr\n___elf_lazy_png_get_progressive_ptr:\n\tadrp x16, ___elf_lazy_symbol_png_get_progressive_ptr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_progressive_ptr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_progressive_ptr = { 0, "png_get_progressive_ptr" };
__asm__(".text\n.align 2\n.globl _png_get_progressive_ptr\n_png_get_progressive_ptr:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_progressive_ptr$pb\nLpng_get_progressive_ptr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_progressive_ptr-Lpng_get_progressive_ptr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_progressive_ptr-Lpng_get_progressive_ptr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_progressive_ptr() {
	__asm__(".symbol_resolver _png_get_progressive_ptr");
#if defined(__arm64__)
	return __elf_lazy_png_get_progressive_ptr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_progressive_ptr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_rgb_to_gray_status = { 0, "png_get_rgb_to_gray_status" };
extern void __elf_lazy_png_get_rgb_to_gray_status(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_rgb_to_gray_status\n___elf_lazy_png_get_rgb_to_gray_status:\n\tadrp x16, ___elf_lazy_symbol_png_get_rgb_to_gray_status@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_rgb_to_gray_status@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_rgb_to_gray_status = { 0, "png_get_rgb_to_gray_status" };
__asm__(".text\n.align 2\n.globl _png_get_rgb_to_gray_status\n_png_get_rgb_to_gray_status:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_rgb_to_gray_status$pb\nLpng_get_rgb_to_gray_status$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_rgb_to_gray_status-Lpng_get_rgb_to_gray_status$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_rgb_to_gray_status-Lpng_get_rgb_to_gray_status$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_rgb_to_gray_status() {
	__asm__(".symbol_resolver _png_get_rgb_to_gray_status");
#if defined(__arm64__)
	return __elf_lazy_png_get_rgb_to_gray_status;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_rgb_to_gray_status");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_rowbytes = { 0, "png_get_rowbytes" };
extern void __elf_lazy_png_get_rowbytes(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_rowbytes\n___elf_lazy_png_get_rowbytes:\n\tadrp x16, ___elf_lazy_symbol_png_get_rowbytes@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_rowbytes@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_rowbytes = { 0, "png_get_rowbytes" };
__asm__(".text\n.align 2\n.globl _png_get_rowbytes\n_png_get_rowbytes:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_rowbytes$pb\nLpng_get_rowbytes$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_rowbytes-Lpng_get_rowbytes$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_rowbytes-Lpng_get_rowbytes$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_rowbytes() {
	__asm__(".symbol_resolver _png_get_rowbytes");
#if defined(__arm64__)
	return __elf_lazy_png_get_rowbytes;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_rowbytes");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_rows = { 0, "png_get_rows" };
extern void __elf_lazy_png_get_rows(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_rows\n___elf_lazy_png_get_rows:\n\tadrp x16, ___elf_lazy_symbol_png_get_rows@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_rows@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_rows = { 0, "png_get_rows" };
__asm__(".text\n.align 2\n.globl _png_get_rows\n_png_get_rows:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_rows$pb\nLpng_get_rows$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_rows-Lpng_get_rows$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_rows-Lpng_get_rows$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_rows() {
	__asm__(".symbol_resolver _png_get_rows");
#if defined(__arm64__)
	return __elf_lazy_png_get_rows;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_rows");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_sBIT = { 0, "png_get_sBIT" };
extern void __elf_lazy_png_get_sBIT(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_sBIT\n___elf_lazy_png_get_sBIT:\n\tadrp x16, ___elf_lazy_symbol_png_get_sBIT@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_sBIT@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_sBIT = { 0, "png_get_sBIT" };
__asm__(".text\n.align 2\n.globl _png_get_sBIT\n_png_get_sBIT:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_sBIT$pb\nLpng_get_sBIT$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_sBIT-Lpng_get_sBIT$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_sBIT-Lpng_get_sBIT$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_sBIT() {
	__asm__(".symbol_resolver _png_get_sBIT");
#if defined(__arm64__)
	return __elf_lazy_png_get_sBIT;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_sBIT");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_sCAL = { 0, "png_get_sCAL" };
extern void __elf_lazy_png_get_sCAL(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_sCAL\n___elf_lazy_png_get_sCAL:\n\tadrp x16, ___elf_lazy_symbol_png_get_sCAL@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_sCAL@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_sCAL = { 0, "png_get_sCAL" };
__asm__(".text\n.align 2\n.globl _png_get_sCAL\n_png_get_sCAL:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_sCAL$pb\nLpng_get_sCAL$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_sCAL-Lpng_get_sCAL$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_sCAL-Lpng_get_sCAL$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_sCAL() {
	__asm__(".symbol_resolver _png_get_sCAL");
#if defined(__arm64__)
	return __elf_lazy_png_get_sCAL;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_sCAL");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_sCAL_fixed = { 0, "png_get_sCAL_fixed" };
extern void __elf_lazy_png_get_sCAL_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_sCAL_fixed\n___elf_lazy_png_get_sCAL_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_get_sCAL_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_sCAL_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_sCAL_fixed = { 0, "png_get_sCAL_fixed" };
__asm__(".text\n.align 2\n.globl _png_get_sCAL_fixed\n_png_get_sCAL_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_sCAL_fixed$pb\nLpng_get_sCAL_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_sCAL_fixed-Lpng_get_sCAL_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_sCAL_fixed-Lpng_get_sCAL_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_sCAL_fixed() {
	__asm__(".symbol_resolver _png_get_sCAL_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_get_sCAL_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_sCAL_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_sCAL_s = { 0, "png_get_sCAL_s" };
extern void __elf_lazy_png_get_sCAL_s(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_sCAL_s\n___elf_lazy_png_get_sCAL_s:\n\tadrp x16, ___elf_lazy_symbol_png_get_sCAL_s@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_sCAL_s@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_sCAL_s = { 0, "png_get_sCAL_s" };
__asm__(".text\n.align 2\n.globl _png_get_sCAL_s\n_png_get_sCAL_s:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_sCAL_s$pb\nLpng_get_sCAL_s$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_sCAL_s-Lpng_get_sCAL_s$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_sCAL_s-Lpng_get_sCAL_s$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_sCAL_s() {
	__asm__(".symbol_resolver _png_get_sCAL_s");
#if defined(__arm64__)
	return __elf_lazy_png_get_sCAL_s;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_sCAL_s");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_sPLT = { 0, "png_get_sPLT" };
extern void __elf_lazy_png_get_sPLT(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_sPLT\n___elf_lazy_png_get_sPLT:\n\tadrp x16, ___elf_lazy_symbol_png_get_sPLT@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_sPLT@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_sPLT = { 0, "png_get_sPLT" };
__asm__(".text\n.align 2\n.globl _png_get_sPLT\n_png_get_sPLT:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_sPLT$pb\nLpng_get_sPLT$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_sPLT-Lpng_get_sPLT$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_sPLT-Lpng_get_sPLT$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_sPLT() {
	__asm__(".symbol_resolver _png_get_sPLT");
#if defined(__arm64__)
	return __elf_lazy_png_get_sPLT;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_sPLT");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_sRGB = { 0, "png_get_sRGB" };
extern void __elf_lazy_png_get_sRGB(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_sRGB\n___elf_lazy_png_get_sRGB:\n\tadrp x16, ___elf_lazy_symbol_png_get_sRGB@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_sRGB@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_sRGB = { 0, "png_get_sRGB" };
__asm__(".text\n.align 2\n.globl _png_get_sRGB\n_png_get_sRGB:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_sRGB$pb\nLpng_get_sRGB$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_sRGB-Lpng_get_sRGB$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_sRGB-Lpng_get_sRGB$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_sRGB() {
	__asm__(".symbol_resolver _png_get_sRGB");
#if defined(__arm64__)
	return __elf_lazy_png_get_sRGB;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_sRGB");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_signature = { 0, "png_get_signature" };
extern void __elf_lazy_png_get_signature(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_signature\n___elf_lazy_png_get_signature:\n\tadrp x16, ___elf_lazy_symbol_png_get_signature@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_signature@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_signature = { 0, "png_get_signature" };
__asm__(".text\n.align 2\n.globl _png_get_signature\n_png_get_signature:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_signature$pb\nLpng_get_signature$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_signature-Lpng_get_signature$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_signature-Lpng_get_signature$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_signature() {
	__asm__(".symbol_resolver _png_get_signature");
#if defined(__arm64__)
	return __elf_lazy_png_get_signature;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_signature");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_tIME = { 0, "png_get_tIME" };
extern void __elf_lazy_png_get_tIME(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_tIME\n___elf_lazy_png_get_tIME:\n\tadrp x16, ___elf_lazy_symbol_png_get_tIME@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_tIME@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_tIME = { 0, "png_get_tIME" };
__asm__(".text\n.align 2\n.globl _png_get_tIME\n_png_get_tIME:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_tIME$pb\nLpng_get_tIME$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_tIME-Lpng_get_tIME$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_tIME-Lpng_get_tIME$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_tIME() {
	__asm__(".symbol_resolver _png_get_tIME");
#if defined(__arm64__)
	return __elf_lazy_png_get_tIME;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_tIME");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_tRNS = { 0, "png_get_tRNS" };
extern void __elf_lazy_png_get_tRNS(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_tRNS\n___elf_lazy_png_get_tRNS:\n\tadrp x16, ___elf_lazy_symbol_png_get_tRNS@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_tRNS@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_tRNS = { 0, "png_get_tRNS" };
__asm__(".text\n.align 2\n.globl _png_get_tRNS\n_png_get_tRNS:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_tRNS$pb\nLpng_get_tRNS$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_tRNS-Lpng_get_tRNS$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_tRNS-Lpng_get_tRNS$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_tRNS() {
	__asm__(".symbol_resolver _png_get_tRNS");
#if defined(__arm64__)
	return __elf_lazy_png_get_tRNS;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_tRNS");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_text = { 0, "png_get_text" };
extern void __elf_lazy_png_get_text(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_text\n___elf_lazy_png_get_text:\n\tadrp x16, ___elf_lazy_symbol_png_get_text@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_text@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_text = { 0, "png_get_text" };
__asm__(".text\n.align 2\n.globl _png_get_text\n_png_get_text:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_text$pb\nLpng_get_text$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_text-Lpng_get_text$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_text-Lpng_get_text$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_text() {
	__asm__(".symbol_resolver _png_get_text");
#if defined(__arm64__)
	return __elf_lazy_png_get_text;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_text");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_uint_16 = { 0, "png_get_uint_16" };
extern void __elf_lazy_png_get_uint_16(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_uint_16\n___elf_lazy_png_get_uint_16:\n\tadrp x16, ___elf_lazy_symbol_png_get_uint_16@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_uint_16@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_uint_16 = { 0, "png_get_uint_16" };
__asm__(".text\n.align 2\n.globl _png_get_uint_16\n_png_get_uint_16:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_uint_16$pb\nLpng_get_uint_16$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_uint_16-Lpng_get_uint_16$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_uint_16-Lpng_get_uint_16$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_uint_16() {
	__asm__(".symbol_resolver _png_get_uint_16");
#if defined(__arm64__)
	return __elf_lazy_png_get_uint_16;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_uint_16");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_uint_31 = { 0, "png_get_uint_31" };
extern void __elf_lazy_png_get_uint_31(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_uint_31\n___elf_lazy_png_get_uint_31:\n\tadrp x16, ___elf_lazy_symbol_png_get_uint_31@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_uint_31@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_uint_31 = { 0, "png_get_uint_31" };
__asm__(".text\n.align 2\n.globl _png_get_uint_31\n_png_get_uint_31:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_uint_31$pb\nLpng_get_uint_31$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_uint_31-Lpng_get_uint_31$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_uint_31-Lpng_get_uint_31$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_uint_31() {
	__asm__(".symbol_resolver _png_get_uint_31");
#if defined(__arm64__)
	return __elf_lazy_png_get_uint_31;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_uint_31");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_uint_32 = { 0, "png_get_uint_32" };
extern void __elf_lazy_png_get_uint_32(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_uint_32\n___elf_lazy_png_get_uint_32:\n\tadrp x16, ___elf_lazy_symbol_png_get_uint_32@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_uint_32@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_uint_32 = { 0, "png_get_uint_32" };
__asm__(".text\n.align 2\n.globl _png_get_uint_32\n_png_get_uint_32:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_uint_32$pb\nLpng_get_uint_32$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_uint_32-Lpng_get_uint_32$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_uint_32-Lpng_get_uint_32$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_uint_32() {
	__asm__(".symbol_resolver _png_get_uint_32");
#if defined(__arm64__)
	return __elf_lazy_png_get_uint_32;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_uint_32");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_unknown_chunks = { 0, "png_get_unknown_chunks" };
extern void __elf_lazy_png_get_unknown_chunks(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_unknown_chunks\n___elf_lazy_png_get_unknown_chunks:\n\tadrp x16, ___elf_lazy_symbol_png_get_unknown_chunks@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_unknown_chunks@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_unknown_chunks = { 0, "png_get_unknown_chunks" };
__asm__(".text\n.align 2\n.globl _png_get_unknown_chunks\n_png_get_unknown_chunks:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_unknown_chunks$pb\nLpng_get_unknown_chunks$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_unknown_chunks-Lpng_get_unknown_chunks$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_unknown_chunks-Lpng_get_unknown_chunks$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_unknown_chunks() {
	__asm__(".symbol_resolver _png_get_unknown_chunks");
#if defined(__arm64__)
	return __elf_lazy_png_get_unknown_chunks;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_unknown_chunks");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_user_chunk_ptr = { 0, "png_get_user_chunk_ptr" };
extern void __elf_lazy_png_get_user_chunk_ptr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_user_chunk_ptr\n___elf_lazy_png_get_user_chunk_ptr:\n\tadrp x16, ___elf_lazy_symbol_png_get_user_chunk_ptr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_user_chunk_ptr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_user_chunk_ptr = { 0, "png_get_user_chunk_ptr" };
__asm__(".text\n.align 2\n.globl _png_get_user_chunk_ptr\n_png_get_user_chunk_ptr:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_user_chunk_ptr$pb\nLpng_get_user_chunk_ptr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_user_chunk_ptr-Lpng_get_user_chunk_ptr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_user_chunk_ptr-Lpng_get_user_chunk_ptr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_user_chunk_ptr() {
	__asm__(".symbol_resolver _png_get_user_chunk_ptr");
#if defined(__arm64__)
	return __elf_lazy_png_get_user_chunk_ptr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_user_chunk_ptr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_user_height_max = { 0, "png_get_user_height_max" };
extern void __elf_lazy_png_get_user_height_max(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_user_height_max\n___elf_lazy_png_get_user_height_max:\n\tadrp x16, ___elf_lazy_symbol_png_get_user_height_max@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_user_height_max@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_user_height_max = { 0, "png_get_user_height_max" };
__asm__(".text\n.align 2\n.globl _png_get_user_height_max\n_png_get_user_height_max:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_user_height_max$pb\nLpng_get_user_height_max$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_user_height_max-Lpng_get_user_height_max$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_user_height_max-Lpng_get_user_height_max$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_user_height_max() {
	__asm__(".symbol_resolver _png_get_user_height_max");
#if defined(__arm64__)
	return __elf_lazy_png_get_user_height_max;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_user_height_max");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_user_transform_ptr = { 0, "png_get_user_transform_ptr" };
extern void __elf_lazy_png_get_user_transform_ptr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_user_transform_ptr\n___elf_lazy_png_get_user_transform_ptr:\n\tadrp x16, ___elf_lazy_symbol_png_get_user_transform_ptr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_user_transform_ptr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_user_transform_ptr = { 0, "png_get_user_transform_ptr" };
__asm__(".text\n.align 2\n.globl _png_get_user_transform_ptr\n_png_get_user_transform_ptr:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_user_transform_ptr$pb\nLpng_get_user_transform_ptr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_user_transform_ptr-Lpng_get_user_transform_ptr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_user_transform_ptr-Lpng_get_user_transform_ptr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_user_transform_ptr() {
	__asm__(".symbol_resolver _png_get_user_transform_ptr");
#if defined(__arm64__)
	return __elf_lazy_png_get_user_transform_ptr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_user_transform_ptr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_user_width_max = { 0, "png_get_user_width_max" };
extern void __elf_lazy_png_get_user_width_max(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_user_width_max\n___elf_lazy_png_get_user_width_max:\n\tadrp x16, ___elf_lazy_symbol_png_get_user_width_max@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_user_width_max@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_user_width_max = { 0, "png_get_user_width_max" };
__asm__(".text\n.align 2\n.globl _png_get_user_width_max\n_png_get_user_width_max:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_user_width_max$pb\nLpng_get_user_width_max$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_user_width_max-Lpng_get_user_width_max$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_user_width_max-Lpng_get_user_width_max$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_user_width_max() {
	__asm__(".symbol_resolver _png_get_user_width_max");
#if defined(__arm64__)
	return __elf_lazy_png_get_user_width_max;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_user_width_max");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_valid = { 0, "png_get_valid" };
extern void __elf_lazy_png_get_valid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_valid\n___elf_lazy_png_get_valid:\n\tadrp x16, ___elf_lazy_symbol_png_get_valid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_valid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_valid = { 0, "png_get_valid" };
__asm__(".text\n.align 2\n.globl _png_get_valid\n_png_get_valid:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_valid$pb\nLpng_get_valid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_valid-Lpng_get_valid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_valid-Lpng_get_valid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_valid() {
	__asm__(".symbol_resolver _png_get_valid");
#if defined(__arm64__)
	return __elf_lazy_png_get_valid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_valid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_x_offset_inches = { 0, "png_get_x_offset_inches" };
extern void __elf_lazy_png_get_x_offset_inches(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_x_offset_inches\n___elf_lazy_png_get_x_offset_inches:\n\tadrp x16, ___elf_lazy_symbol_png_get_x_offset_inches@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_x_offset_inches@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_x_offset_inches = { 0, "png_get_x_offset_inches" };
__asm__(".text\n.align 2\n.globl _png_get_x_offset_inches\n_png_get_x_offset_inches:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_x_offset_inches$pb\nLpng_get_x_offset_inches$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_x_offset_inches-Lpng_get_x_offset_inches$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_x_offset_inches-Lpng_get_x_offset_inches$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_x_offset_inches() {
	__asm__(".symbol_resolver _png_get_x_offset_inches");
#if defined(__arm64__)
	return __elf_lazy_png_get_x_offset_inches;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_x_offset_inches");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_x_offset_inches_fixed = { 0, "png_get_x_offset_inches_fixed" };
extern void __elf_lazy_png_get_x_offset_inches_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_x_offset_inches_fixed\n___elf_lazy_png_get_x_offset_inches_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_get_x_offset_inches_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_x_offset_inches_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_x_offset_inches_fixed = { 0, "png_get_x_offset_inches_fixed" };
__asm__(".text\n.align 2\n.globl _png_get_x_offset_inches_fixed\n_png_get_x_offset_inches_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_x_offset_inches_fixed$pb\nLpng_get_x_offset_inches_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_x_offset_inches_fixed-Lpng_get_x_offset_inches_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_x_offset_inches_fixed-Lpng_get_x_offset_inches_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_x_offset_inches_fixed() {
	__asm__(".symbol_resolver _png_get_x_offset_inches_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_get_x_offset_inches_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_x_offset_inches_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_x_offset_microns = { 0, "png_get_x_offset_microns" };
extern void __elf_lazy_png_get_x_offset_microns(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_x_offset_microns\n___elf_lazy_png_get_x_offset_microns:\n\tadrp x16, ___elf_lazy_symbol_png_get_x_offset_microns@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_x_offset_microns@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_x_offset_microns = { 0, "png_get_x_offset_microns" };
__asm__(".text\n.align 2\n.globl _png_get_x_offset_microns\n_png_get_x_offset_microns:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_x_offset_microns$pb\nLpng_get_x_offset_microns$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_x_offset_microns-Lpng_get_x_offset_microns$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_x_offset_microns-Lpng_get_x_offset_microns$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_x_offset_microns() {
	__asm__(".symbol_resolver _png_get_x_offset_microns");
#if defined(__arm64__)
	return __elf_lazy_png_get_x_offset_microns;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_x_offset_microns");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_x_offset_pixels = { 0, "png_get_x_offset_pixels" };
extern void __elf_lazy_png_get_x_offset_pixels(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_x_offset_pixels\n___elf_lazy_png_get_x_offset_pixels:\n\tadrp x16, ___elf_lazy_symbol_png_get_x_offset_pixels@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_x_offset_pixels@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_x_offset_pixels = { 0, "png_get_x_offset_pixels" };
__asm__(".text\n.align 2\n.globl _png_get_x_offset_pixels\n_png_get_x_offset_pixels:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_x_offset_pixels$pb\nLpng_get_x_offset_pixels$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_x_offset_pixels-Lpng_get_x_offset_pixels$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_x_offset_pixels-Lpng_get_x_offset_pixels$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_x_offset_pixels() {
	__asm__(".symbol_resolver _png_get_x_offset_pixels");
#if defined(__arm64__)
	return __elf_lazy_png_get_x_offset_pixels;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_x_offset_pixels");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_x_pixels_per_inch = { 0, "png_get_x_pixels_per_inch" };
extern void __elf_lazy_png_get_x_pixels_per_inch(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_x_pixels_per_inch\n___elf_lazy_png_get_x_pixels_per_inch:\n\tadrp x16, ___elf_lazy_symbol_png_get_x_pixels_per_inch@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_x_pixels_per_inch@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_x_pixels_per_inch = { 0, "png_get_x_pixels_per_inch" };
__asm__(".text\n.align 2\n.globl _png_get_x_pixels_per_inch\n_png_get_x_pixels_per_inch:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_x_pixels_per_inch$pb\nLpng_get_x_pixels_per_inch$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_x_pixels_per_inch-Lpng_get_x_pixels_per_inch$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_x_pixels_per_inch-Lpng_get_x_pixels_per_inch$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_x_pixels_per_inch() {
	__asm__(".symbol_resolver _png_get_x_pixels_per_inch");
#if defined(__arm64__)
	return __elf_lazy_png_get_x_pixels_per_inch;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_x_pixels_per_inch");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_x_pixels_per_meter = { 0, "png_get_x_pixels_per_meter" };
extern void __elf_lazy_png_get_x_pixels_per_meter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_x_pixels_per_meter\n___elf_lazy_png_get_x_pixels_per_meter:\n\tadrp x16, ___elf_lazy_symbol_png_get_x_pixels_per_meter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_x_pixels_per_meter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_x_pixels_per_meter = { 0, "png_get_x_pixels_per_meter" };
__asm__(".text\n.align 2\n.globl _png_get_x_pixels_per_meter\n_png_get_x_pixels_per_meter:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_x_pixels_per_meter$pb\nLpng_get_x_pixels_per_meter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_x_pixels_per_meter-Lpng_get_x_pixels_per_meter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_x_pixels_per_meter-Lpng_get_x_pixels_per_meter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_x_pixels_per_meter() {
	__asm__(".symbol_resolver _png_get_x_pixels_per_meter");
#if defined(__arm64__)
	return __elf_lazy_png_get_x_pixels_per_meter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_x_pixels_per_meter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_y_offset_inches = { 0, "png_get_y_offset_inches" };
extern void __elf_lazy_png_get_y_offset_inches(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_y_offset_inches\n___elf_lazy_png_get_y_offset_inches:\n\tadrp x16, ___elf_lazy_symbol_png_get_y_offset_inches@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_y_offset_inches@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_y_offset_inches = { 0, "png_get_y_offset_inches" };
__asm__(".text\n.align 2\n.globl _png_get_y_offset_inches\n_png_get_y_offset_inches:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_y_offset_inches$pb\nLpng_get_y_offset_inches$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_y_offset_inches-Lpng_get_y_offset_inches$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_y_offset_inches-Lpng_get_y_offset_inches$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_y_offset_inches() {
	__asm__(".symbol_resolver _png_get_y_offset_inches");
#if defined(__arm64__)
	return __elf_lazy_png_get_y_offset_inches;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_y_offset_inches");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_y_offset_inches_fixed = { 0, "png_get_y_offset_inches_fixed" };
extern void __elf_lazy_png_get_y_offset_inches_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_y_offset_inches_fixed\n___elf_lazy_png_get_y_offset_inches_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_get_y_offset_inches_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_y_offset_inches_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_y_offset_inches_fixed = { 0, "png_get_y_offset_inches_fixed" };
__asm__(".text\n.align 2\n.globl _png_get_y_offset_inches_fixed\n_png_get_y_offset_inches_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_y_offset_inches_fixed$pb\nLpng_get_y_offset_inches_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_y_offset_inches_fixed-Lpng_get_y_offset_inches_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_y_offset_inches_fixed-Lpng_get_y_offset_inches_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_y_offset_inches_fixed() {
	__asm__(".symbol_resolver _png_get_y_offset_inches_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_get_y_offset_inches_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_y_offset_inches_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_y_offset_microns = { 0, "png_get_y_offset_microns" };
extern void __elf_lazy_png_get_y_offset_microns(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_y_offset_microns\n___elf_lazy_png_get_y_offset_microns:\n\tadrp x16, ___elf_lazy_symbol_png_get_y_offset_microns@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_y_offset_microns@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_y_offset_microns = { 0, "png_get_y_offset_microns" };
__asm__(".text\n.align 2\n.globl _png_get_y_offset_microns\n_png_get_y_offset_microns:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_y_offset_microns$pb\nLpng_get_y_offset_microns$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_y_offset_microns-Lpng_get_y_offset_microns$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_y_offset_microns-Lpng_get_y_offset_microns$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_y_offset_microns() {
	__asm__(".symbol_resolver _png_get_y_offset_microns");
#if defined(__arm64__)
	return __elf_lazy_png_get_y_offset_microns;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_y_offset_microns");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_y_offset_pixels = { 0, "png_get_y_offset_pixels" };
extern void __elf_lazy_png_get_y_offset_pixels(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_y_offset_pixels\n___elf_lazy_png_get_y_offset_pixels:\n\tadrp x16, ___elf_lazy_symbol_png_get_y_offset_pixels@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_y_offset_pixels@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_y_offset_pixels = { 0, "png_get_y_offset_pixels" };
__asm__(".text\n.align 2\n.globl _png_get_y_offset_pixels\n_png_get_y_offset_pixels:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_y_offset_pixels$pb\nLpng_get_y_offset_pixels$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_y_offset_pixels-Lpng_get_y_offset_pixels$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_y_offset_pixels-Lpng_get_y_offset_pixels$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_y_offset_pixels() {
	__asm__(".symbol_resolver _png_get_y_offset_pixels");
#if defined(__arm64__)
	return __elf_lazy_png_get_y_offset_pixels;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_y_offset_pixels");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_y_pixels_per_inch = { 0, "png_get_y_pixels_per_inch" };
extern void __elf_lazy_png_get_y_pixels_per_inch(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_y_pixels_per_inch\n___elf_lazy_png_get_y_pixels_per_inch:\n\tadrp x16, ___elf_lazy_symbol_png_get_y_pixels_per_inch@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_y_pixels_per_inch@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_y_pixels_per_inch = { 0, "png_get_y_pixels_per_inch" };
__asm__(".text\n.align 2\n.globl _png_get_y_pixels_per_inch\n_png_get_y_pixels_per_inch:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_y_pixels_per_inch$pb\nLpng_get_y_pixels_per_inch$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_y_pixels_per_inch-Lpng_get_y_pixels_per_inch$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_y_pixels_per_inch-Lpng_get_y_pixels_per_inch$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_y_pixels_per_inch() {
	__asm__(".symbol_resolver _png_get_y_pixels_per_inch");
#if defined(__arm64__)
	return __elf_lazy_png_get_y_pixels_per_inch;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_y_pixels_per_inch");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_y_pixels_per_meter = { 0, "png_get_y_pixels_per_meter" };
extern void __elf_lazy_png_get_y_pixels_per_meter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_get_y_pixels_per_meter\n___elf_lazy_png_get_y_pixels_per_meter:\n\tadrp x16, ___elf_lazy_symbol_png_get_y_pixels_per_meter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_get_y_pixels_per_meter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_get_y_pixels_per_meter = { 0, "png_get_y_pixels_per_meter" };
__asm__(".text\n.align 2\n.globl _png_get_y_pixels_per_meter\n_png_get_y_pixels_per_meter:\n\tmflr r0\n\tbcl 20, 31, Lpng_get_y_pixels_per_meter$pb\nLpng_get_y_pixels_per_meter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_get_y_pixels_per_meter-Lpng_get_y_pixels_per_meter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_get_y_pixels_per_meter-Lpng_get_y_pixels_per_meter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_get_y_pixels_per_meter() {
	__asm__(".symbol_resolver _png_get_y_pixels_per_meter");
#if defined(__arm64__)
	return __elf_lazy_png_get_y_pixels_per_meter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_get_y_pixels_per_meter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_handle_as_unknown = { 0, "png_handle_as_unknown" };
extern void __elf_lazy_png_handle_as_unknown(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_handle_as_unknown\n___elf_lazy_png_handle_as_unknown:\n\tadrp x16, ___elf_lazy_symbol_png_handle_as_unknown@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_handle_as_unknown@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_handle_as_unknown = { 0, "png_handle_as_unknown" };
__asm__(".text\n.align 2\n.globl _png_handle_as_unknown\n_png_handle_as_unknown:\n\tmflr r0\n\tbcl 20, 31, Lpng_handle_as_unknown$pb\nLpng_handle_as_unknown$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_handle_as_unknown-Lpng_handle_as_unknown$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_handle_as_unknown-Lpng_handle_as_unknown$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_handle_as_unknown() {
	__asm__(".symbol_resolver _png_handle_as_unknown");
#if defined(__arm64__)
	return __elf_lazy_png_handle_as_unknown;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_handle_as_unknown");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_begin_read_from_file = { 0, "png_image_begin_read_from_file" };
extern void __elf_lazy_png_image_begin_read_from_file(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_image_begin_read_from_file\n___elf_lazy_png_image_begin_read_from_file:\n\tadrp x16, ___elf_lazy_symbol_png_image_begin_read_from_file@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_image_begin_read_from_file@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_begin_read_from_file = { 0, "png_image_begin_read_from_file" };
__asm__(".text\n.align 2\n.globl _png_image_begin_read_from_file\n_png_image_begin_read_from_file:\n\tmflr r0\n\tbcl 20, 31, Lpng_image_begin_read_from_file$pb\nLpng_image_begin_read_from_file$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_image_begin_read_from_file-Lpng_image_begin_read_from_file$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_image_begin_read_from_file-Lpng_image_begin_read_from_file$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_image_begin_read_from_file() {
	__asm__(".symbol_resolver _png_image_begin_read_from_file");
#if defined(__arm64__)
	return __elf_lazy_png_image_begin_read_from_file;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_image_begin_read_from_file");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_begin_read_from_memory = { 0, "png_image_begin_read_from_memory" };
extern void __elf_lazy_png_image_begin_read_from_memory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_image_begin_read_from_memory\n___elf_lazy_png_image_begin_read_from_memory:\n\tadrp x16, ___elf_lazy_symbol_png_image_begin_read_from_memory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_image_begin_read_from_memory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_begin_read_from_memory = { 0, "png_image_begin_read_from_memory" };
__asm__(".text\n.align 2\n.globl _png_image_begin_read_from_memory\n_png_image_begin_read_from_memory:\n\tmflr r0\n\tbcl 20, 31, Lpng_image_begin_read_from_memory$pb\nLpng_image_begin_read_from_memory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_image_begin_read_from_memory-Lpng_image_begin_read_from_memory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_image_begin_read_from_memory-Lpng_image_begin_read_from_memory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_image_begin_read_from_memory() {
	__asm__(".symbol_resolver _png_image_begin_read_from_memory");
#if defined(__arm64__)
	return __elf_lazy_png_image_begin_read_from_memory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_image_begin_read_from_memory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_begin_read_from_stdio = { 0, "png_image_begin_read_from_stdio" };
extern void __elf_lazy_png_image_begin_read_from_stdio(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_image_begin_read_from_stdio\n___elf_lazy_png_image_begin_read_from_stdio:\n\tadrp x16, ___elf_lazy_symbol_png_image_begin_read_from_stdio@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_image_begin_read_from_stdio@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_begin_read_from_stdio = { 0, "png_image_begin_read_from_stdio" };
__asm__(".text\n.align 2\n.globl _png_image_begin_read_from_stdio\n_png_image_begin_read_from_stdio:\n\tmflr r0\n\tbcl 20, 31, Lpng_image_begin_read_from_stdio$pb\nLpng_image_begin_read_from_stdio$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_image_begin_read_from_stdio-Lpng_image_begin_read_from_stdio$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_image_begin_read_from_stdio-Lpng_image_begin_read_from_stdio$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_image_begin_read_from_stdio() {
	__asm__(".symbol_resolver _png_image_begin_read_from_stdio");
#if defined(__arm64__)
	return __elf_lazy_png_image_begin_read_from_stdio;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_image_begin_read_from_stdio");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_finish_read = { 0, "png_image_finish_read" };
extern void __elf_lazy_png_image_finish_read(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_image_finish_read\n___elf_lazy_png_image_finish_read:\n\tadrp x16, ___elf_lazy_symbol_png_image_finish_read@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_image_finish_read@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_finish_read = { 0, "png_image_finish_read" };
__asm__(".text\n.align 2\n.globl _png_image_finish_read\n_png_image_finish_read:\n\tmflr r0\n\tbcl 20, 31, Lpng_image_finish_read$pb\nLpng_image_finish_read$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_image_finish_read-Lpng_image_finish_read$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_image_finish_read-Lpng_image_finish_read$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_image_finish_read() {
	__asm__(".symbol_resolver _png_image_finish_read");
#if defined(__arm64__)
	return __elf_lazy_png_image_finish_read;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_image_finish_read");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_free = { 0, "png_image_free" };
extern void __elf_lazy_png_image_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_image_free\n___elf_lazy_png_image_free:\n\tadrp x16, ___elf_lazy_symbol_png_image_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_image_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_free = { 0, "png_image_free" };
__asm__(".text\n.align 2\n.globl _png_image_free\n_png_image_free:\n\tmflr r0\n\tbcl 20, 31, Lpng_image_free$pb\nLpng_image_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_image_free-Lpng_image_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_image_free-Lpng_image_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_image_free() {
	__asm__(".symbol_resolver _png_image_free");
#if defined(__arm64__)
	return __elf_lazy_png_image_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_image_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_write_to_file = { 0, "png_image_write_to_file" };
extern void __elf_lazy_png_image_write_to_file(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_image_write_to_file\n___elf_lazy_png_image_write_to_file:\n\tadrp x16, ___elf_lazy_symbol_png_image_write_to_file@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_image_write_to_file@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_write_to_file = { 0, "png_image_write_to_file" };
__asm__(".text\n.align 2\n.globl _png_image_write_to_file\n_png_image_write_to_file:\n\tmflr r0\n\tbcl 20, 31, Lpng_image_write_to_file$pb\nLpng_image_write_to_file$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_image_write_to_file-Lpng_image_write_to_file$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_image_write_to_file-Lpng_image_write_to_file$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_image_write_to_file() {
	__asm__(".symbol_resolver _png_image_write_to_file");
#if defined(__arm64__)
	return __elf_lazy_png_image_write_to_file;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_image_write_to_file");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_write_to_memory = { 0, "png_image_write_to_memory" };
extern void __elf_lazy_png_image_write_to_memory(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_image_write_to_memory\n___elf_lazy_png_image_write_to_memory:\n\tadrp x16, ___elf_lazy_symbol_png_image_write_to_memory@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_image_write_to_memory@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_write_to_memory = { 0, "png_image_write_to_memory" };
__asm__(".text\n.align 2\n.globl _png_image_write_to_memory\n_png_image_write_to_memory:\n\tmflr r0\n\tbcl 20, 31, Lpng_image_write_to_memory$pb\nLpng_image_write_to_memory$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_image_write_to_memory-Lpng_image_write_to_memory$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_image_write_to_memory-Lpng_image_write_to_memory$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_image_write_to_memory() {
	__asm__(".symbol_resolver _png_image_write_to_memory");
#if defined(__arm64__)
	return __elf_lazy_png_image_write_to_memory;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_image_write_to_memory");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_write_to_stdio = { 0, "png_image_write_to_stdio" };
extern void __elf_lazy_png_image_write_to_stdio(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_image_write_to_stdio\n___elf_lazy_png_image_write_to_stdio:\n\tadrp x16, ___elf_lazy_symbol_png_image_write_to_stdio@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_image_write_to_stdio@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_image_write_to_stdio = { 0, "png_image_write_to_stdio" };
__asm__(".text\n.align 2\n.globl _png_image_write_to_stdio\n_png_image_write_to_stdio:\n\tmflr r0\n\tbcl 20, 31, Lpng_image_write_to_stdio$pb\nLpng_image_write_to_stdio$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_image_write_to_stdio-Lpng_image_write_to_stdio$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_image_write_to_stdio-Lpng_image_write_to_stdio$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_image_write_to_stdio() {
	__asm__(".symbol_resolver _png_image_write_to_stdio");
#if defined(__arm64__)
	return __elf_lazy_png_image_write_to_stdio;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_image_write_to_stdio");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_info_init_3 = { 0, "png_info_init_3" };
extern void __elf_lazy_png_info_init_3(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_info_init_3\n___elf_lazy_png_info_init_3:\n\tadrp x16, ___elf_lazy_symbol_png_info_init_3@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_info_init_3@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_info_init_3 = { 0, "png_info_init_3" };
__asm__(".text\n.align 2\n.globl _png_info_init_3\n_png_info_init_3:\n\tmflr r0\n\tbcl 20, 31, Lpng_info_init_3$pb\nLpng_info_init_3$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_info_init_3-Lpng_info_init_3$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_info_init_3-Lpng_info_init_3$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_info_init_3() {
	__asm__(".symbol_resolver _png_info_init_3");
#if defined(__arm64__)
	return __elf_lazy_png_info_init_3;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_info_init_3");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_init_io = { 0, "png_init_io" };
extern void __elf_lazy_png_init_io(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_init_io\n___elf_lazy_png_init_io:\n\tadrp x16, ___elf_lazy_symbol_png_init_io@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_init_io@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_init_io = { 0, "png_init_io" };
__asm__(".text\n.align 2\n.globl _png_init_io\n_png_init_io:\n\tmflr r0\n\tbcl 20, 31, Lpng_init_io$pb\nLpng_init_io$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_init_io-Lpng_init_io$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_init_io-Lpng_init_io$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_init_io() {
	__asm__(".symbol_resolver _png_init_io");
#if defined(__arm64__)
	return __elf_lazy_png_init_io;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_init_io");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_longjmp = { 0, "png_longjmp" };
extern void __elf_lazy_png_longjmp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_longjmp\n___elf_lazy_png_longjmp:\n\tadrp x16, ___elf_lazy_symbol_png_longjmp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_longjmp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_longjmp = { 0, "png_longjmp" };
__asm__(".text\n.align 2\n.globl _png_longjmp\n_png_longjmp:\n\tmflr r0\n\tbcl 20, 31, Lpng_longjmp$pb\nLpng_longjmp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_longjmp-Lpng_longjmp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_longjmp-Lpng_longjmp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_longjmp() {
	__asm__(".symbol_resolver _png_longjmp");
#if defined(__arm64__)
	return __elf_lazy_png_longjmp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_longjmp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_malloc = { 0, "png_malloc" };
extern void __elf_lazy_png_malloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_malloc\n___elf_lazy_png_malloc:\n\tadrp x16, ___elf_lazy_symbol_png_malloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_malloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_malloc = { 0, "png_malloc" };
__asm__(".text\n.align 2\n.globl _png_malloc\n_png_malloc:\n\tmflr r0\n\tbcl 20, 31, Lpng_malloc$pb\nLpng_malloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_malloc-Lpng_malloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_malloc-Lpng_malloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_malloc() {
	__asm__(".symbol_resolver _png_malloc");
#if defined(__arm64__)
	return __elf_lazy_png_malloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_malloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_malloc_default = { 0, "png_malloc_default" };
extern void __elf_lazy_png_malloc_default(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_malloc_default\n___elf_lazy_png_malloc_default:\n\tadrp x16, ___elf_lazy_symbol_png_malloc_default@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_malloc_default@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_malloc_default = { 0, "png_malloc_default" };
__asm__(".text\n.align 2\n.globl _png_malloc_default\n_png_malloc_default:\n\tmflr r0\n\tbcl 20, 31, Lpng_malloc_default$pb\nLpng_malloc_default$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_malloc_default-Lpng_malloc_default$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_malloc_default-Lpng_malloc_default$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_malloc_default() {
	__asm__(".symbol_resolver _png_malloc_default");
#if defined(__arm64__)
	return __elf_lazy_png_malloc_default;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_malloc_default");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_malloc_warn = { 0, "png_malloc_warn" };
extern void __elf_lazy_png_malloc_warn(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_malloc_warn\n___elf_lazy_png_malloc_warn:\n\tadrp x16, ___elf_lazy_symbol_png_malloc_warn@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_malloc_warn@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_malloc_warn = { 0, "png_malloc_warn" };
__asm__(".text\n.align 2\n.globl _png_malloc_warn\n_png_malloc_warn:\n\tmflr r0\n\tbcl 20, 31, Lpng_malloc_warn$pb\nLpng_malloc_warn$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_malloc_warn-Lpng_malloc_warn$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_malloc_warn-Lpng_malloc_warn$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_malloc_warn() {
	__asm__(".symbol_resolver _png_malloc_warn");
#if defined(__arm64__)
	return __elf_lazy_png_malloc_warn;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_malloc_warn");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_permit_mng_features = { 0, "png_permit_mng_features" };
extern void __elf_lazy_png_permit_mng_features(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_permit_mng_features\n___elf_lazy_png_permit_mng_features:\n\tadrp x16, ___elf_lazy_symbol_png_permit_mng_features@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_permit_mng_features@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_permit_mng_features = { 0, "png_permit_mng_features" };
__asm__(".text\n.align 2\n.globl _png_permit_mng_features\n_png_permit_mng_features:\n\tmflr r0\n\tbcl 20, 31, Lpng_permit_mng_features$pb\nLpng_permit_mng_features$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_permit_mng_features-Lpng_permit_mng_features$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_permit_mng_features-Lpng_permit_mng_features$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_permit_mng_features() {
	__asm__(".symbol_resolver _png_permit_mng_features");
#if defined(__arm64__)
	return __elf_lazy_png_permit_mng_features;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_permit_mng_features");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_process_data = { 0, "png_process_data" };
extern void __elf_lazy_png_process_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_process_data\n___elf_lazy_png_process_data:\n\tadrp x16, ___elf_lazy_symbol_png_process_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_process_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_process_data = { 0, "png_process_data" };
__asm__(".text\n.align 2\n.globl _png_process_data\n_png_process_data:\n\tmflr r0\n\tbcl 20, 31, Lpng_process_data$pb\nLpng_process_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_process_data-Lpng_process_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_process_data-Lpng_process_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_process_data() {
	__asm__(".symbol_resolver _png_process_data");
#if defined(__arm64__)
	return __elf_lazy_png_process_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_process_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_process_data_pause = { 0, "png_process_data_pause" };
extern void __elf_lazy_png_process_data_pause(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_process_data_pause\n___elf_lazy_png_process_data_pause:\n\tadrp x16, ___elf_lazy_symbol_png_process_data_pause@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_process_data_pause@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_process_data_pause = { 0, "png_process_data_pause" };
__asm__(".text\n.align 2\n.globl _png_process_data_pause\n_png_process_data_pause:\n\tmflr r0\n\tbcl 20, 31, Lpng_process_data_pause$pb\nLpng_process_data_pause$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_process_data_pause-Lpng_process_data_pause$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_process_data_pause-Lpng_process_data_pause$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_process_data_pause() {
	__asm__(".symbol_resolver _png_process_data_pause");
#if defined(__arm64__)
	return __elf_lazy_png_process_data_pause;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_process_data_pause");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_process_data_skip = { 0, "png_process_data_skip" };
extern void __elf_lazy_png_process_data_skip(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_process_data_skip\n___elf_lazy_png_process_data_skip:\n\tadrp x16, ___elf_lazy_symbol_png_process_data_skip@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_process_data_skip@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_process_data_skip = { 0, "png_process_data_skip" };
__asm__(".text\n.align 2\n.globl _png_process_data_skip\n_png_process_data_skip:\n\tmflr r0\n\tbcl 20, 31, Lpng_process_data_skip$pb\nLpng_process_data_skip$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_process_data_skip-Lpng_process_data_skip$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_process_data_skip-Lpng_process_data_skip$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_process_data_skip() {
	__asm__(".symbol_resolver _png_process_data_skip");
#if defined(__arm64__)
	return __elf_lazy_png_process_data_skip;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_process_data_skip");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_progressive_combine_row = { 0, "png_progressive_combine_row" };
extern void __elf_lazy_png_progressive_combine_row(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_progressive_combine_row\n___elf_lazy_png_progressive_combine_row:\n\tadrp x16, ___elf_lazy_symbol_png_progressive_combine_row@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_progressive_combine_row@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_progressive_combine_row = { 0, "png_progressive_combine_row" };
__asm__(".text\n.align 2\n.globl _png_progressive_combine_row\n_png_progressive_combine_row:\n\tmflr r0\n\tbcl 20, 31, Lpng_progressive_combine_row$pb\nLpng_progressive_combine_row$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_progressive_combine_row-Lpng_progressive_combine_row$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_progressive_combine_row-Lpng_progressive_combine_row$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_progressive_combine_row() {
	__asm__(".symbol_resolver _png_progressive_combine_row");
#if defined(__arm64__)
	return __elf_lazy_png_progressive_combine_row;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_progressive_combine_row");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_read_end = { 0, "png_read_end" };
extern void __elf_lazy_png_read_end(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_read_end\n___elf_lazy_png_read_end:\n\tadrp x16, ___elf_lazy_symbol_png_read_end@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_read_end@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_read_end = { 0, "png_read_end" };
__asm__(".text\n.align 2\n.globl _png_read_end\n_png_read_end:\n\tmflr r0\n\tbcl 20, 31, Lpng_read_end$pb\nLpng_read_end$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_read_end-Lpng_read_end$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_read_end-Lpng_read_end$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_read_end() {
	__asm__(".symbol_resolver _png_read_end");
#if defined(__arm64__)
	return __elf_lazy_png_read_end;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_read_end");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_read_image = { 0, "png_read_image" };
extern void __elf_lazy_png_read_image(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_read_image\n___elf_lazy_png_read_image:\n\tadrp x16, ___elf_lazy_symbol_png_read_image@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_read_image@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_read_image = { 0, "png_read_image" };
__asm__(".text\n.align 2\n.globl _png_read_image\n_png_read_image:\n\tmflr r0\n\tbcl 20, 31, Lpng_read_image$pb\nLpng_read_image$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_read_image-Lpng_read_image$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_read_image-Lpng_read_image$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_read_image() {
	__asm__(".symbol_resolver _png_read_image");
#if defined(__arm64__)
	return __elf_lazy_png_read_image;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_read_image");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_read_info = { 0, "png_read_info" };
extern void __elf_lazy_png_read_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_read_info\n___elf_lazy_png_read_info:\n\tadrp x16, ___elf_lazy_symbol_png_read_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_read_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_read_info = { 0, "png_read_info" };
__asm__(".text\n.align 2\n.globl _png_read_info\n_png_read_info:\n\tmflr r0\n\tbcl 20, 31, Lpng_read_info$pb\nLpng_read_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_read_info-Lpng_read_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_read_info-Lpng_read_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_read_info() {
	__asm__(".symbol_resolver _png_read_info");
#if defined(__arm64__)
	return __elf_lazy_png_read_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_read_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_read_png = { 0, "png_read_png" };
extern void __elf_lazy_png_read_png(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_read_png\n___elf_lazy_png_read_png:\n\tadrp x16, ___elf_lazy_symbol_png_read_png@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_read_png@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_read_png = { 0, "png_read_png" };
__asm__(".text\n.align 2\n.globl _png_read_png\n_png_read_png:\n\tmflr r0\n\tbcl 20, 31, Lpng_read_png$pb\nLpng_read_png$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_read_png-Lpng_read_png$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_read_png-Lpng_read_png$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_read_png() {
	__asm__(".symbol_resolver _png_read_png");
#if defined(__arm64__)
	return __elf_lazy_png_read_png;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_read_png");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_read_row = { 0, "png_read_row" };
extern void __elf_lazy_png_read_row(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_read_row\n___elf_lazy_png_read_row:\n\tadrp x16, ___elf_lazy_symbol_png_read_row@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_read_row@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_read_row = { 0, "png_read_row" };
__asm__(".text\n.align 2\n.globl _png_read_row\n_png_read_row:\n\tmflr r0\n\tbcl 20, 31, Lpng_read_row$pb\nLpng_read_row$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_read_row-Lpng_read_row$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_read_row-Lpng_read_row$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_read_row() {
	__asm__(".symbol_resolver _png_read_row");
#if defined(__arm64__)
	return __elf_lazy_png_read_row;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_read_row");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_read_rows = { 0, "png_read_rows" };
extern void __elf_lazy_png_read_rows(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_read_rows\n___elf_lazy_png_read_rows:\n\tadrp x16, ___elf_lazy_symbol_png_read_rows@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_read_rows@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_read_rows = { 0, "png_read_rows" };
__asm__(".text\n.align 2\n.globl _png_read_rows\n_png_read_rows:\n\tmflr r0\n\tbcl 20, 31, Lpng_read_rows$pb\nLpng_read_rows$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_read_rows-Lpng_read_rows$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_read_rows-Lpng_read_rows$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_read_rows() {
	__asm__(".symbol_resolver _png_read_rows");
#if defined(__arm64__)
	return __elf_lazy_png_read_rows;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_read_rows");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_read_update_info = { 0, "png_read_update_info" };
extern void __elf_lazy_png_read_update_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_read_update_info\n___elf_lazy_png_read_update_info:\n\tadrp x16, ___elf_lazy_symbol_png_read_update_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_read_update_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_read_update_info = { 0, "png_read_update_info" };
__asm__(".text\n.align 2\n.globl _png_read_update_info\n_png_read_update_info:\n\tmflr r0\n\tbcl 20, 31, Lpng_read_update_info$pb\nLpng_read_update_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_read_update_info-Lpng_read_update_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_read_update_info-Lpng_read_update_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_read_update_info() {
	__asm__(".symbol_resolver _png_read_update_info");
#if defined(__arm64__)
	return __elf_lazy_png_read_update_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_read_update_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_reset_zstream = { 0, "png_reset_zstream" };
extern void __elf_lazy_png_reset_zstream(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_reset_zstream\n___elf_lazy_png_reset_zstream:\n\tadrp x16, ___elf_lazy_symbol_png_reset_zstream@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_reset_zstream@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_reset_zstream = { 0, "png_reset_zstream" };
__asm__(".text\n.align 2\n.globl _png_reset_zstream\n_png_reset_zstream:\n\tmflr r0\n\tbcl 20, 31, Lpng_reset_zstream$pb\nLpng_reset_zstream$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_reset_zstream-Lpng_reset_zstream$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_reset_zstream-Lpng_reset_zstream$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_reset_zstream() {
	__asm__(".symbol_resolver _png_reset_zstream");
#if defined(__arm64__)
	return __elf_lazy_png_reset_zstream;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_reset_zstream");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_save_int_32 = { 0, "png_save_int_32" };
extern void __elf_lazy_png_save_int_32(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_save_int_32\n___elf_lazy_png_save_int_32:\n\tadrp x16, ___elf_lazy_symbol_png_save_int_32@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_save_int_32@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_save_int_32 = { 0, "png_save_int_32" };
__asm__(".text\n.align 2\n.globl _png_save_int_32\n_png_save_int_32:\n\tmflr r0\n\tbcl 20, 31, Lpng_save_int_32$pb\nLpng_save_int_32$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_save_int_32-Lpng_save_int_32$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_save_int_32-Lpng_save_int_32$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_save_int_32() {
	__asm__(".symbol_resolver _png_save_int_32");
#if defined(__arm64__)
	return __elf_lazy_png_save_int_32;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_save_int_32");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_save_uint_16 = { 0, "png_save_uint_16" };
extern void __elf_lazy_png_save_uint_16(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_save_uint_16\n___elf_lazy_png_save_uint_16:\n\tadrp x16, ___elf_lazy_symbol_png_save_uint_16@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_save_uint_16@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_save_uint_16 = { 0, "png_save_uint_16" };
__asm__(".text\n.align 2\n.globl _png_save_uint_16\n_png_save_uint_16:\n\tmflr r0\n\tbcl 20, 31, Lpng_save_uint_16$pb\nLpng_save_uint_16$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_save_uint_16-Lpng_save_uint_16$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_save_uint_16-Lpng_save_uint_16$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_save_uint_16() {
	__asm__(".symbol_resolver _png_save_uint_16");
#if defined(__arm64__)
	return __elf_lazy_png_save_uint_16;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_save_uint_16");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_save_uint_32 = { 0, "png_save_uint_32" };
extern void __elf_lazy_png_save_uint_32(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_save_uint_32\n___elf_lazy_png_save_uint_32:\n\tadrp x16, ___elf_lazy_symbol_png_save_uint_32@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_save_uint_32@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_save_uint_32 = { 0, "png_save_uint_32" };
__asm__(".text\n.align 2\n.globl _png_save_uint_32\n_png_save_uint_32:\n\tmflr r0\n\tbcl 20, 31, Lpng_save_uint_32$pb\nLpng_save_uint_32$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_save_uint_32-Lpng_save_uint_32$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_save_uint_32-Lpng_save_uint_32$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_save_uint_32() {
	__asm__(".symbol_resolver _png_save_uint_32");
#if defined(__arm64__)
	return __elf_lazy_png_save_uint_32;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_save_uint_32");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_IHDR = { 0, "png_set_IHDR" };
extern void __elf_lazy_png_set_IHDR(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_IHDR\n___elf_lazy_png_set_IHDR:\n\tadrp x16, ___elf_lazy_symbol_png_set_IHDR@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_IHDR@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_IHDR = { 0, "png_set_IHDR" };
__asm__(".text\n.align 2\n.globl _png_set_IHDR\n_png_set_IHDR:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_IHDR$pb\nLpng_set_IHDR$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_IHDR-Lpng_set_IHDR$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_IHDR-Lpng_set_IHDR$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_IHDR() {
	__asm__(".symbol_resolver _png_set_IHDR");
#if defined(__arm64__)
	return __elf_lazy_png_set_IHDR;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_IHDR");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_PLTE = { 0, "png_set_PLTE" };
extern void __elf_lazy_png_set_PLTE(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_PLTE\n___elf_lazy_png_set_PLTE:\n\tadrp x16, ___elf_lazy_symbol_png_set_PLTE@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_PLTE@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_PLTE = { 0, "png_set_PLTE" };
__asm__(".text\n.align 2\n.globl _png_set_PLTE\n_png_set_PLTE:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_PLTE$pb\nLpng_set_PLTE$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_PLTE-Lpng_set_PLTE$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_PLTE-Lpng_set_PLTE$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_PLTE() {
	__asm__(".symbol_resolver _png_set_PLTE");
#if defined(__arm64__)
	return __elf_lazy_png_set_PLTE;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_PLTE");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_add_alpha = { 0, "png_set_add_alpha" };
extern void __elf_lazy_png_set_add_alpha(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_add_alpha\n___elf_lazy_png_set_add_alpha:\n\tadrp x16, ___elf_lazy_symbol_png_set_add_alpha@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_add_alpha@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_add_alpha = { 0, "png_set_add_alpha" };
__asm__(".text\n.align 2\n.globl _png_set_add_alpha\n_png_set_add_alpha:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_add_alpha$pb\nLpng_set_add_alpha$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_add_alpha-Lpng_set_add_alpha$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_add_alpha-Lpng_set_add_alpha$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_add_alpha() {
	__asm__(".symbol_resolver _png_set_add_alpha");
#if defined(__arm64__)
	return __elf_lazy_png_set_add_alpha;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_add_alpha");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_alpha_mode = { 0, "png_set_alpha_mode" };
extern void __elf_lazy_png_set_alpha_mode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_alpha_mode\n___elf_lazy_png_set_alpha_mode:\n\tadrp x16, ___elf_lazy_symbol_png_set_alpha_mode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_alpha_mode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_alpha_mode = { 0, "png_set_alpha_mode" };
__asm__(".text\n.align 2\n.globl _png_set_alpha_mode\n_png_set_alpha_mode:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_alpha_mode$pb\nLpng_set_alpha_mode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_alpha_mode-Lpng_set_alpha_mode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_alpha_mode-Lpng_set_alpha_mode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_alpha_mode() {
	__asm__(".symbol_resolver _png_set_alpha_mode");
#if defined(__arm64__)
	return __elf_lazy_png_set_alpha_mode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_alpha_mode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_alpha_mode_fixed = { 0, "png_set_alpha_mode_fixed" };
extern void __elf_lazy_png_set_alpha_mode_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_alpha_mode_fixed\n___elf_lazy_png_set_alpha_mode_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_set_alpha_mode_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_alpha_mode_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_alpha_mode_fixed = { 0, "png_set_alpha_mode_fixed" };
__asm__(".text\n.align 2\n.globl _png_set_alpha_mode_fixed\n_png_set_alpha_mode_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_alpha_mode_fixed$pb\nLpng_set_alpha_mode_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_alpha_mode_fixed-Lpng_set_alpha_mode_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_alpha_mode_fixed-Lpng_set_alpha_mode_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_alpha_mode_fixed() {
	__asm__(".symbol_resolver _png_set_alpha_mode_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_set_alpha_mode_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_alpha_mode_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_bKGD = { 0, "png_set_bKGD" };
extern void __elf_lazy_png_set_bKGD(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_bKGD\n___elf_lazy_png_set_bKGD:\n\tadrp x16, ___elf_lazy_symbol_png_set_bKGD@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_bKGD@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_bKGD = { 0, "png_set_bKGD" };
__asm__(".text\n.align 2\n.globl _png_set_bKGD\n_png_set_bKGD:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_bKGD$pb\nLpng_set_bKGD$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_bKGD-Lpng_set_bKGD$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_bKGD-Lpng_set_bKGD$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_bKGD() {
	__asm__(".symbol_resolver _png_set_bKGD");
#if defined(__arm64__)
	return __elf_lazy_png_set_bKGD;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_bKGD");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_background = { 0, "png_set_background" };
extern void __elf_lazy_png_set_background(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_background\n___elf_lazy_png_set_background:\n\tadrp x16, ___elf_lazy_symbol_png_set_background@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_background@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_background = { 0, "png_set_background" };
__asm__(".text\n.align 2\n.globl _png_set_background\n_png_set_background:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_background$pb\nLpng_set_background$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_background-Lpng_set_background$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_background-Lpng_set_background$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_background() {
	__asm__(".symbol_resolver _png_set_background");
#if defined(__arm64__)
	return __elf_lazy_png_set_background;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_background");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_background_fixed = { 0, "png_set_background_fixed" };
extern void __elf_lazy_png_set_background_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_background_fixed\n___elf_lazy_png_set_background_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_set_background_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_background_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_background_fixed = { 0, "png_set_background_fixed" };
__asm__(".text\n.align 2\n.globl _png_set_background_fixed\n_png_set_background_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_background_fixed$pb\nLpng_set_background_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_background_fixed-Lpng_set_background_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_background_fixed-Lpng_set_background_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_background_fixed() {
	__asm__(".symbol_resolver _png_set_background_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_set_background_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_background_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_benign_errors = { 0, "png_set_benign_errors" };
extern void __elf_lazy_png_set_benign_errors(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_benign_errors\n___elf_lazy_png_set_benign_errors:\n\tadrp x16, ___elf_lazy_symbol_png_set_benign_errors@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_benign_errors@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_benign_errors = { 0, "png_set_benign_errors" };
__asm__(".text\n.align 2\n.globl _png_set_benign_errors\n_png_set_benign_errors:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_benign_errors$pb\nLpng_set_benign_errors$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_benign_errors-Lpng_set_benign_errors$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_benign_errors-Lpng_set_benign_errors$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_benign_errors() {
	__asm__(".symbol_resolver _png_set_benign_errors");
#if defined(__arm64__)
	return __elf_lazy_png_set_benign_errors;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_benign_errors");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_bgr = { 0, "png_set_bgr" };
extern void __elf_lazy_png_set_bgr(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_bgr\n___elf_lazy_png_set_bgr:\n\tadrp x16, ___elf_lazy_symbol_png_set_bgr@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_bgr@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_bgr = { 0, "png_set_bgr" };
__asm__(".text\n.align 2\n.globl _png_set_bgr\n_png_set_bgr:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_bgr$pb\nLpng_set_bgr$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_bgr-Lpng_set_bgr$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_bgr-Lpng_set_bgr$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_bgr() {
	__asm__(".symbol_resolver _png_set_bgr");
#if defined(__arm64__)
	return __elf_lazy_png_set_bgr;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_bgr");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_cHRM = { 0, "png_set_cHRM" };
extern void __elf_lazy_png_set_cHRM(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_cHRM\n___elf_lazy_png_set_cHRM:\n\tadrp x16, ___elf_lazy_symbol_png_set_cHRM@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_cHRM@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_cHRM = { 0, "png_set_cHRM" };
__asm__(".text\n.align 2\n.globl _png_set_cHRM\n_png_set_cHRM:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_cHRM$pb\nLpng_set_cHRM$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_cHRM-Lpng_set_cHRM$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_cHRM-Lpng_set_cHRM$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_cHRM() {
	__asm__(".symbol_resolver _png_set_cHRM");
#if defined(__arm64__)
	return __elf_lazy_png_set_cHRM;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_cHRM");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_cHRM_XYZ = { 0, "png_set_cHRM_XYZ" };
extern void __elf_lazy_png_set_cHRM_XYZ(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_cHRM_XYZ\n___elf_lazy_png_set_cHRM_XYZ:\n\tadrp x16, ___elf_lazy_symbol_png_set_cHRM_XYZ@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_cHRM_XYZ@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_cHRM_XYZ = { 0, "png_set_cHRM_XYZ" };
__asm__(".text\n.align 2\n.globl _png_set_cHRM_XYZ\n_png_set_cHRM_XYZ:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_cHRM_XYZ$pb\nLpng_set_cHRM_XYZ$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_cHRM_XYZ-Lpng_set_cHRM_XYZ$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_cHRM_XYZ-Lpng_set_cHRM_XYZ$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_cHRM_XYZ() {
	__asm__(".symbol_resolver _png_set_cHRM_XYZ");
#if defined(__arm64__)
	return __elf_lazy_png_set_cHRM_XYZ;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_cHRM_XYZ");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_cHRM_XYZ_fixed = { 0, "png_set_cHRM_XYZ_fixed" };
extern void __elf_lazy_png_set_cHRM_XYZ_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_cHRM_XYZ_fixed\n___elf_lazy_png_set_cHRM_XYZ_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_set_cHRM_XYZ_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_cHRM_XYZ_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_cHRM_XYZ_fixed = { 0, "png_set_cHRM_XYZ_fixed" };
__asm__(".text\n.align 2\n.globl _png_set_cHRM_XYZ_fixed\n_png_set_cHRM_XYZ_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_cHRM_XYZ_fixed$pb\nLpng_set_cHRM_XYZ_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_cHRM_XYZ_fixed-Lpng_set_cHRM_XYZ_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_cHRM_XYZ_fixed-Lpng_set_cHRM_XYZ_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_cHRM_XYZ_fixed() {
	__asm__(".symbol_resolver _png_set_cHRM_XYZ_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_set_cHRM_XYZ_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_cHRM_XYZ_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_cHRM_fixed = { 0, "png_set_cHRM_fixed" };
extern void __elf_lazy_png_set_cHRM_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_cHRM_fixed\n___elf_lazy_png_set_cHRM_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_set_cHRM_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_cHRM_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_cHRM_fixed = { 0, "png_set_cHRM_fixed" };
__asm__(".text\n.align 2\n.globl _png_set_cHRM_fixed\n_png_set_cHRM_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_cHRM_fixed$pb\nLpng_set_cHRM_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_cHRM_fixed-Lpng_set_cHRM_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_cHRM_fixed-Lpng_set_cHRM_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_cHRM_fixed() {
	__asm__(".symbol_resolver _png_set_cHRM_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_set_cHRM_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_cHRM_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_cICP = { 0, "png_set_cICP" };
extern void __elf_lazy_png_set_cICP(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_cICP\n___elf_lazy_png_set_cICP:\n\tadrp x16, ___elf_lazy_symbol_png_set_cICP@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_cICP@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_cICP = { 0, "png_set_cICP" };
__asm__(".text\n.align 2\n.globl _png_set_cICP\n_png_set_cICP:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_cICP$pb\nLpng_set_cICP$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_cICP-Lpng_set_cICP$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_cICP-Lpng_set_cICP$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_cICP() {
	__asm__(".symbol_resolver _png_set_cICP");
#if defined(__arm64__)
	return __elf_lazy_png_set_cICP;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_cICP");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_cLLI = { 0, "png_set_cLLI" };
extern void __elf_lazy_png_set_cLLI(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_cLLI\n___elf_lazy_png_set_cLLI:\n\tadrp x16, ___elf_lazy_symbol_png_set_cLLI@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_cLLI@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_cLLI = { 0, "png_set_cLLI" };
__asm__(".text\n.align 2\n.globl _png_set_cLLI\n_png_set_cLLI:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_cLLI$pb\nLpng_set_cLLI$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_cLLI-Lpng_set_cLLI$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_cLLI-Lpng_set_cLLI$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_cLLI() {
	__asm__(".symbol_resolver _png_set_cLLI");
#if defined(__arm64__)
	return __elf_lazy_png_set_cLLI;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_cLLI");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_cLLI_fixed = { 0, "png_set_cLLI_fixed" };
extern void __elf_lazy_png_set_cLLI_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_cLLI_fixed\n___elf_lazy_png_set_cLLI_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_set_cLLI_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_cLLI_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_cLLI_fixed = { 0, "png_set_cLLI_fixed" };
__asm__(".text\n.align 2\n.globl _png_set_cLLI_fixed\n_png_set_cLLI_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_cLLI_fixed$pb\nLpng_set_cLLI_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_cLLI_fixed-Lpng_set_cLLI_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_cLLI_fixed-Lpng_set_cLLI_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_cLLI_fixed() {
	__asm__(".symbol_resolver _png_set_cLLI_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_set_cLLI_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_cLLI_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_check_for_invalid_index = { 0, "png_set_check_for_invalid_index" };
extern void __elf_lazy_png_set_check_for_invalid_index(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_check_for_invalid_index\n___elf_lazy_png_set_check_for_invalid_index:\n\tadrp x16, ___elf_lazy_symbol_png_set_check_for_invalid_index@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_check_for_invalid_index@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_check_for_invalid_index = { 0, "png_set_check_for_invalid_index" };
__asm__(".text\n.align 2\n.globl _png_set_check_for_invalid_index\n_png_set_check_for_invalid_index:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_check_for_invalid_index$pb\nLpng_set_check_for_invalid_index$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_check_for_invalid_index-Lpng_set_check_for_invalid_index$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_check_for_invalid_index-Lpng_set_check_for_invalid_index$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_check_for_invalid_index() {
	__asm__(".symbol_resolver _png_set_check_for_invalid_index");
#if defined(__arm64__)
	return __elf_lazy_png_set_check_for_invalid_index;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_check_for_invalid_index");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_chunk_cache_max = { 0, "png_set_chunk_cache_max" };
extern void __elf_lazy_png_set_chunk_cache_max(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_chunk_cache_max\n___elf_lazy_png_set_chunk_cache_max:\n\tadrp x16, ___elf_lazy_symbol_png_set_chunk_cache_max@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_chunk_cache_max@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_chunk_cache_max = { 0, "png_set_chunk_cache_max" };
__asm__(".text\n.align 2\n.globl _png_set_chunk_cache_max\n_png_set_chunk_cache_max:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_chunk_cache_max$pb\nLpng_set_chunk_cache_max$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_chunk_cache_max-Lpng_set_chunk_cache_max$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_chunk_cache_max-Lpng_set_chunk_cache_max$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_chunk_cache_max() {
	__asm__(".symbol_resolver _png_set_chunk_cache_max");
#if defined(__arm64__)
	return __elf_lazy_png_set_chunk_cache_max;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_chunk_cache_max");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_chunk_malloc_max = { 0, "png_set_chunk_malloc_max" };
extern void __elf_lazy_png_set_chunk_malloc_max(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_chunk_malloc_max\n___elf_lazy_png_set_chunk_malloc_max:\n\tadrp x16, ___elf_lazy_symbol_png_set_chunk_malloc_max@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_chunk_malloc_max@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_chunk_malloc_max = { 0, "png_set_chunk_malloc_max" };
__asm__(".text\n.align 2\n.globl _png_set_chunk_malloc_max\n_png_set_chunk_malloc_max:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_chunk_malloc_max$pb\nLpng_set_chunk_malloc_max$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_chunk_malloc_max-Lpng_set_chunk_malloc_max$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_chunk_malloc_max-Lpng_set_chunk_malloc_max$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_chunk_malloc_max() {
	__asm__(".symbol_resolver _png_set_chunk_malloc_max");
#if defined(__arm64__)
	return __elf_lazy_png_set_chunk_malloc_max;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_chunk_malloc_max");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_compression_buffer_size = { 0, "png_set_compression_buffer_size" };
extern void __elf_lazy_png_set_compression_buffer_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_compression_buffer_size\n___elf_lazy_png_set_compression_buffer_size:\n\tadrp x16, ___elf_lazy_symbol_png_set_compression_buffer_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_compression_buffer_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_compression_buffer_size = { 0, "png_set_compression_buffer_size" };
__asm__(".text\n.align 2\n.globl _png_set_compression_buffer_size\n_png_set_compression_buffer_size:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_compression_buffer_size$pb\nLpng_set_compression_buffer_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_compression_buffer_size-Lpng_set_compression_buffer_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_compression_buffer_size-Lpng_set_compression_buffer_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_compression_buffer_size() {
	__asm__(".symbol_resolver _png_set_compression_buffer_size");
#if defined(__arm64__)
	return __elf_lazy_png_set_compression_buffer_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_compression_buffer_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_compression_level = { 0, "png_set_compression_level" };
extern void __elf_lazy_png_set_compression_level(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_compression_level\n___elf_lazy_png_set_compression_level:\n\tadrp x16, ___elf_lazy_symbol_png_set_compression_level@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_compression_level@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_compression_level = { 0, "png_set_compression_level" };
__asm__(".text\n.align 2\n.globl _png_set_compression_level\n_png_set_compression_level:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_compression_level$pb\nLpng_set_compression_level$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_compression_level-Lpng_set_compression_level$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_compression_level-Lpng_set_compression_level$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_compression_level() {
	__asm__(".symbol_resolver _png_set_compression_level");
#if defined(__arm64__)
	return __elf_lazy_png_set_compression_level;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_compression_level");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_compression_mem_level = { 0, "png_set_compression_mem_level" };
extern void __elf_lazy_png_set_compression_mem_level(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_compression_mem_level\n___elf_lazy_png_set_compression_mem_level:\n\tadrp x16, ___elf_lazy_symbol_png_set_compression_mem_level@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_compression_mem_level@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_compression_mem_level = { 0, "png_set_compression_mem_level" };
__asm__(".text\n.align 2\n.globl _png_set_compression_mem_level\n_png_set_compression_mem_level:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_compression_mem_level$pb\nLpng_set_compression_mem_level$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_compression_mem_level-Lpng_set_compression_mem_level$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_compression_mem_level-Lpng_set_compression_mem_level$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_compression_mem_level() {
	__asm__(".symbol_resolver _png_set_compression_mem_level");
#if defined(__arm64__)
	return __elf_lazy_png_set_compression_mem_level;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_compression_mem_level");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_compression_method = { 0, "png_set_compression_method" };
extern void __elf_lazy_png_set_compression_method(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_compression_method\n___elf_lazy_png_set_compression_method:\n\tadrp x16, ___elf_lazy_symbol_png_set_compression_method@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_compression_method@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_compression_method = { 0, "png_set_compression_method" };
__asm__(".text\n.align 2\n.globl _png_set_compression_method\n_png_set_compression_method:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_compression_method$pb\nLpng_set_compression_method$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_compression_method-Lpng_set_compression_method$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_compression_method-Lpng_set_compression_method$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_compression_method() {
	__asm__(".symbol_resolver _png_set_compression_method");
#if defined(__arm64__)
	return __elf_lazy_png_set_compression_method;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_compression_method");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_compression_strategy = { 0, "png_set_compression_strategy" };
extern void __elf_lazy_png_set_compression_strategy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_compression_strategy\n___elf_lazy_png_set_compression_strategy:\n\tadrp x16, ___elf_lazy_symbol_png_set_compression_strategy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_compression_strategy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_compression_strategy = { 0, "png_set_compression_strategy" };
__asm__(".text\n.align 2\n.globl _png_set_compression_strategy\n_png_set_compression_strategy:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_compression_strategy$pb\nLpng_set_compression_strategy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_compression_strategy-Lpng_set_compression_strategy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_compression_strategy-Lpng_set_compression_strategy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_compression_strategy() {
	__asm__(".symbol_resolver _png_set_compression_strategy");
#if defined(__arm64__)
	return __elf_lazy_png_set_compression_strategy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_compression_strategy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_compression_window_bits = { 0, "png_set_compression_window_bits" };
extern void __elf_lazy_png_set_compression_window_bits(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_compression_window_bits\n___elf_lazy_png_set_compression_window_bits:\n\tadrp x16, ___elf_lazy_symbol_png_set_compression_window_bits@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_compression_window_bits@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_compression_window_bits = { 0, "png_set_compression_window_bits" };
__asm__(".text\n.align 2\n.globl _png_set_compression_window_bits\n_png_set_compression_window_bits:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_compression_window_bits$pb\nLpng_set_compression_window_bits$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_compression_window_bits-Lpng_set_compression_window_bits$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_compression_window_bits-Lpng_set_compression_window_bits$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_compression_window_bits() {
	__asm__(".symbol_resolver _png_set_compression_window_bits");
#if defined(__arm64__)
	return __elf_lazy_png_set_compression_window_bits;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_compression_window_bits");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_crc_action = { 0, "png_set_crc_action" };
extern void __elf_lazy_png_set_crc_action(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_crc_action\n___elf_lazy_png_set_crc_action:\n\tadrp x16, ___elf_lazy_symbol_png_set_crc_action@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_crc_action@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_crc_action = { 0, "png_set_crc_action" };
__asm__(".text\n.align 2\n.globl _png_set_crc_action\n_png_set_crc_action:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_crc_action$pb\nLpng_set_crc_action$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_crc_action-Lpng_set_crc_action$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_crc_action-Lpng_set_crc_action$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_crc_action() {
	__asm__(".symbol_resolver _png_set_crc_action");
#if defined(__arm64__)
	return __elf_lazy_png_set_crc_action;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_crc_action");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_eXIf = { 0, "png_set_eXIf" };
extern void __elf_lazy_png_set_eXIf(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_eXIf\n___elf_lazy_png_set_eXIf:\n\tadrp x16, ___elf_lazy_symbol_png_set_eXIf@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_eXIf@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_eXIf = { 0, "png_set_eXIf" };
__asm__(".text\n.align 2\n.globl _png_set_eXIf\n_png_set_eXIf:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_eXIf$pb\nLpng_set_eXIf$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_eXIf-Lpng_set_eXIf$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_eXIf-Lpng_set_eXIf$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_eXIf() {
	__asm__(".symbol_resolver _png_set_eXIf");
#if defined(__arm64__)
	return __elf_lazy_png_set_eXIf;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_eXIf");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_eXIf_1 = { 0, "png_set_eXIf_1" };
extern void __elf_lazy_png_set_eXIf_1(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_eXIf_1\n___elf_lazy_png_set_eXIf_1:\n\tadrp x16, ___elf_lazy_symbol_png_set_eXIf_1@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_eXIf_1@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_eXIf_1 = { 0, "png_set_eXIf_1" };
__asm__(".text\n.align 2\n.globl _png_set_eXIf_1\n_png_set_eXIf_1:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_eXIf_1$pb\nLpng_set_eXIf_1$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_eXIf_1-Lpng_set_eXIf_1$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_eXIf_1-Lpng_set_eXIf_1$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_eXIf_1() {
	__asm__(".symbol_resolver _png_set_eXIf_1");
#if defined(__arm64__)
	return __elf_lazy_png_set_eXIf_1;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_eXIf_1");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_error_fn = { 0, "png_set_error_fn" };
extern void __elf_lazy_png_set_error_fn(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_error_fn\n___elf_lazy_png_set_error_fn:\n\tadrp x16, ___elf_lazy_symbol_png_set_error_fn@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_error_fn@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_error_fn = { 0, "png_set_error_fn" };
__asm__(".text\n.align 2\n.globl _png_set_error_fn\n_png_set_error_fn:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_error_fn$pb\nLpng_set_error_fn$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_error_fn-Lpng_set_error_fn$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_error_fn-Lpng_set_error_fn$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_error_fn() {
	__asm__(".symbol_resolver _png_set_error_fn");
#if defined(__arm64__)
	return __elf_lazy_png_set_error_fn;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_error_fn");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_expand = { 0, "png_set_expand" };
extern void __elf_lazy_png_set_expand(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_expand\n___elf_lazy_png_set_expand:\n\tadrp x16, ___elf_lazy_symbol_png_set_expand@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_expand@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_expand = { 0, "png_set_expand" };
__asm__(".text\n.align 2\n.globl _png_set_expand\n_png_set_expand:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_expand$pb\nLpng_set_expand$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_expand-Lpng_set_expand$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_expand-Lpng_set_expand$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_expand() {
	__asm__(".symbol_resolver _png_set_expand");
#if defined(__arm64__)
	return __elf_lazy_png_set_expand;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_expand");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_expand_16 = { 0, "png_set_expand_16" };
extern void __elf_lazy_png_set_expand_16(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_expand_16\n___elf_lazy_png_set_expand_16:\n\tadrp x16, ___elf_lazy_symbol_png_set_expand_16@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_expand_16@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_expand_16 = { 0, "png_set_expand_16" };
__asm__(".text\n.align 2\n.globl _png_set_expand_16\n_png_set_expand_16:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_expand_16$pb\nLpng_set_expand_16$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_expand_16-Lpng_set_expand_16$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_expand_16-Lpng_set_expand_16$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_expand_16() {
	__asm__(".symbol_resolver _png_set_expand_16");
#if defined(__arm64__)
	return __elf_lazy_png_set_expand_16;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_expand_16");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_expand_gray_1_2_4_to_8 = { 0, "png_set_expand_gray_1_2_4_to_8" };
extern void __elf_lazy_png_set_expand_gray_1_2_4_to_8(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_expand_gray_1_2_4_to_8\n___elf_lazy_png_set_expand_gray_1_2_4_to_8:\n\tadrp x16, ___elf_lazy_symbol_png_set_expand_gray_1_2_4_to_8@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_expand_gray_1_2_4_to_8@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_expand_gray_1_2_4_to_8 = { 0, "png_set_expand_gray_1_2_4_to_8" };
__asm__(".text\n.align 2\n.globl _png_set_expand_gray_1_2_4_to_8\n_png_set_expand_gray_1_2_4_to_8:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_expand_gray_1_2_4_to_8$pb\nLpng_set_expand_gray_1_2_4_to_8$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_expand_gray_1_2_4_to_8-Lpng_set_expand_gray_1_2_4_to_8$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_expand_gray_1_2_4_to_8-Lpng_set_expand_gray_1_2_4_to_8$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_expand_gray_1_2_4_to_8() {
	__asm__(".symbol_resolver _png_set_expand_gray_1_2_4_to_8");
#if defined(__arm64__)
	return __elf_lazy_png_set_expand_gray_1_2_4_to_8;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_expand_gray_1_2_4_to_8");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_filler = { 0, "png_set_filler" };
extern void __elf_lazy_png_set_filler(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_filler\n___elf_lazy_png_set_filler:\n\tadrp x16, ___elf_lazy_symbol_png_set_filler@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_filler@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_filler = { 0, "png_set_filler" };
__asm__(".text\n.align 2\n.globl _png_set_filler\n_png_set_filler:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_filler$pb\nLpng_set_filler$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_filler-Lpng_set_filler$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_filler-Lpng_set_filler$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_filler() {
	__asm__(".symbol_resolver _png_set_filler");
#if defined(__arm64__)
	return __elf_lazy_png_set_filler;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_filler");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_filter = { 0, "png_set_filter" };
extern void __elf_lazy_png_set_filter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_filter\n___elf_lazy_png_set_filter:\n\tadrp x16, ___elf_lazy_symbol_png_set_filter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_filter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_filter = { 0, "png_set_filter" };
__asm__(".text\n.align 2\n.globl _png_set_filter\n_png_set_filter:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_filter$pb\nLpng_set_filter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_filter-Lpng_set_filter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_filter-Lpng_set_filter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_filter() {
	__asm__(".symbol_resolver _png_set_filter");
#if defined(__arm64__)
	return __elf_lazy_png_set_filter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_filter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_filter_heuristics = { 0, "png_set_filter_heuristics" };
extern void __elf_lazy_png_set_filter_heuristics(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_filter_heuristics\n___elf_lazy_png_set_filter_heuristics:\n\tadrp x16, ___elf_lazy_symbol_png_set_filter_heuristics@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_filter_heuristics@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_filter_heuristics = { 0, "png_set_filter_heuristics" };
__asm__(".text\n.align 2\n.globl _png_set_filter_heuristics\n_png_set_filter_heuristics:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_filter_heuristics$pb\nLpng_set_filter_heuristics$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_filter_heuristics-Lpng_set_filter_heuristics$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_filter_heuristics-Lpng_set_filter_heuristics$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_filter_heuristics() {
	__asm__(".symbol_resolver _png_set_filter_heuristics");
#if defined(__arm64__)
	return __elf_lazy_png_set_filter_heuristics;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_filter_heuristics");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_filter_heuristics_fixed = { 0, "png_set_filter_heuristics_fixed" };
extern void __elf_lazy_png_set_filter_heuristics_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_filter_heuristics_fixed\n___elf_lazy_png_set_filter_heuristics_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_set_filter_heuristics_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_filter_heuristics_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_filter_heuristics_fixed = { 0, "png_set_filter_heuristics_fixed" };
__asm__(".text\n.align 2\n.globl _png_set_filter_heuristics_fixed\n_png_set_filter_heuristics_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_filter_heuristics_fixed$pb\nLpng_set_filter_heuristics_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_filter_heuristics_fixed-Lpng_set_filter_heuristics_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_filter_heuristics_fixed-Lpng_set_filter_heuristics_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_filter_heuristics_fixed() {
	__asm__(".symbol_resolver _png_set_filter_heuristics_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_set_filter_heuristics_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_filter_heuristics_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_flush = { 0, "png_set_flush" };
extern void __elf_lazy_png_set_flush(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_flush\n___elf_lazy_png_set_flush:\n\tadrp x16, ___elf_lazy_symbol_png_set_flush@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_flush@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_flush = { 0, "png_set_flush" };
__asm__(".text\n.align 2\n.globl _png_set_flush\n_png_set_flush:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_flush$pb\nLpng_set_flush$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_flush-Lpng_set_flush$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_flush-Lpng_set_flush$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_flush() {
	__asm__(".symbol_resolver _png_set_flush");
#if defined(__arm64__)
	return __elf_lazy_png_set_flush;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_flush");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_gAMA = { 0, "png_set_gAMA" };
extern void __elf_lazy_png_set_gAMA(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_gAMA\n___elf_lazy_png_set_gAMA:\n\tadrp x16, ___elf_lazy_symbol_png_set_gAMA@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_gAMA@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_gAMA = { 0, "png_set_gAMA" };
__asm__(".text\n.align 2\n.globl _png_set_gAMA\n_png_set_gAMA:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_gAMA$pb\nLpng_set_gAMA$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_gAMA-Lpng_set_gAMA$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_gAMA-Lpng_set_gAMA$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_gAMA() {
	__asm__(".symbol_resolver _png_set_gAMA");
#if defined(__arm64__)
	return __elf_lazy_png_set_gAMA;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_gAMA");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_gAMA_fixed = { 0, "png_set_gAMA_fixed" };
extern void __elf_lazy_png_set_gAMA_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_gAMA_fixed\n___elf_lazy_png_set_gAMA_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_set_gAMA_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_gAMA_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_gAMA_fixed = { 0, "png_set_gAMA_fixed" };
__asm__(".text\n.align 2\n.globl _png_set_gAMA_fixed\n_png_set_gAMA_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_gAMA_fixed$pb\nLpng_set_gAMA_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_gAMA_fixed-Lpng_set_gAMA_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_gAMA_fixed-Lpng_set_gAMA_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_gAMA_fixed() {
	__asm__(".symbol_resolver _png_set_gAMA_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_set_gAMA_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_gAMA_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_gamma = { 0, "png_set_gamma" };
extern void __elf_lazy_png_set_gamma(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_gamma\n___elf_lazy_png_set_gamma:\n\tadrp x16, ___elf_lazy_symbol_png_set_gamma@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_gamma@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_gamma = { 0, "png_set_gamma" };
__asm__(".text\n.align 2\n.globl _png_set_gamma\n_png_set_gamma:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_gamma$pb\nLpng_set_gamma$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_gamma-Lpng_set_gamma$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_gamma-Lpng_set_gamma$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_gamma() {
	__asm__(".symbol_resolver _png_set_gamma");
#if defined(__arm64__)
	return __elf_lazy_png_set_gamma;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_gamma");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_gamma_fixed = { 0, "png_set_gamma_fixed" };
extern void __elf_lazy_png_set_gamma_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_gamma_fixed\n___elf_lazy_png_set_gamma_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_set_gamma_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_gamma_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_gamma_fixed = { 0, "png_set_gamma_fixed" };
__asm__(".text\n.align 2\n.globl _png_set_gamma_fixed\n_png_set_gamma_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_gamma_fixed$pb\nLpng_set_gamma_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_gamma_fixed-Lpng_set_gamma_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_gamma_fixed-Lpng_set_gamma_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_gamma_fixed() {
	__asm__(".symbol_resolver _png_set_gamma_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_set_gamma_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_gamma_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_gray_to_rgb = { 0, "png_set_gray_to_rgb" };
extern void __elf_lazy_png_set_gray_to_rgb(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_gray_to_rgb\n___elf_lazy_png_set_gray_to_rgb:\n\tadrp x16, ___elf_lazy_symbol_png_set_gray_to_rgb@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_gray_to_rgb@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_gray_to_rgb = { 0, "png_set_gray_to_rgb" };
__asm__(".text\n.align 2\n.globl _png_set_gray_to_rgb\n_png_set_gray_to_rgb:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_gray_to_rgb$pb\nLpng_set_gray_to_rgb$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_gray_to_rgb-Lpng_set_gray_to_rgb$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_gray_to_rgb-Lpng_set_gray_to_rgb$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_gray_to_rgb() {
	__asm__(".symbol_resolver _png_set_gray_to_rgb");
#if defined(__arm64__)
	return __elf_lazy_png_set_gray_to_rgb;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_gray_to_rgb");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_hIST = { 0, "png_set_hIST" };
extern void __elf_lazy_png_set_hIST(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_hIST\n___elf_lazy_png_set_hIST:\n\tadrp x16, ___elf_lazy_symbol_png_set_hIST@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_hIST@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_hIST = { 0, "png_set_hIST" };
__asm__(".text\n.align 2\n.globl _png_set_hIST\n_png_set_hIST:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_hIST$pb\nLpng_set_hIST$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_hIST-Lpng_set_hIST$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_hIST-Lpng_set_hIST$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_hIST() {
	__asm__(".symbol_resolver _png_set_hIST");
#if defined(__arm64__)
	return __elf_lazy_png_set_hIST;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_hIST");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_iCCP = { 0, "png_set_iCCP" };
extern void __elf_lazy_png_set_iCCP(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_iCCP\n___elf_lazy_png_set_iCCP:\n\tadrp x16, ___elf_lazy_symbol_png_set_iCCP@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_iCCP@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_iCCP = { 0, "png_set_iCCP" };
__asm__(".text\n.align 2\n.globl _png_set_iCCP\n_png_set_iCCP:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_iCCP$pb\nLpng_set_iCCP$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_iCCP-Lpng_set_iCCP$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_iCCP-Lpng_set_iCCP$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_iCCP() {
	__asm__(".symbol_resolver _png_set_iCCP");
#if defined(__arm64__)
	return __elf_lazy_png_set_iCCP;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_iCCP");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_interlace_handling = { 0, "png_set_interlace_handling" };
extern void __elf_lazy_png_set_interlace_handling(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_interlace_handling\n___elf_lazy_png_set_interlace_handling:\n\tadrp x16, ___elf_lazy_symbol_png_set_interlace_handling@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_interlace_handling@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_interlace_handling = { 0, "png_set_interlace_handling" };
__asm__(".text\n.align 2\n.globl _png_set_interlace_handling\n_png_set_interlace_handling:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_interlace_handling$pb\nLpng_set_interlace_handling$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_interlace_handling-Lpng_set_interlace_handling$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_interlace_handling-Lpng_set_interlace_handling$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_interlace_handling() {
	__asm__(".symbol_resolver _png_set_interlace_handling");
#if defined(__arm64__)
	return __elf_lazy_png_set_interlace_handling;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_interlace_handling");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_invalid = { 0, "png_set_invalid" };
extern void __elf_lazy_png_set_invalid(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_invalid\n___elf_lazy_png_set_invalid:\n\tadrp x16, ___elf_lazy_symbol_png_set_invalid@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_invalid@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_invalid = { 0, "png_set_invalid" };
__asm__(".text\n.align 2\n.globl _png_set_invalid\n_png_set_invalid:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_invalid$pb\nLpng_set_invalid$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_invalid-Lpng_set_invalid$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_invalid-Lpng_set_invalid$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_invalid() {
	__asm__(".symbol_resolver _png_set_invalid");
#if defined(__arm64__)
	return __elf_lazy_png_set_invalid;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_invalid");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_invert_alpha = { 0, "png_set_invert_alpha" };
extern void __elf_lazy_png_set_invert_alpha(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_invert_alpha\n___elf_lazy_png_set_invert_alpha:\n\tadrp x16, ___elf_lazy_symbol_png_set_invert_alpha@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_invert_alpha@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_invert_alpha = { 0, "png_set_invert_alpha" };
__asm__(".text\n.align 2\n.globl _png_set_invert_alpha\n_png_set_invert_alpha:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_invert_alpha$pb\nLpng_set_invert_alpha$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_invert_alpha-Lpng_set_invert_alpha$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_invert_alpha-Lpng_set_invert_alpha$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_invert_alpha() {
	__asm__(".symbol_resolver _png_set_invert_alpha");
#if defined(__arm64__)
	return __elf_lazy_png_set_invert_alpha;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_invert_alpha");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_invert_mono = { 0, "png_set_invert_mono" };
extern void __elf_lazy_png_set_invert_mono(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_invert_mono\n___elf_lazy_png_set_invert_mono:\n\tadrp x16, ___elf_lazy_symbol_png_set_invert_mono@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_invert_mono@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_invert_mono = { 0, "png_set_invert_mono" };
__asm__(".text\n.align 2\n.globl _png_set_invert_mono\n_png_set_invert_mono:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_invert_mono$pb\nLpng_set_invert_mono$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_invert_mono-Lpng_set_invert_mono$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_invert_mono-Lpng_set_invert_mono$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_invert_mono() {
	__asm__(".symbol_resolver _png_set_invert_mono");
#if defined(__arm64__)
	return __elf_lazy_png_set_invert_mono;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_invert_mono");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_keep_unknown_chunks = { 0, "png_set_keep_unknown_chunks" };
extern void __elf_lazy_png_set_keep_unknown_chunks(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_keep_unknown_chunks\n___elf_lazy_png_set_keep_unknown_chunks:\n\tadrp x16, ___elf_lazy_symbol_png_set_keep_unknown_chunks@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_keep_unknown_chunks@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_keep_unknown_chunks = { 0, "png_set_keep_unknown_chunks" };
__asm__(".text\n.align 2\n.globl _png_set_keep_unknown_chunks\n_png_set_keep_unknown_chunks:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_keep_unknown_chunks$pb\nLpng_set_keep_unknown_chunks$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_keep_unknown_chunks-Lpng_set_keep_unknown_chunks$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_keep_unknown_chunks-Lpng_set_keep_unknown_chunks$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_keep_unknown_chunks() {
	__asm__(".symbol_resolver _png_set_keep_unknown_chunks");
#if defined(__arm64__)
	return __elf_lazy_png_set_keep_unknown_chunks;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_keep_unknown_chunks");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_longjmp_fn = { 0, "png_set_longjmp_fn" };
extern void __elf_lazy_png_set_longjmp_fn(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_longjmp_fn\n___elf_lazy_png_set_longjmp_fn:\n\tadrp x16, ___elf_lazy_symbol_png_set_longjmp_fn@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_longjmp_fn@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_longjmp_fn = { 0, "png_set_longjmp_fn" };
__asm__(".text\n.align 2\n.globl _png_set_longjmp_fn\n_png_set_longjmp_fn:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_longjmp_fn$pb\nLpng_set_longjmp_fn$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_longjmp_fn-Lpng_set_longjmp_fn$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_longjmp_fn-Lpng_set_longjmp_fn$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_longjmp_fn() {
	__asm__(".symbol_resolver _png_set_longjmp_fn");
#if defined(__arm64__)
	return __elf_lazy_png_set_longjmp_fn;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_longjmp_fn");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_mDCV = { 0, "png_set_mDCV" };
extern void __elf_lazy_png_set_mDCV(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_mDCV\n___elf_lazy_png_set_mDCV:\n\tadrp x16, ___elf_lazy_symbol_png_set_mDCV@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_mDCV@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_mDCV = { 0, "png_set_mDCV" };
__asm__(".text\n.align 2\n.globl _png_set_mDCV\n_png_set_mDCV:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_mDCV$pb\nLpng_set_mDCV$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_mDCV-Lpng_set_mDCV$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_mDCV-Lpng_set_mDCV$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_mDCV() {
	__asm__(".symbol_resolver _png_set_mDCV");
#if defined(__arm64__)
	return __elf_lazy_png_set_mDCV;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_mDCV");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_mDCV_fixed = { 0, "png_set_mDCV_fixed" };
extern void __elf_lazy_png_set_mDCV_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_mDCV_fixed\n___elf_lazy_png_set_mDCV_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_set_mDCV_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_mDCV_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_mDCV_fixed = { 0, "png_set_mDCV_fixed" };
__asm__(".text\n.align 2\n.globl _png_set_mDCV_fixed\n_png_set_mDCV_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_mDCV_fixed$pb\nLpng_set_mDCV_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_mDCV_fixed-Lpng_set_mDCV_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_mDCV_fixed-Lpng_set_mDCV_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_mDCV_fixed() {
	__asm__(".symbol_resolver _png_set_mDCV_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_set_mDCV_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_mDCV_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_mem_fn = { 0, "png_set_mem_fn" };
extern void __elf_lazy_png_set_mem_fn(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_mem_fn\n___elf_lazy_png_set_mem_fn:\n\tadrp x16, ___elf_lazy_symbol_png_set_mem_fn@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_mem_fn@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_mem_fn = { 0, "png_set_mem_fn" };
__asm__(".text\n.align 2\n.globl _png_set_mem_fn\n_png_set_mem_fn:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_mem_fn$pb\nLpng_set_mem_fn$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_mem_fn-Lpng_set_mem_fn$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_mem_fn-Lpng_set_mem_fn$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_mem_fn() {
	__asm__(".symbol_resolver _png_set_mem_fn");
#if defined(__arm64__)
	return __elf_lazy_png_set_mem_fn;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_mem_fn");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_oFFs = { 0, "png_set_oFFs" };
extern void __elf_lazy_png_set_oFFs(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_oFFs\n___elf_lazy_png_set_oFFs:\n\tadrp x16, ___elf_lazy_symbol_png_set_oFFs@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_oFFs@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_oFFs = { 0, "png_set_oFFs" };
__asm__(".text\n.align 2\n.globl _png_set_oFFs\n_png_set_oFFs:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_oFFs$pb\nLpng_set_oFFs$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_oFFs-Lpng_set_oFFs$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_oFFs-Lpng_set_oFFs$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_oFFs() {
	__asm__(".symbol_resolver _png_set_oFFs");
#if defined(__arm64__)
	return __elf_lazy_png_set_oFFs;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_oFFs");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_option = { 0, "png_set_option" };
extern void __elf_lazy_png_set_option(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_option\n___elf_lazy_png_set_option:\n\tadrp x16, ___elf_lazy_symbol_png_set_option@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_option@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_option = { 0, "png_set_option" };
__asm__(".text\n.align 2\n.globl _png_set_option\n_png_set_option:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_option$pb\nLpng_set_option$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_option-Lpng_set_option$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_option-Lpng_set_option$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_option() {
	__asm__(".symbol_resolver _png_set_option");
#if defined(__arm64__)
	return __elf_lazy_png_set_option;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_option");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_pCAL = { 0, "png_set_pCAL" };
extern void __elf_lazy_png_set_pCAL(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_pCAL\n___elf_lazy_png_set_pCAL:\n\tadrp x16, ___elf_lazy_symbol_png_set_pCAL@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_pCAL@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_pCAL = { 0, "png_set_pCAL" };
__asm__(".text\n.align 2\n.globl _png_set_pCAL\n_png_set_pCAL:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_pCAL$pb\nLpng_set_pCAL$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_pCAL-Lpng_set_pCAL$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_pCAL-Lpng_set_pCAL$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_pCAL() {
	__asm__(".symbol_resolver _png_set_pCAL");
#if defined(__arm64__)
	return __elf_lazy_png_set_pCAL;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_pCAL");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_pHYs = { 0, "png_set_pHYs" };
extern void __elf_lazy_png_set_pHYs(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_pHYs\n___elf_lazy_png_set_pHYs:\n\tadrp x16, ___elf_lazy_symbol_png_set_pHYs@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_pHYs@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_pHYs = { 0, "png_set_pHYs" };
__asm__(".text\n.align 2\n.globl _png_set_pHYs\n_png_set_pHYs:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_pHYs$pb\nLpng_set_pHYs$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_pHYs-Lpng_set_pHYs$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_pHYs-Lpng_set_pHYs$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_pHYs() {
	__asm__(".symbol_resolver _png_set_pHYs");
#if defined(__arm64__)
	return __elf_lazy_png_set_pHYs;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_pHYs");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_packing = { 0, "png_set_packing" };
extern void __elf_lazy_png_set_packing(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_packing\n___elf_lazy_png_set_packing:\n\tadrp x16, ___elf_lazy_symbol_png_set_packing@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_packing@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_packing = { 0, "png_set_packing" };
__asm__(".text\n.align 2\n.globl _png_set_packing\n_png_set_packing:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_packing$pb\nLpng_set_packing$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_packing-Lpng_set_packing$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_packing-Lpng_set_packing$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_packing() {
	__asm__(".symbol_resolver _png_set_packing");
#if defined(__arm64__)
	return __elf_lazy_png_set_packing;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_packing");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_packswap = { 0, "png_set_packswap" };
extern void __elf_lazy_png_set_packswap(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_packswap\n___elf_lazy_png_set_packswap:\n\tadrp x16, ___elf_lazy_symbol_png_set_packswap@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_packswap@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_packswap = { 0, "png_set_packswap" };
__asm__(".text\n.align 2\n.globl _png_set_packswap\n_png_set_packswap:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_packswap$pb\nLpng_set_packswap$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_packswap-Lpng_set_packswap$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_packswap-Lpng_set_packswap$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_packswap() {
	__asm__(".symbol_resolver _png_set_packswap");
#if defined(__arm64__)
	return __elf_lazy_png_set_packswap;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_packswap");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_palette_to_rgb = { 0, "png_set_palette_to_rgb" };
extern void __elf_lazy_png_set_palette_to_rgb(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_palette_to_rgb\n___elf_lazy_png_set_palette_to_rgb:\n\tadrp x16, ___elf_lazy_symbol_png_set_palette_to_rgb@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_palette_to_rgb@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_palette_to_rgb = { 0, "png_set_palette_to_rgb" };
__asm__(".text\n.align 2\n.globl _png_set_palette_to_rgb\n_png_set_palette_to_rgb:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_palette_to_rgb$pb\nLpng_set_palette_to_rgb$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_palette_to_rgb-Lpng_set_palette_to_rgb$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_palette_to_rgb-Lpng_set_palette_to_rgb$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_palette_to_rgb() {
	__asm__(".symbol_resolver _png_set_palette_to_rgb");
#if defined(__arm64__)
	return __elf_lazy_png_set_palette_to_rgb;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_palette_to_rgb");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_progressive_read_fn = { 0, "png_set_progressive_read_fn" };
extern void __elf_lazy_png_set_progressive_read_fn(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_progressive_read_fn\n___elf_lazy_png_set_progressive_read_fn:\n\tadrp x16, ___elf_lazy_symbol_png_set_progressive_read_fn@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_progressive_read_fn@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_progressive_read_fn = { 0, "png_set_progressive_read_fn" };
__asm__(".text\n.align 2\n.globl _png_set_progressive_read_fn\n_png_set_progressive_read_fn:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_progressive_read_fn$pb\nLpng_set_progressive_read_fn$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_progressive_read_fn-Lpng_set_progressive_read_fn$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_progressive_read_fn-Lpng_set_progressive_read_fn$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_progressive_read_fn() {
	__asm__(".symbol_resolver _png_set_progressive_read_fn");
#if defined(__arm64__)
	return __elf_lazy_png_set_progressive_read_fn;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_progressive_read_fn");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_quantize = { 0, "png_set_quantize" };
extern void __elf_lazy_png_set_quantize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_quantize\n___elf_lazy_png_set_quantize:\n\tadrp x16, ___elf_lazy_symbol_png_set_quantize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_quantize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_quantize = { 0, "png_set_quantize" };
__asm__(".text\n.align 2\n.globl _png_set_quantize\n_png_set_quantize:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_quantize$pb\nLpng_set_quantize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_quantize-Lpng_set_quantize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_quantize-Lpng_set_quantize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_quantize() {
	__asm__(".symbol_resolver _png_set_quantize");
#if defined(__arm64__)
	return __elf_lazy_png_set_quantize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_quantize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_read_fn = { 0, "png_set_read_fn" };
extern void __elf_lazy_png_set_read_fn(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_read_fn\n___elf_lazy_png_set_read_fn:\n\tadrp x16, ___elf_lazy_symbol_png_set_read_fn@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_read_fn@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_read_fn = { 0, "png_set_read_fn" };
__asm__(".text\n.align 2\n.globl _png_set_read_fn\n_png_set_read_fn:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_read_fn$pb\nLpng_set_read_fn$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_read_fn-Lpng_set_read_fn$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_read_fn-Lpng_set_read_fn$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_read_fn() {
	__asm__(".symbol_resolver _png_set_read_fn");
#if defined(__arm64__)
	return __elf_lazy_png_set_read_fn;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_read_fn");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_read_status_fn = { 0, "png_set_read_status_fn" };
extern void __elf_lazy_png_set_read_status_fn(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_read_status_fn\n___elf_lazy_png_set_read_status_fn:\n\tadrp x16, ___elf_lazy_symbol_png_set_read_status_fn@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_read_status_fn@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_read_status_fn = { 0, "png_set_read_status_fn" };
__asm__(".text\n.align 2\n.globl _png_set_read_status_fn\n_png_set_read_status_fn:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_read_status_fn$pb\nLpng_set_read_status_fn$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_read_status_fn-Lpng_set_read_status_fn$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_read_status_fn-Lpng_set_read_status_fn$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_read_status_fn() {
	__asm__(".symbol_resolver _png_set_read_status_fn");
#if defined(__arm64__)
	return __elf_lazy_png_set_read_status_fn;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_read_status_fn");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_read_user_chunk_fn = { 0, "png_set_read_user_chunk_fn" };
extern void __elf_lazy_png_set_read_user_chunk_fn(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_read_user_chunk_fn\n___elf_lazy_png_set_read_user_chunk_fn:\n\tadrp x16, ___elf_lazy_symbol_png_set_read_user_chunk_fn@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_read_user_chunk_fn@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_read_user_chunk_fn = { 0, "png_set_read_user_chunk_fn" };
__asm__(".text\n.align 2\n.globl _png_set_read_user_chunk_fn\n_png_set_read_user_chunk_fn:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_read_user_chunk_fn$pb\nLpng_set_read_user_chunk_fn$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_read_user_chunk_fn-Lpng_set_read_user_chunk_fn$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_read_user_chunk_fn-Lpng_set_read_user_chunk_fn$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_read_user_chunk_fn() {
	__asm__(".symbol_resolver _png_set_read_user_chunk_fn");
#if defined(__arm64__)
	return __elf_lazy_png_set_read_user_chunk_fn;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_read_user_chunk_fn");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_read_user_transform_fn = { 0, "png_set_read_user_transform_fn" };
extern void __elf_lazy_png_set_read_user_transform_fn(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_read_user_transform_fn\n___elf_lazy_png_set_read_user_transform_fn:\n\tadrp x16, ___elf_lazy_symbol_png_set_read_user_transform_fn@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_read_user_transform_fn@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_read_user_transform_fn = { 0, "png_set_read_user_transform_fn" };
__asm__(".text\n.align 2\n.globl _png_set_read_user_transform_fn\n_png_set_read_user_transform_fn:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_read_user_transform_fn$pb\nLpng_set_read_user_transform_fn$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_read_user_transform_fn-Lpng_set_read_user_transform_fn$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_read_user_transform_fn-Lpng_set_read_user_transform_fn$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_read_user_transform_fn() {
	__asm__(".symbol_resolver _png_set_read_user_transform_fn");
#if defined(__arm64__)
	return __elf_lazy_png_set_read_user_transform_fn;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_read_user_transform_fn");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_rgb_to_gray = { 0, "png_set_rgb_to_gray" };
extern void __elf_lazy_png_set_rgb_to_gray(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_rgb_to_gray\n___elf_lazy_png_set_rgb_to_gray:\n\tadrp x16, ___elf_lazy_symbol_png_set_rgb_to_gray@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_rgb_to_gray@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_rgb_to_gray = { 0, "png_set_rgb_to_gray" };
__asm__(".text\n.align 2\n.globl _png_set_rgb_to_gray\n_png_set_rgb_to_gray:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_rgb_to_gray$pb\nLpng_set_rgb_to_gray$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_rgb_to_gray-Lpng_set_rgb_to_gray$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_rgb_to_gray-Lpng_set_rgb_to_gray$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_rgb_to_gray() {
	__asm__(".symbol_resolver _png_set_rgb_to_gray");
#if defined(__arm64__)
	return __elf_lazy_png_set_rgb_to_gray;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_rgb_to_gray");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_rgb_to_gray_fixed = { 0, "png_set_rgb_to_gray_fixed" };
extern void __elf_lazy_png_set_rgb_to_gray_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_rgb_to_gray_fixed\n___elf_lazy_png_set_rgb_to_gray_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_set_rgb_to_gray_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_rgb_to_gray_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_rgb_to_gray_fixed = { 0, "png_set_rgb_to_gray_fixed" };
__asm__(".text\n.align 2\n.globl _png_set_rgb_to_gray_fixed\n_png_set_rgb_to_gray_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_rgb_to_gray_fixed$pb\nLpng_set_rgb_to_gray_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_rgb_to_gray_fixed-Lpng_set_rgb_to_gray_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_rgb_to_gray_fixed-Lpng_set_rgb_to_gray_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_rgb_to_gray_fixed() {
	__asm__(".symbol_resolver _png_set_rgb_to_gray_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_set_rgb_to_gray_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_rgb_to_gray_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_rows = { 0, "png_set_rows" };
extern void __elf_lazy_png_set_rows(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_rows\n___elf_lazy_png_set_rows:\n\tadrp x16, ___elf_lazy_symbol_png_set_rows@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_rows@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_rows = { 0, "png_set_rows" };
__asm__(".text\n.align 2\n.globl _png_set_rows\n_png_set_rows:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_rows$pb\nLpng_set_rows$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_rows-Lpng_set_rows$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_rows-Lpng_set_rows$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_rows() {
	__asm__(".symbol_resolver _png_set_rows");
#if defined(__arm64__)
	return __elf_lazy_png_set_rows;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_rows");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sBIT = { 0, "png_set_sBIT" };
extern void __elf_lazy_png_set_sBIT(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_sBIT\n___elf_lazy_png_set_sBIT:\n\tadrp x16, ___elf_lazy_symbol_png_set_sBIT@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_sBIT@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sBIT = { 0, "png_set_sBIT" };
__asm__(".text\n.align 2\n.globl _png_set_sBIT\n_png_set_sBIT:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_sBIT$pb\nLpng_set_sBIT$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_sBIT-Lpng_set_sBIT$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_sBIT-Lpng_set_sBIT$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_sBIT() {
	__asm__(".symbol_resolver _png_set_sBIT");
#if defined(__arm64__)
	return __elf_lazy_png_set_sBIT;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_sBIT");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sCAL = { 0, "png_set_sCAL" };
extern void __elf_lazy_png_set_sCAL(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_sCAL\n___elf_lazy_png_set_sCAL:\n\tadrp x16, ___elf_lazy_symbol_png_set_sCAL@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_sCAL@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sCAL = { 0, "png_set_sCAL" };
__asm__(".text\n.align 2\n.globl _png_set_sCAL\n_png_set_sCAL:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_sCAL$pb\nLpng_set_sCAL$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_sCAL-Lpng_set_sCAL$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_sCAL-Lpng_set_sCAL$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_sCAL() {
	__asm__(".symbol_resolver _png_set_sCAL");
#if defined(__arm64__)
	return __elf_lazy_png_set_sCAL;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_sCAL");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sCAL_fixed = { 0, "png_set_sCAL_fixed" };
extern void __elf_lazy_png_set_sCAL_fixed(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_sCAL_fixed\n___elf_lazy_png_set_sCAL_fixed:\n\tadrp x16, ___elf_lazy_symbol_png_set_sCAL_fixed@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_sCAL_fixed@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sCAL_fixed = { 0, "png_set_sCAL_fixed" };
__asm__(".text\n.align 2\n.globl _png_set_sCAL_fixed\n_png_set_sCAL_fixed:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_sCAL_fixed$pb\nLpng_set_sCAL_fixed$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_sCAL_fixed-Lpng_set_sCAL_fixed$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_sCAL_fixed-Lpng_set_sCAL_fixed$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_sCAL_fixed() {
	__asm__(".symbol_resolver _png_set_sCAL_fixed");
#if defined(__arm64__)
	return __elf_lazy_png_set_sCAL_fixed;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_sCAL_fixed");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sCAL_s = { 0, "png_set_sCAL_s" };
extern void __elf_lazy_png_set_sCAL_s(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_sCAL_s\n___elf_lazy_png_set_sCAL_s:\n\tadrp x16, ___elf_lazy_symbol_png_set_sCAL_s@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_sCAL_s@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sCAL_s = { 0, "png_set_sCAL_s" };
__asm__(".text\n.align 2\n.globl _png_set_sCAL_s\n_png_set_sCAL_s:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_sCAL_s$pb\nLpng_set_sCAL_s$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_sCAL_s-Lpng_set_sCAL_s$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_sCAL_s-Lpng_set_sCAL_s$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_sCAL_s() {
	__asm__(".symbol_resolver _png_set_sCAL_s");
#if defined(__arm64__)
	return __elf_lazy_png_set_sCAL_s;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_sCAL_s");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sPLT = { 0, "png_set_sPLT" };
extern void __elf_lazy_png_set_sPLT(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_sPLT\n___elf_lazy_png_set_sPLT:\n\tadrp x16, ___elf_lazy_symbol_png_set_sPLT@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_sPLT@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sPLT = { 0, "png_set_sPLT" };
__asm__(".text\n.align 2\n.globl _png_set_sPLT\n_png_set_sPLT:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_sPLT$pb\nLpng_set_sPLT$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_sPLT-Lpng_set_sPLT$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_sPLT-Lpng_set_sPLT$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_sPLT() {
	__asm__(".symbol_resolver _png_set_sPLT");
#if defined(__arm64__)
	return __elf_lazy_png_set_sPLT;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_sPLT");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sRGB = { 0, "png_set_sRGB" };
extern void __elf_lazy_png_set_sRGB(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_sRGB\n___elf_lazy_png_set_sRGB:\n\tadrp x16, ___elf_lazy_symbol_png_set_sRGB@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_sRGB@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sRGB = { 0, "png_set_sRGB" };
__asm__(".text\n.align 2\n.globl _png_set_sRGB\n_png_set_sRGB:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_sRGB$pb\nLpng_set_sRGB$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_sRGB-Lpng_set_sRGB$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_sRGB-Lpng_set_sRGB$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_sRGB() {
	__asm__(".symbol_resolver _png_set_sRGB");
#if defined(__arm64__)
	return __elf_lazy_png_set_sRGB;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_sRGB");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sRGB_gAMA_and_cHRM = { 0, "png_set_sRGB_gAMA_and_cHRM" };
extern void __elf_lazy_png_set_sRGB_gAMA_and_cHRM(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_sRGB_gAMA_and_cHRM\n___elf_lazy_png_set_sRGB_gAMA_and_cHRM:\n\tadrp x16, ___elf_lazy_symbol_png_set_sRGB_gAMA_and_cHRM@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_sRGB_gAMA_and_cHRM@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sRGB_gAMA_and_cHRM = { 0, "png_set_sRGB_gAMA_and_cHRM" };
__asm__(".text\n.align 2\n.globl _png_set_sRGB_gAMA_and_cHRM\n_png_set_sRGB_gAMA_and_cHRM:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_sRGB_gAMA_and_cHRM$pb\nLpng_set_sRGB_gAMA_and_cHRM$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_sRGB_gAMA_and_cHRM-Lpng_set_sRGB_gAMA_and_cHRM$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_sRGB_gAMA_and_cHRM-Lpng_set_sRGB_gAMA_and_cHRM$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_sRGB_gAMA_and_cHRM() {
	__asm__(".symbol_resolver _png_set_sRGB_gAMA_and_cHRM");
#if defined(__arm64__)
	return __elf_lazy_png_set_sRGB_gAMA_and_cHRM;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_sRGB_gAMA_and_cHRM");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_scale_16 = { 0, "png_set_scale_16" };
extern void __elf_lazy_png_set_scale_16(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_scale_16\n___elf_lazy_png_set_scale_16:\n\tadrp x16, ___elf_lazy_symbol_png_set_scale_16@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_scale_16@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_scale_16 = { 0, "png_set_scale_16" };
__asm__(".text\n.align 2\n.globl _png_set_scale_16\n_png_set_scale_16:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_scale_16$pb\nLpng_set_scale_16$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_scale_16-Lpng_set_scale_16$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_scale_16-Lpng_set_scale_16$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_scale_16() {
	__asm__(".symbol_resolver _png_set_scale_16");
#if defined(__arm64__)
	return __elf_lazy_png_set_scale_16;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_scale_16");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_shift = { 0, "png_set_shift" };
extern void __elf_lazy_png_set_shift(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_shift\n___elf_lazy_png_set_shift:\n\tadrp x16, ___elf_lazy_symbol_png_set_shift@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_shift@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_shift = { 0, "png_set_shift" };
__asm__(".text\n.align 2\n.globl _png_set_shift\n_png_set_shift:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_shift$pb\nLpng_set_shift$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_shift-Lpng_set_shift$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_shift-Lpng_set_shift$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_shift() {
	__asm__(".symbol_resolver _png_set_shift");
#if defined(__arm64__)
	return __elf_lazy_png_set_shift;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_shift");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sig_bytes = { 0, "png_set_sig_bytes" };
extern void __elf_lazy_png_set_sig_bytes(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_sig_bytes\n___elf_lazy_png_set_sig_bytes:\n\tadrp x16, ___elf_lazy_symbol_png_set_sig_bytes@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_sig_bytes@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_sig_bytes = { 0, "png_set_sig_bytes" };
__asm__(".text\n.align 2\n.globl _png_set_sig_bytes\n_png_set_sig_bytes:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_sig_bytes$pb\nLpng_set_sig_bytes$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_sig_bytes-Lpng_set_sig_bytes$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_sig_bytes-Lpng_set_sig_bytes$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_sig_bytes() {
	__asm__(".symbol_resolver _png_set_sig_bytes");
#if defined(__arm64__)
	return __elf_lazy_png_set_sig_bytes;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_sig_bytes");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_strip_16 = { 0, "png_set_strip_16" };
extern void __elf_lazy_png_set_strip_16(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_strip_16\n___elf_lazy_png_set_strip_16:\n\tadrp x16, ___elf_lazy_symbol_png_set_strip_16@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_strip_16@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_strip_16 = { 0, "png_set_strip_16" };
__asm__(".text\n.align 2\n.globl _png_set_strip_16\n_png_set_strip_16:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_strip_16$pb\nLpng_set_strip_16$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_strip_16-Lpng_set_strip_16$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_strip_16-Lpng_set_strip_16$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_strip_16() {
	__asm__(".symbol_resolver _png_set_strip_16");
#if defined(__arm64__)
	return __elf_lazy_png_set_strip_16;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_strip_16");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_strip_alpha = { 0, "png_set_strip_alpha" };
extern void __elf_lazy_png_set_strip_alpha(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_strip_alpha\n___elf_lazy_png_set_strip_alpha:\n\tadrp x16, ___elf_lazy_symbol_png_set_strip_alpha@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_strip_alpha@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_strip_alpha = { 0, "png_set_strip_alpha" };
__asm__(".text\n.align 2\n.globl _png_set_strip_alpha\n_png_set_strip_alpha:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_strip_alpha$pb\nLpng_set_strip_alpha$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_strip_alpha-Lpng_set_strip_alpha$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_strip_alpha-Lpng_set_strip_alpha$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_strip_alpha() {
	__asm__(".symbol_resolver _png_set_strip_alpha");
#if defined(__arm64__)
	return __elf_lazy_png_set_strip_alpha;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_strip_alpha");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_swap = { 0, "png_set_swap" };
extern void __elf_lazy_png_set_swap(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_swap\n___elf_lazy_png_set_swap:\n\tadrp x16, ___elf_lazy_symbol_png_set_swap@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_swap@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_swap = { 0, "png_set_swap" };
__asm__(".text\n.align 2\n.globl _png_set_swap\n_png_set_swap:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_swap$pb\nLpng_set_swap$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_swap-Lpng_set_swap$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_swap-Lpng_set_swap$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_swap() {
	__asm__(".symbol_resolver _png_set_swap");
#if defined(__arm64__)
	return __elf_lazy_png_set_swap;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_swap");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_swap_alpha = { 0, "png_set_swap_alpha" };
extern void __elf_lazy_png_set_swap_alpha(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_swap_alpha\n___elf_lazy_png_set_swap_alpha:\n\tadrp x16, ___elf_lazy_symbol_png_set_swap_alpha@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_swap_alpha@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_swap_alpha = { 0, "png_set_swap_alpha" };
__asm__(".text\n.align 2\n.globl _png_set_swap_alpha\n_png_set_swap_alpha:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_swap_alpha$pb\nLpng_set_swap_alpha$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_swap_alpha-Lpng_set_swap_alpha$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_swap_alpha-Lpng_set_swap_alpha$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_swap_alpha() {
	__asm__(".symbol_resolver _png_set_swap_alpha");
#if defined(__arm64__)
	return __elf_lazy_png_set_swap_alpha;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_swap_alpha");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_tIME = { 0, "png_set_tIME" };
extern void __elf_lazy_png_set_tIME(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_tIME\n___elf_lazy_png_set_tIME:\n\tadrp x16, ___elf_lazy_symbol_png_set_tIME@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_tIME@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_tIME = { 0, "png_set_tIME" };
__asm__(".text\n.align 2\n.globl _png_set_tIME\n_png_set_tIME:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_tIME$pb\nLpng_set_tIME$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_tIME-Lpng_set_tIME$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_tIME-Lpng_set_tIME$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_tIME() {
	__asm__(".symbol_resolver _png_set_tIME");
#if defined(__arm64__)
	return __elf_lazy_png_set_tIME;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_tIME");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_tRNS = { 0, "png_set_tRNS" };
extern void __elf_lazy_png_set_tRNS(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_tRNS\n___elf_lazy_png_set_tRNS:\n\tadrp x16, ___elf_lazy_symbol_png_set_tRNS@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_tRNS@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_tRNS = { 0, "png_set_tRNS" };
__asm__(".text\n.align 2\n.globl _png_set_tRNS\n_png_set_tRNS:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_tRNS$pb\nLpng_set_tRNS$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_tRNS-Lpng_set_tRNS$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_tRNS-Lpng_set_tRNS$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_tRNS() {
	__asm__(".symbol_resolver _png_set_tRNS");
#if defined(__arm64__)
	return __elf_lazy_png_set_tRNS;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_tRNS");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_tRNS_to_alpha = { 0, "png_set_tRNS_to_alpha" };
extern void __elf_lazy_png_set_tRNS_to_alpha(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_tRNS_to_alpha\n___elf_lazy_png_set_tRNS_to_alpha:\n\tadrp x16, ___elf_lazy_symbol_png_set_tRNS_to_alpha@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_tRNS_to_alpha@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_tRNS_to_alpha = { 0, "png_set_tRNS_to_alpha" };
__asm__(".text\n.align 2\n.globl _png_set_tRNS_to_alpha\n_png_set_tRNS_to_alpha:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_tRNS_to_alpha$pb\nLpng_set_tRNS_to_alpha$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_tRNS_to_alpha-Lpng_set_tRNS_to_alpha$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_tRNS_to_alpha-Lpng_set_tRNS_to_alpha$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_tRNS_to_alpha() {
	__asm__(".symbol_resolver _png_set_tRNS_to_alpha");
#if defined(__arm64__)
	return __elf_lazy_png_set_tRNS_to_alpha;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_tRNS_to_alpha");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_text = { 0, "png_set_text" };
extern void __elf_lazy_png_set_text(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_text\n___elf_lazy_png_set_text:\n\tadrp x16, ___elf_lazy_symbol_png_set_text@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_text@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_text = { 0, "png_set_text" };
__asm__(".text\n.align 2\n.globl _png_set_text\n_png_set_text:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_text$pb\nLpng_set_text$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_text-Lpng_set_text$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_text-Lpng_set_text$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_text() {
	__asm__(".symbol_resolver _png_set_text");
#if defined(__arm64__)
	return __elf_lazy_png_set_text;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_text");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_text_compression_level = { 0, "png_set_text_compression_level" };
extern void __elf_lazy_png_set_text_compression_level(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_text_compression_level\n___elf_lazy_png_set_text_compression_level:\n\tadrp x16, ___elf_lazy_symbol_png_set_text_compression_level@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_text_compression_level@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_text_compression_level = { 0, "png_set_text_compression_level" };
__asm__(".text\n.align 2\n.globl _png_set_text_compression_level\n_png_set_text_compression_level:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_text_compression_level$pb\nLpng_set_text_compression_level$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_text_compression_level-Lpng_set_text_compression_level$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_text_compression_level-Lpng_set_text_compression_level$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_text_compression_level() {
	__asm__(".symbol_resolver _png_set_text_compression_level");
#if defined(__arm64__)
	return __elf_lazy_png_set_text_compression_level;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_text_compression_level");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_text_compression_mem_level = { 0, "png_set_text_compression_mem_level" };
extern void __elf_lazy_png_set_text_compression_mem_level(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_text_compression_mem_level\n___elf_lazy_png_set_text_compression_mem_level:\n\tadrp x16, ___elf_lazy_symbol_png_set_text_compression_mem_level@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_text_compression_mem_level@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_text_compression_mem_level = { 0, "png_set_text_compression_mem_level" };
__asm__(".text\n.align 2\n.globl _png_set_text_compression_mem_level\n_png_set_text_compression_mem_level:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_text_compression_mem_level$pb\nLpng_set_text_compression_mem_level$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_text_compression_mem_level-Lpng_set_text_compression_mem_level$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_text_compression_mem_level-Lpng_set_text_compression_mem_level$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_text_compression_mem_level() {
	__asm__(".symbol_resolver _png_set_text_compression_mem_level");
#if defined(__arm64__)
	return __elf_lazy_png_set_text_compression_mem_level;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_text_compression_mem_level");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_text_compression_method = { 0, "png_set_text_compression_method" };
extern void __elf_lazy_png_set_text_compression_method(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_text_compression_method\n___elf_lazy_png_set_text_compression_method:\n\tadrp x16, ___elf_lazy_symbol_png_set_text_compression_method@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_text_compression_method@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_text_compression_method = { 0, "png_set_text_compression_method" };
__asm__(".text\n.align 2\n.globl _png_set_text_compression_method\n_png_set_text_compression_method:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_text_compression_method$pb\nLpng_set_text_compression_method$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_text_compression_method-Lpng_set_text_compression_method$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_text_compression_method-Lpng_set_text_compression_method$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_text_compression_method() {
	__asm__(".symbol_resolver _png_set_text_compression_method");
#if defined(__arm64__)
	return __elf_lazy_png_set_text_compression_method;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_text_compression_method");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_text_compression_strategy = { 0, "png_set_text_compression_strategy" };
extern void __elf_lazy_png_set_text_compression_strategy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_text_compression_strategy\n___elf_lazy_png_set_text_compression_strategy:\n\tadrp x16, ___elf_lazy_symbol_png_set_text_compression_strategy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_text_compression_strategy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_text_compression_strategy = { 0, "png_set_text_compression_strategy" };
__asm__(".text\n.align 2\n.globl _png_set_text_compression_strategy\n_png_set_text_compression_strategy:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_text_compression_strategy$pb\nLpng_set_text_compression_strategy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_text_compression_strategy-Lpng_set_text_compression_strategy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_text_compression_strategy-Lpng_set_text_compression_strategy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_text_compression_strategy() {
	__asm__(".symbol_resolver _png_set_text_compression_strategy");
#if defined(__arm64__)
	return __elf_lazy_png_set_text_compression_strategy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_text_compression_strategy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_text_compression_window_bits = { 0, "png_set_text_compression_window_bits" };
extern void __elf_lazy_png_set_text_compression_window_bits(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_text_compression_window_bits\n___elf_lazy_png_set_text_compression_window_bits:\n\tadrp x16, ___elf_lazy_symbol_png_set_text_compression_window_bits@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_text_compression_window_bits@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_text_compression_window_bits = { 0, "png_set_text_compression_window_bits" };
__asm__(".text\n.align 2\n.globl _png_set_text_compression_window_bits\n_png_set_text_compression_window_bits:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_text_compression_window_bits$pb\nLpng_set_text_compression_window_bits$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_text_compression_window_bits-Lpng_set_text_compression_window_bits$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_text_compression_window_bits-Lpng_set_text_compression_window_bits$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_text_compression_window_bits() {
	__asm__(".symbol_resolver _png_set_text_compression_window_bits");
#if defined(__arm64__)
	return __elf_lazy_png_set_text_compression_window_bits;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_text_compression_window_bits");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_unknown_chunk_location = { 0, "png_set_unknown_chunk_location" };
extern void __elf_lazy_png_set_unknown_chunk_location(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_unknown_chunk_location\n___elf_lazy_png_set_unknown_chunk_location:\n\tadrp x16, ___elf_lazy_symbol_png_set_unknown_chunk_location@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_unknown_chunk_location@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_unknown_chunk_location = { 0, "png_set_unknown_chunk_location" };
__asm__(".text\n.align 2\n.globl _png_set_unknown_chunk_location\n_png_set_unknown_chunk_location:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_unknown_chunk_location$pb\nLpng_set_unknown_chunk_location$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_unknown_chunk_location-Lpng_set_unknown_chunk_location$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_unknown_chunk_location-Lpng_set_unknown_chunk_location$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_unknown_chunk_location() {
	__asm__(".symbol_resolver _png_set_unknown_chunk_location");
#if defined(__arm64__)
	return __elf_lazy_png_set_unknown_chunk_location;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_unknown_chunk_location");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_unknown_chunks = { 0, "png_set_unknown_chunks" };
extern void __elf_lazy_png_set_unknown_chunks(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_unknown_chunks\n___elf_lazy_png_set_unknown_chunks:\n\tadrp x16, ___elf_lazy_symbol_png_set_unknown_chunks@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_unknown_chunks@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_unknown_chunks = { 0, "png_set_unknown_chunks" };
__asm__(".text\n.align 2\n.globl _png_set_unknown_chunks\n_png_set_unknown_chunks:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_unknown_chunks$pb\nLpng_set_unknown_chunks$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_unknown_chunks-Lpng_set_unknown_chunks$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_unknown_chunks-Lpng_set_unknown_chunks$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_unknown_chunks() {
	__asm__(".symbol_resolver _png_set_unknown_chunks");
#if defined(__arm64__)
	return __elf_lazy_png_set_unknown_chunks;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_unknown_chunks");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_user_limits = { 0, "png_set_user_limits" };
extern void __elf_lazy_png_set_user_limits(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_user_limits\n___elf_lazy_png_set_user_limits:\n\tadrp x16, ___elf_lazy_symbol_png_set_user_limits@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_user_limits@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_user_limits = { 0, "png_set_user_limits" };
__asm__(".text\n.align 2\n.globl _png_set_user_limits\n_png_set_user_limits:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_user_limits$pb\nLpng_set_user_limits$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_user_limits-Lpng_set_user_limits$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_user_limits-Lpng_set_user_limits$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_user_limits() {
	__asm__(".symbol_resolver _png_set_user_limits");
#if defined(__arm64__)
	return __elf_lazy_png_set_user_limits;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_user_limits");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_user_transform_info = { 0, "png_set_user_transform_info" };
extern void __elf_lazy_png_set_user_transform_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_user_transform_info\n___elf_lazy_png_set_user_transform_info:\n\tadrp x16, ___elf_lazy_symbol_png_set_user_transform_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_user_transform_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_user_transform_info = { 0, "png_set_user_transform_info" };
__asm__(".text\n.align 2\n.globl _png_set_user_transform_info\n_png_set_user_transform_info:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_user_transform_info$pb\nLpng_set_user_transform_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_user_transform_info-Lpng_set_user_transform_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_user_transform_info-Lpng_set_user_transform_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_user_transform_info() {
	__asm__(".symbol_resolver _png_set_user_transform_info");
#if defined(__arm64__)
	return __elf_lazy_png_set_user_transform_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_user_transform_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_write_fn = { 0, "png_set_write_fn" };
extern void __elf_lazy_png_set_write_fn(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_write_fn\n___elf_lazy_png_set_write_fn:\n\tadrp x16, ___elf_lazy_symbol_png_set_write_fn@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_write_fn@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_write_fn = { 0, "png_set_write_fn" };
__asm__(".text\n.align 2\n.globl _png_set_write_fn\n_png_set_write_fn:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_write_fn$pb\nLpng_set_write_fn$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_write_fn-Lpng_set_write_fn$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_write_fn-Lpng_set_write_fn$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_write_fn() {
	__asm__(".symbol_resolver _png_set_write_fn");
#if defined(__arm64__)
	return __elf_lazy_png_set_write_fn;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_write_fn");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_write_status_fn = { 0, "png_set_write_status_fn" };
extern void __elf_lazy_png_set_write_status_fn(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_write_status_fn\n___elf_lazy_png_set_write_status_fn:\n\tadrp x16, ___elf_lazy_symbol_png_set_write_status_fn@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_write_status_fn@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_write_status_fn = { 0, "png_set_write_status_fn" };
__asm__(".text\n.align 2\n.globl _png_set_write_status_fn\n_png_set_write_status_fn:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_write_status_fn$pb\nLpng_set_write_status_fn$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_write_status_fn-Lpng_set_write_status_fn$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_write_status_fn-Lpng_set_write_status_fn$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_write_status_fn() {
	__asm__(".symbol_resolver _png_set_write_status_fn");
#if defined(__arm64__)
	return __elf_lazy_png_set_write_status_fn;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_write_status_fn");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_write_user_transform_fn = { 0, "png_set_write_user_transform_fn" };
extern void __elf_lazy_png_set_write_user_transform_fn(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_set_write_user_transform_fn\n___elf_lazy_png_set_write_user_transform_fn:\n\tadrp x16, ___elf_lazy_symbol_png_set_write_user_transform_fn@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_set_write_user_transform_fn@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_set_write_user_transform_fn = { 0, "png_set_write_user_transform_fn" };
__asm__(".text\n.align 2\n.globl _png_set_write_user_transform_fn\n_png_set_write_user_transform_fn:\n\tmflr r0\n\tbcl 20, 31, Lpng_set_write_user_transform_fn$pb\nLpng_set_write_user_transform_fn$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_set_write_user_transform_fn-Lpng_set_write_user_transform_fn$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_set_write_user_transform_fn-Lpng_set_write_user_transform_fn$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_set_write_user_transform_fn() {
	__asm__(".symbol_resolver _png_set_write_user_transform_fn");
#if defined(__arm64__)
	return __elf_lazy_png_set_write_user_transform_fn;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_set_write_user_transform_fn");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_sig_cmp = { 0, "png_sig_cmp" };
extern void __elf_lazy_png_sig_cmp(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_sig_cmp\n___elf_lazy_png_sig_cmp:\n\tadrp x16, ___elf_lazy_symbol_png_sig_cmp@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_sig_cmp@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_sig_cmp = { 0, "png_sig_cmp" };
__asm__(".text\n.align 2\n.globl _png_sig_cmp\n_png_sig_cmp:\n\tmflr r0\n\tbcl 20, 31, Lpng_sig_cmp$pb\nLpng_sig_cmp$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_sig_cmp-Lpng_sig_cmp$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_sig_cmp-Lpng_sig_cmp$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_sig_cmp() {
	__asm__(".symbol_resolver _png_sig_cmp");
#if defined(__arm64__)
	return __elf_lazy_png_sig_cmp;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_sig_cmp");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_start_read_image = { 0, "png_start_read_image" };
extern void __elf_lazy_png_start_read_image(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_start_read_image\n___elf_lazy_png_start_read_image:\n\tadrp x16, ___elf_lazy_symbol_png_start_read_image@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_start_read_image@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_start_read_image = { 0, "png_start_read_image" };
__asm__(".text\n.align 2\n.globl _png_start_read_image\n_png_start_read_image:\n\tmflr r0\n\tbcl 20, 31, Lpng_start_read_image$pb\nLpng_start_read_image$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_start_read_image-Lpng_start_read_image$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_start_read_image-Lpng_start_read_image$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_start_read_image() {
	__asm__(".symbol_resolver _png_start_read_image");
#if defined(__arm64__)
	return __elf_lazy_png_start_read_image;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_start_read_image");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_warning = { 0, "png_warning" };
extern void __elf_lazy_png_warning(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_warning\n___elf_lazy_png_warning:\n\tadrp x16, ___elf_lazy_symbol_png_warning@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_warning@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_warning = { 0, "png_warning" };
__asm__(".text\n.align 2\n.globl _png_warning\n_png_warning:\n\tmflr r0\n\tbcl 20, 31, Lpng_warning$pb\nLpng_warning$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_warning-Lpng_warning$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_warning-Lpng_warning$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_warning() {
	__asm__(".symbol_resolver _png_warning");
#if defined(__arm64__)
	return __elf_lazy_png_warning;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_warning");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_chunk = { 0, "png_write_chunk" };
extern void __elf_lazy_png_write_chunk(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_write_chunk\n___elf_lazy_png_write_chunk:\n\tadrp x16, ___elf_lazy_symbol_png_write_chunk@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_write_chunk@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_chunk = { 0, "png_write_chunk" };
__asm__(".text\n.align 2\n.globl _png_write_chunk\n_png_write_chunk:\n\tmflr r0\n\tbcl 20, 31, Lpng_write_chunk$pb\nLpng_write_chunk$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_write_chunk-Lpng_write_chunk$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_write_chunk-Lpng_write_chunk$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_write_chunk() {
	__asm__(".symbol_resolver _png_write_chunk");
#if defined(__arm64__)
	return __elf_lazy_png_write_chunk;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_write_chunk");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_chunk_data = { 0, "png_write_chunk_data" };
extern void __elf_lazy_png_write_chunk_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_write_chunk_data\n___elf_lazy_png_write_chunk_data:\n\tadrp x16, ___elf_lazy_symbol_png_write_chunk_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_write_chunk_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_chunk_data = { 0, "png_write_chunk_data" };
__asm__(".text\n.align 2\n.globl _png_write_chunk_data\n_png_write_chunk_data:\n\tmflr r0\n\tbcl 20, 31, Lpng_write_chunk_data$pb\nLpng_write_chunk_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_write_chunk_data-Lpng_write_chunk_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_write_chunk_data-Lpng_write_chunk_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_write_chunk_data() {
	__asm__(".symbol_resolver _png_write_chunk_data");
#if defined(__arm64__)
	return __elf_lazy_png_write_chunk_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_write_chunk_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_chunk_end = { 0, "png_write_chunk_end" };
extern void __elf_lazy_png_write_chunk_end(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_write_chunk_end\n___elf_lazy_png_write_chunk_end:\n\tadrp x16, ___elf_lazy_symbol_png_write_chunk_end@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_write_chunk_end@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_chunk_end = { 0, "png_write_chunk_end" };
__asm__(".text\n.align 2\n.globl _png_write_chunk_end\n_png_write_chunk_end:\n\tmflr r0\n\tbcl 20, 31, Lpng_write_chunk_end$pb\nLpng_write_chunk_end$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_write_chunk_end-Lpng_write_chunk_end$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_write_chunk_end-Lpng_write_chunk_end$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_write_chunk_end() {
	__asm__(".symbol_resolver _png_write_chunk_end");
#if defined(__arm64__)
	return __elf_lazy_png_write_chunk_end;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_write_chunk_end");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_chunk_start = { 0, "png_write_chunk_start" };
extern void __elf_lazy_png_write_chunk_start(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_write_chunk_start\n___elf_lazy_png_write_chunk_start:\n\tadrp x16, ___elf_lazy_symbol_png_write_chunk_start@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_write_chunk_start@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_chunk_start = { 0, "png_write_chunk_start" };
__asm__(".text\n.align 2\n.globl _png_write_chunk_start\n_png_write_chunk_start:\n\tmflr r0\n\tbcl 20, 31, Lpng_write_chunk_start$pb\nLpng_write_chunk_start$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_write_chunk_start-Lpng_write_chunk_start$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_write_chunk_start-Lpng_write_chunk_start$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_write_chunk_start() {
	__asm__(".symbol_resolver _png_write_chunk_start");
#if defined(__arm64__)
	return __elf_lazy_png_write_chunk_start;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_write_chunk_start");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_end = { 0, "png_write_end" };
extern void __elf_lazy_png_write_end(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_write_end\n___elf_lazy_png_write_end:\n\tadrp x16, ___elf_lazy_symbol_png_write_end@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_write_end@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_end = { 0, "png_write_end" };
__asm__(".text\n.align 2\n.globl _png_write_end\n_png_write_end:\n\tmflr r0\n\tbcl 20, 31, Lpng_write_end$pb\nLpng_write_end$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_write_end-Lpng_write_end$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_write_end-Lpng_write_end$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_write_end() {
	__asm__(".symbol_resolver _png_write_end");
#if defined(__arm64__)
	return __elf_lazy_png_write_end;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_write_end");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_flush = { 0, "png_write_flush" };
extern void __elf_lazy_png_write_flush(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_write_flush\n___elf_lazy_png_write_flush:\n\tadrp x16, ___elf_lazy_symbol_png_write_flush@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_write_flush@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_flush = { 0, "png_write_flush" };
__asm__(".text\n.align 2\n.globl _png_write_flush\n_png_write_flush:\n\tmflr r0\n\tbcl 20, 31, Lpng_write_flush$pb\nLpng_write_flush$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_write_flush-Lpng_write_flush$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_write_flush-Lpng_write_flush$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_write_flush() {
	__asm__(".symbol_resolver _png_write_flush");
#if defined(__arm64__)
	return __elf_lazy_png_write_flush;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_write_flush");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_image = { 0, "png_write_image" };
extern void __elf_lazy_png_write_image(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_write_image\n___elf_lazy_png_write_image:\n\tadrp x16, ___elf_lazy_symbol_png_write_image@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_write_image@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_image = { 0, "png_write_image" };
__asm__(".text\n.align 2\n.globl _png_write_image\n_png_write_image:\n\tmflr r0\n\tbcl 20, 31, Lpng_write_image$pb\nLpng_write_image$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_write_image-Lpng_write_image$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_write_image-Lpng_write_image$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_write_image() {
	__asm__(".symbol_resolver _png_write_image");
#if defined(__arm64__)
	return __elf_lazy_png_write_image;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_write_image");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_info = { 0, "png_write_info" };
extern void __elf_lazy_png_write_info(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_write_info\n___elf_lazy_png_write_info:\n\tadrp x16, ___elf_lazy_symbol_png_write_info@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_write_info@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_info = { 0, "png_write_info" };
__asm__(".text\n.align 2\n.globl _png_write_info\n_png_write_info:\n\tmflr r0\n\tbcl 20, 31, Lpng_write_info$pb\nLpng_write_info$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_write_info-Lpng_write_info$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_write_info-Lpng_write_info$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_write_info() {
	__asm__(".symbol_resolver _png_write_info");
#if defined(__arm64__)
	return __elf_lazy_png_write_info;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_write_info");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_info_before_PLTE = { 0, "png_write_info_before_PLTE" };
extern void __elf_lazy_png_write_info_before_PLTE(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_write_info_before_PLTE\n___elf_lazy_png_write_info_before_PLTE:\n\tadrp x16, ___elf_lazy_symbol_png_write_info_before_PLTE@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_write_info_before_PLTE@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_info_before_PLTE = { 0, "png_write_info_before_PLTE" };
__asm__(".text\n.align 2\n.globl _png_write_info_before_PLTE\n_png_write_info_before_PLTE:\n\tmflr r0\n\tbcl 20, 31, Lpng_write_info_before_PLTE$pb\nLpng_write_info_before_PLTE$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_write_info_before_PLTE-Lpng_write_info_before_PLTE$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_write_info_before_PLTE-Lpng_write_info_before_PLTE$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_write_info_before_PLTE() {
	__asm__(".symbol_resolver _png_write_info_before_PLTE");
#if defined(__arm64__)
	return __elf_lazy_png_write_info_before_PLTE;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_write_info_before_PLTE");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_png = { 0, "png_write_png" };
extern void __elf_lazy_png_write_png(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_write_png\n___elf_lazy_png_write_png:\n\tadrp x16, ___elf_lazy_symbol_png_write_png@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_write_png@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_png = { 0, "png_write_png" };
__asm__(".text\n.align 2\n.globl _png_write_png\n_png_write_png:\n\tmflr r0\n\tbcl 20, 31, Lpng_write_png$pb\nLpng_write_png$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_write_png-Lpng_write_png$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_write_png-Lpng_write_png$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_write_png() {
	__asm__(".symbol_resolver _png_write_png");
#if defined(__arm64__)
	return __elf_lazy_png_write_png;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_write_png");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_row = { 0, "png_write_row" };
extern void __elf_lazy_png_write_row(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_write_row\n___elf_lazy_png_write_row:\n\tadrp x16, ___elf_lazy_symbol_png_write_row@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_write_row@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_row = { 0, "png_write_row" };
__asm__(".text\n.align 2\n.globl _png_write_row\n_png_write_row:\n\tmflr r0\n\tbcl 20, 31, Lpng_write_row$pb\nLpng_write_row$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_write_row-Lpng_write_row$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_write_row-Lpng_write_row$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_write_row() {
	__asm__(".symbol_resolver _png_write_row");
#if defined(__arm64__)
	return __elf_lazy_png_write_row;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_write_row");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_rows = { 0, "png_write_rows" };
extern void __elf_lazy_png_write_rows(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_write_rows\n___elf_lazy_png_write_rows:\n\tadrp x16, ___elf_lazy_symbol_png_write_rows@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_write_rows@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_rows = { 0, "png_write_rows" };
__asm__(".text\n.align 2\n.globl _png_write_rows\n_png_write_rows:\n\tmflr r0\n\tbcl 20, 31, Lpng_write_rows$pb\nLpng_write_rows$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_write_rows-Lpng_write_rows$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_write_rows-Lpng_write_rows$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_write_rows() {
	__asm__(".symbol_resolver _png_write_rows");
#if defined(__arm64__)
	return __elf_lazy_png_write_rows;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_write_rows");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_sig = { 0, "png_write_sig" };
extern void __elf_lazy_png_write_sig(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_png_write_sig\n___elf_lazy_png_write_sig:\n\tadrp x16, ___elf_lazy_symbol_png_write_sig@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_png_write_sig@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_png_write_sig = { 0, "png_write_sig" };
__asm__(".text\n.align 2\n.globl _png_write_sig\n_png_write_sig:\n\tmflr r0\n\tbcl 20, 31, Lpng_write_sig$pb\nLpng_write_sig$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_png_write_sig-Lpng_write_sig$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_png_write_sig-Lpng_write_sig$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* png_write_sig() {
	__asm__(".symbol_resolver _png_write_sig");
#if defined(__arm64__)
	return __elf_lazy_png_write_sig;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "png_write_sig");
}
#endif

asm(".section __TEXT,__elfname\n.private_extern ___elfname\n___elfname: .asciz \"libpng16.so.16\"");
