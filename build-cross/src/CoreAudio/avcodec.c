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

__attribute__((visibility("default"))) int darling_avcodec_available(void) {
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
struct lazy_symbol __elf_lazy_symbol_av_ac3_parse_header = { 0, "av_ac3_parse_header" };
extern void __elf_lazy_av_ac3_parse_header(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_ac3_parse_header\n___elf_lazy_av_ac3_parse_header:\n\tadrp x16, ___elf_lazy_symbol_av_ac3_parse_header@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_ac3_parse_header@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_ac3_parse_header = { 0, "av_ac3_parse_header" };
__asm__(".text\n.align 2\n.globl _av_ac3_parse_header\n_av_ac3_parse_header:\n\tmflr r0\n\tbcl 20, 31, Lav_ac3_parse_header$pb\nLav_ac3_parse_header$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_ac3_parse_header-Lav_ac3_parse_header$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_ac3_parse_header-Lav_ac3_parse_header$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_ac3_parse_header() {
	__asm__(".symbol_resolver _av_ac3_parse_header");
#if defined(__arm64__)
	return __elf_lazy_av_ac3_parse_header;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_ac3_parse_header");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_adts_header_parse = { 0, "av_adts_header_parse" };
extern void __elf_lazy_av_adts_header_parse(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_adts_header_parse\n___elf_lazy_av_adts_header_parse:\n\tadrp x16, ___elf_lazy_symbol_av_adts_header_parse@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_adts_header_parse@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_adts_header_parse = { 0, "av_adts_header_parse" };
__asm__(".text\n.align 2\n.globl _av_adts_header_parse\n_av_adts_header_parse:\n\tmflr r0\n\tbcl 20, 31, Lav_adts_header_parse$pb\nLav_adts_header_parse$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_adts_header_parse-Lav_adts_header_parse$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_adts_header_parse-Lav_adts_header_parse$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_adts_header_parse() {
	__asm__(".symbol_resolver _av_adts_header_parse");
#if defined(__arm64__)
	return __elf_lazy_av_adts_header_parse;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_adts_header_parse");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_alloc = { 0, "av_bsf_alloc" };
extern void __elf_lazy_av_bsf_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_alloc\n___elf_lazy_av_bsf_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_alloc = { 0, "av_bsf_alloc" };
__asm__(".text\n.align 2\n.globl _av_bsf_alloc\n_av_bsf_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_alloc$pb\nLav_bsf_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_alloc-Lav_bsf_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_alloc-Lav_bsf_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_alloc() {
	__asm__(".symbol_resolver _av_bsf_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_flush = { 0, "av_bsf_flush" };
extern void __elf_lazy_av_bsf_flush(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_flush\n___elf_lazy_av_bsf_flush:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_flush@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_flush@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_flush = { 0, "av_bsf_flush" };
__asm__(".text\n.align 2\n.globl _av_bsf_flush\n_av_bsf_flush:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_flush$pb\nLav_bsf_flush$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_flush-Lav_bsf_flush$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_flush-Lav_bsf_flush$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_flush() {
	__asm__(".symbol_resolver _av_bsf_flush");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_flush;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_flush");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_free = { 0, "av_bsf_free" };
extern void __elf_lazy_av_bsf_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_free\n___elf_lazy_av_bsf_free:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_free = { 0, "av_bsf_free" };
__asm__(".text\n.align 2\n.globl _av_bsf_free\n_av_bsf_free:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_free$pb\nLav_bsf_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_free-Lav_bsf_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_free-Lav_bsf_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_free() {
	__asm__(".symbol_resolver _av_bsf_free");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_get_by_name = { 0, "av_bsf_get_by_name" };
extern void __elf_lazy_av_bsf_get_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_get_by_name\n___elf_lazy_av_bsf_get_by_name:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_get_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_get_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_get_by_name = { 0, "av_bsf_get_by_name" };
__asm__(".text\n.align 2\n.globl _av_bsf_get_by_name\n_av_bsf_get_by_name:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_get_by_name$pb\nLav_bsf_get_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_get_by_name-Lav_bsf_get_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_get_by_name-Lav_bsf_get_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_get_by_name() {
	__asm__(".symbol_resolver _av_bsf_get_by_name");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_get_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_get_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_get_class = { 0, "av_bsf_get_class" };
extern void __elf_lazy_av_bsf_get_class(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_get_class\n___elf_lazy_av_bsf_get_class:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_get_class@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_get_class@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_get_class = { 0, "av_bsf_get_class" };
__asm__(".text\n.align 2\n.globl _av_bsf_get_class\n_av_bsf_get_class:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_get_class$pb\nLav_bsf_get_class$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_get_class-Lav_bsf_get_class$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_get_class-Lav_bsf_get_class$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_get_class() {
	__asm__(".symbol_resolver _av_bsf_get_class");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_get_class;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_get_class");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_get_null_filter = { 0, "av_bsf_get_null_filter" };
extern void __elf_lazy_av_bsf_get_null_filter(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_get_null_filter\n___elf_lazy_av_bsf_get_null_filter:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_get_null_filter@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_get_null_filter@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_get_null_filter = { 0, "av_bsf_get_null_filter" };
__asm__(".text\n.align 2\n.globl _av_bsf_get_null_filter\n_av_bsf_get_null_filter:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_get_null_filter$pb\nLav_bsf_get_null_filter$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_get_null_filter-Lav_bsf_get_null_filter$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_get_null_filter-Lav_bsf_get_null_filter$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_get_null_filter() {
	__asm__(".symbol_resolver _av_bsf_get_null_filter");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_get_null_filter;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_get_null_filter");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_init = { 0, "av_bsf_init" };
extern void __elf_lazy_av_bsf_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_init\n___elf_lazy_av_bsf_init:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_init = { 0, "av_bsf_init" };
__asm__(".text\n.align 2\n.globl _av_bsf_init\n_av_bsf_init:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_init$pb\nLav_bsf_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_init-Lav_bsf_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_init-Lav_bsf_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_init() {
	__asm__(".symbol_resolver _av_bsf_init");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_iterate = { 0, "av_bsf_iterate" };
extern void __elf_lazy_av_bsf_iterate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_iterate\n___elf_lazy_av_bsf_iterate:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_iterate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_iterate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_iterate = { 0, "av_bsf_iterate" };
__asm__(".text\n.align 2\n.globl _av_bsf_iterate\n_av_bsf_iterate:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_iterate$pb\nLav_bsf_iterate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_iterate-Lav_bsf_iterate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_iterate-Lav_bsf_iterate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_iterate() {
	__asm__(".symbol_resolver _av_bsf_iterate");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_iterate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_iterate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_list_alloc = { 0, "av_bsf_list_alloc" };
extern void __elf_lazy_av_bsf_list_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_list_alloc\n___elf_lazy_av_bsf_list_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_list_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_list_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_list_alloc = { 0, "av_bsf_list_alloc" };
__asm__(".text\n.align 2\n.globl _av_bsf_list_alloc\n_av_bsf_list_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_list_alloc$pb\nLav_bsf_list_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_list_alloc-Lav_bsf_list_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_list_alloc-Lav_bsf_list_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_list_alloc() {
	__asm__(".symbol_resolver _av_bsf_list_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_list_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_list_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_list_append = { 0, "av_bsf_list_append" };
extern void __elf_lazy_av_bsf_list_append(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_list_append\n___elf_lazy_av_bsf_list_append:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_list_append@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_list_append@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_list_append = { 0, "av_bsf_list_append" };
__asm__(".text\n.align 2\n.globl _av_bsf_list_append\n_av_bsf_list_append:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_list_append$pb\nLav_bsf_list_append$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_list_append-Lav_bsf_list_append$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_list_append-Lav_bsf_list_append$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_list_append() {
	__asm__(".symbol_resolver _av_bsf_list_append");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_list_append;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_list_append");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_list_append2 = { 0, "av_bsf_list_append2" };
extern void __elf_lazy_av_bsf_list_append2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_list_append2\n___elf_lazy_av_bsf_list_append2:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_list_append2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_list_append2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_list_append2 = { 0, "av_bsf_list_append2" };
__asm__(".text\n.align 2\n.globl _av_bsf_list_append2\n_av_bsf_list_append2:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_list_append2$pb\nLav_bsf_list_append2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_list_append2-Lav_bsf_list_append2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_list_append2-Lav_bsf_list_append2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_list_append2() {
	__asm__(".symbol_resolver _av_bsf_list_append2");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_list_append2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_list_append2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_list_finalize = { 0, "av_bsf_list_finalize" };
extern void __elf_lazy_av_bsf_list_finalize(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_list_finalize\n___elf_lazy_av_bsf_list_finalize:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_list_finalize@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_list_finalize@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_list_finalize = { 0, "av_bsf_list_finalize" };
__asm__(".text\n.align 2\n.globl _av_bsf_list_finalize\n_av_bsf_list_finalize:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_list_finalize$pb\nLav_bsf_list_finalize$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_list_finalize-Lav_bsf_list_finalize$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_list_finalize-Lav_bsf_list_finalize$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_list_finalize() {
	__asm__(".symbol_resolver _av_bsf_list_finalize");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_list_finalize;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_list_finalize");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_list_free = { 0, "av_bsf_list_free" };
extern void __elf_lazy_av_bsf_list_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_list_free\n___elf_lazy_av_bsf_list_free:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_list_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_list_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_list_free = { 0, "av_bsf_list_free" };
__asm__(".text\n.align 2\n.globl _av_bsf_list_free\n_av_bsf_list_free:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_list_free$pb\nLav_bsf_list_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_list_free-Lav_bsf_list_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_list_free-Lav_bsf_list_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_list_free() {
	__asm__(".symbol_resolver _av_bsf_list_free");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_list_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_list_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_list_parse_str = { 0, "av_bsf_list_parse_str" };
extern void __elf_lazy_av_bsf_list_parse_str(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_list_parse_str\n___elf_lazy_av_bsf_list_parse_str:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_list_parse_str@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_list_parse_str@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_list_parse_str = { 0, "av_bsf_list_parse_str" };
__asm__(".text\n.align 2\n.globl _av_bsf_list_parse_str\n_av_bsf_list_parse_str:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_list_parse_str$pb\nLav_bsf_list_parse_str$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_list_parse_str-Lav_bsf_list_parse_str$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_list_parse_str-Lav_bsf_list_parse_str$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_list_parse_str() {
	__asm__(".symbol_resolver _av_bsf_list_parse_str");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_list_parse_str;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_list_parse_str");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_receive_packet = { 0, "av_bsf_receive_packet" };
extern void __elf_lazy_av_bsf_receive_packet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_receive_packet\n___elf_lazy_av_bsf_receive_packet:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_receive_packet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_receive_packet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_receive_packet = { 0, "av_bsf_receive_packet" };
__asm__(".text\n.align 2\n.globl _av_bsf_receive_packet\n_av_bsf_receive_packet:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_receive_packet$pb\nLav_bsf_receive_packet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_receive_packet-Lav_bsf_receive_packet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_receive_packet-Lav_bsf_receive_packet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_receive_packet() {
	__asm__(".symbol_resolver _av_bsf_receive_packet");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_receive_packet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_receive_packet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_send_packet = { 0, "av_bsf_send_packet" };
extern void __elf_lazy_av_bsf_send_packet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_bsf_send_packet\n___elf_lazy_av_bsf_send_packet:\n\tadrp x16, ___elf_lazy_symbol_av_bsf_send_packet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_bsf_send_packet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_bsf_send_packet = { 0, "av_bsf_send_packet" };
__asm__(".text\n.align 2\n.globl _av_bsf_send_packet\n_av_bsf_send_packet:\n\tmflr r0\n\tbcl 20, 31, Lav_bsf_send_packet$pb\nLav_bsf_send_packet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_bsf_send_packet-Lav_bsf_send_packet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_bsf_send_packet-Lav_bsf_send_packet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_bsf_send_packet() {
	__asm__(".symbol_resolver _av_bsf_send_packet");
#if defined(__arm64__)
	return __elf_lazy_av_bsf_send_packet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_bsf_send_packet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_codec_is_decoder = { 0, "av_codec_is_decoder" };
extern void __elf_lazy_av_codec_is_decoder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_codec_is_decoder\n___elf_lazy_av_codec_is_decoder:\n\tadrp x16, ___elf_lazy_symbol_av_codec_is_decoder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_codec_is_decoder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_codec_is_decoder = { 0, "av_codec_is_decoder" };
__asm__(".text\n.align 2\n.globl _av_codec_is_decoder\n_av_codec_is_decoder:\n\tmflr r0\n\tbcl 20, 31, Lav_codec_is_decoder$pb\nLav_codec_is_decoder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_codec_is_decoder-Lav_codec_is_decoder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_codec_is_decoder-Lav_codec_is_decoder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_codec_is_decoder() {
	__asm__(".symbol_resolver _av_codec_is_decoder");
#if defined(__arm64__)
	return __elf_lazy_av_codec_is_decoder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_codec_is_decoder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_codec_is_encoder = { 0, "av_codec_is_encoder" };
extern void __elf_lazy_av_codec_is_encoder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_codec_is_encoder\n___elf_lazy_av_codec_is_encoder:\n\tadrp x16, ___elf_lazy_symbol_av_codec_is_encoder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_codec_is_encoder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_codec_is_encoder = { 0, "av_codec_is_encoder" };
__asm__(".text\n.align 2\n.globl _av_codec_is_encoder\n_av_codec_is_encoder:\n\tmflr r0\n\tbcl 20, 31, Lav_codec_is_encoder$pb\nLav_codec_is_encoder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_codec_is_encoder-Lav_codec_is_encoder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_codec_is_encoder-Lav_codec_is_encoder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_codec_is_encoder() {
	__asm__(".symbol_resolver _av_codec_is_encoder");
#if defined(__arm64__)
	return __elf_lazy_av_codec_is_encoder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_codec_is_encoder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_codec_iterate = { 0, "av_codec_iterate" };
extern void __elf_lazy_av_codec_iterate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_codec_iterate\n___elf_lazy_av_codec_iterate:\n\tadrp x16, ___elf_lazy_symbol_av_codec_iterate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_codec_iterate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_codec_iterate = { 0, "av_codec_iterate" };
__asm__(".text\n.align 2\n.globl _av_codec_iterate\n_av_codec_iterate:\n\tmflr r0\n\tbcl 20, 31, Lav_codec_iterate$pb\nLav_codec_iterate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_codec_iterate-Lav_codec_iterate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_codec_iterate-Lav_codec_iterate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_codec_iterate() {
	__asm__(".symbol_resolver _av_codec_iterate");
#if defined(__arm64__)
	return __elf_lazy_av_codec_iterate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_codec_iterate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_alloc_avpacket = { 0, "av_container_fifo_alloc_avpacket" };
extern void __elf_lazy_av_container_fifo_alloc_avpacket(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_container_fifo_alloc_avpacket\n___elf_lazy_av_container_fifo_alloc_avpacket:\n\tadrp x16, ___elf_lazy_symbol_av_container_fifo_alloc_avpacket@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_container_fifo_alloc_avpacket@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_container_fifo_alloc_avpacket = { 0, "av_container_fifo_alloc_avpacket" };
__asm__(".text\n.align 2\n.globl _av_container_fifo_alloc_avpacket\n_av_container_fifo_alloc_avpacket:\n\tmflr r0\n\tbcl 20, 31, Lav_container_fifo_alloc_avpacket$pb\nLav_container_fifo_alloc_avpacket$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_container_fifo_alloc_avpacket-Lav_container_fifo_alloc_avpacket$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_container_fifo_alloc_avpacket-Lav_container_fifo_alloc_avpacket$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_container_fifo_alloc_avpacket() {
	__asm__(".symbol_resolver _av_container_fifo_alloc_avpacket");
#if defined(__arm64__)
	return __elf_lazy_av_container_fifo_alloc_avpacket;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_container_fifo_alloc_avpacket");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cpb_properties_alloc = { 0, "av_cpb_properties_alloc" };
extern void __elf_lazy_av_cpb_properties_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_cpb_properties_alloc\n___elf_lazy_av_cpb_properties_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_cpb_properties_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_cpb_properties_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_cpb_properties_alloc = { 0, "av_cpb_properties_alloc" };
__asm__(".text\n.align 2\n.globl _av_cpb_properties_alloc\n_av_cpb_properties_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_cpb_properties_alloc$pb\nLav_cpb_properties_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_cpb_properties_alloc-Lav_cpb_properties_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_cpb_properties_alloc-Lav_cpb_properties_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_cpb_properties_alloc() {
	__asm__(".symbol_resolver _av_cpb_properties_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_cpb_properties_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_cpb_properties_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_d3d11va_alloc_context = { 0, "av_d3d11va_alloc_context" };
extern void __elf_lazy_av_d3d11va_alloc_context(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_d3d11va_alloc_context\n___elf_lazy_av_d3d11va_alloc_context:\n\tadrp x16, ___elf_lazy_symbol_av_d3d11va_alloc_context@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_d3d11va_alloc_context@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_d3d11va_alloc_context = { 0, "av_d3d11va_alloc_context" };
__asm__(".text\n.align 2\n.globl _av_d3d11va_alloc_context\n_av_d3d11va_alloc_context:\n\tmflr r0\n\tbcl 20, 31, Lav_d3d11va_alloc_context$pb\nLav_d3d11va_alloc_context$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_d3d11va_alloc_context-Lav_d3d11va_alloc_context$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_d3d11va_alloc_context-Lav_d3d11va_alloc_context$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_d3d11va_alloc_context() {
	__asm__(".symbol_resolver _av_d3d11va_alloc_context");
#if defined(__arm64__)
	return __elf_lazy_av_d3d11va_alloc_context;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_d3d11va_alloc_context");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dirac_parse_sequence_header = { 0, "av_dirac_parse_sequence_header" };
extern void __elf_lazy_av_dirac_parse_sequence_header(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dirac_parse_sequence_header\n___elf_lazy_av_dirac_parse_sequence_header:\n\tadrp x16, ___elf_lazy_symbol_av_dirac_parse_sequence_header@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dirac_parse_sequence_header@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dirac_parse_sequence_header = { 0, "av_dirac_parse_sequence_header" };
__asm__(".text\n.align 2\n.globl _av_dirac_parse_sequence_header\n_av_dirac_parse_sequence_header:\n\tmflr r0\n\tbcl 20, 31, Lav_dirac_parse_sequence_header$pb\nLav_dirac_parse_sequence_header$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dirac_parse_sequence_header-Lav_dirac_parse_sequence_header$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dirac_parse_sequence_header-Lav_dirac_parse_sequence_header$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dirac_parse_sequence_header() {
	__asm__(".symbol_resolver _av_dirac_parse_sequence_header");
#if defined(__arm64__)
	return __elf_lazy_av_dirac_parse_sequence_header;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dirac_parse_sequence_header");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dv_codec_profile = { 0, "av_dv_codec_profile" };
extern void __elf_lazy_av_dv_codec_profile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dv_codec_profile\n___elf_lazy_av_dv_codec_profile:\n\tadrp x16, ___elf_lazy_symbol_av_dv_codec_profile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dv_codec_profile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dv_codec_profile = { 0, "av_dv_codec_profile" };
__asm__(".text\n.align 2\n.globl _av_dv_codec_profile\n_av_dv_codec_profile:\n\tmflr r0\n\tbcl 20, 31, Lav_dv_codec_profile$pb\nLav_dv_codec_profile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dv_codec_profile-Lav_dv_codec_profile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dv_codec_profile-Lav_dv_codec_profile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dv_codec_profile() {
	__asm__(".symbol_resolver _av_dv_codec_profile");
#if defined(__arm64__)
	return __elf_lazy_av_dv_codec_profile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dv_codec_profile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dv_codec_profile2 = { 0, "av_dv_codec_profile2" };
extern void __elf_lazy_av_dv_codec_profile2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dv_codec_profile2\n___elf_lazy_av_dv_codec_profile2:\n\tadrp x16, ___elf_lazy_symbol_av_dv_codec_profile2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dv_codec_profile2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dv_codec_profile2 = { 0, "av_dv_codec_profile2" };
__asm__(".text\n.align 2\n.globl _av_dv_codec_profile2\n_av_dv_codec_profile2:\n\tmflr r0\n\tbcl 20, 31, Lav_dv_codec_profile2$pb\nLav_dv_codec_profile2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dv_codec_profile2-Lav_dv_codec_profile2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dv_codec_profile2-Lav_dv_codec_profile2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dv_codec_profile2() {
	__asm__(".symbol_resolver _av_dv_codec_profile2");
#if defined(__arm64__)
	return __elf_lazy_av_dv_codec_profile2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dv_codec_profile2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dv_frame_profile = { 0, "av_dv_frame_profile" };
extern void __elf_lazy_av_dv_frame_profile(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_dv_frame_profile\n___elf_lazy_av_dv_frame_profile:\n\tadrp x16, ___elf_lazy_symbol_av_dv_frame_profile@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_dv_frame_profile@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_dv_frame_profile = { 0, "av_dv_frame_profile" };
__asm__(".text\n.align 2\n.globl _av_dv_frame_profile\n_av_dv_frame_profile:\n\tmflr r0\n\tbcl 20, 31, Lav_dv_frame_profile$pb\nLav_dv_frame_profile$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_dv_frame_profile-Lav_dv_frame_profile$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_dv_frame_profile-Lav_dv_frame_profile$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_dv_frame_profile() {
	__asm__(".symbol_resolver _av_dv_frame_profile");
#if defined(__arm64__)
	return __elf_lazy_av_dv_frame_profile;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_dv_frame_profile");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_clone_ifd = { 0, "av_exif_clone_ifd" };
extern void __elf_lazy_av_exif_clone_ifd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_exif_clone_ifd\n___elf_lazy_av_exif_clone_ifd:\n\tadrp x16, ___elf_lazy_symbol_av_exif_clone_ifd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_exif_clone_ifd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_clone_ifd = { 0, "av_exif_clone_ifd" };
__asm__(".text\n.align 2\n.globl _av_exif_clone_ifd\n_av_exif_clone_ifd:\n\tmflr r0\n\tbcl 20, 31, Lav_exif_clone_ifd$pb\nLav_exif_clone_ifd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_exif_clone_ifd-Lav_exif_clone_ifd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_exif_clone_ifd-Lav_exif_clone_ifd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_exif_clone_ifd() {
	__asm__(".symbol_resolver _av_exif_clone_ifd");
#if defined(__arm64__)
	return __elf_lazy_av_exif_clone_ifd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_exif_clone_ifd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_free = { 0, "av_exif_free" };
extern void __elf_lazy_av_exif_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_exif_free\n___elf_lazy_av_exif_free:\n\tadrp x16, ___elf_lazy_symbol_av_exif_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_exif_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_free = { 0, "av_exif_free" };
__asm__(".text\n.align 2\n.globl _av_exif_free\n_av_exif_free:\n\tmflr r0\n\tbcl 20, 31, Lav_exif_free$pb\nLav_exif_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_exif_free-Lav_exif_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_exif_free-Lav_exif_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_exif_free() {
	__asm__(".symbol_resolver _av_exif_free");
#if defined(__arm64__)
	return __elf_lazy_av_exif_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_exif_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_get_entry = { 0, "av_exif_get_entry" };
extern void __elf_lazy_av_exif_get_entry(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_exif_get_entry\n___elf_lazy_av_exif_get_entry:\n\tadrp x16, ___elf_lazy_symbol_av_exif_get_entry@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_exif_get_entry@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_get_entry = { 0, "av_exif_get_entry" };
__asm__(".text\n.align 2\n.globl _av_exif_get_entry\n_av_exif_get_entry:\n\tmflr r0\n\tbcl 20, 31, Lav_exif_get_entry$pb\nLav_exif_get_entry$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_exif_get_entry-Lav_exif_get_entry$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_exif_get_entry-Lav_exif_get_entry$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_exif_get_entry() {
	__asm__(".symbol_resolver _av_exif_get_entry");
#if defined(__arm64__)
	return __elf_lazy_av_exif_get_entry;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_exif_get_entry");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_get_tag_id = { 0, "av_exif_get_tag_id" };
extern void __elf_lazy_av_exif_get_tag_id(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_exif_get_tag_id\n___elf_lazy_av_exif_get_tag_id:\n\tadrp x16, ___elf_lazy_symbol_av_exif_get_tag_id@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_exif_get_tag_id@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_get_tag_id = { 0, "av_exif_get_tag_id" };
__asm__(".text\n.align 2\n.globl _av_exif_get_tag_id\n_av_exif_get_tag_id:\n\tmflr r0\n\tbcl 20, 31, Lav_exif_get_tag_id$pb\nLav_exif_get_tag_id$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_exif_get_tag_id-Lav_exif_get_tag_id$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_exif_get_tag_id-Lav_exif_get_tag_id$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_exif_get_tag_id() {
	__asm__(".symbol_resolver _av_exif_get_tag_id");
#if defined(__arm64__)
	return __elf_lazy_av_exif_get_tag_id;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_exif_get_tag_id");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_get_tag_name = { 0, "av_exif_get_tag_name" };
extern void __elf_lazy_av_exif_get_tag_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_exif_get_tag_name\n___elf_lazy_av_exif_get_tag_name:\n\tadrp x16, ___elf_lazy_symbol_av_exif_get_tag_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_exif_get_tag_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_get_tag_name = { 0, "av_exif_get_tag_name" };
__asm__(".text\n.align 2\n.globl _av_exif_get_tag_name\n_av_exif_get_tag_name:\n\tmflr r0\n\tbcl 20, 31, Lav_exif_get_tag_name$pb\nLav_exif_get_tag_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_exif_get_tag_name-Lav_exif_get_tag_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_exif_get_tag_name-Lav_exif_get_tag_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_exif_get_tag_name() {
	__asm__(".symbol_resolver _av_exif_get_tag_name");
#if defined(__arm64__)
	return __elf_lazy_av_exif_get_tag_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_exif_get_tag_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_ifd_to_dict = { 0, "av_exif_ifd_to_dict" };
extern void __elf_lazy_av_exif_ifd_to_dict(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_exif_ifd_to_dict\n___elf_lazy_av_exif_ifd_to_dict:\n\tadrp x16, ___elf_lazy_symbol_av_exif_ifd_to_dict@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_exif_ifd_to_dict@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_ifd_to_dict = { 0, "av_exif_ifd_to_dict" };
__asm__(".text\n.align 2\n.globl _av_exif_ifd_to_dict\n_av_exif_ifd_to_dict:\n\tmflr r0\n\tbcl 20, 31, Lav_exif_ifd_to_dict$pb\nLav_exif_ifd_to_dict$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_exif_ifd_to_dict-Lav_exif_ifd_to_dict$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_exif_ifd_to_dict-Lav_exif_ifd_to_dict$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_exif_ifd_to_dict() {
	__asm__(".symbol_resolver _av_exif_ifd_to_dict");
#if defined(__arm64__)
	return __elf_lazy_av_exif_ifd_to_dict;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_exif_ifd_to_dict");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_matrix_to_orientation = { 0, "av_exif_matrix_to_orientation" };
extern void __elf_lazy_av_exif_matrix_to_orientation(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_exif_matrix_to_orientation\n___elf_lazy_av_exif_matrix_to_orientation:\n\tadrp x16, ___elf_lazy_symbol_av_exif_matrix_to_orientation@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_exif_matrix_to_orientation@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_matrix_to_orientation = { 0, "av_exif_matrix_to_orientation" };
__asm__(".text\n.align 2\n.globl _av_exif_matrix_to_orientation\n_av_exif_matrix_to_orientation:\n\tmflr r0\n\tbcl 20, 31, Lav_exif_matrix_to_orientation$pb\nLav_exif_matrix_to_orientation$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_exif_matrix_to_orientation-Lav_exif_matrix_to_orientation$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_exif_matrix_to_orientation-Lav_exif_matrix_to_orientation$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_exif_matrix_to_orientation() {
	__asm__(".symbol_resolver _av_exif_matrix_to_orientation");
#if defined(__arm64__)
	return __elf_lazy_av_exif_matrix_to_orientation;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_exif_matrix_to_orientation");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_orientation_to_matrix = { 0, "av_exif_orientation_to_matrix" };
extern void __elf_lazy_av_exif_orientation_to_matrix(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_exif_orientation_to_matrix\n___elf_lazy_av_exif_orientation_to_matrix:\n\tadrp x16, ___elf_lazy_symbol_av_exif_orientation_to_matrix@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_exif_orientation_to_matrix@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_orientation_to_matrix = { 0, "av_exif_orientation_to_matrix" };
__asm__(".text\n.align 2\n.globl _av_exif_orientation_to_matrix\n_av_exif_orientation_to_matrix:\n\tmflr r0\n\tbcl 20, 31, Lav_exif_orientation_to_matrix$pb\nLav_exif_orientation_to_matrix$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_exif_orientation_to_matrix-Lav_exif_orientation_to_matrix$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_exif_orientation_to_matrix-Lav_exif_orientation_to_matrix$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_exif_orientation_to_matrix() {
	__asm__(".symbol_resolver _av_exif_orientation_to_matrix");
#if defined(__arm64__)
	return __elf_lazy_av_exif_orientation_to_matrix;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_exif_orientation_to_matrix");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_parse_buffer = { 0, "av_exif_parse_buffer" };
extern void __elf_lazy_av_exif_parse_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_exif_parse_buffer\n___elf_lazy_av_exif_parse_buffer:\n\tadrp x16, ___elf_lazy_symbol_av_exif_parse_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_exif_parse_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_parse_buffer = { 0, "av_exif_parse_buffer" };
__asm__(".text\n.align 2\n.globl _av_exif_parse_buffer\n_av_exif_parse_buffer:\n\tmflr r0\n\tbcl 20, 31, Lav_exif_parse_buffer$pb\nLav_exif_parse_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_exif_parse_buffer-Lav_exif_parse_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_exif_parse_buffer-Lav_exif_parse_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_exif_parse_buffer() {
	__asm__(".symbol_resolver _av_exif_parse_buffer");
#if defined(__arm64__)
	return __elf_lazy_av_exif_parse_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_exif_parse_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_remove_entry = { 0, "av_exif_remove_entry" };
extern void __elf_lazy_av_exif_remove_entry(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_exif_remove_entry\n___elf_lazy_av_exif_remove_entry:\n\tadrp x16, ___elf_lazy_symbol_av_exif_remove_entry@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_exif_remove_entry@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_remove_entry = { 0, "av_exif_remove_entry" };
__asm__(".text\n.align 2\n.globl _av_exif_remove_entry\n_av_exif_remove_entry:\n\tmflr r0\n\tbcl 20, 31, Lav_exif_remove_entry$pb\nLav_exif_remove_entry$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_exif_remove_entry-Lav_exif_remove_entry$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_exif_remove_entry-Lav_exif_remove_entry$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_exif_remove_entry() {
	__asm__(".symbol_resolver _av_exif_remove_entry");
#if defined(__arm64__)
	return __elf_lazy_av_exif_remove_entry;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_exif_remove_entry");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_set_entry = { 0, "av_exif_set_entry" };
extern void __elf_lazy_av_exif_set_entry(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_exif_set_entry\n___elf_lazy_av_exif_set_entry:\n\tadrp x16, ___elf_lazy_symbol_av_exif_set_entry@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_exif_set_entry@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_set_entry = { 0, "av_exif_set_entry" };
__asm__(".text\n.align 2\n.globl _av_exif_set_entry\n_av_exif_set_entry:\n\tmflr r0\n\tbcl 20, 31, Lav_exif_set_entry$pb\nLav_exif_set_entry$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_exif_set_entry-Lav_exif_set_entry$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_exif_set_entry-Lav_exif_set_entry$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_exif_set_entry() {
	__asm__(".symbol_resolver _av_exif_set_entry");
#if defined(__arm64__)
	return __elf_lazy_av_exif_set_entry;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_exif_set_entry");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_write = { 0, "av_exif_write" };
extern void __elf_lazy_av_exif_write(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_exif_write\n___elf_lazy_av_exif_write:\n\tadrp x16, ___elf_lazy_symbol_av_exif_write@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_exif_write@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_exif_write = { 0, "av_exif_write" };
__asm__(".text\n.align 2\n.globl _av_exif_write\n_av_exif_write:\n\tmflr r0\n\tbcl 20, 31, Lav_exif_write$pb\nLav_exif_write$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_exif_write-Lav_exif_write$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_exif_write-Lav_exif_write$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_exif_write() {
	__asm__(".symbol_resolver _av_exif_write");
#if defined(__arm64__)
	return __elf_lazy_av_exif_write;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_exif_write");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fast_padded_malloc = { 0, "av_fast_padded_malloc" };
extern void __elf_lazy_av_fast_padded_malloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fast_padded_malloc\n___elf_lazy_av_fast_padded_malloc:\n\tadrp x16, ___elf_lazy_symbol_av_fast_padded_malloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fast_padded_malloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fast_padded_malloc = { 0, "av_fast_padded_malloc" };
__asm__(".text\n.align 2\n.globl _av_fast_padded_malloc\n_av_fast_padded_malloc:\n\tmflr r0\n\tbcl 20, 31, Lav_fast_padded_malloc$pb\nLav_fast_padded_malloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fast_padded_malloc-Lav_fast_padded_malloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fast_padded_malloc-Lav_fast_padded_malloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fast_padded_malloc() {
	__asm__(".symbol_resolver _av_fast_padded_malloc");
#if defined(__arm64__)
	return __elf_lazy_av_fast_padded_malloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fast_padded_malloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fast_padded_mallocz = { 0, "av_fast_padded_mallocz" };
extern void __elf_lazy_av_fast_padded_mallocz(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_fast_padded_mallocz\n___elf_lazy_av_fast_padded_mallocz:\n\tadrp x16, ___elf_lazy_symbol_av_fast_padded_mallocz@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_fast_padded_mallocz@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_fast_padded_mallocz = { 0, "av_fast_padded_mallocz" };
__asm__(".text\n.align 2\n.globl _av_fast_padded_mallocz\n_av_fast_padded_mallocz:\n\tmflr r0\n\tbcl 20, 31, Lav_fast_padded_mallocz$pb\nLav_fast_padded_mallocz$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_fast_padded_mallocz-Lav_fast_padded_mallocz$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_fast_padded_mallocz-Lav_fast_padded_mallocz$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_fast_padded_mallocz() {
	__asm__(".symbol_resolver _av_fast_padded_mallocz");
#if defined(__arm64__)
	return __elf_lazy_av_fast_padded_mallocz;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_fast_padded_mallocz");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_audio_frame_duration = { 0, "av_get_audio_frame_duration" };
extern void __elf_lazy_av_get_audio_frame_duration(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_audio_frame_duration\n___elf_lazy_av_get_audio_frame_duration:\n\tadrp x16, ___elf_lazy_symbol_av_get_audio_frame_duration@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_audio_frame_duration@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_audio_frame_duration = { 0, "av_get_audio_frame_duration" };
__asm__(".text\n.align 2\n.globl _av_get_audio_frame_duration\n_av_get_audio_frame_duration:\n\tmflr r0\n\tbcl 20, 31, Lav_get_audio_frame_duration$pb\nLav_get_audio_frame_duration$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_audio_frame_duration-Lav_get_audio_frame_duration$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_audio_frame_duration-Lav_get_audio_frame_duration$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_audio_frame_duration() {
	__asm__(".symbol_resolver _av_get_audio_frame_duration");
#if defined(__arm64__)
	return __elf_lazy_av_get_audio_frame_duration;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_audio_frame_duration");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_audio_frame_duration2 = { 0, "av_get_audio_frame_duration2" };
extern void __elf_lazy_av_get_audio_frame_duration2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_audio_frame_duration2\n___elf_lazy_av_get_audio_frame_duration2:\n\tadrp x16, ___elf_lazy_symbol_av_get_audio_frame_duration2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_audio_frame_duration2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_audio_frame_duration2 = { 0, "av_get_audio_frame_duration2" };
__asm__(".text\n.align 2\n.globl _av_get_audio_frame_duration2\n_av_get_audio_frame_duration2:\n\tmflr r0\n\tbcl 20, 31, Lav_get_audio_frame_duration2$pb\nLav_get_audio_frame_duration2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_audio_frame_duration2-Lav_get_audio_frame_duration2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_audio_frame_duration2-Lav_get_audio_frame_duration2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_audio_frame_duration2() {
	__asm__(".symbol_resolver _av_get_audio_frame_duration2");
#if defined(__arm64__)
	return __elf_lazy_av_get_audio_frame_duration2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_audio_frame_duration2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_bits_per_sample = { 0, "av_get_bits_per_sample" };
extern void __elf_lazy_av_get_bits_per_sample(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_bits_per_sample\n___elf_lazy_av_get_bits_per_sample:\n\tadrp x16, ___elf_lazy_symbol_av_get_bits_per_sample@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_bits_per_sample@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_bits_per_sample = { 0, "av_get_bits_per_sample" };
__asm__(".text\n.align 2\n.globl _av_get_bits_per_sample\n_av_get_bits_per_sample:\n\tmflr r0\n\tbcl 20, 31, Lav_get_bits_per_sample$pb\nLav_get_bits_per_sample$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_bits_per_sample-Lav_get_bits_per_sample$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_bits_per_sample-Lav_get_bits_per_sample$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_bits_per_sample() {
	__asm__(".symbol_resolver _av_get_bits_per_sample");
#if defined(__arm64__)
	return __elf_lazy_av_get_bits_per_sample;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_bits_per_sample");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_exact_bits_per_sample = { 0, "av_get_exact_bits_per_sample" };
extern void __elf_lazy_av_get_exact_bits_per_sample(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_exact_bits_per_sample\n___elf_lazy_av_get_exact_bits_per_sample:\n\tadrp x16, ___elf_lazy_symbol_av_get_exact_bits_per_sample@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_exact_bits_per_sample@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_exact_bits_per_sample = { 0, "av_get_exact_bits_per_sample" };
__asm__(".text\n.align 2\n.globl _av_get_exact_bits_per_sample\n_av_get_exact_bits_per_sample:\n\tmflr r0\n\tbcl 20, 31, Lav_get_exact_bits_per_sample$pb\nLav_get_exact_bits_per_sample$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_exact_bits_per_sample-Lav_get_exact_bits_per_sample$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_exact_bits_per_sample-Lav_get_exact_bits_per_sample$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_exact_bits_per_sample() {
	__asm__(".symbol_resolver _av_get_exact_bits_per_sample");
#if defined(__arm64__)
	return __elf_lazy_av_get_exact_bits_per_sample;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_exact_bits_per_sample");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_pcm_codec = { 0, "av_get_pcm_codec" };
extern void __elf_lazy_av_get_pcm_codec(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_pcm_codec\n___elf_lazy_av_get_pcm_codec:\n\tadrp x16, ___elf_lazy_symbol_av_get_pcm_codec@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_pcm_codec@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_pcm_codec = { 0, "av_get_pcm_codec" };
__asm__(".text\n.align 2\n.globl _av_get_pcm_codec\n_av_get_pcm_codec:\n\tmflr r0\n\tbcl 20, 31, Lav_get_pcm_codec$pb\nLav_get_pcm_codec$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_pcm_codec-Lav_get_pcm_codec$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_pcm_codec-Lav_get_pcm_codec$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_pcm_codec() {
	__asm__(".symbol_resolver _av_get_pcm_codec");
#if defined(__arm64__)
	return __elf_lazy_av_get_pcm_codec;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_pcm_codec");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_profile_name = { 0, "av_get_profile_name" };
extern void __elf_lazy_av_get_profile_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_get_profile_name\n___elf_lazy_av_get_profile_name:\n\tadrp x16, ___elf_lazy_symbol_av_get_profile_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_get_profile_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_get_profile_name = { 0, "av_get_profile_name" };
__asm__(".text\n.align 2\n.globl _av_get_profile_name\n_av_get_profile_name:\n\tmflr r0\n\tbcl 20, 31, Lav_get_profile_name$pb\nLav_get_profile_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_get_profile_name-Lav_get_profile_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_get_profile_name-Lav_get_profile_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_get_profile_name() {
	__asm__(".symbol_resolver _av_get_profile_name");
#if defined(__arm64__)
	return __elf_lazy_av_get_profile_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_get_profile_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_grow_packet = { 0, "av_grow_packet" };
extern void __elf_lazy_av_grow_packet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_grow_packet\n___elf_lazy_av_grow_packet:\n\tadrp x16, ___elf_lazy_symbol_av_grow_packet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_grow_packet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_grow_packet = { 0, "av_grow_packet" };
__asm__(".text\n.align 2\n.globl _av_grow_packet\n_av_grow_packet:\n\tmflr r0\n\tbcl 20, 31, Lav_grow_packet$pb\nLav_grow_packet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_grow_packet-Lav_grow_packet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_grow_packet-Lav_grow_packet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_grow_packet() {
	__asm__(".symbol_resolver _av_grow_packet");
#if defined(__arm64__)
	return __elf_lazy_av_grow_packet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_grow_packet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_init_packet = { 0, "av_init_packet" };
extern void __elf_lazy_av_init_packet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_init_packet\n___elf_lazy_av_init_packet:\n\tadrp x16, ___elf_lazy_symbol_av_init_packet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_init_packet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_init_packet = { 0, "av_init_packet" };
__asm__(".text\n.align 2\n.globl _av_init_packet\n_av_init_packet:\n\tmflr r0\n\tbcl 20, 31, Lav_init_packet$pb\nLav_init_packet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_init_packet-Lav_init_packet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_init_packet-Lav_init_packet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_init_packet() {
	__asm__(".symbol_resolver _av_init_packet");
#if defined(__arm64__)
	return __elf_lazy_av_init_packet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_init_packet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_jni_get_java_vm = { 0, "av_jni_get_java_vm" };
extern void __elf_lazy_av_jni_get_java_vm(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_jni_get_java_vm\n___elf_lazy_av_jni_get_java_vm:\n\tadrp x16, ___elf_lazy_symbol_av_jni_get_java_vm@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_jni_get_java_vm@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_jni_get_java_vm = { 0, "av_jni_get_java_vm" };
__asm__(".text\n.align 2\n.globl _av_jni_get_java_vm\n_av_jni_get_java_vm:\n\tmflr r0\n\tbcl 20, 31, Lav_jni_get_java_vm$pb\nLav_jni_get_java_vm$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_jni_get_java_vm-Lav_jni_get_java_vm$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_jni_get_java_vm-Lav_jni_get_java_vm$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_jni_get_java_vm() {
	__asm__(".symbol_resolver _av_jni_get_java_vm");
#if defined(__arm64__)
	return __elf_lazy_av_jni_get_java_vm;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_jni_get_java_vm");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_jni_set_java_vm = { 0, "av_jni_set_java_vm" };
extern void __elf_lazy_av_jni_set_java_vm(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_jni_set_java_vm\n___elf_lazy_av_jni_set_java_vm:\n\tadrp x16, ___elf_lazy_symbol_av_jni_set_java_vm@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_jni_set_java_vm@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_jni_set_java_vm = { 0, "av_jni_set_java_vm" };
__asm__(".text\n.align 2\n.globl _av_jni_set_java_vm\n_av_jni_set_java_vm:\n\tmflr r0\n\tbcl 20, 31, Lav_jni_set_java_vm$pb\nLav_jni_set_java_vm$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_jni_set_java_vm-Lav_jni_set_java_vm$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_jni_set_java_vm-Lav_jni_set_java_vm$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_jni_set_java_vm() {
	__asm__(".symbol_resolver _av_jni_set_java_vm");
#if defined(__arm64__)
	return __elf_lazy_av_jni_set_java_vm;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_jni_set_java_vm");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mediacodec_alloc_context = { 0, "av_mediacodec_alloc_context" };
extern void __elf_lazy_av_mediacodec_alloc_context(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_mediacodec_alloc_context\n___elf_lazy_av_mediacodec_alloc_context:\n\tadrp x16, ___elf_lazy_symbol_av_mediacodec_alloc_context@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_mediacodec_alloc_context@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mediacodec_alloc_context = { 0, "av_mediacodec_alloc_context" };
__asm__(".text\n.align 2\n.globl _av_mediacodec_alloc_context\n_av_mediacodec_alloc_context:\n\tmflr r0\n\tbcl 20, 31, Lav_mediacodec_alloc_context$pb\nLav_mediacodec_alloc_context$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_mediacodec_alloc_context-Lav_mediacodec_alloc_context$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_mediacodec_alloc_context-Lav_mediacodec_alloc_context$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_mediacodec_alloc_context() {
	__asm__(".symbol_resolver _av_mediacodec_alloc_context");
#if defined(__arm64__)
	return __elf_lazy_av_mediacodec_alloc_context;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_mediacodec_alloc_context");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mediacodec_default_free = { 0, "av_mediacodec_default_free" };
extern void __elf_lazy_av_mediacodec_default_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_mediacodec_default_free\n___elf_lazy_av_mediacodec_default_free:\n\tadrp x16, ___elf_lazy_symbol_av_mediacodec_default_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_mediacodec_default_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mediacodec_default_free = { 0, "av_mediacodec_default_free" };
__asm__(".text\n.align 2\n.globl _av_mediacodec_default_free\n_av_mediacodec_default_free:\n\tmflr r0\n\tbcl 20, 31, Lav_mediacodec_default_free$pb\nLav_mediacodec_default_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_mediacodec_default_free-Lav_mediacodec_default_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_mediacodec_default_free-Lav_mediacodec_default_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_mediacodec_default_free() {
	__asm__(".symbol_resolver _av_mediacodec_default_free");
#if defined(__arm64__)
	return __elf_lazy_av_mediacodec_default_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_mediacodec_default_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mediacodec_default_init = { 0, "av_mediacodec_default_init" };
extern void __elf_lazy_av_mediacodec_default_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_mediacodec_default_init\n___elf_lazy_av_mediacodec_default_init:\n\tadrp x16, ___elf_lazy_symbol_av_mediacodec_default_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_mediacodec_default_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mediacodec_default_init = { 0, "av_mediacodec_default_init" };
__asm__(".text\n.align 2\n.globl _av_mediacodec_default_init\n_av_mediacodec_default_init:\n\tmflr r0\n\tbcl 20, 31, Lav_mediacodec_default_init$pb\nLav_mediacodec_default_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_mediacodec_default_init-Lav_mediacodec_default_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_mediacodec_default_init-Lav_mediacodec_default_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_mediacodec_default_init() {
	__asm__(".symbol_resolver _av_mediacodec_default_init");
#if defined(__arm64__)
	return __elf_lazy_av_mediacodec_default_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_mediacodec_default_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mediacodec_release_buffer = { 0, "av_mediacodec_release_buffer" };
extern void __elf_lazy_av_mediacodec_release_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_mediacodec_release_buffer\n___elf_lazy_av_mediacodec_release_buffer:\n\tadrp x16, ___elf_lazy_symbol_av_mediacodec_release_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_mediacodec_release_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mediacodec_release_buffer = { 0, "av_mediacodec_release_buffer" };
__asm__(".text\n.align 2\n.globl _av_mediacodec_release_buffer\n_av_mediacodec_release_buffer:\n\tmflr r0\n\tbcl 20, 31, Lav_mediacodec_release_buffer$pb\nLav_mediacodec_release_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_mediacodec_release_buffer-Lav_mediacodec_release_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_mediacodec_release_buffer-Lav_mediacodec_release_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_mediacodec_release_buffer() {
	__asm__(".symbol_resolver _av_mediacodec_release_buffer");
#if defined(__arm64__)
	return __elf_lazy_av_mediacodec_release_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_mediacodec_release_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mediacodec_render_buffer_at_time = { 0, "av_mediacodec_render_buffer_at_time" };
extern void __elf_lazy_av_mediacodec_render_buffer_at_time(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_mediacodec_render_buffer_at_time\n___elf_lazy_av_mediacodec_render_buffer_at_time:\n\tadrp x16, ___elf_lazy_symbol_av_mediacodec_render_buffer_at_time@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_mediacodec_render_buffer_at_time@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_mediacodec_render_buffer_at_time = { 0, "av_mediacodec_render_buffer_at_time" };
__asm__(".text\n.align 2\n.globl _av_mediacodec_render_buffer_at_time\n_av_mediacodec_render_buffer_at_time:\n\tmflr r0\n\tbcl 20, 31, Lav_mediacodec_render_buffer_at_time$pb\nLav_mediacodec_render_buffer_at_time$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_mediacodec_render_buffer_at_time-Lav_mediacodec_render_buffer_at_time$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_mediacodec_render_buffer_at_time-Lav_mediacodec_render_buffer_at_time$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_mediacodec_render_buffer_at_time() {
	__asm__(".symbol_resolver _av_mediacodec_render_buffer_at_time");
#if defined(__arm64__)
	return __elf_lazy_av_mediacodec_render_buffer_at_time;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_mediacodec_render_buffer_at_time");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_new_packet = { 0, "av_new_packet" };
extern void __elf_lazy_av_new_packet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_new_packet\n___elf_lazy_av_new_packet:\n\tadrp x16, ___elf_lazy_symbol_av_new_packet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_new_packet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_new_packet = { 0, "av_new_packet" };
__asm__(".text\n.align 2\n.globl _av_new_packet\n_av_new_packet:\n\tmflr r0\n\tbcl 20, 31, Lav_new_packet$pb\nLav_new_packet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_new_packet-Lav_new_packet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_new_packet-Lav_new_packet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_new_packet() {
	__asm__(".symbol_resolver _av_new_packet");
#if defined(__arm64__)
	return __elf_lazy_av_new_packet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_new_packet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_add_side_data = { 0, "av_packet_add_side_data" };
extern void __elf_lazy_av_packet_add_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_add_side_data\n___elf_lazy_av_packet_add_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_packet_add_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_add_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_add_side_data = { 0, "av_packet_add_side_data" };
__asm__(".text\n.align 2\n.globl _av_packet_add_side_data\n_av_packet_add_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_add_side_data$pb\nLav_packet_add_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_add_side_data-Lav_packet_add_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_add_side_data-Lav_packet_add_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_add_side_data() {
	__asm__(".symbol_resolver _av_packet_add_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_packet_add_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_add_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_alloc = { 0, "av_packet_alloc" };
extern void __elf_lazy_av_packet_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_alloc\n___elf_lazy_av_packet_alloc:\n\tadrp x16, ___elf_lazy_symbol_av_packet_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_alloc = { 0, "av_packet_alloc" };
__asm__(".text\n.align 2\n.globl _av_packet_alloc\n_av_packet_alloc:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_alloc$pb\nLav_packet_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_alloc-Lav_packet_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_alloc-Lav_packet_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_alloc() {
	__asm__(".symbol_resolver _av_packet_alloc");
#if defined(__arm64__)
	return __elf_lazy_av_packet_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_clone = { 0, "av_packet_clone" };
extern void __elf_lazy_av_packet_clone(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_clone\n___elf_lazy_av_packet_clone:\n\tadrp x16, ___elf_lazy_symbol_av_packet_clone@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_clone@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_clone = { 0, "av_packet_clone" };
__asm__(".text\n.align 2\n.globl _av_packet_clone\n_av_packet_clone:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_clone$pb\nLav_packet_clone$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_clone-Lav_packet_clone$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_clone-Lav_packet_clone$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_clone() {
	__asm__(".symbol_resolver _av_packet_clone");
#if defined(__arm64__)
	return __elf_lazy_av_packet_clone;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_clone");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_copy_props = { 0, "av_packet_copy_props" };
extern void __elf_lazy_av_packet_copy_props(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_copy_props\n___elf_lazy_av_packet_copy_props:\n\tadrp x16, ___elf_lazy_symbol_av_packet_copy_props@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_copy_props@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_copy_props = { 0, "av_packet_copy_props" };
__asm__(".text\n.align 2\n.globl _av_packet_copy_props\n_av_packet_copy_props:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_copy_props$pb\nLav_packet_copy_props$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_copy_props-Lav_packet_copy_props$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_copy_props-Lav_packet_copy_props$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_copy_props() {
	__asm__(".symbol_resolver _av_packet_copy_props");
#if defined(__arm64__)
	return __elf_lazy_av_packet_copy_props;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_copy_props");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_free = { 0, "av_packet_free" };
extern void __elf_lazy_av_packet_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_free\n___elf_lazy_av_packet_free:\n\tadrp x16, ___elf_lazy_symbol_av_packet_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_free = { 0, "av_packet_free" };
__asm__(".text\n.align 2\n.globl _av_packet_free\n_av_packet_free:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_free$pb\nLav_packet_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_free-Lav_packet_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_free-Lav_packet_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_free() {
	__asm__(".symbol_resolver _av_packet_free");
#if defined(__arm64__)
	return __elf_lazy_av_packet_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_free_side_data = { 0, "av_packet_free_side_data" };
extern void __elf_lazy_av_packet_free_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_free_side_data\n___elf_lazy_av_packet_free_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_packet_free_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_free_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_free_side_data = { 0, "av_packet_free_side_data" };
__asm__(".text\n.align 2\n.globl _av_packet_free_side_data\n_av_packet_free_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_free_side_data$pb\nLav_packet_free_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_free_side_data-Lav_packet_free_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_free_side_data-Lav_packet_free_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_free_side_data() {
	__asm__(".symbol_resolver _av_packet_free_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_packet_free_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_free_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_from_data = { 0, "av_packet_from_data" };
extern void __elf_lazy_av_packet_from_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_from_data\n___elf_lazy_av_packet_from_data:\n\tadrp x16, ___elf_lazy_symbol_av_packet_from_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_from_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_from_data = { 0, "av_packet_from_data" };
__asm__(".text\n.align 2\n.globl _av_packet_from_data\n_av_packet_from_data:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_from_data$pb\nLav_packet_from_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_from_data-Lav_packet_from_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_from_data-Lav_packet_from_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_from_data() {
	__asm__(".symbol_resolver _av_packet_from_data");
#if defined(__arm64__)
	return __elf_lazy_av_packet_from_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_from_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_get_side_data = { 0, "av_packet_get_side_data" };
extern void __elf_lazy_av_packet_get_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_get_side_data\n___elf_lazy_av_packet_get_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_packet_get_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_get_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_get_side_data = { 0, "av_packet_get_side_data" };
__asm__(".text\n.align 2\n.globl _av_packet_get_side_data\n_av_packet_get_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_get_side_data$pb\nLav_packet_get_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_get_side_data-Lav_packet_get_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_get_side_data-Lav_packet_get_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_get_side_data() {
	__asm__(".symbol_resolver _av_packet_get_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_packet_get_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_get_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_make_refcounted = { 0, "av_packet_make_refcounted" };
extern void __elf_lazy_av_packet_make_refcounted(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_make_refcounted\n___elf_lazy_av_packet_make_refcounted:\n\tadrp x16, ___elf_lazy_symbol_av_packet_make_refcounted@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_make_refcounted@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_make_refcounted = { 0, "av_packet_make_refcounted" };
__asm__(".text\n.align 2\n.globl _av_packet_make_refcounted\n_av_packet_make_refcounted:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_make_refcounted$pb\nLav_packet_make_refcounted$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_make_refcounted-Lav_packet_make_refcounted$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_make_refcounted-Lav_packet_make_refcounted$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_make_refcounted() {
	__asm__(".symbol_resolver _av_packet_make_refcounted");
#if defined(__arm64__)
	return __elf_lazy_av_packet_make_refcounted;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_make_refcounted");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_make_writable = { 0, "av_packet_make_writable" };
extern void __elf_lazy_av_packet_make_writable(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_make_writable\n___elf_lazy_av_packet_make_writable:\n\tadrp x16, ___elf_lazy_symbol_av_packet_make_writable@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_make_writable@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_make_writable = { 0, "av_packet_make_writable" };
__asm__(".text\n.align 2\n.globl _av_packet_make_writable\n_av_packet_make_writable:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_make_writable$pb\nLav_packet_make_writable$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_make_writable-Lav_packet_make_writable$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_make_writable-Lav_packet_make_writable$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_make_writable() {
	__asm__(".symbol_resolver _av_packet_make_writable");
#if defined(__arm64__)
	return __elf_lazy_av_packet_make_writable;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_make_writable");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_move_ref = { 0, "av_packet_move_ref" };
extern void __elf_lazy_av_packet_move_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_move_ref\n___elf_lazy_av_packet_move_ref:\n\tadrp x16, ___elf_lazy_symbol_av_packet_move_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_move_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_move_ref = { 0, "av_packet_move_ref" };
__asm__(".text\n.align 2\n.globl _av_packet_move_ref\n_av_packet_move_ref:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_move_ref$pb\nLav_packet_move_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_move_ref-Lav_packet_move_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_move_ref-Lav_packet_move_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_move_ref() {
	__asm__(".symbol_resolver _av_packet_move_ref");
#if defined(__arm64__)
	return __elf_lazy_av_packet_move_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_move_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_new_side_data = { 0, "av_packet_new_side_data" };
extern void __elf_lazy_av_packet_new_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_new_side_data\n___elf_lazy_av_packet_new_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_packet_new_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_new_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_new_side_data = { 0, "av_packet_new_side_data" };
__asm__(".text\n.align 2\n.globl _av_packet_new_side_data\n_av_packet_new_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_new_side_data$pb\nLav_packet_new_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_new_side_data-Lav_packet_new_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_new_side_data-Lav_packet_new_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_new_side_data() {
	__asm__(".symbol_resolver _av_packet_new_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_packet_new_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_new_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_pack_dictionary = { 0, "av_packet_pack_dictionary" };
extern void __elf_lazy_av_packet_pack_dictionary(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_pack_dictionary\n___elf_lazy_av_packet_pack_dictionary:\n\tadrp x16, ___elf_lazy_symbol_av_packet_pack_dictionary@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_pack_dictionary@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_pack_dictionary = { 0, "av_packet_pack_dictionary" };
__asm__(".text\n.align 2\n.globl _av_packet_pack_dictionary\n_av_packet_pack_dictionary:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_pack_dictionary$pb\nLav_packet_pack_dictionary$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_pack_dictionary-Lav_packet_pack_dictionary$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_pack_dictionary-Lav_packet_pack_dictionary$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_pack_dictionary() {
	__asm__(".symbol_resolver _av_packet_pack_dictionary");
#if defined(__arm64__)
	return __elf_lazy_av_packet_pack_dictionary;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_pack_dictionary");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_ref = { 0, "av_packet_ref" };
extern void __elf_lazy_av_packet_ref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_ref\n___elf_lazy_av_packet_ref:\n\tadrp x16, ___elf_lazy_symbol_av_packet_ref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_ref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_ref = { 0, "av_packet_ref" };
__asm__(".text\n.align 2\n.globl _av_packet_ref\n_av_packet_ref:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_ref$pb\nLav_packet_ref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_ref-Lav_packet_ref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_ref-Lav_packet_ref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_ref() {
	__asm__(".symbol_resolver _av_packet_ref");
#if defined(__arm64__)
	return __elf_lazy_av_packet_ref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_ref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_rescale_ts = { 0, "av_packet_rescale_ts" };
extern void __elf_lazy_av_packet_rescale_ts(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_rescale_ts\n___elf_lazy_av_packet_rescale_ts:\n\tadrp x16, ___elf_lazy_symbol_av_packet_rescale_ts@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_rescale_ts@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_rescale_ts = { 0, "av_packet_rescale_ts" };
__asm__(".text\n.align 2\n.globl _av_packet_rescale_ts\n_av_packet_rescale_ts:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_rescale_ts$pb\nLav_packet_rescale_ts$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_rescale_ts-Lav_packet_rescale_ts$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_rescale_ts-Lav_packet_rescale_ts$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_rescale_ts() {
	__asm__(".symbol_resolver _av_packet_rescale_ts");
#if defined(__arm64__)
	return __elf_lazy_av_packet_rescale_ts;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_rescale_ts");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_shrink_side_data = { 0, "av_packet_shrink_side_data" };
extern void __elf_lazy_av_packet_shrink_side_data(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_shrink_side_data\n___elf_lazy_av_packet_shrink_side_data:\n\tadrp x16, ___elf_lazy_symbol_av_packet_shrink_side_data@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_shrink_side_data@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_shrink_side_data = { 0, "av_packet_shrink_side_data" };
__asm__(".text\n.align 2\n.globl _av_packet_shrink_side_data\n_av_packet_shrink_side_data:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_shrink_side_data$pb\nLav_packet_shrink_side_data$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_shrink_side_data-Lav_packet_shrink_side_data$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_shrink_side_data-Lav_packet_shrink_side_data$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_shrink_side_data() {
	__asm__(".symbol_resolver _av_packet_shrink_side_data");
#if defined(__arm64__)
	return __elf_lazy_av_packet_shrink_side_data;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_shrink_side_data");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_add = { 0, "av_packet_side_data_add" };
extern void __elf_lazy_av_packet_side_data_add(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_side_data_add\n___elf_lazy_av_packet_side_data_add:\n\tadrp x16, ___elf_lazy_symbol_av_packet_side_data_add@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_side_data_add@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_add = { 0, "av_packet_side_data_add" };
__asm__(".text\n.align 2\n.globl _av_packet_side_data_add\n_av_packet_side_data_add:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_side_data_add$pb\nLav_packet_side_data_add$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_side_data_add-Lav_packet_side_data_add$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_side_data_add-Lav_packet_side_data_add$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_side_data_add() {
	__asm__(".symbol_resolver _av_packet_side_data_add");
#if defined(__arm64__)
	return __elf_lazy_av_packet_side_data_add;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_side_data_add");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_free = { 0, "av_packet_side_data_free" };
extern void __elf_lazy_av_packet_side_data_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_side_data_free\n___elf_lazy_av_packet_side_data_free:\n\tadrp x16, ___elf_lazy_symbol_av_packet_side_data_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_side_data_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_free = { 0, "av_packet_side_data_free" };
__asm__(".text\n.align 2\n.globl _av_packet_side_data_free\n_av_packet_side_data_free:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_side_data_free$pb\nLav_packet_side_data_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_side_data_free-Lav_packet_side_data_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_side_data_free-Lav_packet_side_data_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_side_data_free() {
	__asm__(".symbol_resolver _av_packet_side_data_free");
#if defined(__arm64__)
	return __elf_lazy_av_packet_side_data_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_side_data_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_from_frame = { 0, "av_packet_side_data_from_frame" };
extern void __elf_lazy_av_packet_side_data_from_frame(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_side_data_from_frame\n___elf_lazy_av_packet_side_data_from_frame:\n\tadrp x16, ___elf_lazy_symbol_av_packet_side_data_from_frame@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_side_data_from_frame@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_from_frame = { 0, "av_packet_side_data_from_frame" };
__asm__(".text\n.align 2\n.globl _av_packet_side_data_from_frame\n_av_packet_side_data_from_frame:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_side_data_from_frame$pb\nLav_packet_side_data_from_frame$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_side_data_from_frame-Lav_packet_side_data_from_frame$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_side_data_from_frame-Lav_packet_side_data_from_frame$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_side_data_from_frame() {
	__asm__(".symbol_resolver _av_packet_side_data_from_frame");
#if defined(__arm64__)
	return __elf_lazy_av_packet_side_data_from_frame;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_side_data_from_frame");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_get = { 0, "av_packet_side_data_get" };
extern void __elf_lazy_av_packet_side_data_get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_side_data_get\n___elf_lazy_av_packet_side_data_get:\n\tadrp x16, ___elf_lazy_symbol_av_packet_side_data_get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_side_data_get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_get = { 0, "av_packet_side_data_get" };
__asm__(".text\n.align 2\n.globl _av_packet_side_data_get\n_av_packet_side_data_get:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_side_data_get$pb\nLav_packet_side_data_get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_side_data_get-Lav_packet_side_data_get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_side_data_get-Lav_packet_side_data_get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_side_data_get() {
	__asm__(".symbol_resolver _av_packet_side_data_get");
#if defined(__arm64__)
	return __elf_lazy_av_packet_side_data_get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_side_data_get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_name = { 0, "av_packet_side_data_name" };
extern void __elf_lazy_av_packet_side_data_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_side_data_name\n___elf_lazy_av_packet_side_data_name:\n\tadrp x16, ___elf_lazy_symbol_av_packet_side_data_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_side_data_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_name = { 0, "av_packet_side_data_name" };
__asm__(".text\n.align 2\n.globl _av_packet_side_data_name\n_av_packet_side_data_name:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_side_data_name$pb\nLav_packet_side_data_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_side_data_name-Lav_packet_side_data_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_side_data_name-Lav_packet_side_data_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_side_data_name() {
	__asm__(".symbol_resolver _av_packet_side_data_name");
#if defined(__arm64__)
	return __elf_lazy_av_packet_side_data_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_side_data_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_new = { 0, "av_packet_side_data_new" };
extern void __elf_lazy_av_packet_side_data_new(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_side_data_new\n___elf_lazy_av_packet_side_data_new:\n\tadrp x16, ___elf_lazy_symbol_av_packet_side_data_new@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_side_data_new@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_new = { 0, "av_packet_side_data_new" };
__asm__(".text\n.align 2\n.globl _av_packet_side_data_new\n_av_packet_side_data_new:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_side_data_new$pb\nLav_packet_side_data_new$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_side_data_new-Lav_packet_side_data_new$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_side_data_new-Lav_packet_side_data_new$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_side_data_new() {
	__asm__(".symbol_resolver _av_packet_side_data_new");
#if defined(__arm64__)
	return __elf_lazy_av_packet_side_data_new;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_side_data_new");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_remove = { 0, "av_packet_side_data_remove" };
extern void __elf_lazy_av_packet_side_data_remove(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_side_data_remove\n___elf_lazy_av_packet_side_data_remove:\n\tadrp x16, ___elf_lazy_symbol_av_packet_side_data_remove@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_side_data_remove@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_remove = { 0, "av_packet_side_data_remove" };
__asm__(".text\n.align 2\n.globl _av_packet_side_data_remove\n_av_packet_side_data_remove:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_side_data_remove$pb\nLav_packet_side_data_remove$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_side_data_remove-Lav_packet_side_data_remove$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_side_data_remove-Lav_packet_side_data_remove$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_side_data_remove() {
	__asm__(".symbol_resolver _av_packet_side_data_remove");
#if defined(__arm64__)
	return __elf_lazy_av_packet_side_data_remove;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_side_data_remove");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_to_frame = { 0, "av_packet_side_data_to_frame" };
extern void __elf_lazy_av_packet_side_data_to_frame(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_side_data_to_frame\n___elf_lazy_av_packet_side_data_to_frame:\n\tadrp x16, ___elf_lazy_symbol_av_packet_side_data_to_frame@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_side_data_to_frame@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_side_data_to_frame = { 0, "av_packet_side_data_to_frame" };
__asm__(".text\n.align 2\n.globl _av_packet_side_data_to_frame\n_av_packet_side_data_to_frame:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_side_data_to_frame$pb\nLav_packet_side_data_to_frame$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_side_data_to_frame-Lav_packet_side_data_to_frame$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_side_data_to_frame-Lav_packet_side_data_to_frame$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_side_data_to_frame() {
	__asm__(".symbol_resolver _av_packet_side_data_to_frame");
#if defined(__arm64__)
	return __elf_lazy_av_packet_side_data_to_frame;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_side_data_to_frame");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_unpack_dictionary = { 0, "av_packet_unpack_dictionary" };
extern void __elf_lazy_av_packet_unpack_dictionary(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_unpack_dictionary\n___elf_lazy_av_packet_unpack_dictionary:\n\tadrp x16, ___elf_lazy_symbol_av_packet_unpack_dictionary@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_unpack_dictionary@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_unpack_dictionary = { 0, "av_packet_unpack_dictionary" };
__asm__(".text\n.align 2\n.globl _av_packet_unpack_dictionary\n_av_packet_unpack_dictionary:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_unpack_dictionary$pb\nLav_packet_unpack_dictionary$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_unpack_dictionary-Lav_packet_unpack_dictionary$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_unpack_dictionary-Lav_packet_unpack_dictionary$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_unpack_dictionary() {
	__asm__(".symbol_resolver _av_packet_unpack_dictionary");
#if defined(__arm64__)
	return __elf_lazy_av_packet_unpack_dictionary;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_unpack_dictionary");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_unref = { 0, "av_packet_unref" };
extern void __elf_lazy_av_packet_unref(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_packet_unref\n___elf_lazy_av_packet_unref:\n\tadrp x16, ___elf_lazy_symbol_av_packet_unref@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_packet_unref@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_packet_unref = { 0, "av_packet_unref" };
__asm__(".text\n.align 2\n.globl _av_packet_unref\n_av_packet_unref:\n\tmflr r0\n\tbcl 20, 31, Lav_packet_unref$pb\nLav_packet_unref$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_packet_unref-Lav_packet_unref$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_packet_unref-Lav_packet_unref$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_packet_unref() {
	__asm__(".symbol_resolver _av_packet_unref");
#if defined(__arm64__)
	return __elf_lazy_av_packet_unref;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_packet_unref");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parser_close = { 0, "av_parser_close" };
extern void __elf_lazy_av_parser_close(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_parser_close\n___elf_lazy_av_parser_close:\n\tadrp x16, ___elf_lazy_symbol_av_parser_close@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_parser_close@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parser_close = { 0, "av_parser_close" };
__asm__(".text\n.align 2\n.globl _av_parser_close\n_av_parser_close:\n\tmflr r0\n\tbcl 20, 31, Lav_parser_close$pb\nLav_parser_close$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_parser_close-Lav_parser_close$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_parser_close-Lav_parser_close$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_parser_close() {
	__asm__(".symbol_resolver _av_parser_close");
#if defined(__arm64__)
	return __elf_lazy_av_parser_close;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_parser_close");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parser_init = { 0, "av_parser_init" };
extern void __elf_lazy_av_parser_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_parser_init\n___elf_lazy_av_parser_init:\n\tadrp x16, ___elf_lazy_symbol_av_parser_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_parser_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parser_init = { 0, "av_parser_init" };
__asm__(".text\n.align 2\n.globl _av_parser_init\n_av_parser_init:\n\tmflr r0\n\tbcl 20, 31, Lav_parser_init$pb\nLav_parser_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_parser_init-Lav_parser_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_parser_init-Lav_parser_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_parser_init() {
	__asm__(".symbol_resolver _av_parser_init");
#if defined(__arm64__)
	return __elf_lazy_av_parser_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_parser_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parser_iterate = { 0, "av_parser_iterate" };
extern void __elf_lazy_av_parser_iterate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_parser_iterate\n___elf_lazy_av_parser_iterate:\n\tadrp x16, ___elf_lazy_symbol_av_parser_iterate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_parser_iterate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parser_iterate = { 0, "av_parser_iterate" };
__asm__(".text\n.align 2\n.globl _av_parser_iterate\n_av_parser_iterate:\n\tmflr r0\n\tbcl 20, 31, Lav_parser_iterate$pb\nLav_parser_iterate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_parser_iterate-Lav_parser_iterate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_parser_iterate-Lav_parser_iterate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_parser_iterate() {
	__asm__(".symbol_resolver _av_parser_iterate");
#if defined(__arm64__)
	return __elf_lazy_av_parser_iterate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_parser_iterate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parser_parse2 = { 0, "av_parser_parse2" };
extern void __elf_lazy_av_parser_parse2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_parser_parse2\n___elf_lazy_av_parser_parse2:\n\tadrp x16, ___elf_lazy_symbol_av_parser_parse2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_parser_parse2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_parser_parse2 = { 0, "av_parser_parse2" };
__asm__(".text\n.align 2\n.globl _av_parser_parse2\n_av_parser_parse2:\n\tmflr r0\n\tbcl 20, 31, Lav_parser_parse2$pb\nLav_parser_parse2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_parser_parse2-Lav_parser_parse2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_parser_parse2-Lav_parser_parse2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_parser_parse2() {
	__asm__(".symbol_resolver _av_parser_parse2");
#if defined(__arm64__)
	return __elf_lazy_av_parser_parse2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_parser_parse2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_qsv_alloc_context = { 0, "av_qsv_alloc_context" };
extern void __elf_lazy_av_qsv_alloc_context(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_qsv_alloc_context\n___elf_lazy_av_qsv_alloc_context:\n\tadrp x16, ___elf_lazy_symbol_av_qsv_alloc_context@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_qsv_alloc_context@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_qsv_alloc_context = { 0, "av_qsv_alloc_context" };
__asm__(".text\n.align 2\n.globl _av_qsv_alloc_context\n_av_qsv_alloc_context:\n\tmflr r0\n\tbcl 20, 31, Lav_qsv_alloc_context$pb\nLav_qsv_alloc_context$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_qsv_alloc_context-Lav_qsv_alloc_context$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_qsv_alloc_context-Lav_qsv_alloc_context$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_qsv_alloc_context() {
	__asm__(".symbol_resolver _av_qsv_alloc_context");
#if defined(__arm64__)
	return __elf_lazy_av_qsv_alloc_context;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_qsv_alloc_context");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_shrink_packet = { 0, "av_shrink_packet" };
extern void __elf_lazy_av_shrink_packet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_shrink_packet\n___elf_lazy_av_shrink_packet:\n\tadrp x16, ___elf_lazy_symbol_av_shrink_packet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_shrink_packet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_shrink_packet = { 0, "av_shrink_packet" };
__asm__(".text\n.align 2\n.globl _av_shrink_packet\n_av_shrink_packet:\n\tmflr r0\n\tbcl 20, 31, Lav_shrink_packet$pb\nLav_shrink_packet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_shrink_packet-Lav_shrink_packet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_shrink_packet-Lav_shrink_packet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_shrink_packet() {
	__asm__(".symbol_resolver _av_shrink_packet");
#if defined(__arm64__)
	return __elf_lazy_av_shrink_packet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_shrink_packet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_291m_anc_8bit_decode = { 0, "av_smpte_291m_anc_8bit_decode" };
extern void __elf_lazy_av_smpte_291m_anc_8bit_decode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_smpte_291m_anc_8bit_decode\n___elf_lazy_av_smpte_291m_anc_8bit_decode:\n\tadrp x16, ___elf_lazy_symbol_av_smpte_291m_anc_8bit_decode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_smpte_291m_anc_8bit_decode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_291m_anc_8bit_decode = { 0, "av_smpte_291m_anc_8bit_decode" };
__asm__(".text\n.align 2\n.globl _av_smpte_291m_anc_8bit_decode\n_av_smpte_291m_anc_8bit_decode:\n\tmflr r0\n\tbcl 20, 31, Lav_smpte_291m_anc_8bit_decode$pb\nLav_smpte_291m_anc_8bit_decode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_smpte_291m_anc_8bit_decode-Lav_smpte_291m_anc_8bit_decode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_smpte_291m_anc_8bit_decode-Lav_smpte_291m_anc_8bit_decode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_smpte_291m_anc_8bit_decode() {
	__asm__(".symbol_resolver _av_smpte_291m_anc_8bit_decode");
#if defined(__arm64__)
	return __elf_lazy_av_smpte_291m_anc_8bit_decode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_smpte_291m_anc_8bit_decode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_291m_anc_8bit_encode = { 0, "av_smpte_291m_anc_8bit_encode" };
extern void __elf_lazy_av_smpte_291m_anc_8bit_encode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_smpte_291m_anc_8bit_encode\n___elf_lazy_av_smpte_291m_anc_8bit_encode:\n\tadrp x16, ___elf_lazy_symbol_av_smpte_291m_anc_8bit_encode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_smpte_291m_anc_8bit_encode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_291m_anc_8bit_encode = { 0, "av_smpte_291m_anc_8bit_encode" };
__asm__(".text\n.align 2\n.globl _av_smpte_291m_anc_8bit_encode\n_av_smpte_291m_anc_8bit_encode:\n\tmflr r0\n\tbcl 20, 31, Lav_smpte_291m_anc_8bit_encode$pb\nLav_smpte_291m_anc_8bit_encode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_smpte_291m_anc_8bit_encode-Lav_smpte_291m_anc_8bit_encode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_smpte_291m_anc_8bit_encode-Lav_smpte_291m_anc_8bit_encode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_smpte_291m_anc_8bit_encode() {
	__asm__(".symbol_resolver _av_smpte_291m_anc_8bit_encode");
#if defined(__arm64__)
	return __elf_lazy_av_smpte_291m_anc_8bit_encode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_smpte_291m_anc_8bit_encode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_291m_anc_8bit_extract_cta_708 = { 0, "av_smpte_291m_anc_8bit_extract_cta_708" };
extern void __elf_lazy_av_smpte_291m_anc_8bit_extract_cta_708(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_smpte_291m_anc_8bit_extract_cta_708\n___elf_lazy_av_smpte_291m_anc_8bit_extract_cta_708:\n\tadrp x16, ___elf_lazy_symbol_av_smpte_291m_anc_8bit_extract_cta_708@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_smpte_291m_anc_8bit_extract_cta_708@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_291m_anc_8bit_extract_cta_708 = { 0, "av_smpte_291m_anc_8bit_extract_cta_708" };
__asm__(".text\n.align 2\n.globl _av_smpte_291m_anc_8bit_extract_cta_708\n_av_smpte_291m_anc_8bit_extract_cta_708:\n\tmflr r0\n\tbcl 20, 31, Lav_smpte_291m_anc_8bit_extract_cta_708$pb\nLav_smpte_291m_anc_8bit_extract_cta_708$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_smpte_291m_anc_8bit_extract_cta_708-Lav_smpte_291m_anc_8bit_extract_cta_708$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_smpte_291m_anc_8bit_extract_cta_708-Lav_smpte_291m_anc_8bit_extract_cta_708$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_smpte_291m_anc_8bit_extract_cta_708() {
	__asm__(".symbol_resolver _av_smpte_291m_anc_8bit_extract_cta_708");
#if defined(__arm64__)
	return __elf_lazy_av_smpte_291m_anc_8bit_extract_cta_708;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_smpte_291m_anc_8bit_extract_cta_708");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_291m_anc_8bit_fill_checksum = { 0, "av_smpte_291m_anc_8bit_fill_checksum" };
extern void __elf_lazy_av_smpte_291m_anc_8bit_fill_checksum(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_smpte_291m_anc_8bit_fill_checksum\n___elf_lazy_av_smpte_291m_anc_8bit_fill_checksum:\n\tadrp x16, ___elf_lazy_symbol_av_smpte_291m_anc_8bit_fill_checksum@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_smpte_291m_anc_8bit_fill_checksum@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_291m_anc_8bit_fill_checksum = { 0, "av_smpte_291m_anc_8bit_fill_checksum" };
__asm__(".text\n.align 2\n.globl _av_smpte_291m_anc_8bit_fill_checksum\n_av_smpte_291m_anc_8bit_fill_checksum:\n\tmflr r0\n\tbcl 20, 31, Lav_smpte_291m_anc_8bit_fill_checksum$pb\nLav_smpte_291m_anc_8bit_fill_checksum$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_smpte_291m_anc_8bit_fill_checksum-Lav_smpte_291m_anc_8bit_fill_checksum$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_smpte_291m_anc_8bit_fill_checksum-Lav_smpte_291m_anc_8bit_fill_checksum$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_smpte_291m_anc_8bit_fill_checksum() {
	__asm__(".symbol_resolver _av_smpte_291m_anc_8bit_fill_checksum");
#if defined(__arm64__)
	return __elf_lazy_av_smpte_291m_anc_8bit_fill_checksum;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_smpte_291m_anc_8bit_fill_checksum");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_291m_anc_8bit_get_sample_count = { 0, "av_smpte_291m_anc_8bit_get_sample_count" };
extern void __elf_lazy_av_smpte_291m_anc_8bit_get_sample_count(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_smpte_291m_anc_8bit_get_sample_count\n___elf_lazy_av_smpte_291m_anc_8bit_get_sample_count:\n\tadrp x16, ___elf_lazy_symbol_av_smpte_291m_anc_8bit_get_sample_count@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_smpte_291m_anc_8bit_get_sample_count@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_291m_anc_8bit_get_sample_count = { 0, "av_smpte_291m_anc_8bit_get_sample_count" };
__asm__(".text\n.align 2\n.globl _av_smpte_291m_anc_8bit_get_sample_count\n_av_smpte_291m_anc_8bit_get_sample_count:\n\tmflr r0\n\tbcl 20, 31, Lav_smpte_291m_anc_8bit_get_sample_count$pb\nLav_smpte_291m_anc_8bit_get_sample_count$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_smpte_291m_anc_8bit_get_sample_count-Lav_smpte_291m_anc_8bit_get_sample_count$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_smpte_291m_anc_8bit_get_sample_count-Lav_smpte_291m_anc_8bit_get_sample_count$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_smpte_291m_anc_8bit_get_sample_count() {
	__asm__(".symbol_resolver _av_smpte_291m_anc_8bit_get_sample_count");
#if defined(__arm64__)
	return __elf_lazy_av_smpte_291m_anc_8bit_get_sample_count;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_smpte_291m_anc_8bit_get_sample_count");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_436m_anc_append = { 0, "av_smpte_436m_anc_append" };
extern void __elf_lazy_av_smpte_436m_anc_append(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_smpte_436m_anc_append\n___elf_lazy_av_smpte_436m_anc_append:\n\tadrp x16, ___elf_lazy_symbol_av_smpte_436m_anc_append@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_smpte_436m_anc_append@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_436m_anc_append = { 0, "av_smpte_436m_anc_append" };
__asm__(".text\n.align 2\n.globl _av_smpte_436m_anc_append\n_av_smpte_436m_anc_append:\n\tmflr r0\n\tbcl 20, 31, Lav_smpte_436m_anc_append$pb\nLav_smpte_436m_anc_append$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_smpte_436m_anc_append-Lav_smpte_436m_anc_append$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_smpte_436m_anc_append-Lav_smpte_436m_anc_append$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_smpte_436m_anc_append() {
	__asm__(".symbol_resolver _av_smpte_436m_anc_append");
#if defined(__arm64__)
	return __elf_lazy_av_smpte_436m_anc_append;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_smpte_436m_anc_append");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_436m_anc_encode = { 0, "av_smpte_436m_anc_encode" };
extern void __elf_lazy_av_smpte_436m_anc_encode(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_smpte_436m_anc_encode\n___elf_lazy_av_smpte_436m_anc_encode:\n\tadrp x16, ___elf_lazy_symbol_av_smpte_436m_anc_encode@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_smpte_436m_anc_encode@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_436m_anc_encode = { 0, "av_smpte_436m_anc_encode" };
__asm__(".text\n.align 2\n.globl _av_smpte_436m_anc_encode\n_av_smpte_436m_anc_encode:\n\tmflr r0\n\tbcl 20, 31, Lav_smpte_436m_anc_encode$pb\nLav_smpte_436m_anc_encode$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_smpte_436m_anc_encode-Lav_smpte_436m_anc_encode$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_smpte_436m_anc_encode-Lav_smpte_436m_anc_encode$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_smpte_436m_anc_encode() {
	__asm__(".symbol_resolver _av_smpte_436m_anc_encode");
#if defined(__arm64__)
	return __elf_lazy_av_smpte_436m_anc_encode;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_smpte_436m_anc_encode");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_436m_anc_iter_init = { 0, "av_smpte_436m_anc_iter_init" };
extern void __elf_lazy_av_smpte_436m_anc_iter_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_smpte_436m_anc_iter_init\n___elf_lazy_av_smpte_436m_anc_iter_init:\n\tadrp x16, ___elf_lazy_symbol_av_smpte_436m_anc_iter_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_smpte_436m_anc_iter_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_436m_anc_iter_init = { 0, "av_smpte_436m_anc_iter_init" };
__asm__(".text\n.align 2\n.globl _av_smpte_436m_anc_iter_init\n_av_smpte_436m_anc_iter_init:\n\tmflr r0\n\tbcl 20, 31, Lav_smpte_436m_anc_iter_init$pb\nLav_smpte_436m_anc_iter_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_smpte_436m_anc_iter_init-Lav_smpte_436m_anc_iter_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_smpte_436m_anc_iter_init-Lav_smpte_436m_anc_iter_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_smpte_436m_anc_iter_init() {
	__asm__(".symbol_resolver _av_smpte_436m_anc_iter_init");
#if defined(__arm64__)
	return __elf_lazy_av_smpte_436m_anc_iter_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_smpte_436m_anc_iter_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_436m_anc_iter_next = { 0, "av_smpte_436m_anc_iter_next" };
extern void __elf_lazy_av_smpte_436m_anc_iter_next(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_smpte_436m_anc_iter_next\n___elf_lazy_av_smpte_436m_anc_iter_next:\n\tadrp x16, ___elf_lazy_symbol_av_smpte_436m_anc_iter_next@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_smpte_436m_anc_iter_next@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_436m_anc_iter_next = { 0, "av_smpte_436m_anc_iter_next" };
__asm__(".text\n.align 2\n.globl _av_smpte_436m_anc_iter_next\n_av_smpte_436m_anc_iter_next:\n\tmflr r0\n\tbcl 20, 31, Lav_smpte_436m_anc_iter_next$pb\nLav_smpte_436m_anc_iter_next$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_smpte_436m_anc_iter_next-Lav_smpte_436m_anc_iter_next$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_smpte_436m_anc_iter_next-Lav_smpte_436m_anc_iter_next$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_smpte_436m_anc_iter_next() {
	__asm__(".symbol_resolver _av_smpte_436m_anc_iter_next");
#if defined(__arm64__)
	return __elf_lazy_av_smpte_436m_anc_iter_next;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_smpte_436m_anc_iter_next");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_436m_coded_anc_payload_size = { 0, "av_smpte_436m_coded_anc_payload_size" };
extern void __elf_lazy_av_smpte_436m_coded_anc_payload_size(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_smpte_436m_coded_anc_payload_size\n___elf_lazy_av_smpte_436m_coded_anc_payload_size:\n\tadrp x16, ___elf_lazy_symbol_av_smpte_436m_coded_anc_payload_size@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_smpte_436m_coded_anc_payload_size@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_436m_coded_anc_payload_size = { 0, "av_smpte_436m_coded_anc_payload_size" };
__asm__(".text\n.align 2\n.globl _av_smpte_436m_coded_anc_payload_size\n_av_smpte_436m_coded_anc_payload_size:\n\tmflr r0\n\tbcl 20, 31, Lav_smpte_436m_coded_anc_payload_size$pb\nLav_smpte_436m_coded_anc_payload_size$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_smpte_436m_coded_anc_payload_size-Lav_smpte_436m_coded_anc_payload_size$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_smpte_436m_coded_anc_payload_size-Lav_smpte_436m_coded_anc_payload_size$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_smpte_436m_coded_anc_payload_size() {
	__asm__(".symbol_resolver _av_smpte_436m_coded_anc_payload_size");
#if defined(__arm64__)
	return __elf_lazy_av_smpte_436m_coded_anc_payload_size;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_smpte_436m_coded_anc_payload_size");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_436m_coded_anc_validate = { 0, "av_smpte_436m_coded_anc_validate" };
extern void __elf_lazy_av_smpte_436m_coded_anc_validate(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_smpte_436m_coded_anc_validate\n___elf_lazy_av_smpte_436m_coded_anc_validate:\n\tadrp x16, ___elf_lazy_symbol_av_smpte_436m_coded_anc_validate@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_smpte_436m_coded_anc_validate@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_smpte_436m_coded_anc_validate = { 0, "av_smpte_436m_coded_anc_validate" };
__asm__(".text\n.align 2\n.globl _av_smpte_436m_coded_anc_validate\n_av_smpte_436m_coded_anc_validate:\n\tmflr r0\n\tbcl 20, 31, Lav_smpte_436m_coded_anc_validate$pb\nLav_smpte_436m_coded_anc_validate$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_smpte_436m_coded_anc_validate-Lav_smpte_436m_coded_anc_validate$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_smpte_436m_coded_anc_validate-Lav_smpte_436m_coded_anc_validate$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_smpte_436m_coded_anc_validate() {
	__asm__(".symbol_resolver _av_smpte_436m_coded_anc_validate");
#if defined(__arm64__)
	return __elf_lazy_av_smpte_436m_coded_anc_validate;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_smpte_436m_coded_anc_validate");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vdpau_bind_context = { 0, "av_vdpau_bind_context" };
extern void __elf_lazy_av_vdpau_bind_context(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_vdpau_bind_context\n___elf_lazy_av_vdpau_bind_context:\n\tadrp x16, ___elf_lazy_symbol_av_vdpau_bind_context@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_vdpau_bind_context@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vdpau_bind_context = { 0, "av_vdpau_bind_context" };
__asm__(".text\n.align 2\n.globl _av_vdpau_bind_context\n_av_vdpau_bind_context:\n\tmflr r0\n\tbcl 20, 31, Lav_vdpau_bind_context$pb\nLav_vdpau_bind_context$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_vdpau_bind_context-Lav_vdpau_bind_context$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_vdpau_bind_context-Lav_vdpau_bind_context$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_vdpau_bind_context() {
	__asm__(".symbol_resolver _av_vdpau_bind_context");
#if defined(__arm64__)
	return __elf_lazy_av_vdpau_bind_context;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_vdpau_bind_context");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vdpau_get_surface_parameters = { 0, "av_vdpau_get_surface_parameters" };
extern void __elf_lazy_av_vdpau_get_surface_parameters(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_vdpau_get_surface_parameters\n___elf_lazy_av_vdpau_get_surface_parameters:\n\tadrp x16, ___elf_lazy_symbol_av_vdpau_get_surface_parameters@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_vdpau_get_surface_parameters@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vdpau_get_surface_parameters = { 0, "av_vdpau_get_surface_parameters" };
__asm__(".text\n.align 2\n.globl _av_vdpau_get_surface_parameters\n_av_vdpau_get_surface_parameters:\n\tmflr r0\n\tbcl 20, 31, Lav_vdpau_get_surface_parameters$pb\nLav_vdpau_get_surface_parameters$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_vdpau_get_surface_parameters-Lav_vdpau_get_surface_parameters$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_vdpau_get_surface_parameters-Lav_vdpau_get_surface_parameters$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_vdpau_get_surface_parameters() {
	__asm__(".symbol_resolver _av_vdpau_get_surface_parameters");
#if defined(__arm64__)
	return __elf_lazy_av_vdpau_get_surface_parameters;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_vdpau_get_surface_parameters");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vorbis_parse_frame = { 0, "av_vorbis_parse_frame" };
extern void __elf_lazy_av_vorbis_parse_frame(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_vorbis_parse_frame\n___elf_lazy_av_vorbis_parse_frame:\n\tadrp x16, ___elf_lazy_symbol_av_vorbis_parse_frame@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_vorbis_parse_frame@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vorbis_parse_frame = { 0, "av_vorbis_parse_frame" };
__asm__(".text\n.align 2\n.globl _av_vorbis_parse_frame\n_av_vorbis_parse_frame:\n\tmflr r0\n\tbcl 20, 31, Lav_vorbis_parse_frame$pb\nLav_vorbis_parse_frame$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_vorbis_parse_frame-Lav_vorbis_parse_frame$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_vorbis_parse_frame-Lav_vorbis_parse_frame$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_vorbis_parse_frame() {
	__asm__(".symbol_resolver _av_vorbis_parse_frame");
#if defined(__arm64__)
	return __elf_lazy_av_vorbis_parse_frame;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_vorbis_parse_frame");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vorbis_parse_frame_flags = { 0, "av_vorbis_parse_frame_flags" };
extern void __elf_lazy_av_vorbis_parse_frame_flags(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_vorbis_parse_frame_flags\n___elf_lazy_av_vorbis_parse_frame_flags:\n\tadrp x16, ___elf_lazy_symbol_av_vorbis_parse_frame_flags@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_vorbis_parse_frame_flags@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vorbis_parse_frame_flags = { 0, "av_vorbis_parse_frame_flags" };
__asm__(".text\n.align 2\n.globl _av_vorbis_parse_frame_flags\n_av_vorbis_parse_frame_flags:\n\tmflr r0\n\tbcl 20, 31, Lav_vorbis_parse_frame_flags$pb\nLav_vorbis_parse_frame_flags$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_vorbis_parse_frame_flags-Lav_vorbis_parse_frame_flags$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_vorbis_parse_frame_flags-Lav_vorbis_parse_frame_flags$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_vorbis_parse_frame_flags() {
	__asm__(".symbol_resolver _av_vorbis_parse_frame_flags");
#if defined(__arm64__)
	return __elf_lazy_av_vorbis_parse_frame_flags;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_vorbis_parse_frame_flags");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vorbis_parse_free = { 0, "av_vorbis_parse_free" };
extern void __elf_lazy_av_vorbis_parse_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_vorbis_parse_free\n___elf_lazy_av_vorbis_parse_free:\n\tadrp x16, ___elf_lazy_symbol_av_vorbis_parse_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_vorbis_parse_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vorbis_parse_free = { 0, "av_vorbis_parse_free" };
__asm__(".text\n.align 2\n.globl _av_vorbis_parse_free\n_av_vorbis_parse_free:\n\tmflr r0\n\tbcl 20, 31, Lav_vorbis_parse_free$pb\nLav_vorbis_parse_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_vorbis_parse_free-Lav_vorbis_parse_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_vorbis_parse_free-Lav_vorbis_parse_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_vorbis_parse_free() {
	__asm__(".symbol_resolver _av_vorbis_parse_free");
#if defined(__arm64__)
	return __elf_lazy_av_vorbis_parse_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_vorbis_parse_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vorbis_parse_init = { 0, "av_vorbis_parse_init" };
extern void __elf_lazy_av_vorbis_parse_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_vorbis_parse_init\n___elf_lazy_av_vorbis_parse_init:\n\tadrp x16, ___elf_lazy_symbol_av_vorbis_parse_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_vorbis_parse_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vorbis_parse_init = { 0, "av_vorbis_parse_init" };
__asm__(".text\n.align 2\n.globl _av_vorbis_parse_init\n_av_vorbis_parse_init:\n\tmflr r0\n\tbcl 20, 31, Lav_vorbis_parse_init$pb\nLav_vorbis_parse_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_vorbis_parse_init-Lav_vorbis_parse_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_vorbis_parse_init-Lav_vorbis_parse_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_vorbis_parse_init() {
	__asm__(".symbol_resolver _av_vorbis_parse_init");
#if defined(__arm64__)
	return __elf_lazy_av_vorbis_parse_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_vorbis_parse_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vorbis_parse_reset = { 0, "av_vorbis_parse_reset" };
extern void __elf_lazy_av_vorbis_parse_reset(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_vorbis_parse_reset\n___elf_lazy_av_vorbis_parse_reset:\n\tadrp x16, ___elf_lazy_symbol_av_vorbis_parse_reset@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_vorbis_parse_reset@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_vorbis_parse_reset = { 0, "av_vorbis_parse_reset" };
__asm__(".text\n.align 2\n.globl _av_vorbis_parse_reset\n_av_vorbis_parse_reset:\n\tmflr r0\n\tbcl 20, 31, Lav_vorbis_parse_reset$pb\nLav_vorbis_parse_reset$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_vorbis_parse_reset-Lav_vorbis_parse_reset$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_vorbis_parse_reset-Lav_vorbis_parse_reset$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_vorbis_parse_reset() {
	__asm__(".symbol_resolver _av_vorbis_parse_reset");
#if defined(__arm64__)
	return __elf_lazy_av_vorbis_parse_reset;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_vorbis_parse_reset");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_xiphlacing = { 0, "av_xiphlacing" };
extern void __elf_lazy_av_xiphlacing(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_av_xiphlacing\n___elf_lazy_av_xiphlacing:\n\tadrp x16, ___elf_lazy_symbol_av_xiphlacing@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_av_xiphlacing@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_av_xiphlacing = { 0, "av_xiphlacing" };
__asm__(".text\n.align 2\n.globl _av_xiphlacing\n_av_xiphlacing:\n\tmflr r0\n\tbcl 20, 31, Lav_xiphlacing$pb\nLav_xiphlacing$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_av_xiphlacing-Lav_xiphlacing$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_av_xiphlacing-Lav_xiphlacing$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* av_xiphlacing() {
	__asm__(".symbol_resolver _av_xiphlacing");
#if defined(__arm64__)
	return __elf_lazy_av_xiphlacing;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_xiphlacing");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_align_dimensions = { 0, "avcodec_align_dimensions" };
extern void __elf_lazy_avcodec_align_dimensions(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_align_dimensions\n___elf_lazy_avcodec_align_dimensions:\n\tadrp x16, ___elf_lazy_symbol_avcodec_align_dimensions@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_align_dimensions@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_align_dimensions = { 0, "avcodec_align_dimensions" };
__asm__(".text\n.align 2\n.globl _avcodec_align_dimensions\n_avcodec_align_dimensions:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_align_dimensions$pb\nLavcodec_align_dimensions$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_align_dimensions-Lavcodec_align_dimensions$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_align_dimensions-Lavcodec_align_dimensions$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_align_dimensions() {
	__asm__(".symbol_resolver _avcodec_align_dimensions");
#if defined(__arm64__)
	return __elf_lazy_avcodec_align_dimensions;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_align_dimensions");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_align_dimensions2 = { 0, "avcodec_align_dimensions2" };
extern void __elf_lazy_avcodec_align_dimensions2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_align_dimensions2\n___elf_lazy_avcodec_align_dimensions2:\n\tadrp x16, ___elf_lazy_symbol_avcodec_align_dimensions2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_align_dimensions2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_align_dimensions2 = { 0, "avcodec_align_dimensions2" };
__asm__(".text\n.align 2\n.globl _avcodec_align_dimensions2\n_avcodec_align_dimensions2:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_align_dimensions2$pb\nLavcodec_align_dimensions2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_align_dimensions2-Lavcodec_align_dimensions2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_align_dimensions2-Lavcodec_align_dimensions2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_align_dimensions2() {
	__asm__(".symbol_resolver _avcodec_align_dimensions2");
#if defined(__arm64__)
	return __elf_lazy_avcodec_align_dimensions2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_align_dimensions2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_alloc_context3 = { 0, "avcodec_alloc_context3" };
extern void __elf_lazy_avcodec_alloc_context3(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_alloc_context3\n___elf_lazy_avcodec_alloc_context3:\n\tadrp x16, ___elf_lazy_symbol_avcodec_alloc_context3@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_alloc_context3@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_alloc_context3 = { 0, "avcodec_alloc_context3" };
__asm__(".text\n.align 2\n.globl _avcodec_alloc_context3\n_avcodec_alloc_context3:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_alloc_context3$pb\nLavcodec_alloc_context3$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_alloc_context3-Lavcodec_alloc_context3$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_alloc_context3-Lavcodec_alloc_context3$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_alloc_context3() {
	__asm__(".symbol_resolver _avcodec_alloc_context3");
#if defined(__arm64__)
	return __elf_lazy_avcodec_alloc_context3;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_alloc_context3");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_configuration = { 0, "avcodec_configuration" };
extern void __elf_lazy_avcodec_configuration(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_configuration\n___elf_lazy_avcodec_configuration:\n\tadrp x16, ___elf_lazy_symbol_avcodec_configuration@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_configuration@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_configuration = { 0, "avcodec_configuration" };
__asm__(".text\n.align 2\n.globl _avcodec_configuration\n_avcodec_configuration:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_configuration$pb\nLavcodec_configuration$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_configuration-Lavcodec_configuration$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_configuration-Lavcodec_configuration$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_configuration() {
	__asm__(".symbol_resolver _avcodec_configuration");
#if defined(__arm64__)
	return __elf_lazy_avcodec_configuration;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_configuration");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_dct_alloc = { 0, "avcodec_dct_alloc" };
extern void __elf_lazy_avcodec_dct_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_dct_alloc\n___elf_lazy_avcodec_dct_alloc:\n\tadrp x16, ___elf_lazy_symbol_avcodec_dct_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_dct_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_dct_alloc = { 0, "avcodec_dct_alloc" };
__asm__(".text\n.align 2\n.globl _avcodec_dct_alloc\n_avcodec_dct_alloc:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_dct_alloc$pb\nLavcodec_dct_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_dct_alloc-Lavcodec_dct_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_dct_alloc-Lavcodec_dct_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_dct_alloc() {
	__asm__(".symbol_resolver _avcodec_dct_alloc");
#if defined(__arm64__)
	return __elf_lazy_avcodec_dct_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_dct_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_dct_get_class = { 0, "avcodec_dct_get_class" };
extern void __elf_lazy_avcodec_dct_get_class(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_dct_get_class\n___elf_lazy_avcodec_dct_get_class:\n\tadrp x16, ___elf_lazy_symbol_avcodec_dct_get_class@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_dct_get_class@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_dct_get_class = { 0, "avcodec_dct_get_class" };
__asm__(".text\n.align 2\n.globl _avcodec_dct_get_class\n_avcodec_dct_get_class:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_dct_get_class$pb\nLavcodec_dct_get_class$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_dct_get_class-Lavcodec_dct_get_class$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_dct_get_class-Lavcodec_dct_get_class$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_dct_get_class() {
	__asm__(".symbol_resolver _avcodec_dct_get_class");
#if defined(__arm64__)
	return __elf_lazy_avcodec_dct_get_class;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_dct_get_class");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_dct_init = { 0, "avcodec_dct_init" };
extern void __elf_lazy_avcodec_dct_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_dct_init\n___elf_lazy_avcodec_dct_init:\n\tadrp x16, ___elf_lazy_symbol_avcodec_dct_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_dct_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_dct_init = { 0, "avcodec_dct_init" };
__asm__(".text\n.align 2\n.globl _avcodec_dct_init\n_avcodec_dct_init:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_dct_init$pb\nLavcodec_dct_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_dct_init-Lavcodec_dct_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_dct_init-Lavcodec_dct_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_dct_init() {
	__asm__(".symbol_resolver _avcodec_dct_init");
#if defined(__arm64__)
	return __elf_lazy_avcodec_dct_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_dct_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_decode_subtitle2 = { 0, "avcodec_decode_subtitle2" };
extern void __elf_lazy_avcodec_decode_subtitle2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_decode_subtitle2\n___elf_lazy_avcodec_decode_subtitle2:\n\tadrp x16, ___elf_lazy_symbol_avcodec_decode_subtitle2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_decode_subtitle2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_decode_subtitle2 = { 0, "avcodec_decode_subtitle2" };
__asm__(".text\n.align 2\n.globl _avcodec_decode_subtitle2\n_avcodec_decode_subtitle2:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_decode_subtitle2$pb\nLavcodec_decode_subtitle2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_decode_subtitle2-Lavcodec_decode_subtitle2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_decode_subtitle2-Lavcodec_decode_subtitle2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_decode_subtitle2() {
	__asm__(".symbol_resolver _avcodec_decode_subtitle2");
#if defined(__arm64__)
	return __elf_lazy_avcodec_decode_subtitle2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_decode_subtitle2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_default_execute = { 0, "avcodec_default_execute" };
extern void __elf_lazy_avcodec_default_execute(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_default_execute\n___elf_lazy_avcodec_default_execute:\n\tadrp x16, ___elf_lazy_symbol_avcodec_default_execute@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_default_execute@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_default_execute = { 0, "avcodec_default_execute" };
__asm__(".text\n.align 2\n.globl _avcodec_default_execute\n_avcodec_default_execute:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_default_execute$pb\nLavcodec_default_execute$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_default_execute-Lavcodec_default_execute$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_default_execute-Lavcodec_default_execute$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_default_execute() {
	__asm__(".symbol_resolver _avcodec_default_execute");
#if defined(__arm64__)
	return __elf_lazy_avcodec_default_execute;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_default_execute");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_default_execute2 = { 0, "avcodec_default_execute2" };
extern void __elf_lazy_avcodec_default_execute2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_default_execute2\n___elf_lazy_avcodec_default_execute2:\n\tadrp x16, ___elf_lazy_symbol_avcodec_default_execute2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_default_execute2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_default_execute2 = { 0, "avcodec_default_execute2" };
__asm__(".text\n.align 2\n.globl _avcodec_default_execute2\n_avcodec_default_execute2:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_default_execute2$pb\nLavcodec_default_execute2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_default_execute2-Lavcodec_default_execute2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_default_execute2-Lavcodec_default_execute2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_default_execute2() {
	__asm__(".symbol_resolver _avcodec_default_execute2");
#if defined(__arm64__)
	return __elf_lazy_avcodec_default_execute2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_default_execute2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_default_get_buffer2 = { 0, "avcodec_default_get_buffer2" };
extern void __elf_lazy_avcodec_default_get_buffer2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_default_get_buffer2\n___elf_lazy_avcodec_default_get_buffer2:\n\tadrp x16, ___elf_lazy_symbol_avcodec_default_get_buffer2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_default_get_buffer2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_default_get_buffer2 = { 0, "avcodec_default_get_buffer2" };
__asm__(".text\n.align 2\n.globl _avcodec_default_get_buffer2\n_avcodec_default_get_buffer2:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_default_get_buffer2$pb\nLavcodec_default_get_buffer2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_default_get_buffer2-Lavcodec_default_get_buffer2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_default_get_buffer2-Lavcodec_default_get_buffer2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_default_get_buffer2() {
	__asm__(".symbol_resolver _avcodec_default_get_buffer2");
#if defined(__arm64__)
	return __elf_lazy_avcodec_default_get_buffer2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_default_get_buffer2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_default_get_encode_buffer = { 0, "avcodec_default_get_encode_buffer" };
extern void __elf_lazy_avcodec_default_get_encode_buffer(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_default_get_encode_buffer\n___elf_lazy_avcodec_default_get_encode_buffer:\n\tadrp x16, ___elf_lazy_symbol_avcodec_default_get_encode_buffer@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_default_get_encode_buffer@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_default_get_encode_buffer = { 0, "avcodec_default_get_encode_buffer" };
__asm__(".text\n.align 2\n.globl _avcodec_default_get_encode_buffer\n_avcodec_default_get_encode_buffer:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_default_get_encode_buffer$pb\nLavcodec_default_get_encode_buffer$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_default_get_encode_buffer-Lavcodec_default_get_encode_buffer$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_default_get_encode_buffer-Lavcodec_default_get_encode_buffer$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_default_get_encode_buffer() {
	__asm__(".symbol_resolver _avcodec_default_get_encode_buffer");
#if defined(__arm64__)
	return __elf_lazy_avcodec_default_get_encode_buffer;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_default_get_encode_buffer");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_default_get_format = { 0, "avcodec_default_get_format" };
extern void __elf_lazy_avcodec_default_get_format(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_default_get_format\n___elf_lazy_avcodec_default_get_format:\n\tadrp x16, ___elf_lazy_symbol_avcodec_default_get_format@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_default_get_format@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_default_get_format = { 0, "avcodec_default_get_format" };
__asm__(".text\n.align 2\n.globl _avcodec_default_get_format\n_avcodec_default_get_format:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_default_get_format$pb\nLavcodec_default_get_format$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_default_get_format-Lavcodec_default_get_format$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_default_get_format-Lavcodec_default_get_format$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_default_get_format() {
	__asm__(".symbol_resolver _avcodec_default_get_format");
#if defined(__arm64__)
	return __elf_lazy_avcodec_default_get_format;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_default_get_format");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_descriptor_get = { 0, "avcodec_descriptor_get" };
extern void __elf_lazy_avcodec_descriptor_get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_descriptor_get\n___elf_lazy_avcodec_descriptor_get:\n\tadrp x16, ___elf_lazy_symbol_avcodec_descriptor_get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_descriptor_get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_descriptor_get = { 0, "avcodec_descriptor_get" };
__asm__(".text\n.align 2\n.globl _avcodec_descriptor_get\n_avcodec_descriptor_get:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_descriptor_get$pb\nLavcodec_descriptor_get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_descriptor_get-Lavcodec_descriptor_get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_descriptor_get-Lavcodec_descriptor_get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_descriptor_get() {
	__asm__(".symbol_resolver _avcodec_descriptor_get");
#if defined(__arm64__)
	return __elf_lazy_avcodec_descriptor_get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_descriptor_get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_descriptor_get_by_name = { 0, "avcodec_descriptor_get_by_name" };
extern void __elf_lazy_avcodec_descriptor_get_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_descriptor_get_by_name\n___elf_lazy_avcodec_descriptor_get_by_name:\n\tadrp x16, ___elf_lazy_symbol_avcodec_descriptor_get_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_descriptor_get_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_descriptor_get_by_name = { 0, "avcodec_descriptor_get_by_name" };
__asm__(".text\n.align 2\n.globl _avcodec_descriptor_get_by_name\n_avcodec_descriptor_get_by_name:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_descriptor_get_by_name$pb\nLavcodec_descriptor_get_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_descriptor_get_by_name-Lavcodec_descriptor_get_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_descriptor_get_by_name-Lavcodec_descriptor_get_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_descriptor_get_by_name() {
	__asm__(".symbol_resolver _avcodec_descriptor_get_by_name");
#if defined(__arm64__)
	return __elf_lazy_avcodec_descriptor_get_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_descriptor_get_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_descriptor_next = { 0, "avcodec_descriptor_next" };
extern void __elf_lazy_avcodec_descriptor_next(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_descriptor_next\n___elf_lazy_avcodec_descriptor_next:\n\tadrp x16, ___elf_lazy_symbol_avcodec_descriptor_next@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_descriptor_next@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_descriptor_next = { 0, "avcodec_descriptor_next" };
__asm__(".text\n.align 2\n.globl _avcodec_descriptor_next\n_avcodec_descriptor_next:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_descriptor_next$pb\nLavcodec_descriptor_next$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_descriptor_next-Lavcodec_descriptor_next$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_descriptor_next-Lavcodec_descriptor_next$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_descriptor_next() {
	__asm__(".symbol_resolver _avcodec_descriptor_next");
#if defined(__arm64__)
	return __elf_lazy_avcodec_descriptor_next;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_descriptor_next");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_encode_subtitle = { 0, "avcodec_encode_subtitle" };
extern void __elf_lazy_avcodec_encode_subtitle(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_encode_subtitle\n___elf_lazy_avcodec_encode_subtitle:\n\tadrp x16, ___elf_lazy_symbol_avcodec_encode_subtitle@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_encode_subtitle@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_encode_subtitle = { 0, "avcodec_encode_subtitle" };
__asm__(".text\n.align 2\n.globl _avcodec_encode_subtitle\n_avcodec_encode_subtitle:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_encode_subtitle$pb\nLavcodec_encode_subtitle$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_encode_subtitle-Lavcodec_encode_subtitle$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_encode_subtitle-Lavcodec_encode_subtitle$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_encode_subtitle() {
	__asm__(".symbol_resolver _avcodec_encode_subtitle");
#if defined(__arm64__)
	return __elf_lazy_avcodec_encode_subtitle;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_encode_subtitle");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_fill_audio_frame = { 0, "avcodec_fill_audio_frame" };
extern void __elf_lazy_avcodec_fill_audio_frame(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_fill_audio_frame\n___elf_lazy_avcodec_fill_audio_frame:\n\tadrp x16, ___elf_lazy_symbol_avcodec_fill_audio_frame@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_fill_audio_frame@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_fill_audio_frame = { 0, "avcodec_fill_audio_frame" };
__asm__(".text\n.align 2\n.globl _avcodec_fill_audio_frame\n_avcodec_fill_audio_frame:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_fill_audio_frame$pb\nLavcodec_fill_audio_frame$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_fill_audio_frame-Lavcodec_fill_audio_frame$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_fill_audio_frame-Lavcodec_fill_audio_frame$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_fill_audio_frame() {
	__asm__(".symbol_resolver _avcodec_fill_audio_frame");
#if defined(__arm64__)
	return __elf_lazy_avcodec_fill_audio_frame;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_fill_audio_frame");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_find_best_pix_fmt_of_list = { 0, "avcodec_find_best_pix_fmt_of_list" };
extern void __elf_lazy_avcodec_find_best_pix_fmt_of_list(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_find_best_pix_fmt_of_list\n___elf_lazy_avcodec_find_best_pix_fmt_of_list:\n\tadrp x16, ___elf_lazy_symbol_avcodec_find_best_pix_fmt_of_list@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_find_best_pix_fmt_of_list@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_find_best_pix_fmt_of_list = { 0, "avcodec_find_best_pix_fmt_of_list" };
__asm__(".text\n.align 2\n.globl _avcodec_find_best_pix_fmt_of_list\n_avcodec_find_best_pix_fmt_of_list:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_find_best_pix_fmt_of_list$pb\nLavcodec_find_best_pix_fmt_of_list$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_find_best_pix_fmt_of_list-Lavcodec_find_best_pix_fmt_of_list$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_find_best_pix_fmt_of_list-Lavcodec_find_best_pix_fmt_of_list$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_find_best_pix_fmt_of_list() {
	__asm__(".symbol_resolver _avcodec_find_best_pix_fmt_of_list");
#if defined(__arm64__)
	return __elf_lazy_avcodec_find_best_pix_fmt_of_list;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_find_best_pix_fmt_of_list");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_find_decoder = { 0, "avcodec_find_decoder" };
extern void __elf_lazy_avcodec_find_decoder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_find_decoder\n___elf_lazy_avcodec_find_decoder:\n\tadrp x16, ___elf_lazy_symbol_avcodec_find_decoder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_find_decoder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_find_decoder = { 0, "avcodec_find_decoder" };
__asm__(".text\n.align 2\n.globl _avcodec_find_decoder\n_avcodec_find_decoder:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_find_decoder$pb\nLavcodec_find_decoder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_find_decoder-Lavcodec_find_decoder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_find_decoder-Lavcodec_find_decoder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_find_decoder() {
	__asm__(".symbol_resolver _avcodec_find_decoder");
#if defined(__arm64__)
	return __elf_lazy_avcodec_find_decoder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_find_decoder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_find_decoder_by_name = { 0, "avcodec_find_decoder_by_name" };
extern void __elf_lazy_avcodec_find_decoder_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_find_decoder_by_name\n___elf_lazy_avcodec_find_decoder_by_name:\n\tadrp x16, ___elf_lazy_symbol_avcodec_find_decoder_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_find_decoder_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_find_decoder_by_name = { 0, "avcodec_find_decoder_by_name" };
__asm__(".text\n.align 2\n.globl _avcodec_find_decoder_by_name\n_avcodec_find_decoder_by_name:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_find_decoder_by_name$pb\nLavcodec_find_decoder_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_find_decoder_by_name-Lavcodec_find_decoder_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_find_decoder_by_name-Lavcodec_find_decoder_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_find_decoder_by_name() {
	__asm__(".symbol_resolver _avcodec_find_decoder_by_name");
#if defined(__arm64__)
	return __elf_lazy_avcodec_find_decoder_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_find_decoder_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_find_encoder = { 0, "avcodec_find_encoder" };
extern void __elf_lazy_avcodec_find_encoder(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_find_encoder\n___elf_lazy_avcodec_find_encoder:\n\tadrp x16, ___elf_lazy_symbol_avcodec_find_encoder@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_find_encoder@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_find_encoder = { 0, "avcodec_find_encoder" };
__asm__(".text\n.align 2\n.globl _avcodec_find_encoder\n_avcodec_find_encoder:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_find_encoder$pb\nLavcodec_find_encoder$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_find_encoder-Lavcodec_find_encoder$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_find_encoder-Lavcodec_find_encoder$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_find_encoder() {
	__asm__(".symbol_resolver _avcodec_find_encoder");
#if defined(__arm64__)
	return __elf_lazy_avcodec_find_encoder;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_find_encoder");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_find_encoder_by_name = { 0, "avcodec_find_encoder_by_name" };
extern void __elf_lazy_avcodec_find_encoder_by_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_find_encoder_by_name\n___elf_lazy_avcodec_find_encoder_by_name:\n\tadrp x16, ___elf_lazy_symbol_avcodec_find_encoder_by_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_find_encoder_by_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_find_encoder_by_name = { 0, "avcodec_find_encoder_by_name" };
__asm__(".text\n.align 2\n.globl _avcodec_find_encoder_by_name\n_avcodec_find_encoder_by_name:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_find_encoder_by_name$pb\nLavcodec_find_encoder_by_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_find_encoder_by_name-Lavcodec_find_encoder_by_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_find_encoder_by_name-Lavcodec_find_encoder_by_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_find_encoder_by_name() {
	__asm__(".symbol_resolver _avcodec_find_encoder_by_name");
#if defined(__arm64__)
	return __elf_lazy_avcodec_find_encoder_by_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_find_encoder_by_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_flush_buffers = { 0, "avcodec_flush_buffers" };
extern void __elf_lazy_avcodec_flush_buffers(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_flush_buffers\n___elf_lazy_avcodec_flush_buffers:\n\tadrp x16, ___elf_lazy_symbol_avcodec_flush_buffers@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_flush_buffers@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_flush_buffers = { 0, "avcodec_flush_buffers" };
__asm__(".text\n.align 2\n.globl _avcodec_flush_buffers\n_avcodec_flush_buffers:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_flush_buffers$pb\nLavcodec_flush_buffers$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_flush_buffers-Lavcodec_flush_buffers$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_flush_buffers-Lavcodec_flush_buffers$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_flush_buffers() {
	__asm__(".symbol_resolver _avcodec_flush_buffers");
#if defined(__arm64__)
	return __elf_lazy_avcodec_flush_buffers;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_flush_buffers");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_free_context = { 0, "avcodec_free_context" };
extern void __elf_lazy_avcodec_free_context(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_free_context\n___elf_lazy_avcodec_free_context:\n\tadrp x16, ___elf_lazy_symbol_avcodec_free_context@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_free_context@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_free_context = { 0, "avcodec_free_context" };
__asm__(".text\n.align 2\n.globl _avcodec_free_context\n_avcodec_free_context:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_free_context$pb\nLavcodec_free_context$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_free_context-Lavcodec_free_context$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_free_context-Lavcodec_free_context$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_free_context() {
	__asm__(".symbol_resolver _avcodec_free_context");
#if defined(__arm64__)
	return __elf_lazy_avcodec_free_context;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_free_context");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_get_class = { 0, "avcodec_get_class" };
extern void __elf_lazy_avcodec_get_class(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_get_class\n___elf_lazy_avcodec_get_class:\n\tadrp x16, ___elf_lazy_symbol_avcodec_get_class@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_get_class@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_get_class = { 0, "avcodec_get_class" };
__asm__(".text\n.align 2\n.globl _avcodec_get_class\n_avcodec_get_class:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_get_class$pb\nLavcodec_get_class$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_get_class-Lavcodec_get_class$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_get_class-Lavcodec_get_class$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_get_class() {
	__asm__(".symbol_resolver _avcodec_get_class");
#if defined(__arm64__)
	return __elf_lazy_avcodec_get_class;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_get_class");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_get_hw_config = { 0, "avcodec_get_hw_config" };
extern void __elf_lazy_avcodec_get_hw_config(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_get_hw_config\n___elf_lazy_avcodec_get_hw_config:\n\tadrp x16, ___elf_lazy_symbol_avcodec_get_hw_config@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_get_hw_config@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_get_hw_config = { 0, "avcodec_get_hw_config" };
__asm__(".text\n.align 2\n.globl _avcodec_get_hw_config\n_avcodec_get_hw_config:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_get_hw_config$pb\nLavcodec_get_hw_config$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_get_hw_config-Lavcodec_get_hw_config$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_get_hw_config-Lavcodec_get_hw_config$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_get_hw_config() {
	__asm__(".symbol_resolver _avcodec_get_hw_config");
#if defined(__arm64__)
	return __elf_lazy_avcodec_get_hw_config;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_get_hw_config");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_get_hw_frames_parameters = { 0, "avcodec_get_hw_frames_parameters" };
extern void __elf_lazy_avcodec_get_hw_frames_parameters(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_get_hw_frames_parameters\n___elf_lazy_avcodec_get_hw_frames_parameters:\n\tadrp x16, ___elf_lazy_symbol_avcodec_get_hw_frames_parameters@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_get_hw_frames_parameters@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_get_hw_frames_parameters = { 0, "avcodec_get_hw_frames_parameters" };
__asm__(".text\n.align 2\n.globl _avcodec_get_hw_frames_parameters\n_avcodec_get_hw_frames_parameters:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_get_hw_frames_parameters$pb\nLavcodec_get_hw_frames_parameters$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_get_hw_frames_parameters-Lavcodec_get_hw_frames_parameters$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_get_hw_frames_parameters-Lavcodec_get_hw_frames_parameters$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_get_hw_frames_parameters() {
	__asm__(".symbol_resolver _avcodec_get_hw_frames_parameters");
#if defined(__arm64__)
	return __elf_lazy_avcodec_get_hw_frames_parameters;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_get_hw_frames_parameters");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_get_name = { 0, "avcodec_get_name" };
extern void __elf_lazy_avcodec_get_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_get_name\n___elf_lazy_avcodec_get_name:\n\tadrp x16, ___elf_lazy_symbol_avcodec_get_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_get_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_get_name = { 0, "avcodec_get_name" };
__asm__(".text\n.align 2\n.globl _avcodec_get_name\n_avcodec_get_name:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_get_name$pb\nLavcodec_get_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_get_name-Lavcodec_get_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_get_name-Lavcodec_get_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_get_name() {
	__asm__(".symbol_resolver _avcodec_get_name");
#if defined(__arm64__)
	return __elf_lazy_avcodec_get_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_get_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_get_subtitle_rect_class = { 0, "avcodec_get_subtitle_rect_class" };
extern void __elf_lazy_avcodec_get_subtitle_rect_class(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_get_subtitle_rect_class\n___elf_lazy_avcodec_get_subtitle_rect_class:\n\tadrp x16, ___elf_lazy_symbol_avcodec_get_subtitle_rect_class@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_get_subtitle_rect_class@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_get_subtitle_rect_class = { 0, "avcodec_get_subtitle_rect_class" };
__asm__(".text\n.align 2\n.globl _avcodec_get_subtitle_rect_class\n_avcodec_get_subtitle_rect_class:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_get_subtitle_rect_class$pb\nLavcodec_get_subtitle_rect_class$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_get_subtitle_rect_class-Lavcodec_get_subtitle_rect_class$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_get_subtitle_rect_class-Lavcodec_get_subtitle_rect_class$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_get_subtitle_rect_class() {
	__asm__(".symbol_resolver _avcodec_get_subtitle_rect_class");
#if defined(__arm64__)
	return __elf_lazy_avcodec_get_subtitle_rect_class;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_get_subtitle_rect_class");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_get_supported_config = { 0, "avcodec_get_supported_config" };
extern void __elf_lazy_avcodec_get_supported_config(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_get_supported_config\n___elf_lazy_avcodec_get_supported_config:\n\tadrp x16, ___elf_lazy_symbol_avcodec_get_supported_config@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_get_supported_config@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_get_supported_config = { 0, "avcodec_get_supported_config" };
__asm__(".text\n.align 2\n.globl _avcodec_get_supported_config\n_avcodec_get_supported_config:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_get_supported_config$pb\nLavcodec_get_supported_config$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_get_supported_config-Lavcodec_get_supported_config$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_get_supported_config-Lavcodec_get_supported_config$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_get_supported_config() {
	__asm__(".symbol_resolver _avcodec_get_supported_config");
#if defined(__arm64__)
	return __elf_lazy_avcodec_get_supported_config;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_get_supported_config");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_get_type = { 0, "avcodec_get_type" };
extern void __elf_lazy_avcodec_get_type(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_get_type\n___elf_lazy_avcodec_get_type:\n\tadrp x16, ___elf_lazy_symbol_avcodec_get_type@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_get_type@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_get_type = { 0, "avcodec_get_type" };
__asm__(".text\n.align 2\n.globl _avcodec_get_type\n_avcodec_get_type:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_get_type$pb\nLavcodec_get_type$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_get_type-Lavcodec_get_type$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_get_type-Lavcodec_get_type$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_get_type() {
	__asm__(".symbol_resolver _avcodec_get_type");
#if defined(__arm64__)
	return __elf_lazy_avcodec_get_type;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_get_type");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_is_open = { 0, "avcodec_is_open" };
extern void __elf_lazy_avcodec_is_open(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_is_open\n___elf_lazy_avcodec_is_open:\n\tadrp x16, ___elf_lazy_symbol_avcodec_is_open@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_is_open@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_is_open = { 0, "avcodec_is_open" };
__asm__(".text\n.align 2\n.globl _avcodec_is_open\n_avcodec_is_open:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_is_open$pb\nLavcodec_is_open$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_is_open-Lavcodec_is_open$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_is_open-Lavcodec_is_open$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_is_open() {
	__asm__(".symbol_resolver _avcodec_is_open");
#if defined(__arm64__)
	return __elf_lazy_avcodec_is_open;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_is_open");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_license = { 0, "avcodec_license" };
extern void __elf_lazy_avcodec_license(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_license\n___elf_lazy_avcodec_license:\n\tadrp x16, ___elf_lazy_symbol_avcodec_license@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_license@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_license = { 0, "avcodec_license" };
__asm__(".text\n.align 2\n.globl _avcodec_license\n_avcodec_license:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_license$pb\nLavcodec_license$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_license-Lavcodec_license$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_license-Lavcodec_license$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_license() {
	__asm__(".symbol_resolver _avcodec_license");
#if defined(__arm64__)
	return __elf_lazy_avcodec_license;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_license");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_open2 = { 0, "avcodec_open2" };
extern void __elf_lazy_avcodec_open2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_open2\n___elf_lazy_avcodec_open2:\n\tadrp x16, ___elf_lazy_symbol_avcodec_open2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_open2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_open2 = { 0, "avcodec_open2" };
__asm__(".text\n.align 2\n.globl _avcodec_open2\n_avcodec_open2:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_open2$pb\nLavcodec_open2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_open2-Lavcodec_open2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_open2-Lavcodec_open2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_open2() {
	__asm__(".symbol_resolver _avcodec_open2");
#if defined(__arm64__)
	return __elf_lazy_avcodec_open2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_open2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_parameters_alloc = { 0, "avcodec_parameters_alloc" };
extern void __elf_lazy_avcodec_parameters_alloc(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_parameters_alloc\n___elf_lazy_avcodec_parameters_alloc:\n\tadrp x16, ___elf_lazy_symbol_avcodec_parameters_alloc@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_parameters_alloc@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_parameters_alloc = { 0, "avcodec_parameters_alloc" };
__asm__(".text\n.align 2\n.globl _avcodec_parameters_alloc\n_avcodec_parameters_alloc:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_parameters_alloc$pb\nLavcodec_parameters_alloc$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_parameters_alloc-Lavcodec_parameters_alloc$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_parameters_alloc-Lavcodec_parameters_alloc$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_parameters_alloc() {
	__asm__(".symbol_resolver _avcodec_parameters_alloc");
#if defined(__arm64__)
	return __elf_lazy_avcodec_parameters_alloc;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_parameters_alloc");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_parameters_copy = { 0, "avcodec_parameters_copy" };
extern void __elf_lazy_avcodec_parameters_copy(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_parameters_copy\n___elf_lazy_avcodec_parameters_copy:\n\tadrp x16, ___elf_lazy_symbol_avcodec_parameters_copy@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_parameters_copy@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_parameters_copy = { 0, "avcodec_parameters_copy" };
__asm__(".text\n.align 2\n.globl _avcodec_parameters_copy\n_avcodec_parameters_copy:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_parameters_copy$pb\nLavcodec_parameters_copy$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_parameters_copy-Lavcodec_parameters_copy$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_parameters_copy-Lavcodec_parameters_copy$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_parameters_copy() {
	__asm__(".symbol_resolver _avcodec_parameters_copy");
#if defined(__arm64__)
	return __elf_lazy_avcodec_parameters_copy;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_parameters_copy");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_parameters_free = { 0, "avcodec_parameters_free" };
extern void __elf_lazy_avcodec_parameters_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_parameters_free\n___elf_lazy_avcodec_parameters_free:\n\tadrp x16, ___elf_lazy_symbol_avcodec_parameters_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_parameters_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_parameters_free = { 0, "avcodec_parameters_free" };
__asm__(".text\n.align 2\n.globl _avcodec_parameters_free\n_avcodec_parameters_free:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_parameters_free$pb\nLavcodec_parameters_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_parameters_free-Lavcodec_parameters_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_parameters_free-Lavcodec_parameters_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_parameters_free() {
	__asm__(".symbol_resolver _avcodec_parameters_free");
#if defined(__arm64__)
	return __elf_lazy_avcodec_parameters_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_parameters_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_parameters_from_context = { 0, "avcodec_parameters_from_context" };
extern void __elf_lazy_avcodec_parameters_from_context(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_parameters_from_context\n___elf_lazy_avcodec_parameters_from_context:\n\tadrp x16, ___elf_lazy_symbol_avcodec_parameters_from_context@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_parameters_from_context@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_parameters_from_context = { 0, "avcodec_parameters_from_context" };
__asm__(".text\n.align 2\n.globl _avcodec_parameters_from_context\n_avcodec_parameters_from_context:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_parameters_from_context$pb\nLavcodec_parameters_from_context$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_parameters_from_context-Lavcodec_parameters_from_context$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_parameters_from_context-Lavcodec_parameters_from_context$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_parameters_from_context() {
	__asm__(".symbol_resolver _avcodec_parameters_from_context");
#if defined(__arm64__)
	return __elf_lazy_avcodec_parameters_from_context;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_parameters_from_context");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_parameters_to_context = { 0, "avcodec_parameters_to_context" };
extern void __elf_lazy_avcodec_parameters_to_context(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_parameters_to_context\n___elf_lazy_avcodec_parameters_to_context:\n\tadrp x16, ___elf_lazy_symbol_avcodec_parameters_to_context@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_parameters_to_context@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_parameters_to_context = { 0, "avcodec_parameters_to_context" };
__asm__(".text\n.align 2\n.globl _avcodec_parameters_to_context\n_avcodec_parameters_to_context:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_parameters_to_context$pb\nLavcodec_parameters_to_context$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_parameters_to_context-Lavcodec_parameters_to_context$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_parameters_to_context-Lavcodec_parameters_to_context$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_parameters_to_context() {
	__asm__(".symbol_resolver _avcodec_parameters_to_context");
#if defined(__arm64__)
	return __elf_lazy_avcodec_parameters_to_context;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_parameters_to_context");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_pix_fmt_to_codec_tag = { 0, "avcodec_pix_fmt_to_codec_tag" };
extern void __elf_lazy_avcodec_pix_fmt_to_codec_tag(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_pix_fmt_to_codec_tag\n___elf_lazy_avcodec_pix_fmt_to_codec_tag:\n\tadrp x16, ___elf_lazy_symbol_avcodec_pix_fmt_to_codec_tag@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_pix_fmt_to_codec_tag@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_pix_fmt_to_codec_tag = { 0, "avcodec_pix_fmt_to_codec_tag" };
__asm__(".text\n.align 2\n.globl _avcodec_pix_fmt_to_codec_tag\n_avcodec_pix_fmt_to_codec_tag:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_pix_fmt_to_codec_tag$pb\nLavcodec_pix_fmt_to_codec_tag$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_pix_fmt_to_codec_tag-Lavcodec_pix_fmt_to_codec_tag$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_pix_fmt_to_codec_tag-Lavcodec_pix_fmt_to_codec_tag$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_pix_fmt_to_codec_tag() {
	__asm__(".symbol_resolver _avcodec_pix_fmt_to_codec_tag");
#if defined(__arm64__)
	return __elf_lazy_avcodec_pix_fmt_to_codec_tag;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_pix_fmt_to_codec_tag");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_profile_name = { 0, "avcodec_profile_name" };
extern void __elf_lazy_avcodec_profile_name(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_profile_name\n___elf_lazy_avcodec_profile_name:\n\tadrp x16, ___elf_lazy_symbol_avcodec_profile_name@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_profile_name@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_profile_name = { 0, "avcodec_profile_name" };
__asm__(".text\n.align 2\n.globl _avcodec_profile_name\n_avcodec_profile_name:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_profile_name$pb\nLavcodec_profile_name$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_profile_name-Lavcodec_profile_name$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_profile_name-Lavcodec_profile_name$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_profile_name() {
	__asm__(".symbol_resolver _avcodec_profile_name");
#if defined(__arm64__)
	return __elf_lazy_avcodec_profile_name;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_profile_name");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_receive_frame = { 0, "avcodec_receive_frame" };
extern void __elf_lazy_avcodec_receive_frame(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_receive_frame\n___elf_lazy_avcodec_receive_frame:\n\tadrp x16, ___elf_lazy_symbol_avcodec_receive_frame@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_receive_frame@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_receive_frame = { 0, "avcodec_receive_frame" };
__asm__(".text\n.align 2\n.globl _avcodec_receive_frame\n_avcodec_receive_frame:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_receive_frame$pb\nLavcodec_receive_frame$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_receive_frame-Lavcodec_receive_frame$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_receive_frame-Lavcodec_receive_frame$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_receive_frame() {
	__asm__(".symbol_resolver _avcodec_receive_frame");
#if defined(__arm64__)
	return __elf_lazy_avcodec_receive_frame;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_receive_frame");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_receive_frame_flags = { 0, "avcodec_receive_frame_flags" };
extern void __elf_lazy_avcodec_receive_frame_flags(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_receive_frame_flags\n___elf_lazy_avcodec_receive_frame_flags:\n\tadrp x16, ___elf_lazy_symbol_avcodec_receive_frame_flags@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_receive_frame_flags@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_receive_frame_flags = { 0, "avcodec_receive_frame_flags" };
__asm__(".text\n.align 2\n.globl _avcodec_receive_frame_flags\n_avcodec_receive_frame_flags:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_receive_frame_flags$pb\nLavcodec_receive_frame_flags$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_receive_frame_flags-Lavcodec_receive_frame_flags$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_receive_frame_flags-Lavcodec_receive_frame_flags$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_receive_frame_flags() {
	__asm__(".symbol_resolver _avcodec_receive_frame_flags");
#if defined(__arm64__)
	return __elf_lazy_avcodec_receive_frame_flags;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_receive_frame_flags");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_receive_packet = { 0, "avcodec_receive_packet" };
extern void __elf_lazy_avcodec_receive_packet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_receive_packet\n___elf_lazy_avcodec_receive_packet:\n\tadrp x16, ___elf_lazy_symbol_avcodec_receive_packet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_receive_packet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_receive_packet = { 0, "avcodec_receive_packet" };
__asm__(".text\n.align 2\n.globl _avcodec_receive_packet\n_avcodec_receive_packet:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_receive_packet$pb\nLavcodec_receive_packet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_receive_packet-Lavcodec_receive_packet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_receive_packet-Lavcodec_receive_packet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_receive_packet() {
	__asm__(".symbol_resolver _avcodec_receive_packet");
#if defined(__arm64__)
	return __elf_lazy_avcodec_receive_packet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_receive_packet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_send_frame = { 0, "avcodec_send_frame" };
extern void __elf_lazy_avcodec_send_frame(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_send_frame\n___elf_lazy_avcodec_send_frame:\n\tadrp x16, ___elf_lazy_symbol_avcodec_send_frame@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_send_frame@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_send_frame = { 0, "avcodec_send_frame" };
__asm__(".text\n.align 2\n.globl _avcodec_send_frame\n_avcodec_send_frame:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_send_frame$pb\nLavcodec_send_frame$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_send_frame-Lavcodec_send_frame$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_send_frame-Lavcodec_send_frame$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_send_frame() {
	__asm__(".symbol_resolver _avcodec_send_frame");
#if defined(__arm64__)
	return __elf_lazy_avcodec_send_frame;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_send_frame");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_send_packet = { 0, "avcodec_send_packet" };
extern void __elf_lazy_avcodec_send_packet(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_send_packet\n___elf_lazy_avcodec_send_packet:\n\tadrp x16, ___elf_lazy_symbol_avcodec_send_packet@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_send_packet@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_send_packet = { 0, "avcodec_send_packet" };
__asm__(".text\n.align 2\n.globl _avcodec_send_packet\n_avcodec_send_packet:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_send_packet$pb\nLavcodec_send_packet$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_send_packet-Lavcodec_send_packet$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_send_packet-Lavcodec_send_packet$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_send_packet() {
	__asm__(".symbol_resolver _avcodec_send_packet");
#if defined(__arm64__)
	return __elf_lazy_avcodec_send_packet;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_send_packet");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_string = { 0, "avcodec_string" };
extern void __elf_lazy_avcodec_string(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_string\n___elf_lazy_avcodec_string:\n\tadrp x16, ___elf_lazy_symbol_avcodec_string@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_string@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_string = { 0, "avcodec_string" };
__asm__(".text\n.align 2\n.globl _avcodec_string\n_avcodec_string:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_string$pb\nLavcodec_string$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_string-Lavcodec_string$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_string-Lavcodec_string$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_string() {
	__asm__(".symbol_resolver _avcodec_string");
#if defined(__arm64__)
	return __elf_lazy_avcodec_string;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_string");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_version = { 0, "avcodec_version" };
extern void __elf_lazy_avcodec_version(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avcodec_version\n___elf_lazy_avcodec_version:\n\tadrp x16, ___elf_lazy_symbol_avcodec_version@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avcodec_version@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avcodec_version = { 0, "avcodec_version" };
__asm__(".text\n.align 2\n.globl _avcodec_version\n_avcodec_version:\n\tmflr r0\n\tbcl 20, 31, Lavcodec_version$pb\nLavcodec_version$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avcodec_version-Lavcodec_version$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avcodec_version-Lavcodec_version$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avcodec_version() {
	__asm__(".symbol_resolver _avcodec_version");
#if defined(__arm64__)
	return __elf_lazy_avcodec_version;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avcodec_version");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_ac3_parse_header = { 0, "avpriv_ac3_parse_header" };
extern void __elf_lazy_avpriv_ac3_parse_header(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_ac3_parse_header\n___elf_lazy_avpriv_ac3_parse_header:\n\tadrp x16, ___elf_lazy_symbol_avpriv_ac3_parse_header@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_ac3_parse_header@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_ac3_parse_header = { 0, "avpriv_ac3_parse_header" };
__asm__(".text\n.align 2\n.globl _avpriv_ac3_parse_header\n_avpriv_ac3_parse_header:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_ac3_parse_header$pb\nLavpriv_ac3_parse_header$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_ac3_parse_header-Lavpriv_ac3_parse_header$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_ac3_parse_header-Lavpriv_ac3_parse_header$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_ac3_parse_header() {
	__asm__(".symbol_resolver _avpriv_ac3_parse_header");
#if defined(__arm64__)
	return __elf_lazy_avpriv_ac3_parse_header;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_ac3_parse_header");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_adts_header_parse = { 0, "avpriv_adts_header_parse" };
extern void __elf_lazy_avpriv_adts_header_parse(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_adts_header_parse\n___elf_lazy_avpriv_adts_header_parse:\n\tadrp x16, ___elf_lazy_symbol_avpriv_adts_header_parse@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_adts_header_parse@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_adts_header_parse = { 0, "avpriv_adts_header_parse" };
__asm__(".text\n.align 2\n.globl _avpriv_adts_header_parse\n_avpriv_adts_header_parse:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_adts_header_parse$pb\nLavpriv_adts_header_parse$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_adts_header_parse-Lavpriv_adts_header_parse$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_adts_header_parse-Lavpriv_adts_header_parse$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_adts_header_parse() {
	__asm__(".symbol_resolver _avpriv_adts_header_parse");
#if defined(__arm64__)
	return __elf_lazy_avpriv_adts_header_parse;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_adts_header_parse");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_codec_get_cap_skip_frame_fill_param = { 0, "avpriv_codec_get_cap_skip_frame_fill_param" };
extern void __elf_lazy_avpriv_codec_get_cap_skip_frame_fill_param(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_codec_get_cap_skip_frame_fill_param\n___elf_lazy_avpriv_codec_get_cap_skip_frame_fill_param:\n\tadrp x16, ___elf_lazy_symbol_avpriv_codec_get_cap_skip_frame_fill_param@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_codec_get_cap_skip_frame_fill_param@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_codec_get_cap_skip_frame_fill_param = { 0, "avpriv_codec_get_cap_skip_frame_fill_param" };
__asm__(".text\n.align 2\n.globl _avpriv_codec_get_cap_skip_frame_fill_param\n_avpriv_codec_get_cap_skip_frame_fill_param:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_codec_get_cap_skip_frame_fill_param$pb\nLavpriv_codec_get_cap_skip_frame_fill_param$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_codec_get_cap_skip_frame_fill_param-Lavpriv_codec_get_cap_skip_frame_fill_param$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_codec_get_cap_skip_frame_fill_param-Lavpriv_codec_get_cap_skip_frame_fill_param$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_codec_get_cap_skip_frame_fill_param() {
	__asm__(".symbol_resolver _avpriv_codec_get_cap_skip_frame_fill_param");
#if defined(__arm64__)
	return __elf_lazy_avpriv_codec_get_cap_skip_frame_fill_param;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_codec_get_cap_skip_frame_fill_param");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_dca_convert_bitstream = { 0, "avpriv_dca_convert_bitstream" };
extern void __elf_lazy_avpriv_dca_convert_bitstream(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_dca_convert_bitstream\n___elf_lazy_avpriv_dca_convert_bitstream:\n\tadrp x16, ___elf_lazy_symbol_avpriv_dca_convert_bitstream@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_dca_convert_bitstream@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_dca_convert_bitstream = { 0, "avpriv_dca_convert_bitstream" };
__asm__(".text\n.align 2\n.globl _avpriv_dca_convert_bitstream\n_avpriv_dca_convert_bitstream:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_dca_convert_bitstream$pb\nLavpriv_dca_convert_bitstream$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_dca_convert_bitstream-Lavpriv_dca_convert_bitstream$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_dca_convert_bitstream-Lavpriv_dca_convert_bitstream$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_dca_convert_bitstream() {
	__asm__(".symbol_resolver _avpriv_dca_convert_bitstream");
#if defined(__arm64__)
	return __elf_lazy_avpriv_dca_convert_bitstream;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_dca_convert_bitstream");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_dca_parse_core_frame_header = { 0, "avpriv_dca_parse_core_frame_header" };
extern void __elf_lazy_avpriv_dca_parse_core_frame_header(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_dca_parse_core_frame_header\n___elf_lazy_avpriv_dca_parse_core_frame_header:\n\tadrp x16, ___elf_lazy_symbol_avpriv_dca_parse_core_frame_header@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_dca_parse_core_frame_header@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_dca_parse_core_frame_header = { 0, "avpriv_dca_parse_core_frame_header" };
__asm__(".text\n.align 2\n.globl _avpriv_dca_parse_core_frame_header\n_avpriv_dca_parse_core_frame_header:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_dca_parse_core_frame_header$pb\nLavpriv_dca_parse_core_frame_header$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_dca_parse_core_frame_header-Lavpriv_dca_parse_core_frame_header$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_dca_parse_core_frame_header-Lavpriv_dca_parse_core_frame_header$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_dca_parse_core_frame_header() {
	__asm__(".symbol_resolver _avpriv_dca_parse_core_frame_header");
#if defined(__arm64__)
	return __elf_lazy_avpriv_dca_parse_core_frame_header;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_dca_parse_core_frame_header");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_elbg_do = { 0, "avpriv_elbg_do" };
extern void __elf_lazy_avpriv_elbg_do(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_elbg_do\n___elf_lazy_avpriv_elbg_do:\n\tadrp x16, ___elf_lazy_symbol_avpriv_elbg_do@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_elbg_do@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_elbg_do = { 0, "avpriv_elbg_do" };
__asm__(".text\n.align 2\n.globl _avpriv_elbg_do\n_avpriv_elbg_do:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_elbg_do$pb\nLavpriv_elbg_do$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_elbg_do-Lavpriv_elbg_do$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_elbg_do-Lavpriv_elbg_do$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_elbg_do() {
	__asm__(".symbol_resolver _avpriv_elbg_do");
#if defined(__arm64__)
	return __elf_lazy_avpriv_elbg_do;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_elbg_do");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_elbg_free = { 0, "avpriv_elbg_free" };
extern void __elf_lazy_avpriv_elbg_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_elbg_free\n___elf_lazy_avpriv_elbg_free:\n\tadrp x16, ___elf_lazy_symbol_avpriv_elbg_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_elbg_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_elbg_free = { 0, "avpriv_elbg_free" };
__asm__(".text\n.align 2\n.globl _avpriv_elbg_free\n_avpriv_elbg_free:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_elbg_free$pb\nLavpriv_elbg_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_elbg_free-Lavpriv_elbg_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_elbg_free-Lavpriv_elbg_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_elbg_free() {
	__asm__(".symbol_resolver _avpriv_elbg_free");
#if defined(__arm64__)
	return __elf_lazy_avpriv_elbg_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_elbg_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_exif_decode_ifd = { 0, "avpriv_exif_decode_ifd" };
extern void __elf_lazy_avpriv_exif_decode_ifd(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_exif_decode_ifd\n___elf_lazy_avpriv_exif_decode_ifd:\n\tadrp x16, ___elf_lazy_symbol_avpriv_exif_decode_ifd@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_exif_decode_ifd@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_exif_decode_ifd = { 0, "avpriv_exif_decode_ifd" };
__asm__(".text\n.align 2\n.globl _avpriv_exif_decode_ifd\n_avpriv_exif_decode_ifd:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_exif_decode_ifd$pb\nLavpriv_exif_decode_ifd$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_exif_decode_ifd-Lavpriv_exif_decode_ifd$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_exif_decode_ifd-Lavpriv_exif_decode_ifd$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_exif_decode_ifd() {
	__asm__(".symbol_resolver _avpriv_exif_decode_ifd");
#if defined(__arm64__)
	return __elf_lazy_avpriv_exif_decode_ifd;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_exif_decode_ifd");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_find_start_code = { 0, "avpriv_find_start_code" };
extern void __elf_lazy_avpriv_find_start_code(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_find_start_code\n___elf_lazy_avpriv_find_start_code:\n\tadrp x16, ___elf_lazy_symbol_avpriv_find_start_code@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_find_start_code@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_find_start_code = { 0, "avpriv_find_start_code" };
__asm__(".text\n.align 2\n.globl _avpriv_find_start_code\n_avpriv_find_start_code:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_find_start_code$pb\nLavpriv_find_start_code$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_find_start_code-Lavpriv_find_start_code$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_find_start_code-Lavpriv_find_start_code$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_find_start_code() {
	__asm__(".symbol_resolver _avpriv_find_start_code");
#if defined(__arm64__)
	return __elf_lazy_avpriv_find_start_code;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_find_start_code");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_fits_header_init = { 0, "avpriv_fits_header_init" };
extern void __elf_lazy_avpriv_fits_header_init(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_fits_header_init\n___elf_lazy_avpriv_fits_header_init:\n\tadrp x16, ___elf_lazy_symbol_avpriv_fits_header_init@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_fits_header_init@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_fits_header_init = { 0, "avpriv_fits_header_init" };
__asm__(".text\n.align 2\n.globl _avpriv_fits_header_init\n_avpriv_fits_header_init:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_fits_header_init$pb\nLavpriv_fits_header_init$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_fits_header_init-Lavpriv_fits_header_init$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_fits_header_init-Lavpriv_fits_header_init$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_fits_header_init() {
	__asm__(".symbol_resolver _avpriv_fits_header_init");
#if defined(__arm64__)
	return __elf_lazy_avpriv_fits_header_init;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_fits_header_init");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_fits_header_parse_line = { 0, "avpriv_fits_header_parse_line" };
extern void __elf_lazy_avpriv_fits_header_parse_line(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_fits_header_parse_line\n___elf_lazy_avpriv_fits_header_parse_line:\n\tadrp x16, ___elf_lazy_symbol_avpriv_fits_header_parse_line@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_fits_header_parse_line@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_fits_header_parse_line = { 0, "avpriv_fits_header_parse_line" };
__asm__(".text\n.align 2\n.globl _avpriv_fits_header_parse_line\n_avpriv_fits_header_parse_line:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_fits_header_parse_line$pb\nLavpriv_fits_header_parse_line$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_fits_header_parse_line-Lavpriv_fits_header_parse_line$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_fits_header_parse_line-Lavpriv_fits_header_parse_line$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_fits_header_parse_line() {
	__asm__(".symbol_resolver _avpriv_fits_header_parse_line");
#if defined(__arm64__)
	return __elf_lazy_avpriv_fits_header_parse_line;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_fits_header_parse_line");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_h264_has_num_reorder_frames = { 0, "avpriv_h264_has_num_reorder_frames" };
extern void __elf_lazy_avpriv_h264_has_num_reorder_frames(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_h264_has_num_reorder_frames\n___elf_lazy_avpriv_h264_has_num_reorder_frames:\n\tadrp x16, ___elf_lazy_symbol_avpriv_h264_has_num_reorder_frames@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_h264_has_num_reorder_frames@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_h264_has_num_reorder_frames = { 0, "avpriv_h264_has_num_reorder_frames" };
__asm__(".text\n.align 2\n.globl _avpriv_h264_has_num_reorder_frames\n_avpriv_h264_has_num_reorder_frames:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_h264_has_num_reorder_frames$pb\nLavpriv_h264_has_num_reorder_frames$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_h264_has_num_reorder_frames-Lavpriv_h264_has_num_reorder_frames$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_h264_has_num_reorder_frames-Lavpriv_h264_has_num_reorder_frames$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_h264_has_num_reorder_frames() {
	__asm__(".symbol_resolver _avpriv_h264_has_num_reorder_frames");
#if defined(__arm64__)
	return __elf_lazy_avpriv_h264_has_num_reorder_frames;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_h264_has_num_reorder_frames");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_mpeg4audio_get_config2 = { 0, "avpriv_mpeg4audio_get_config2" };
extern void __elf_lazy_avpriv_mpeg4audio_get_config2(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_mpeg4audio_get_config2\n___elf_lazy_avpriv_mpeg4audio_get_config2:\n\tadrp x16, ___elf_lazy_symbol_avpriv_mpeg4audio_get_config2@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_mpeg4audio_get_config2@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_mpeg4audio_get_config2 = { 0, "avpriv_mpeg4audio_get_config2" };
__asm__(".text\n.align 2\n.globl _avpriv_mpeg4audio_get_config2\n_avpriv_mpeg4audio_get_config2:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_mpeg4audio_get_config2$pb\nLavpriv_mpeg4audio_get_config2$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_mpeg4audio_get_config2-Lavpriv_mpeg4audio_get_config2$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_mpeg4audio_get_config2-Lavpriv_mpeg4audio_get_config2$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_mpeg4audio_get_config2() {
	__asm__(".symbol_resolver _avpriv_mpeg4audio_get_config2");
#if defined(__arm64__)
	return __elf_lazy_avpriv_mpeg4audio_get_config2;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_mpeg4audio_get_config2");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_mpegaudio_decode_header = { 0, "avpriv_mpegaudio_decode_header" };
extern void __elf_lazy_avpriv_mpegaudio_decode_header(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_mpegaudio_decode_header\n___elf_lazy_avpriv_mpegaudio_decode_header:\n\tadrp x16, ___elf_lazy_symbol_avpriv_mpegaudio_decode_header@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_mpegaudio_decode_header@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_mpegaudio_decode_header = { 0, "avpriv_mpegaudio_decode_header" };
__asm__(".text\n.align 2\n.globl _avpriv_mpegaudio_decode_header\n_avpriv_mpegaudio_decode_header:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_mpegaudio_decode_header$pb\nLavpriv_mpegaudio_decode_header$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_mpegaudio_decode_header-Lavpriv_mpegaudio_decode_header$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_mpegaudio_decode_header-Lavpriv_mpegaudio_decode_header$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_mpegaudio_decode_header() {
	__asm__(".symbol_resolver _avpriv_mpegaudio_decode_header");
#if defined(__arm64__)
	return __elf_lazy_avpriv_mpegaudio_decode_header;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_mpegaudio_decode_header");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_packet_list_free = { 0, "avpriv_packet_list_free" };
extern void __elf_lazy_avpriv_packet_list_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_packet_list_free\n___elf_lazy_avpriv_packet_list_free:\n\tadrp x16, ___elf_lazy_symbol_avpriv_packet_list_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_packet_list_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_packet_list_free = { 0, "avpriv_packet_list_free" };
__asm__(".text\n.align 2\n.globl _avpriv_packet_list_free\n_avpriv_packet_list_free:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_packet_list_free$pb\nLavpriv_packet_list_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_packet_list_free-Lavpriv_packet_list_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_packet_list_free-Lavpriv_packet_list_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_packet_list_free() {
	__asm__(".symbol_resolver _avpriv_packet_list_free");
#if defined(__arm64__)
	return __elf_lazy_avpriv_packet_list_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_packet_list_free");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_packet_list_get = { 0, "avpriv_packet_list_get" };
extern void __elf_lazy_avpriv_packet_list_get(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_packet_list_get\n___elf_lazy_avpriv_packet_list_get:\n\tadrp x16, ___elf_lazy_symbol_avpriv_packet_list_get@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_packet_list_get@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_packet_list_get = { 0, "avpriv_packet_list_get" };
__asm__(".text\n.align 2\n.globl _avpriv_packet_list_get\n_avpriv_packet_list_get:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_packet_list_get$pb\nLavpriv_packet_list_get$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_packet_list_get-Lavpriv_packet_list_get$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_packet_list_get-Lavpriv_packet_list_get$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_packet_list_get() {
	__asm__(".symbol_resolver _avpriv_packet_list_get");
#if defined(__arm64__)
	return __elf_lazy_avpriv_packet_list_get;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_packet_list_get");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_packet_list_put = { 0, "avpriv_packet_list_put" };
extern void __elf_lazy_avpriv_packet_list_put(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_packet_list_put\n___elf_lazy_avpriv_packet_list_put:\n\tadrp x16, ___elf_lazy_symbol_avpriv_packet_list_put@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_packet_list_put@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_packet_list_put = { 0, "avpriv_packet_list_put" };
__asm__(".text\n.align 2\n.globl _avpriv_packet_list_put\n_avpriv_packet_list_put:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_packet_list_put$pb\nLavpriv_packet_list_put$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_packet_list_put-Lavpriv_packet_list_put$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_packet_list_put-Lavpriv_packet_list_put$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_packet_list_put() {
	__asm__(".symbol_resolver _avpriv_packet_list_put");
#if defined(__arm64__)
	return __elf_lazy_avpriv_packet_list_put;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_packet_list_put");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_pix_fmt_find = { 0, "avpriv_pix_fmt_find" };
extern void __elf_lazy_avpriv_pix_fmt_find(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_pix_fmt_find\n___elf_lazy_avpriv_pix_fmt_find:\n\tadrp x16, ___elf_lazy_symbol_avpriv_pix_fmt_find@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_pix_fmt_find@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_pix_fmt_find = { 0, "avpriv_pix_fmt_find" };
__asm__(".text\n.align 2\n.globl _avpriv_pix_fmt_find\n_avpriv_pix_fmt_find:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_pix_fmt_find$pb\nLavpriv_pix_fmt_find$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_pix_fmt_find-Lavpriv_pix_fmt_find$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_pix_fmt_find-Lavpriv_pix_fmt_find$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_pix_fmt_find() {
	__asm__(".symbol_resolver _avpriv_pix_fmt_find");
#if defined(__arm64__)
	return __elf_lazy_avpriv_pix_fmt_find;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_pix_fmt_find");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_split_xiph_headers = { 0, "avpriv_split_xiph_headers" };
extern void __elf_lazy_avpriv_split_xiph_headers(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_split_xiph_headers\n___elf_lazy_avpriv_split_xiph_headers:\n\tadrp x16, ___elf_lazy_symbol_avpriv_split_xiph_headers@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_split_xiph_headers@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_split_xiph_headers = { 0, "avpriv_split_xiph_headers" };
__asm__(".text\n.align 2\n.globl _avpriv_split_xiph_headers\n_avpriv_split_xiph_headers:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_split_xiph_headers$pb\nLavpriv_split_xiph_headers$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_split_xiph_headers-Lavpriv_split_xiph_headers$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_split_xiph_headers-Lavpriv_split_xiph_headers$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_split_xiph_headers() {
	__asm__(".symbol_resolver _avpriv_split_xiph_headers");
#if defined(__arm64__)
	return __elf_lazy_avpriv_split_xiph_headers;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_split_xiph_headers");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_tak_parse_streaminfo = { 0, "avpriv_tak_parse_streaminfo" };
extern void __elf_lazy_avpriv_tak_parse_streaminfo(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avpriv_tak_parse_streaminfo\n___elf_lazy_avpriv_tak_parse_streaminfo:\n\tadrp x16, ___elf_lazy_symbol_avpriv_tak_parse_streaminfo@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avpriv_tak_parse_streaminfo@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avpriv_tak_parse_streaminfo = { 0, "avpriv_tak_parse_streaminfo" };
__asm__(".text\n.align 2\n.globl _avpriv_tak_parse_streaminfo\n_avpriv_tak_parse_streaminfo:\n\tmflr r0\n\tbcl 20, 31, Lavpriv_tak_parse_streaminfo$pb\nLavpriv_tak_parse_streaminfo$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avpriv_tak_parse_streaminfo-Lavpriv_tak_parse_streaminfo$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avpriv_tak_parse_streaminfo-Lavpriv_tak_parse_streaminfo$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avpriv_tak_parse_streaminfo() {
	__asm__(".symbol_resolver _avpriv_tak_parse_streaminfo");
#if defined(__arm64__)
	return __elf_lazy_avpriv_tak_parse_streaminfo;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avpriv_tak_parse_streaminfo");
}
#endif

#if defined(__arm64__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avsubtitle_free = { 0, "avsubtitle_free" };
extern void __elf_lazy_avsubtitle_free(void);
__asm__(".text\n.p2align 2\n.private_extern ___elf_lazy_avsubtitle_free\n___elf_lazy_avsubtitle_free:\n\tadrp x16, ___elf_lazy_symbol_avsubtitle_free@PAGE\n\tadd x16, x16, ___elf_lazy_symbol_avsubtitle_free@PAGEOFF\n\tb ___elf_lazy_common\n");
#endif
#if defined(__ppc__)
__attribute__((visibility("hidden"), used))
struct lazy_symbol __elf_lazy_symbol_avsubtitle_free = { 0, "avsubtitle_free" };
__asm__(".text\n.align 2\n.globl _avsubtitle_free\n_avsubtitle_free:\n\tmflr r0\n\tbcl 20, 31, Lavsubtitle_free$pb\nLavsubtitle_free$pb:\n\tmflr r11\n\tmtlr r0\n\taddis r11, r11, ha16(___elf_lazy_symbol_avsubtitle_free-Lavsubtitle_free$pb)\n\taddi r11, r11, lo16(___elf_lazy_symbol_avsubtitle_free-Lavsubtitle_free$pb)\n\tb ___elf_lazy_common\n");
#else
WRAPGEN_RESOLVER void* avsubtitle_free() {
	__asm__(".symbol_resolver _avsubtitle_free");
#if defined(__arm64__)
	return __elf_lazy_avsubtitle_free;
#endif
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "avsubtitle_free");
}
#endif

asm(".section __TEXT,__elfname\n.private_extern ___elfname\n___elfname: .asciz \"libavcodec.so.62\"");
void* __elf_get_av_codec_ffversion(void) {
	open_library();
	return _elfcalls->dlsym_fatal(lib_handle, "av_codec_ffversion");
}

